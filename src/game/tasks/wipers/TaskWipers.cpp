#include "game/tasks/wipers/TaskWipers.h"

#include "audio/Sound.h"
#include "core/GameApp.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "input/InputManager.h"
#include "math/Matrix.h"
#include "net/InetMessage.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuGraphics.h"

TaskWipers::~TaskWipers() {
    if (gTaskWipers == this) {
        gTaskWipers = nullptr;
    }
}

TaskWipers::TaskWipers(TheGame* game)
    : TaskWipersGlass(game,
          BlockContainer::FindBlockByName<BlockBase>(nullptr, "rain_node"),
          BlockContainer::FindBlockByName<BlockContainer>(nullptr, "GlassKey"),
          "glass",
          BlockContainer::FindBlockByName<BlockBase>(nullptr, "Wiper"),
          BlockContainer::FindBlockByName<BlockSpace>(nullptr, "WiperSpace"),
          BlockContainer::FindBlockByName<BlockBase>(nullptr, "Wiper1"),
          BlockContainer::FindBlockByName<BlockSpace>(nullptr, "Wiper1Space"),
          BlockContainer::FindBlockByName<BlockBase>(nullptr, "Wiper2"),
          BlockContainer::FindBlockByName<BlockSpace>(nullptr, "Wiper2Space")) {
    mWipersOn = 1;
    mFlags |= kWipersRain | kWipersSweep | kWipersGlassView;
    if (gGameApp.mSoundEnabled) {
        mWipersSound = NamedResourceStorage::GetByName<Sound>("wipersSound");
    } else {
        mWipersSound = nullptr;
    }
}

// 0x6F6958 - копия mFlags за кадр; читателей в образе нет.
static int32 gTaskWipersFlags = 0;

void TaskWipers::OnLate() {
    // При записи реплея состояние уходит пакетом 0x3C0 и до, и после переключения.
    auto sendWipersOn = [this]() {
        InetMessage msg;
        uint8 payload[2] = {};
        payload[0]       = static_cast<uint8>(mWipersOn);
        msg.AddDataBlock(kNetMsgWipers, payload, 2);
        gTheGame->SendMsgToAllPlayers(&msg);
    };
    if (GetActionKeyState(kActionWiper)) {
        if (gMenuControls->GetRecordPlayState() == kRecordOn) {
            sendWipersOn();
        }
        mWipersOn ^= 1;
        if (gMenuControls->GetRecordPlayState() == kRecordOn) {
            sendWipersOn();
        }
    }
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        mWipersOn = gReplayWipersOn;
    }
}

void TaskWipers::OnPrepareFrame() {
    const bool inCab      = gViewerInstance->mCameraMode == Viewer::kCameraCab;
    const bool noSideView = gViewerInstance->mSideView == 0;

    // NaN-фаза уходит в ночную ветку
    if (gTaskWeather->GetCloudiness(0.0) > 0.7) {
        const int16 grf = gMenuGraphics->GetGraphicsQuality();
        mFlags          = (inCab && grf > 50) ? (mFlags | kWipersGlassView) : (mFlags & ~kWipersGlassView);
        mFlags          = (!(noSideView && inCab) && grf > 50) ? (mFlags | kWipersRainNode) : (mFlags & ~kWipersRainNode);
        mFlags &= ~kWipersFaded;
    } else {
        BeginWipeFade();
        mFlags &= ~kWipersRain;
    }

    if (inCab) {
        if (mWiper) {
            mWiper->ClearFlag(BlockFlag::Hidden);
        }
        if (mWiper1) {
            mWiper1->ClearFlag(BlockFlag::Hidden);
        }
    } else {
        if (mWiper) {
            mWiper->SetFlag(BlockFlag::Hidden);
        }
        if (mWiper1) {
            mWiper1->SetFlag(BlockFlag::Hidden);
        }
    }

    if (mSweepStarted) {
        if (mWipersOn) {
            mFlags &= ~kWipersSweep;
        } else {
            mFlags |= kWipersSweep;
            if (mWipersSound && inCab) {
                mWipersSound->Play(0.6f, 0.6f);
            }
        }
        mSweepStarted = 0;
    }
    gTaskWipersFlags = mFlags;

    if (Vehicle* const veh = gViewerInstance->mAttachedVehicle) {
        mVehicleSpeed = veh->GetTask()->mVelocity.Length();
    }

    TaskWipersGlass::OnPrepareFrame();

    Matrix pose;
    if (Vehicle* const veh = gViewerInstance->mAttachedVehicle) {
        pose = veh->GetTaskPosMatrix();
    }
    // NaN-фаза гасит бит, NaN-высота его ставит
    if (gTaskWeather->GetCloudiness(0.0) > 0.7 && !(pose.pos.z >= 470.0f)) {
        mFlags |= kWipersRain;
    } else {
        mFlags &= ~kWipersRain;
    }
}
