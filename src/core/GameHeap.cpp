#include "core/GameHeap.h"

#include "platform/Platform.h"

#include <atomic>
#include <cstdlib>
#include <new>

// Пуловый аллокатор игры - SGI `__default_alloc_template<true,0>`

namespace {

struct PoolObj {
    PoolObj* mNext;
};

PoolObj* gPoolFreeListHeads[17] = {}; // 0x68D1E0
// `_S_node_allocator_lock`: 0 свободен, 1 занят
std::atomic<int32> gPoolLock {}; // 0x68D224
// `_STL_mutex_spin<0>::__max` и `__last`
uint32 gPoolSpinMax  = 30; // 0x66C83C
uint32 gPoolSpinLast = 0;  // 0x68D228
// `__malloc_alloc_template<0>::__malloc_alloc_oom_handler`
void (*gPoolOomHandler)() = nullptr; // 0x68D22C
// `_S_heap_size`, `_S_start_free`, `_S_end_free`
uint32 gPoolHeapSize = 0;       // 0x68D230
char* gPoolStartFree = nullptr; // 0x68D234
char* gPoolEndFree   = nullptr; // 0x68D238

const uint32 kPoolMaxBytes = 0x80;

PoolObj** FreeListFor(uint32 size) {
    return &gPoolFreeListHeads[(size + 7) >> 3];
}

// 0x401AA0 - `_STL_mutex_spin<0>::_M_do_lock`
void PoolLock() {
    if (gPoolLock.exchange(1) == 0) {
        return;
    }
    const uint32 spinMax   = gPoolSpinMax;
    const uint32 lastSpins = gPoolSpinLast;
    volatile uint32 junk   = 17;
    for (uint32 i = 0; i < spinMax; ++i) {
        if (i < lastSpins / 2 || gPoolLock) {
            junk *= junk;
            junk *= junk;
            junk *= junk;
            junk *= junk;
            continue;
        }
        if (!gPoolLock.exchange(1)) {
            gPoolSpinLast = i;
            gPoolSpinMax  = 1000;
            return;
        }
    }
    gPoolSpinMax = 30;
    for (int32 i = 0;; ++i) {
        int32 logNsec = i + 6;
        if (logNsec > 27) {
            logNsec = 27;
        }
        if (!gPoolLock.exchange(1)) {
            return;
        }
        if (logNsec <= 20) {
            platform::SleepMs(0);
        } else {
            platform::SleepMs(1u << (logNsec - 20));
        }
    }
}

void PoolUnlock() {
    gPoolLock.store(0, std::memory_order_release);
}

struct PoolLockGuard {
    PoolLockGuard() { PoolLock(); }
    ~PoolLockGuard() { PoolUnlock(); }
};

// 0x44BFB0 - `__malloc_alloc_template<0>::allocate`: malloc и цикл
// oom-обработчика, без обработчика - bad_alloc
void* MallocAllocate(uint32 size) {
    void* result = malloc(size);
    while (!result) {
        if (!gPoolOomHandler) {
            throw std::bad_alloc();
        }
        gPoolOomHandler();
        result = malloc(size);
    }
    return result;
}

// 0x45A480 - `_S_chunk_alloc`: кусок под nobjs объектов размера size (size уже кратен 8);
// nobjs может уменьшиться
char* ChunkAlloc(uint32 size, int32& nobjs) {
    const uint32 totalBytes = size * nobjs;
    const uint32 bytesLeft  = static_cast<uint32>(gPoolEndFree - gPoolStartFree);
    if (bytesLeft >= totalBytes) {
        char* const result = gPoolStartFree;
        gPoolStartFree += totalBytes;
        return result;
    }
    if (bytesLeft >= size) {
        nobjs              = static_cast<int32>(bytesLeft / size);
        char* const result = gPoolStartFree;
        gPoolStartFree += size * nobjs;
        return result;
    }
    const uint32 bytesToGet = 2 * totalBytes + (((gPoolHeapSize >> 4) + 7) & ~7u);
    if (bytesLeft > 0) {
        PoolObj** const freeList                          = FreeListFor(bytesLeft);
        reinterpret_cast<PoolObj*>(gPoolStartFree)->mNext = *freeList;
        *freeList                                         = reinterpret_cast<PoolObj*>(gPoolStartFree);
    }
    gPoolStartFree = static_cast<char*>(malloc(bytesToGet));
    if (!gPoolStartFree) {
        for (uint32 i = size; i <= kPoolMaxBytes; i += 8) {
            PoolObj** const freeList = FreeListFor(i);
            PoolObj* const p         = *freeList;
            if (p) {
                *freeList      = p->mNext;
                gPoolStartFree = reinterpret_cast<char*>(p);
                gPoolEndFree   = gPoolStartFree + i;
                return ChunkAlloc(size, nobjs);
            }
        }
        gPoolEndFree   = nullptr;
        gPoolStartFree = static_cast<char*>(MallocAllocate(bytesToGet));
    }
    gPoolHeapSize += bytesToGet;
    gPoolEndFree = gPoolStartFree + bytesToGet;
    return ChunkAlloc(size, nobjs);
}

// 0x44C010 - `_S_refill`: взять кусок на 20 объектов, первый отдать, остальные сцепить
// во freelist своего класса
void* Refill(uint32 size) {
    int32 nobjs       = 20;
    char* const chunk = ChunkAlloc(size, nobjs);
    if (nobjs == 1) {
        return chunk;
    }
    PoolObj* next      = reinterpret_cast<PoolObj*>(chunk + size);
    *FreeListFor(size) = next;
    for (int32 i = 1;; ++i) {
        PoolObj* const current = next;
        next                   = reinterpret_cast<PoolObj*>(reinterpret_cast<char*>(next) + size);
        if (nobjs - 1 == i) {
            current->mNext = nullptr;
            break;
        }
        current->mNext = next;
    }
    return chunk;
}

} // namespace

const char* const gPoolFreeListsText = reinterpret_cast<const char*>(gPoolFreeListHeads);

// 0x44BA00
void* GamePoolAlloc(uint32 size) {
    if (size > kPoolMaxBytes) {
        return MallocAllocate(size);
    }
    PoolObj** const freeList = FreeListFor(size);
    PoolLockGuard lock;
    PoolObj* const result = *freeList;
    if (!result) {
        return Refill((size + 7) & ~7u);
    }
    *freeList = result->mNext;
    return result;
}

// 0x44B760
void GamePoolFree(void* ptr, uint32 size) {
    if (size > kPoolMaxBytes) {
        free(ptr);
        return;
    }
    PoolObj** const freeList = FreeListFor(size);
    PoolLock();
    PoolObj* const node = static_cast<PoolObj*>(ptr);
    node->mNext         = *freeList;
    *freeList           = node;
    PoolUnlock();
}
