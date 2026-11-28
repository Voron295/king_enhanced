#pragma once
#include "core/GameHeap.h"
#include "core/common.h"

#include <cstdlib>
#include <string.h>

// SchemeDeque<T> - deque под Scheme-лексер: узлы по 512 байт, map из small-block пула.
// Конструктор центрирует первый узел в map[(mapSize - needNodes) >> 1], при опустошении deque
// не пере-центрируется; рост map - сдвиг указателей внутри map, если места хватает, иначе
// новый map с центровкой
template <typename T>
class SchemeDeque {
public:
    static const uint32 kNodeBytes = 512;
    static const uint32 kNodeSize  = kNodeBytes / sizeof(T); // элементов в узле

    // Front-итератор {cur, first, last, node}
    struct Iter {
        T* mCur;
        T* mFirst;
        T* mLast;
        T** mNode;
    };

    // map (минимум 8 слотов) и needNodes центрированных узлов
    explicit SchemeDeque(uint32 capacity = 0) {
        uint32 needNodes = capacity / kNodeSize + 1;
        uint32 wantSlots = capacity / kNodeSize + 3;
        mMapSize         = wantSlots <= 8 ? 8 : wantSlots;
        mMap             = (T**)GamePoolAlloc(mMapSize * sizeof(T*));
        T** firstSlot    = &mMap[(mMapSize - needNodes) >> 1]; // центровка
        T** lastSlot     = &firstSlot[needNodes];              // exclusive
        FillNodes(firstSlot, lastSlot);
        mFront.mNode  = firstSlot;
        mFront.mFirst = *firstSlot;
        mFront.mLast  = *firstSlot + kNodeSize;
        mBack.mNode   = lastSlot - 1;
        mBack.mFirst  = *(lastSlot - 1);
        mBack.mLast   = *(lastSlot - 1) + kNodeSize;
        mFront.mCur   = mFront.mFirst;
        mBack.mCur    = mBack.mFirst + (capacity % kNodeSize);
    }

    // Освободить узлы [front.node .. back.node] и map
    ~SchemeDeque() {
        if (mMap) {
            for (T** slot = mFront.mNode; slot <= mBack.mNode; ++slot) {
                GamePoolFree(*slot, kNodeBytes);
            }
            if (mMapSize) {
                GamePoolFree(mMap, mMapSize * sizeof(T*));
            }
            mMap = 0;
        }
    }

    bool empty() const { return mFront.mCur == mBack.mCur; }
    const T& front() const { return *mFront.mCur; }
    Iter frontIter() const { return mFront; }

    // Значение на смещении n от фронта
    T peekValue(int n) const { return *at(mFront, n); }

    // Число элементов - расстояние итераторов; смещение (0x1FFFFFF << 7 = -128) корректирует
    // одно-узловой случай
    uint32 size() const {
        return (uint32)(mFront.mLast - mFront.mCur) + (((uint32)(mBack.mNode - mFront.mNode) + 0x1FFFFFF) << 7) + (uint32)(mBack.mCur - mBack.mFirst);
    }

    // Дописать элемент в конец. Заполненный узел сразу получает следующий, back.cur - его начало
    void push_back(T value) {
        if (mBack.mCur == mBack.mLast - 1) {
            PushBackFull(value);
        } else {
            if (mBack.mCur) { // недостижимо при живом объекте
                *mBack.mCur = value;
            }
            mBack.mCur = mBack.mCur + 1; // += выполняется и при null
        }
    }

    // Снять узел с фронта - лексер зовёт на границе (front.cur == front.last-1): освободить
    // пройденный узел, шагнуть map-слот, загрузить следующий. Возврат - новый front.last
    T* popFrontNode() {
        GamePoolFree(mFront.mFirst, kNodeBytes);
        mFront.mNode  = mFront.mNode + 1;
        T* node       = *mFront.mNode;
        mFront.mFirst = node;
        mFront.mLast  = node + kNodeSize;
        mFront.mCur   = node;
        return mFront.mLast;
    }

    // Снять один элемент с фронта, пересекая узел на границе. Возврат - новый front.cur
    T* pop_front() {
        if (mFront.mCur == mFront.mLast - 1) {
            popFrontNode();
        } else {
            mFront.mCur = mFront.mCur + 1;
        }
        return mFront.mCur;
    }

