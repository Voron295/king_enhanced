#pragma once
#include "core/Log.h"

#include <cstdlib>

// Пул шагает по mElementSize, который задаётся при инициализации и может не совпадать с sizeof(T)
// (gResourcePool: элемент 24 байта при 60000 элементах): индексация по sizeof(T) выходит за буфер
template <typename T>
class Pool {
private:
    int mElementSize {static_cast<int>(sizeof(T))};
    int mPoolSize;
    T* mData;
    bool* mIsUsed;
    int mLastIndex {};

public:
    // Пул со своим буфером
    explicit Pool(int poolSize)
        : mPoolSize(poolSize),
          mData(static_cast<T*>(malloc(static_cast<size_t>(poolSize) * sizeof(T)))),
          mIsUsed(static_cast<bool*>(calloc(poolSize, sizeof(bool)))) {}

    ~Pool() {
        free(mData);
        free(mIsUsed);
    }

    Pool(const Pool&)            = delete;
    Pool& operator=(const Pool&) = delete;

    T* New() {
        unsigned int idx = mLastIndex;

        if (mIsUsed[idx]) {
            int remaining = mPoolSize;
            while (remaining > 0) {
                idx = (idx + 1) % mPoolSize;
                --remaining;
                if (!mIsUsed[idx])
                    break;
            }
            if (mIsUsed[idx])
                return nullptr;
        }

        mIsUsed[idx] = true;
        mLastIndex   = idx;
        return reinterpret_cast<T*>(reinterpret_cast<char*>(mData) + idx * mElementSize);
    }

    void Free(T* ptr) {
        int id = static_cast<int>(
            (reinterpret_cast<char*>(ptr) - reinterpret_cast<char*>(mData)) / mElementSize);
        if (id < 0 || id >= mPoolSize) {
            LogError("Illegal free u.d. head(1)");
        }
        if (!mIsUsed[id]) {
            LogError("Illegal free u.d. heap(2)");
        }
        mIsUsed[id] = false;
    }

    // 0x5D2A90 - слот занят? (проверка принадлежности пулу, не free)
    bool IsUsed(T* ptr) const {
        int id = static_cast<int>(
            (reinterpret_cast<char*>(ptr) - reinterpret_cast<char*>(mData)) / mElementSize);
        return mIsUsed[id];
    }
};
