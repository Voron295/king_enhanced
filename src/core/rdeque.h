#pragma once
#include "core/GameHeap.h"
#include "core/common.h"

#include <string.h>

// rdeque<T> - deque под FIFO байтового потока Port'а: map указателей на узлы по 512 байт и два итератора
// front/back (cur/first/last/node), узлы из пула GamePoolAlloc/GamePoolFree. Заполненный узел сразу
// получает следующий, map растёт удвоением, при опустошении единственный узел пере-центрируется в map[0]
template <typename T>
class rdeque {
public:
    static const uint32 kNodeBytes = 512;
    static const uint32 kNodeSize  = kNodeBytes / sizeof(T); // элементов в узле

    rdeque() { Init(); }
    ~rdeque() { Free(); }

    bool empty() const { return mFront.mCur == mBack.mCur; }
    const T& front() const { return *mFront.mCur; }

    // Снять один элемент с фронта. На границе узла (cur == last-1) - освободить
    // пройденный узел и перейти к следующему. При опустошении - пере-центрировать.
    T pop_front() {
        T v = *mFront.mCur;
        if (mFront.mCur == mFront.mLast - 1) {
            GamePoolFree(mFront.mFirst, kNodeBytes);
            mFront.mNode  = mFront.mNode + 1;
            T* node       = *mFront.mNode;
            mFront.mFirst = node;
            mFront.mLast  = node + kNodeSize;
            mFront.mCur   = node;
        } else {
            mFront.mCur = mFront.mCur + 1;
        }
        if (mFront.mCur == mBack.mCur) {
            Recenter();
        }
        return v;
    }

    // Дописать [first, last) в конец (аллоцируя узлы по мере заполнения).
    void push_back(const T* first, const T* last) {
        for (const T* p = first; p != last; ++p) {
            *mBack.mCur = *p;
            mBack.mCur  = mBack.mCur + 1;
            if (mBack.mCur == mBack.mLast) {
                AppendNode();
            }
        }
    }

private:
    struct Iter {
        T* mCur;
        T* mFirst;
        T* mLast;
        T** mNode;
    };
    T** mMap; // массив указателей на узлы
    uint32 mMapSize;
    Iter mFront;
    Iter mBack;

    void Init() {
        mMapSize    = 8;
        mMap        = (T**)GamePoolAlloc(mMapSize * sizeof(T*));
        T* node     = (T*)GamePoolAlloc(kNodeBytes);
        mMap[0]     = node;
        mFront.mCur = mFront.mFirst = node;
        mFront.mLast                = node + kNodeSize;
        mFront.mNode                = mMap;
        mBack                       = mFront;
    }

    void Free() {
        if (mMap) {
            for (T** p = mFront.mNode; p <= mBack.mNode; ++p) {
                GamePoolFree(*p, kNodeBytes);
            }
            GamePoolFree(mMap, mMapSize * sizeof(T*));
            mMap = 0;
        }
    }

    void AppendNode() {
        if (mBack.mNode == mMap + mMapSize - 1) {
            GrowMap();
        }
        T* node      = (T*)GamePoolAlloc(kNodeBytes);
        mBack.mNode  = mBack.mNode + 1;
        *mBack.mNode = node;
        mBack.mFirst = node;
        mBack.mLast  = node + kNodeSize;
        mBack.mCur   = node;
    }

    void GrowMap() {
        uint32 frontIdx = (uint32)(mFront.mNode - mMap);
        uint32 backIdx  = (uint32)(mBack.mNode - mMap);
        uint32 newSize  = mMapSize * 2;
        T** newMap      = (T**)GamePoolAlloc(newSize * sizeof(T*));
        memcpy(newMap, mMap, mMapSize * sizeof(T*));
        GamePoolFree(mMap, mMapSize * sizeof(T*));
        mMap         = newMap;
        mMapSize     = newSize;
        mFront.mNode = newMap + frontIdx;
        mBack.mNode  = newMap + backIdx;
    }

    // Пустой буфер (front.cur==back.cur, единственный узел): вернуть узел в map[0].
    void Recenter() {
        T* node      = mFront.mFirst; // == mBack.mFirst (тот же узел)
        mMap[0]      = node;
        mFront.mNode = mMap;
        mBack.mNode  = mMap;
    }
};
