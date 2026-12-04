#pragma once
#include "game/tasks/Task.h"

#include <stddef.h>

class BlockBase;
class ColPoint;
class GameBase;

// Задача, привязанная к блоку сцены (0x28, vtable 0x6512C0, 9 слотов).
class TaskTouch : public Task {
public:
    // 0x20 - блок, к которому привязана задача; при неизвестном типе блока - nullptr.
    BlockBase* mAttachBlock {};
    // 0x24 - игра (Car_V::Run берёт отсюда dt кадра mGlobalRate)
    GameBase* mGame;

    // 0x5A3E60 - Task::Task("touch", phases), привязка блока и регистрация задачи в
    // TaskManager игры.
    TaskTouch(GameBase* game, uint32 phases, BlockBase* block);

    // 0x5A3ED0 - привязать блок и прописать в него обратную ссылку на задачу ("user
    // data столкновения", которое блок кладёт в ColPoint при попадании - по нему
    // предмет узнаёт свои касания). При неизвестном типе привязка отменяется.
    void AttachBlock(BlockBase* block);

    // Слот 8, 0x5DD230 - контакт с поверхностью блока, которым владеет задача:
    // GameBase шлёт сюда ColPoint последнего попадания вида.
    virtual void OnSurfaceContact(ColPoint* contact);
};
