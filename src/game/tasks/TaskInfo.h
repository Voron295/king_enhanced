#pragma once
#include "game/ai/Present.h" // PresentId
#include "game/tasks/Task.h"

class Texture;

// 0x64FE80 - служебная задача HUD "Info" (vtable). Планирование (TaskManager::Add +
// Start) делает вызыватель.
class TaskInfo : public Task {
public:
    // Заявка на правую панель HUD на один тик: код события триггер-объёма
    // и его аргумент. Ставят HandleGameplayEvent и стоянка в
    // TaskTvCameraMonitor; OnLate снимает её в mShownEvent и гасит mPanelEvent
    // в kPanelNone, mPanelParam не трогает.
    enum : int32 {
        kPanelNone               = -1,
        kPanelTownOrder          = 17, // mPanelParam = город * 100 + номер заказа
        kPanelVehicleSale        = 18,
        kPanelTown               = 19, // mPanelParam - город
        kPanelPresentCargo       = 20,
        kPanelHireDriver         = 24,
        kPanelSemitrailerPresent = 25,
    };
    int32 mPanelEvent; // 0x20
    int32 mPanelParam; // 0x24
    // Панель, которую рисует DrawRightSideHud
    int32 mShownEvent {kPanelNone};
    int32 mShownParam {-1};

    TaskInfo();
    ~TaskInfo() override;

    // Снимок заявки для отрисовки и подсказки панелей покупки и найма
    void OnLate() override;

    // 0x56BC10 - правая информационная панель заезда.
    void DrawRightSideHud() const;
};

// 0x6F3454 - живой экземпляр; ставит его InitHudAndSpawnTasks
extern TaskInfo* gTaskInfo;

// 0x6F2F28 - презент, который показывает правая панель HUD (событие 20/25).
extern PresentId gHudPresent;

// Фоны панелей правой стороны HUD; грузит InitHudAndSpawnTasks.
extern Texture* gBackOrderTxr; // 0x6F33E4
extern Texture* gBackSaleTxr;  // 0x6F33E8
extern Texture* gBackJobTxr;   // 0x6F33EC
extern Texture* gBackInfoTxr;  // 0x6F33F0
