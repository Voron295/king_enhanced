#include "game/tasks/TaskNode.h"

#include "game/core/Pool.h"
#include "game/tasks/TaskManager.h"

// new noexcept: при исчерпании пула gTaskNodePool возвращает nullptr, и new-expression отдаёт
// nullptr без вызова ctor.
void* TaskNode::operator new(size_t) noexcept {
    return gTaskNodePool.New();
}
void TaskNode::operator delete(void* p) noexcept {
    if (p) {
        gTaskNodePool.Free(static_cast<TaskNode*>(p));
    }
}
