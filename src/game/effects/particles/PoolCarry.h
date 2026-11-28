#pragma once
#include "core/common.h"

class NodePool;
class PoolNode;

// Перенос связей через четыре глобала: PoolAlloc снимает узел со свободного списка,
// вставляет его в занятый и выкладывает его связи сюда. Вызыватель делает placement-ctor
// поверх узла, и PoolNode::PoolNode восстанавливает поля из глобалов - иначе зануляющий
// ctor порвал бы двусвязные списки пула
inline int32 gPoolCarryDead     = 0;       // 0x6F4BE8
inline PoolNode* gPoolCarryNext = nullptr; // 0x6F4BEC
inline PoolNode* gPoolCarryPrev = nullptr; // 0x6F4BF0
inline NodePool* gPoolCarryPool = nullptr; // 0x6F4BF4
