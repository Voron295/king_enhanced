#pragma once
#include "core/common.h"

#include <vector>

namespace rhi {

// Таблица объектов бэкенда по хэндлам: номер = индекс + 1, освобождённые номера переиспользуются
template <typename T>
struct HandleTable {
    std::vector<T> mItems;
    std::vector<uint8> mUsed;
    std::vector<uint32> mFree;

    uint32 Add(const T& item) {
        if (!mFree.empty()) {
            const uint32 id = mFree.back();
            mFree.pop_back();
            mItems[id - 1] = item;
            mUsed[id - 1]  = 1;
            return id;
        }
        mItems.push_back(item);
        mUsed.push_back(1);
        return static_cast<uint32>(mItems.size());
    }

    T* Get(uint32 id) {
        if (id == 0 || id > mItems.size() || mUsed.data()[id - 1] == 0) {
            return nullptr;
        }
        return mItems.data() + (id - 1);
    }

    void Remove(uint32 id) {
        if (Get(id)) {
            mItems[id - 1] = T {};
            mUsed[id - 1]  = 0;
            mFree.push_back(id);
        }
    }
};

} // namespace rhi
