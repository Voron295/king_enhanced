#pragma once
#include "core/common.h"

class NodePool;

// 0x650334 - базовый узел всех пулов частиц (пыль, брызги, дым, осколки, ветровой мусор,
// следы шин, пешеходы). Узлы - элементы буфера, предвыделенного Preallocate пула, а не кучи:
// занять или освободить узел можно только через PoolAlloc/PoolFree, поэтому
// operator delete класса перенаправлен в PoolFree
class PoolNode {
public:
    int32 mDead {}; // помечен на снос; сносит фаза 2 TaskUnManager::OnPrepareFrame
    PoolNode* mNext {};
    PoolNode* mPrev {};
    NodePool* mPool {}; // пул-владелец (узел принадлежит ему навсегда)

    // 0x5792A0 - не зануляющий конструктор: восстанавливает {mDead, mNext, mPrev, mPool}
    // из глобалов-переносов, которые перед этим выложил PoolAlloc. Зануляющий ctor вырвал бы узел
    // из занятого списка
    PoolNode();
    // mDead = 0
    virtual ~PoolNode();
    virtual void Update() = 0;

    // 0x579300 - пометить узел на снос в конце кадра
    void Kill() { mDead = 1; }

    // Deleting dtor узла ведёт в PoolFree
    static void operator delete(void* p);

    // Восстановление связей из глобалов-переносов
    void AdoptCarriedLinks();
};
