#pragma once
#include "core/GameHeap.h"

#include <new> // placement new - конструирование значения в сыром узле
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <type_traits>

// Циклический список со sentinel-головой из пула, по интерфейсу - как `std::list`. Узел {mNext, mPrev, mValue};
// сам объект - один указатель на голову, поля размера нет. Узлы - из GamePoolAlloc, освобождение строго
// по размеру узла. Конструктора и деструктора нет: жизненный цикл - явные construct()/destruct(),
// глобальные списки строит Make(). Владеющие значения с ручным порядком refcount'а (SchemeValue)
// обслуживаются в точке вызова примитивами BuyNode/LinkBefore/Unlink/FreeNode
template <typename T>
class rlist {
public:
    struct Node {
        Node* mNext;
        Node* mPrev;
        T mValue;
    };

    // Итератор `std::list`: один указатель на узел, значение - через `*`/`->`.
    class iterator {
    public:
        iterator()
            : mNode(nullptr) {}
        explicit iterator(Node* node)
            : mNode(node) {}

        T& operator*() const { return mNode->mValue; }
        T* operator->() const { return &mNode->mValue; }

        iterator& operator++() {
            mNode = mNode->mNext;
            return *this;
        }
        iterator operator++(int) {
            iterator t(mNode);
            mNode = mNode->mNext;
            return t;
        }
        iterator& operator--() {
            mNode = mNode->mPrev;
            return *this;
        }
        iterator operator--(int) {
            iterator t(mNode);
            mNode = mNode->mPrev;
            return t;
        }

        bool operator==(const iterator& o) const { return mNode == o.mNode; }
        bool operator!=(const iterator& o) const { return mNode != o.mNode; }

        // Только для мест, где указатель на узел служит хендлом (PresentId)
        Node* node() const { return mNode; }

    private:
        Node* mNode;
    };

    static_assert(std::is_trivially_copyable<iterator>::value,
        "rlist<T>::iterator обязан копироваться тривиально");

    // -- чтение ------------------------------------------------------------
    // begin/end объявлены const: rlist - одно поле-указатель, и константность
    // хендла ничего не говорит о константности элементов.
    iterator begin() const { return iterator(mHead->mNext); }
    iterator end() const { return iterator(mHead); }
    bool empty() const { return mHead->mNext == mHead; }

    T& front() const { return mHead->mNext->mValue; }
    T& back() const { return mHead->mPrev->mValue; }

    // -- жизненный цикл ----------------------------------------------------

    // Пустой список для глобала, который строится при статической
    // инициализации
    static rlist Make() {
        rlist list;
        list.construct();
        return list;
    }

    // Голова из пула, замкнутая на себя; её значение не инициализируется
    void construct() {
        mHead        = BuyNode();
        mHead->mNext = mHead;
        mHead->mPrev = mHead;
    }

    // Снести оставшиеся узлы без расцепления, замкнуть голову на себя и вернуть её в пул
    void destruct() {
        DropAllNodes();
        FreeNode(mHead);
    }

    // -- изменение ---------------------------------------------------------

    // 0x44B2B0 - узел из пула, значение конструируется в его слоте, сшивка перед pos.
    // Возврат - итератор на новый элемент
    iterator insert(iterator pos, const T& value) {
        Node* node = BuyNode();
        ConstructValue(node, value);
        LinkBefore(pos.node(), node);
        return iterator(node);
    }

    iterator push_back(const T& value) { return insert(end(), value); }

    // 0x491B00 - расцепить, разрушить значение, вернуть узел в пул; возврат - итератор на следующий элемент
    iterator erase(iterator pos) {
        Node* node = pos.node();
        Node* next = Unlink(node);
        DestroyValue(node);
        FreeNode(node);
        return iterator(next);
    }

    // Каждый узел расцепляется по отдельности
    void erase(iterator first, iterator last) {
        while (first != last) {
            first = erase(first);
        }
    }

    // 0x44E970 - снести все узлы без поэлементного расцепления и замкнуть голову на себя
    void clear() { DropAllNodes(); }

    // -- низкоуровневые примитивы ------------------------------------------
    // Для владеющих значений (refcount-handle) копирование значения до сшивки и релиз до возврата узла
    // в пул делает точка вызова

    // Сырой узел из пула, значение не тронуто
    static Node* BuyNode() {
        return static_cast<Node*>(GamePoolAlloc((uint32_t)sizeof(Node)));
    }

    // Освобождение по размеру узла
    static void FreeNode(Node* node) {
        GamePoolFree(node, (uint32_t)sizeof(Node));
    }

    // Сшивка узла перед pos
    static void LinkBefore(Node* pos, Node* node) {
        node->mNext       = pos;
        node->mPrev       = pos->mPrev;
        pos->mPrev->mNext = node;
        pos->mPrev        = node;
    }

    // Расцепление узла, возврат следующего
    static Node* Unlink(Node* node) {
        Node* next         = node->mNext;
        node->mPrev->mNext = next;
        next->mPrev        = node->mPrev;
        return next;
    }

    // Конструирование значения в сыром слоте узла
    static void ConstructValue(Node* node, const T& value) {
        if constexpr (std::is_trivially_copyable_v<T>) {
            memcpy(&node->mValue, &value, sizeof(T));
        } else {
            ::new (static_cast<void*>(&node->mValue)) T(value);
        }
    }

    // Разрушение значения; для тривиально-разрушаемого T исчезает целиком
    static void DestroyValue(Node* node) {
        if constexpr (!std::is_trivially_destructible_v<T>) {
            node->mValue.~T();
        }
    }

private:
    // Общая часть clear/destruct: снести все узлы без поэлементного расцепления и замкнуть голову на себя
    void DropAllNodes() {
        Node* node = mHead->mNext;
        while (node != mHead) {
            Node* dead = node;
            node       = node->mNext;
            DestroyValue(dead);
            FreeNode(dead);
        }
        mHead->mNext = mHead;
        mHead->mPrev = mHead;
    }

    Node* mHead;
};
