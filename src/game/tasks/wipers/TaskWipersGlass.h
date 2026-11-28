#pragma once
#include "game/tasks/wipers/TaskWipersBase.h"

#include <vector>

class BlockContainer;

// 0x651548 - средний уровень задачи дворников (vtable): материал и маски капель "glass",
// поверхность капель, текстура рефракции mRefractTexture (сцена сквозь мокрое стекло - захват
// back-буфера в Process) и поворот блоков дворников.
class TaskWipersGlass : public TaskWipersBase {
public:
    // 0x5A60E0. Task-id 9 задаёт этот уровень
    TaskWipersGlass(TheGame* game, BlockBase* rainNode, BlockContainer* glassKey, const char* glass, BlockBase* wiper, BlockSpace* wiperSpace, BlockBase* wiper1, BlockSpace* wiper1Space, BlockBase* wiper2, BlockSpace* wiper2Space);
    // 0x5A6320. mDropTexture разыменовывается без проверки
    ~TaskWipersGlass() override;

    // 0x5A63A0 - видимость rain_node, TaskWipersBase::Process, поворот дворников и под флагом 8
    // рефракция с заливкой текстур.
    void Process() override;

protected:
    BlockBase* mRainNode;      // 0xC0 - "rain_node"
    BlockContainer* mGlassKey; // 0xC4 - "GlassKey"
    // Переключатели "refer_GlassKey" моделей стекла других кабин: у каждого своё
    // состояние, и без них стекло с каплями этих кабин оставалось бы в состоянии из файла
    std::vector<BlockBase*> mGlassKeyCopies;
    Texture* mRefractTexture; // 0xC8 - текстура рефракции сцены (mModule.mMaterials[idx])
};
