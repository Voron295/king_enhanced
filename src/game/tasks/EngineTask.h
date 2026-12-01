#pragma once
#include "game/tasks/Task.h"

class GameBase;

// Внутренняя задача движка - стадия покадрового конвейера рендера. mEngineTaskId выбирает стадию:
//   400 -> BeginFrame, 0 -> EndFrame, 20/21 -> RenderRoom, 40 -> UpdateView,
//   30/31 -> UpdateBackgroundStage + RenderBackground,
//   10/11 -> RenderForeground + UpdateForegroundStage + DrawForegroundOverlay.
// Нечётный id стерео-пары ставит TheGame::mStereoEye = 1. Задача перепланирует себя каждый кадр.
class EngineTask : public Task {
public:
    GameBase* mTheGame; // 0x20 - игра, чьи виртуалки диспатчит Process
    int mEngineTaskId;  // 0x24 - какую стадию конвейера гонять

    EngineTask(GameBase* game, int engineTaskId);
    void Process() override; // 0x5DE3A0
    // Отрисовка стадии 20: главный вид со светом, тенями и отражениями
    static void DrawRoomStage(GameBase* game);
};
