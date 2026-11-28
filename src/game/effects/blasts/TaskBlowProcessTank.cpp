#include "game/effects/blasts/TaskBlowProcessTank.h"

#include "core/KingRand.h"
#include "game/achievements/Achievements.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/SoundRef.h"
#include "game/effects/blasts/TaskFire.h"
#include "game/effects/blasts/TaskMnBlow.h"
#include "game/effects/blasts/TaskTankNotify.h"
#include "game/items/MovingBox.h"
#include "game/tasks/TaskManager.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleFire.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

namespace {

const Vector3 kBlowPoints[14] = {
    {-1.0f, -9.0f, 1.7f},
    {1.0f, -8.0f, 2.0f},
    {1.45f, -6.6f, 1.3f},
    {-1.45f, -3.5f, 1.3f},
    {1.45f, -3.1f, 1.3f},
    {-1.45f, 0.0f, 1.3f},
    {0.0f, -2.2f, 3.0f},
    {1.45f, 0.0f, 1.3f},
    {-1.45f, -1.0f, 1.3f},
    {0.0f, 1.8f, 3.0f},
    {-1.45f, -3.0f, 1.3f},
    {1.45f, -5.0f, 1.3f},
    {-1.45f, -6.0f, 1.3f},
    {-1.0f, -8.0f, 1.4f},
};

const Vector3 kFirePoints[12] = {
    {-1.45f, -6.6f, 1.0f},
    {-1.45f, -6.1f, 1.0f},
    {-1.45f, -5.6f, 1.0f},
    {-1.45f, -5.1f, 1.0f},
    {-1.45f, -4.6f, 1.0f},
    {0.0f, 1.8f, 3.0f},
    {1.45f, -6.6f, 1.0f},
    {1.45f, -6.1f, 1.0f},
    {1.45f, -5.6f, 1.0f},
    {1.45f, -5.1f, 1.0f},
    {1.45f, -4.6f, 1.0f},
    {0.0f, -2.2f, 3.0f},
};

const Vector3 kFireVelocities[12] = {
    {-1.0f, 0.0f, 4.0f},
    {-1.0f, 0.0f, 4.0f},
    {-1.0f, 0.0f, 4.0f},
    {-1.0f, 0.0f, 4.0f},
    {-1.0f, 0.0f, 4.0f},
    {0.0f, 0.0f, 5.0f},
    {1.0f, 0.0f, 4.0f},
    {1.0f, 0.0f, 4.0f},
    {1.0f, 0.0f, 4.0f},
    {1.0f, 0.0f, 4.0f},
    {1.0f, 0.0f, 4.0f},
    {0.0f, 0.0f, 5.0f},
};

} // namespace

TaskBlowProcessTank::TaskBlowProcessTank(TheGame* game, Vehicle* vehicle, TankBlowCallback callback)
    : Task(0, "BlowProcessTank") {
    mGame = game;
    game->mTaskManager.Add(this);
    mVehicle  = vehicle;
    mCallback = callback;
    for (int32 i = 0; i < 14; ++i) {
        mBlowPoints[i] = kBlowPoints[i];
    }
    for (int32 i = 0; i < 12; ++i) {
        mFirePoints[i]     = kFirePoints[i];
        mFireVelocities[i] = kFireVelocities[i];
    }
    for (uint32 i = 0; i < 14; ++i) {
        const float first = static_cast<float>(KingRand() * static_cast<double>(kKingRandScale));
        mBlowTimes[i]     = static_cast<float>((KingRand() * static_cast<double>(kKingRandScale) - first) * 0.23f + static_cast<double>(i) * 1.5f);
    }
    mMaxBlowTime = 0.0f;
    for (int32 i = 0; i < 14; ++i) {
        // NaN-задержка берётся
        if (!(mMaxBlowTime >= mBlowTimes[i])) {
            mMaxBlowTime = mBlowTimes[i];
        }
    }
    mEndTime = mMaxBlowTime + 2.0f;
    Task::Activate(1);
}

// Сначала поза машины, затем mBodyMatrixInv
Vector3 TaskBlowProcessTank::ToWorld(const Vector3& local) const {
    const Matrix bodyInv = mVehicle->GetTask()->mBodyMatrixInv;
    return bodyInv.TransformPoint(mVehicle->GetTaskPosMatrix().TransformPoint(local));
}

void TaskBlowProcessTank::Process() {
    mElapsed = static_cast<float>(mGame->mGlobalRate + mElapsed);
    for (int32 i = 0; i < 14; ++i) {
        if (!(mElapsed > mBlowTimes[i])) {
            continue;
        }
        if (mBlowStarted[i]) {
            // Толчок цистерны - на 4-м кадре после взрыва точки
            if (mBlowFrames[i] == 3 && mCallback) {
                mCallback(&mBlowPoints[i], 0, mVehicle);
            }
            ++mBlowFrames[i];
            continue;
        }
        mBlowStarted[i]       = 1;
        const Vector3 blowPos = ToWorld(mBlowPoints[i]);
        (new TaskMnBlow(mGame, &blowPos))->Activate(1);
        const Matrix toWorld = mGame->GetViewMatrix().GetInverse();
        // Звук выбирается и при пустом слоте
        SoundRef* const sound = gAEffectsSounds[VisualRand() * static_cast<double>(kKingRandScale) > 0.5f ? 1 : 0];
        if (sound) {
            sound->PlayAt(toWorld.TransformPoint(blowPos), 50.0, 1.0);
        }
    }

    // NaN-флаг считается нулём
    if (mElapsed > mFireTime && !(mFiresStarted < 0.0f) && !(mFiresStarted > 0.0f)) {
        mFiresStarted     = 1.0f;
        float maxLifetime = 0.0f;
        for (int32 j = 0; j < 12; ++j) {
            // 15..20 c
            const float lifetime = static_cast<float>(KingRand() * static_cast<double>(1.5259255e-04f) + 15.0f);
            if (lifetime > maxLifetime) {
                maxLifetime = lifetime;
            }
            const Vector3 firePos = ToWorld(mFirePoints[j]);
            // Скорость дыма остаётся в осях цистерны, без поворота в мир
            (new TaskFire(mGame, &firePos, &mFireVelocities[j], lifetime))->Activate(1);
        }
        new TaskTankNotify(mGame, mCallback, mVehicle, maxLifetime);
    }

    if (mElapsed > mEndTime) {
        CreateNode(1);
    } else {
        AddNodeToManager(1);
    }
}

TaskBlowProcessTank* CreateTankBlowTask(Vehicle* vehicle, TankBlowCallback callback) {
    achievements::OnTankExplosion(vehicle);
    return new TaskBlowProcessTank(gTheGamePtr, vehicle, callback);
}