    // Адрес элемента на смещении n от cur итератора it, без мутации
    static T* at(const Iter& it, int n) {
        int idx = n + (int)(it.mCur - it.mFirst);
        if ((uint32)idx >= kNodeSize) {
            int node_i = idx <= 0 ? -1 - (int)((uint32)(-1 - idx) / kNodeSize)
                                  : idx / (int)kNodeSize;
            T* node    = it.mNode[node_i];
            return node + (idx - node_i * (int)kNodeSize);
        }
        return it.mCur + n;
    }

    // Сдвинуть итератор на месте на n элементов через узлы, обновив все 4 поля
    static void advance(Iter& it, int n) {
        int idx = n + (int)(it.mCur - it.mFirst);
        if ((uint32)idx >= kNodeSize) {
            int node_i = idx <= 0 ? -1 - (int)((uint32)(-1 - idx) / kNodeSize)
                                  : idx / (int)kNodeSize;
            it.mNode   = it.mNode + node_i;
            T* node    = *it.mNode;
            it.mFirst  = node;
            it.mLast   = node + kNodeSize;
            it.mCur    = node + (idx - node_i * (int)kNodeSize);
        } else {
            it.mCur = it.mCur + n;
        }
    }

    // *out = it, затем advance(out, n); исходный итератор не меняется. Возвращает out
    static Iter* peek(Iter* out, const Iter& it, int n) {
        *out = it;
        advance(*out, n);
        return out;
    }

private:
    T** mMap;
    uint32 mMapSize;
    Iter mFront;
    Iter mBack;

    // malloc(0x200) в каждый слот [first, last)
    static void FillNodes(T** first, T** last) {
        for (T** p = first; p < last; ++p) {
            *p = (T*)malloc(kNodeBytes);
        }
    }

    // Записать value в последний слот текущего узла, при нехватке вырастить map, выделить новый
    // узел и перевести back на него
    void PushBackFull(T value) {
        uint32 backIdx = (uint32)(mBack.mNode - mMap);
        if (mMapSize - backIdx < 2) {
            GrowMap(1, false); // резерв 1 у хвоста
        }
        T* node        = (T*)malloc(kNodeBytes);
        mBack.mNode[1] = node;
        if (mBack.mCur) { // недостижимо при живом объекте
            *mBack.mCur = value;
        }
        mBack.mNode  = mBack.mNode + 1;
        mBack.mFirst = node;
        mBack.mLast  = node + kNodeSize;
        mBack.mCur   = node;
    }

    // Рост map: перемещается массив указателей, не узлы, поэтому меняются только
    // front.node/back.node и производные first/last
    void GrowMap(uint32 addNodes, bool atFront) {
        uint32 nodeCount = (uint32)(mBack.mNode - mFront.mNode) + 1;
        uint32 needCount = nodeCount + addNodes;
        T** newFront;
        if (mMapSize <= 2 * needCount) {
            // Новый map с центровкой
            uint32 extra   = mMapSize < addNodes ? addNodes : mMapSize;
            uint32 newSize = mMapSize + extra + 2;
            T** newMap     = (T**)GamePoolAlloc(newSize * sizeof(T*));
            newFront       = &newMap[(atFront ? addNodes : 0) + ((newSize - needCount) >> 1)];
            for (uint32 i = 0; i < nodeCount; ++i) {
                newFront[i] = mFront.mNode[i];
            }
            if (mMapSize) {
                GamePoolFree(mMap, mMapSize * sizeof(T*));
            }
            mMapSize = newSize;
            mMap     = newMap;
        } else {
            // Сдвиг внутри существующего map с центровкой
            uint32 frontIdx = (atFront ? addNodes : 0) + ((mMapSize - needCount) >> 1);
            newFront        = &mMap[frontIdx];
            if (newFront >= mFront.mNode) {
                // сдвиг к старшим индексам - копия с хвоста (overlap-safe reverse)
                T** src = mBack.mNode + 1;
                T** dst = newFront + nodeCount;
                for (uint32 i = 0; i < nodeCount; ++i) {
                    *--dst = *--src;
                }
            } else {
                // сдвиг к младшим индексам - копия с головы
                T** src = mFront.mNode;
                T** dst = newFront;
                for (uint32 i = 0; i < nodeCount; ++i) {
                    *dst++ = *src++;
                }
            }
        }
        mFront.mNode  = newFront;
        mFront.mFirst = *newFront;
        mFront.mLast  = *newFront + kNodeSize;
        mBack.mNode   = &newFront[nodeCount - 1];
        mBack.mFirst  = *mBack.mNode;
        mBack.mLast   = *mBack.mNode + kNodeSize;
    }
};
