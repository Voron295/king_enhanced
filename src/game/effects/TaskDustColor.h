#pragma once
#include "game/tasks/Task.h"

class TheGame;

// Зарезервированные слоты палитры "цвет пыли" (legacy-индексы общей палитры)
enum : int32 {
    kDustColorSlot0 = 252,
    kDustColorSlot1 = 253,
    kDustColorSlot2 = 254,
};

// Задача, перекрашивающая три зарезервированных слота общей палитры ("цвет пыли")
// под освещение суток. В файле палитры (COMMON.RES, чанк PALT) слоты пустые (0,0,0);
// читатель - Render частицы пыли через номер слота (MATERIAL_USE_COL)
class TaskDustColor : public Task {
public:
    TheGame* mTheGame;

    explicit TaskDustColor(TheGame* game);
    // 0x59D990
    void OnPrepareFrame() override;
};

// 0x6F6A94 - задача создаётся один раз за запуск и никогда не сносится
extern TaskDustColor* gTaskDustColor;

// 0x59DA80 - идемпотентное создание задачи
void InitTaskDustColor(TheGame* game);

// 0x4B88A0 - парный писатель тех же трёх слотов палитры: базовые, неосвещённые цвета
void SetDustPaletteBaseColors();
