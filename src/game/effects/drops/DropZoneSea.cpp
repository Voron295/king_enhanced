#include "game/effects/drops/DropZoneSea.h"

#include "core/KingRand.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectRandom.h"
#include "game/effects/drops/DropZoneInternal.h"
#include "game/marine/MarineNode.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/terrain/Terrain.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/CollisionQuery.h"
#include "game/world/Room.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <cmath>

// --- Морское кольцо точек ---

// 0x4C23A0
DropZoneSea::DropZoneSea(MarineNode* marine) {
    mMarine = marine;
}

// 0x4C23E0 - высота волны сэмплируется с Y от p.x вместо p.y,
// то есть не в той точке, куда ставится капля
int DropZoneSea::Sample(int32 idx, Vector3* outPos, Vector3* outNormal) {
    *outNormal = gWorldUp;

    const float rx = static_cast<float>(static_cast<double>(VisualRand()) * kJitterScale);
    const float ry = static_cast<float>(static_cast<double>(VisualRand()) * kJitterScale);

    const Vector3& p = mPoints[idx];

    // Точка запроса волны, Z нулевой
    Vector3 sample;
    sample.x = rx + p.x;
    sample.y = ry + p.x; // p.x вместо p.y
    sample.z = 0.0f;

    const double waveZ = mMarine->SampleWaveHeight(&sample);

    outPos->x = rx + p.x;
    outPos->y = ry + p.y;
    outPos->z = static_cast<float>(waveZ + p.z);
    return 1;
}

// 0x4C24B0 - game не читается. Вне "мастер-моря" не строит ничего;
// в кольцо кладётся XY точки конуса и Z чисто от волны
void DropZoneSea::Refill(TheGame* game) {
    (void)game;

    if (!mMarine->GetMasterMode()) {
        return;
    }

    Vector3 cameraPos;
    Vector3 point;
    SampleViewConePoint(&cameraPos, &point);

    // Индекс считается до сэмплирования волны
    const uint32 idx   = static_cast<uint32>(mCount) % 50u;
    const double waveZ = mMarine->SampleWaveHeightCopy(&point);

    Vector3& slot = mPoints[idx];
    slot.x        = point.x;
    slot.y        = point.y;
    slot.z        = static_cast<float>(waveZ);
    ++mCount;
}
