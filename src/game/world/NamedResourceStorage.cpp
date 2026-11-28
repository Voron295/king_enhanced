#include "game/world/NamedResourceStorage.h"

#include "core/Log.h"
#include "game/world/NamedResource.h"
#include "game/world/OffscreenLamps.h"

bool NamedResourceStorage::mIsInitialized = false; // 0x71E864

// Пул объявлен раньше хранилища: при выгрузке оно возвращает в него свои записи
Pool<NamedResource> gResourcePool(60000);        // 0x71E850
NamedResourceStorage gNamedResourceStorage(500); // 0x71E840

// 0x5D2470
int NamedResourceStorage::GetBucket(const char* name) {
    if (!name) {
        return 0;
    }

    unsigned int hash = 0;
    for (const char* p = name; *p; ++p) {
        hash += static_cast<unsigned char>(*p);
    }

    return static_cast<int>(hash % 500u);
}

NamedResourceStorage::NamedResourceStorage(int bucketsCount) {
    mBucketsCount = bucketsCount;
    mBuckets      = new NamedResource*[bucketsCount];
    for (int i = 0; i < bucketsCount; ++i) {
        mBuckets[i] = nullptr;
    }
    mIsInitialized = true;
}

NamedResourceStorage::~NamedResourceStorage() {
    Flush();
    delete[] mBuckets;
    mIsInitialized = false;
}

void NamedResourceStorage::Flush() {
    if (!mIsInitialized) {
        return;
    }
    for (int i = 0; i < mBucketsCount; ++i) {
        if (mBuckets[i]) {
            while (mBuckets[i]->mNext) {
                auto* next = static_cast<NamedResource*>(mBuckets[i]->mNext);
                next->Remove();
                delete next;
            }
            delete mBuckets[i];
            mBuckets[i] = nullptr;
        }
    }
    if (mLinkList) {
        while (mLinkList->mNext) {
            auto* next = static_cast<NamedResource*>(mLinkList->mNext);
            next->Remove();
            delete next;
        }
        delete mLinkList;
        mLinkList = nullptr;
    }
}

// 0x5D24B0
void NamedResourceStorage::AddResource(const char* name, void* data) {
    if (!name || !*name || !strcmp(name, "nil"))
        return;

    const char* trimmed = name;
    if (*trimmed == ' ') {
        while (*++trimmed == ' ') {
        }
    }
    if (!*trimmed)
        return;

    NamedResource* res = new NamedResource(name);
    if (!res)
        LogError("Not enough blocks in user-defined heap for Name Definition");

    res->mData   = data;
    res->mModule = mCurrentModule;

    int bucket              = GetBucket(name);
    NamedResource* existing = mBuckets[bucket];
    if (existing)
        res->InsertAfter(existing);
    else
        mBuckets[bucket] = res;
}

// 0x5D2690
void NamedResourceStorage::ForEachByName(const char* name, void (*visit)(void* data, void* context), void* context) {
    if (!name) {
        return;
    }
    for (NamedResource* res = mBuckets[GetBucket(name)]; res; res = static_cast<NamedResource*>(res->mNext)) {
        if (!strcmp(name, res->mName)) {
            visit(res->mData, context);
        }
    }
}

bool NamedResourceStorage::Get(const char* name, void** data) {
    if (!name) {
        *data = nullptr;
        return false;
    }

    NamedResource* res = mBuckets[GetBucket(name)];
    if (res) {
        while (strcmp(name, res->mName)) {
            if (!res->mNext) {
                *data = nullptr;
                return false;
            }
            res = static_cast<NamedResource*>(res->mNext);
        }
        *data = res->mData;
        return true;
    }

    *data = nullptr;
    return false;
}

// 0x5D25C0
void NamedResourceStorage::SetLink(const char* name, void* outPtr) {
    if (!name)
        return;

    const char* trimmed = name;
    if (*trimmed == ' ') {
        while (*++trimmed == ' ') {
        }
    }
    if (!*trimmed)
        return;

    NamedResource* res = new NamedResource(name);
    if (!res)
        LogError("Not enough blocks in user-defined heap for Name Definition");

    res->mData   = outPtr;
    res->mModule = mCurrentModule;

    if (mLinkList)
        res->InsertAfter(mLinkList);
    else
        mLinkList = res;
}

// 0x5D2730
const char* NamedResourceStorage::ProcessLink() {
    OffscreenLamps::Invalidate();
    if (!mLinkList)
        return nullptr;

    // Все узлы после головы
    auto* node = static_cast<NamedResource*>(mLinkList->mNext);
    while (node) {
        auto* next = static_cast<NamedResource*>(node->mNext);
        if (Get(node->mName, (void**)node->mData)) {
            node->Remove();
            delete node;
        } else if (strncmp(node->mName, "$$", 2) != 0) {
            return node->mName;
        }
        node = next;
    }

    // Голова
    if (!Get(mLinkList->mName, (void**)mLinkList->mData)) {
        if (strncmp(mLinkList->mName, "$$", 2) != 0)
            return mLinkList->mName;
        return nullptr;
    }

    NamedResource* first = mLinkList;
    if (first->mNext) {
        mLinkList = static_cast<NamedResource*>(first->mNext);
        first->Remove();
    } else {
        mLinkList = nullptr;
    }
    delete first;
    return nullptr;
}

// 0x5D23A0
void NamedResourceStorage::RemoveByModule(GameModule* module) {
    if (!mIsInitialized) {
        return;
    }

    for (int i = 0; i < mBucketsCount; ++i) {
        NamedResource* res = mBuckets[i];
        if (!res) {
            continue;
        }
        NamedResource* next;
        do {
            next = static_cast<NamedResource*>(res->mNext);
            if (res->mModule == module) {
                if (res == mBuckets[i]) {
                    mBuckets[i] = next;
                }
                res->Remove();
                delete res;
            }
            res = next;
        } while (next);
    }

    if (!mLinkList) {
        return;
    }

    auto* node = static_cast<NamedResource*>(mLinkList->mNext);
    while (node) {
        auto* next = static_cast<NamedResource*>(node->mNext);
        if (node->mModule == module) {
            node->Remove();
            delete node;
        }
        node = next;
    }

    if (mLinkList->mModule == module) {
        auto* next = static_cast<NamedResource*>(mLinkList->mNext);
        mLinkList->Remove();
        delete mLinkList;
        mLinkList = next;
    }
}

// 0x5EF380
void* NamedResourceStorage::GetByName(const char* name) {
    void* ptr;
    gNamedResourceStorage.Get(name, &ptr);
    return ptr;
}
