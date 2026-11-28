#pragma once
#include "core/common.h"
#include "game/effects/particles/PoolNode.h"

// Пул узлов: два двусвязных списка в общем буфере - свободный (mFree) и занятый (mUsed).
// Вставка в занятый идёт в голову: частица, рождённая в Update, получает свой Update в том же кадре.
// Буфер узлов принадлежит наследнику (ParticlePool) и освобождается в его деструкторе
class NodePool {
public:
    PoolNode* mFree; // голова свободного списка
    PoolNode* mUsed; // голова занятого списка
    int32 mCapacity; // ёмкость, заданная ctor наследника

    // 0x579390
    explicit NodePool(int32 capacity);
    // 0x5793B0 - разрушает живые узлы и зануляет три поля
    virtual ~NodePool();

    // Предвыделение буфера узлов; у базы пусто
    virtual void Preallocate() {}

    // 0x5793F0 - шаг обхода занятого списка: 0 -> голова, иначе node->mNext
    PoolNode* Next(PoolNode* node) const;
    // 0x579410 - снять узел со свободного списка и вставить в голову занятого
    PoolNode* PopFree();
    // 0x579480 - выдернуть узел из занятого списка и вернуть в свободный
    void PushFree(PoolNode* node);

protected:
    // Разрушить все живые узлы через их deleting dtor; узлы свободного списка деструкторов не получают
    void DestroyUsedNodes();
};

// 0x579310 - выдать узел из пула; 0 - пул исчерпан, эмиттер молча ничего не создаёт.
// size не читается: реальный страйд задаёт Preallocate
PoolNode* PoolAlloc(int32 size, NodePool* pool);

// 0x579380 - вернуть узел в свободный список его пула; NULL не проверяется
void PoolFree(PoolNode* node);
