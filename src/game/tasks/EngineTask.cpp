#include "game/tasks/EngineTask.h"

#include "core/GameClock.h"
#include "game/core/GameBase.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/CascadeShadows.h"
#include "game/world/EnvProbeViews.h"
#include "game/world/OffscreenLamps.h"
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
    gShadowViews.Render(game);
    gCascadeShadows.Render(game);
    gEnvProbeViews.Render(game);
}

bool EngineTask::IsRightEye(int stage) {
    return stage == kStageRoomRight || stage == kStageBackgroundRight || stage == kStageForegroundRight;
}

namespace {

bool IsDrawStage(int stage) {
    switch (stage) {
        case EngineTask::kStageRoom:
        case EngineTask::kStageRoomRight:
        case EngineTask::kStageBackground:
        case EngineTask::kStageBackgroundRight:
        case EngineTask::kStageForeground:
        case EngineTask::kStageForegroundRight:
            return true;
        default:
            return false;
    }
}

} // namespace

void EngineTask::Draw(GameBase* game, int stage) {
    const ClockTrackScope clock(platform::ClockTrack::Render);
    game->mStereoEye = IsRightEye(stage) ? 1 : 0;
    switch (stage) {
        case kStageRoom:
            game->PrepareFrame();
            DrawRoomStage(game);
            break;
        case kStageRoomRight:
            game->RenderRoom();
            break;
        case kStageBackground:
        case kStageBackgroundRight:
            game->RenderBackground();
            break;
        case kStageForeground:
        case kStageForegroundRight:
            game->RenderForeground();
            if (game->mFgOverlay[IsRightEye(stage) ? 1 : 0]) {
                game->DrawForegroundOverlay();
            }
            break;
        default:
            break;
    }
}

// 0x5DE3A0 - стадия кадрового конвейера по id, затем перепланирование на следующий кадр.
// mStereoEye - индекс глаза/прохода (0/1) для стерео-пар.
void EngineTask::Process() {
    // Стадии отрисовки читают часы по дорожке рендера; логика внутри них
    // (UpdateBackgroundStage, UpdateForegroundStage) ставит дорожку логики сама
    const bool drawStage = IsDrawStage(mEngineTaskId);
    const ClockTrackScope clock(drawStage ? platform::ClockTrack::Render : platform::CurrentClockTrack());
    const bool deferred = mTheGame->IsFixedStepActive();
    switch (mEngineTaskId) {
        case kStageBeginFrame:
            mTheGame->BeginFrame();
            break;
        case kStageRoom:
        case kStageRoomRight:
            if (!deferred) {
                Draw(mTheGame, mEngineTaskId);
            }
            break;
        case kStageBackground:
        case kStageBackgroundRight:
            mTheGame->mStereoEye = IsRightEye(mEngineTaskId) ? 1 : 0;
            mTheGame->UpdateBackgroundStage();
            if (!deferred) {
                mTheGame->RenderBackground();
            }
            break;
        case kStageForeground:
        case kStageForegroundRight:
            mTheGame->mStereoEye = IsRightEye(mEngineTaskId) ? 1 : 0;
            if (deferred) {
                mTheGame->mFgOverlay[mTheGame->mStereoEye] = mTheGame->UpdateForegroundStage();
                break;
            }
            mTheGame->RenderForeground();
            if (mTheGame->UpdateForegroundStage()) {
                mTheGame->DrawForegroundOverlay();
            }
            break;
        case kStageEndFrame:
            mTheGame->EndFrame();
            break;
        case kStageView:
            mTheGame->UpdateView();
            break;
        default:
            break;
    }
    AddNodeToManager(1); // прогон на следующем кадре
}
