#include "game/effects/blasts/TaskBlowBenzo.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/SoundRef.h"
#include "game/effects/blasts/TaskMnBlow3.h"
#include "game/items/ItemBenzo.h"
#include "game/tasks/TaskManager.h"

namespace {

const Vector3 kLeftPump   = {-9.0f, 1.0f, 1.0f};
const Vector3 kCenterPump = {0.0f, 1.0f, 1.0f};
const Vector3 kRightPump  = {8.0f, 1.0f, 1.0f};

} // namespace

TaskBlowBenzo::TaskBlowBenzo(TheGame* game, const Matrix* pose, int32 pump, BenzoPumpCallback callback, ItemBenzo* benzo)
    : Task(0, "BlowProcessBenzo") {
    mGame = game;
    game->mTaskManager.Add(this);
    mPose         = *pose;
    mCallback     = callback;
    mBenzoVrIndex = benzo->mVrIndex;
    if (pump == 0) {
        mOffsets[0] = kLeftPump;
        mOffsets[1] = kCenterPump;
        mOffsets[2] = kRightPump;
        mPumpIds[0] = 0;
        mPumpIds[1] = 1;
        mPumpIds[2] = 2;
    } else if (pump == 1) {
        mOffsets[0] = kCenterPump;
        mPumpIds[0] = 1;
        if (KingRand() * static_cast<double>(kKingRandScale) > 0.5f) {
            mPumpIds[1] = 0;
            mPumpIds[2] = 2;
            mOffsets[1] = kLeftPump;
            mOffsets[2] = kRightPump;
        } else {
            mPumpIds[1] = 2;
            mOffsets[1] = kRightPump;
            mOffsets[2] = kLeftPump;
            mPumpIds[2] = 0;
        }
    } else {
        mOffsets[0] = kRightPump;
        mPumpIds[0] = 2;
        mPumpIds[1] = 1;
        mOffsets[1] = kCenterPump;
        mOffsets[2] = kLeftPump;
        mPumpIds[2] = 0;
    }
    for (uint32 i = 0; i < 3; ++i) {
        const float first = static_cast<float>(KingRand() * static_cast<double>(kKingRandScale));
        mBlowTimes[i]     = static_cast<float>((KingRand() * static_cast<double>(kKingRandScale) - first) * 1.5f + static_cast<double>(i) * 4.0f);
    }
    mMaxBlowTime = 0.0f;
    for (int32 i = 0; i < 3; ++i) {
        // NaN-задержка берётся
        if (!(mMaxBlowTime >= mBlowTimes[i])) {
            mMaxBlowTime = mBlowTimes[i];
        }
    }
    mEndTime = static_cast<float>(mMaxBlowTime + 2.0);
    Task::Activate(1);
}

void TaskBlowBenzo::Process() {
    mElapsed = static_cast<float>(mGame->mGlobalRate + mElapsed);
    for (int32 i = 0; i < 3; ++i) {
        if (!(mElapsed > mBlowTimes[i])) {
            continue;
        }
        if (mBlowStarted[i]) {
            if (mBlowFrames[i] == 3 && mCallback) {
                CallBenzoPump(mCallback, mPumpIds[i], 0, mBenzoVrIndex);
            }
            ++mBlowFrames[i];
            continue;
        }
        mBlowStarted[i] = 1;
        // Без колбэка колонка не взрывается вовсе
        if (!mCallback || CallBenzoPump(mCallback, mPumpIds[i], 2, mBenzoVrIndex)) {
            continue;
        }
        TaskMnBlow3* const blow = new TaskMnBlow3(mGame, &mPose, &mOffsets[i]);
        blow->mCallback         = mCallback;
        blow->mBenzoVrIndex     = mBenzoVrIndex;
        blow->mPumpId           = mPumpIds[i];
        blow->Activate(1);
        const Matrix toWorld  = mGame->GetViewMatrix().GetInverse();
        const Vector3 blowPos = mPose.TransformPoint(mOffsets[i]);
        // Звук выбирается и при пустом слоте
        SoundRef* const sound = gAEffectsSounds[VisualRand() * static_cast<double>(kKingRandScale) > 0.5f ? 2 : 3];
        if (sound) {
            sound->PlayAt(toWorld.TransformPoint(blowPos), 50.0, 1.0);
        }
    }
    if (mElapsed > mEndTime) {
        CreateNode(1);
    } else {
        AddNodeToManager(1);
    }
}

TaskBlowBenzo* CreateTaskBlowBenzo(const Matrix* pose, int32 pump, BenzoPumpCallback callback, ItemBenzo* benzo) {
    return new TaskBlowBenzo(gTheGamePtr, pose, pump, callback, benzo);
}

int32 CallBenzoPump(BenzoPumpCallback callback, int32 pump, int32 mode, int32 benzoVrIndex) {
    ItemBenzo* const benzo = ItemBenzo::FromVrIndex(benzoVrIndex);
    return benzo ? callback(pump, mode, benzo) : 1;
}
