#pragma once
#include "game/tasks/Task.h"

class GameBase;

// Внутренняя задача движка - стадия покадрового конвейера рендера. mEngineTaskId выбирает стадию:
//   400 -> BeginFrame, 0 -> EndFrame, 20/21 -> RenderRoom, 40 -> UpdateView,
//   30/31 -> UpdateBackgroundStage + RenderBackground,
//   10/11 -> RenderForeground + UpdateForegroundStage + DrawForegroundOverlay.
// Нечётный id стерео-пары ставит TheGame::mStereoEye = 1. Задача перепланирует себя каждый кадр.
// С фиксированным шагом расчёта стадии в проходе делают только свою логику, отрисовку раз за кадр
// ведёт игра отдельным вызовом Draw
class EngineTask : public Task {
public:
    enum : int {
        kStageEndFrame        = 0,
        kStageForeground      = 10,
        kStageForegroundRight = 11,
        kStageRoom            = 20,
        kStageRoomRight       = 21,
        kStageBackground      = 30,
        kStageBackgroundRight = 31,
        kStageView            = 40,
        kStageBeginFrame      = 400,
    };

    GameBase* mTheGame; // 0x20 - игра, чьи виртуалки диспатчит Process
    int mEngineTaskId;  // 0x24 - какую стадию конвейера гонять

    EngineTask(GameBase* game, int engineTaskId);
    void Process() override; // 0x5DE3A0
    // Отрисовка стадии 20: главный вид со светом, тенями и отражениями
    static void DrawRoomStage(GameBase* game);

    // Точка отрисовки прохода - стадия комнаты
    bool IsDrawPoint() const override { return mEngineTaskId == kStageRoom || mEngineTaskId == kStageRoomRight; }

    // Отрисовка стадии stage без её логики
    static void Draw(GameBase* game, int stage);
    static bool IsRightEye(int stage);
    // Стадии отрисовки в порядке узлов очереди (убывание id)
    static constexpr int kDrawOrder[] = {kStageBackgroundRight, kStageBackground, kStageRoomRight, kStageRoom, kStageForegroundRight, kStageForeground};
};
