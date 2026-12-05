#include "game/effects/TaskEffectAnim.h"

#include "audio/Sound.h"
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"
#include "math/Matrix.h"

// 0x5A4E80
TaskEffectAnim::TaskEffectAnim(TheGame* game, BlockBase* host, Vector3 pos, double size, const char* materialName, const char* soundName, int32 gridSize, double frameDuration)
    : TaskMotion(game, host, pos, (float)size, (float)size, materialName, gridSize * gridSize, gridSize, gridSize, (float)frameDuration, (float)((double)gridSize * gridSize * frameDuration), game->GetDepth() == 1 ? 1 : 4) {
    mSound  = NamedResourceStorage::GetByName<Sound>(soundName);
    mVolume = 1.0;
}

// 0x5A4FA0
void TaskEffectAnim::OnPrepareFrame() {
    if (mRunCount == 0 && mSound) {
        // Позиция эффекта в координатах вида
        const Vector3 local = mTheGame->GetViewMatrix().GetInverse().TransformPoint(mPosition);
        mSound->PlayPositional(local, 50.0, mVolume);
    }
    TaskMotion::OnPrepareFrame();
}
