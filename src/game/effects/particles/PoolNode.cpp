#include "game/effects/particles/PoolNode.h"

#include "game/effects/particles/NodePool.h"
#include "game/effects/particles/PoolCarry.h"

// --- PoolNode ---

void PoolNode::AdoptCarriedLinks() {
    mDead = gPoolCarryDead;
    mNext = gPoolCarryNext;
    mPrev = gPoolCarryPrev;
    mPool = gPoolCarryPool;
}

// 0x5792A0
PoolNode::PoolNode() {
    AdoptCarriedLinks();
}

// Освобождение узла делает operator delete класса (PoolFree)
PoolNode::~PoolNode() {
    mDead = 0;
}

// Узел - часть общего буфера пула, собственного блока кучи у него нет
void PoolNode::operator delete(void* p) {
    PoolFree(static_cast<PoolNode*>(p));
}
