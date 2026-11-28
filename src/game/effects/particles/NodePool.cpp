#include "game/effects/particles/NodePool.h"

#include "core/Log.h"
#include "game/effects/particles/PoolCarry.h"

namespace {

const char* const kSrcFile = "C:\\Nek\\VRAPPLVS\\TRUCK\\mmt.cpp";
const char* const kSrcDate = "Dec  4 2007";
const char* const kAssertFmt =
    "Assertion violated: %s, File = %s, Line = #%ld Date = %s ";

} // namespace

// --- NodePool ---

// 0x579390
NodePool::NodePool(int32 capacity) {
    mUsed     = nullptr;
    mFree     = nullptr;
    mCapacity = capacity;
}

// 0x5793B0
NodePool::~NodePool() {
    DestroyUsedNodes();
    mFree     = nullptr;
    mCapacity = 0;
}

void NodePool::DestroyUsedNodes() {
    PoolNode* node = mUsed;
    while (node) {
        PoolNode* next = node->mNext; // снимается до разрушения узла
        // Deleting dtor: dtor наследника и PoolFree
        delete node;
        node = next;
    }
    mUsed = nullptr;
}

// 0x5793F0
PoolNode* NodePool::Next(PoolNode* node) const {
    if (!node) {
        return mUsed;
    }
    return node->mNext;
}

// 0x579410
PoolNode* NodePool::PopFree() {
    PoolNode* node = mFree;
    if (!node) {
        return nullptr;
    }

    // mPrev снимается до любых правок связей: он уедет новой голове свободного списка
    PoolNode* savedPrev   = node->mPrev;
    PoolNode* newFreeHead = node->mNext;

    if (mUsed) {
        // вставка в голову занятого списка
        node->mPrev  = mUsed->mPrev;
        node->mNext  = mUsed;
        mUsed->mPrev = node;
        mUsed        = node;
    } else {
        mUsed       = node;
        node->mNext = nullptr;
        node->mPrev = nullptr;
    }

    mFree = newFreeHead;
    if (newFreeHead) {
        newFreeHead->mPrev = savedPrev;
    }
    return node;
}

// 0x579480
void NodePool::PushFree(PoolNode* node) {
    if (!node) {
        // Сообщение об ошибке не прерывает выполнение: следующая строка разыменовывает NULL
        KingLogPrintf(kKingLogError, kAssertFmt, "pThis != NULL", kSrcFile, 108, kSrcDate);
    }

    if (mUsed == node) {
        mUsed = node->mNext;
    }
    if (node->mNext) {
        node->mNext->mPrev = node->mPrev;
    }
    if (node->mPrev) {
        node->mPrev->mNext = node->mNext;
    }

    if (!mFree) {
        mFree       = node;
        node->mNext = nullptr;
        node->mPrev = nullptr;
    } else {
        node->mPrev  = mFree->mPrev;
        node->mNext  = mFree;
        mFree->mPrev = node;
        mFree        = node;
    }
}

// --- Свободные функции пула ---

// 0x579310
PoolNode* PoolAlloc(int32 size, NodePool* pool) {
    (void)size; // размер не нужен: страйд задаёт Preallocate

    if (!pool) {
        // Сообщение об ошибке не прерывает выполнение: дальше PopFree разыменовывает NULL
        KingLogPrintf(kKingLogError, kAssertFmt, "pool != NULL", kSrcFile, 25, kSrcDate);
    }

    PoolNode* node = pool->PopFree();
    if (!node) {
        return nullptr; // пул исчерпан
    }

    gPoolCarryDead = 0;
    gPoolCarryNext = node->mNext;
    gPoolCarryPrev = node->mPrev;
    gPoolCarryPool = node->mPool;

    // PoolNode::PoolNode тут же перезаписывает mPool значением из глобала-переноса;
    // безвредно, узел навсегда принадлежит своему пулу
    node->mPool = pool;
    node->mDead = 0;
    return node;
}

// 0x579380
void PoolFree(PoolNode* node) {
    // NULL не проверяется
    node->mPool->PushFree(node);
}
