#include "game/tasks/EngineTask.h"

#include "core/GameClock.h"
#include "game/core/GameBase.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/CascadeShadows.h"
#include "game/world/EnvProbeViews.h"
#include "game/world/OffscreenLamps.h"
#include "game/world/PaintedLamps.h"
#include "game/world/ShadowViews.h"
#include "graphics/frame/FrameRenderer.h"

EngineTask::EngineTask(GameBase* game, int engineTaskId)
    : Task(engineTaskId, "taskinternal"), mTheGame(game), mEngineTaskId(engineTaskId) {}

void EngineTask::DrawRoomStage(GameBase* game) {
    gEnvProbeViews.BeginFrame();
    gFrameRenderer.BeginLitScene();
    gShadowViews.BeginFrame();
    Vehicle::SubmitDeferredLights();
    game->RenderRoom();
    gOffscreenLamps.Submit(game->mGameModules, game->mRenderer);
    gPaintedLamps.Submit();
    gShadowViews.Render(game);
    gCascadeShadows.Render(game);
    gEnvProbeViews.Render(game);
}

// 0x5DE3A0 - стадия кадрового конвейера по id, затем перепланирование на следующий кадр.
// mStereoEye - индекс глаза/прохода (0/1) для стерео-пар.
void EngineTask::Process() {
    // Стадии отрисовки читают часы по дорожке рендера; логика внутри них
    // (UpdateBackgroundStage, UpdateForegroundStage) ставит дорожку логики сама
    const bool drawStage = mEngineTaskId == 20 || mEngineTaskId == 21 || mEngineTaskId == 30 || mEngineTaskId == 31 || mEngineTaskId == 10 || mEngineTaskId == 11;
    const ClockTrackScope clock(drawStage ? platform::ClockTrack::Render : platform::CurrentClockTrack());
    switch (mEngineTaskId) {
        case 400:
            mTheGame->BeginFrame();
            break;
        case 20:
            mTheGame->mStereoEye = 0;
            mTheGame->PrepareFrame();
            DrawRoomStage(mTheGame);
            break;
        case 21:
            mTheGame->mStereoEye = 1;
            mTheGame->RenderRoom();
            break;
        case 30:
            mTheGame->mStereoEye = 0;
            mTheGame->UpdateBackgroundStage();
            mTheGame->RenderBackground();
            break;
        case 31:
            mTheGame->mStereoEye = 1;
            mTheGame->UpdateBackgroundStage();
            mTheGame->RenderBackground();
            break;
        case 10:
            mTheGame->mStereoEye = 0;
            mTheGame->RenderForeground();
            if (mTheGame->UpdateForegroundStage()) {
                mTheGame->DrawForegroundOverlay();
            }
            break;
        case 11:
            mTheGame->mStereoEye = 1;
            mTheGame->RenderForeground();
            if (mTheGame->UpdateForegroundStage()) {
                mTheGame->DrawForegroundOverlay();
            }
            break;
        case 0:
            mTheGame->EndFrame();
            break;
        case 40:
            mTheGame->UpdateView();
            break;
        default:
            break;
    }
    AddNodeToManager(1); // прогон на следующем кадре
}
