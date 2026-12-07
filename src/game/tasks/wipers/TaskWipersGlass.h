#pragma once
#include "game/tasks/wipers/TaskWipersBase.h"

#include <vector>

class BlockContainer;

// 0x651548 - средний уровень задачи дворников (vtable): материал и маски капель "glass",
// поверхность капель, преломление сцены в каплях и поворот блоков дворников.
class TaskWipersGlass : public TaskWipersBase {
public:
    // 0x5A60E0
    TaskWipersGlass(TheGame* game, BlockBase* rainNode, BlockContainer* glassKey, const char* glass, BlockBase* wiper, BlockSpace* wiperSpace, BlockBase* wiper1, BlockSpace* wiper1Space, BlockBase* wiper2, BlockSpace* wiper2Space);
    // 0x5A6320. mDropTexture разыменовывается без проверки
    ~TaskWipersGlass() override;

    // 0x5A63A0 - видимость rain_node, TaskWipersBase::OnEffects, поворот дворников и под
    // флагом 8 заливка текстуры капель.
    void OnEffects() override;

protected:
    BlockBase* mRainNode;      // 0xC0 - "rain_node"
    BlockContainer* mGlassKey; // 0xC4 - "GlassKey"
    // Переключатели "refer_GlassKey" моделей стекла других кабин: у каждого своё
    // состояние, и без них стекло с каплями этих кабин оставалось бы в состоянии из файла
    std::vector<BlockBase*> mGlassKeyCopies;
};
