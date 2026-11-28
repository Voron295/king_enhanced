#include "game/effects/drops/DropZoneList.h"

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

namespace {

// Полуразмер вертикального отрезка, которым зоны щупают геометрию под точкой
const float kProbeHalfHeight = 30.0f;

} // namespace

// Общий пролог всех Refill: случайная точка в треугольнике "камера - два луча по краям
// конуса обзора", удлинённом по скорости машины. outBase - позиция камеры, outPoint - точка.
// FOV, ракурс и позиция камеры берутся из gTheGamePtr, а комнату вызыватель ищет по своему game
void SampleViewConePoint(Vector3* outBase, Vector3* outPoint) {
    // Половина угла округляется до float
    const float halfFov = static_cast<float>(gTheGamePtr->mCurrentRoom->GetFovX() * 0.5f);

    // Края конуса: мировое "вперёд", повёрнутое на +-halfFov, затем на ракурс камеры
    Vector3 rayPos = Matrix::RotationZ(halfFov).TransformPoint(gWorldFront);
    Vector3 rayNeg = Matrix::RotationZ(-halfFov).TransformPoint(gWorldFront);

    rayPos = Matrix::RotationZ(static_cast<float>(gTheGamePtr->mYawCurrent)).TransformPoint(rayPos);
    rayNeg = Matrix::RotationZ(static_cast<float>(gTheGamePtr->mYawCurrent)).TransformPoint(rayNeg);

    // Длина конуса растёт со скоростью машины игрока
    const Vector3 velocity = gViewerInstance->mAttachedVehicle->GetTask()->mVelocity;
    const float reach      = static_cast<float>(velocity.Length() * 0.1f + 6.0f);

    // Результат сразу округляется до float, поэтому cosf точности хватает
    const float cosHalf = std::cos(halfFov);
    const float dist    = reach / cosHalf;

    rayPos *= static_cast<float>(static_cast<double>(VisualRand()) * kKingRandScale * 50.0f / cosHalf + dist);
    rayNeg *= static_cast<float>(static_cast<double>(VisualRand()) * kKingRandScale * 50.0f / cosHalf + dist);

    Vector3 base = gTheGamePtr->mViewPos.ToVector3();

    const Vector3 cornerNeg = base + rayNeg;
    const Vector3 cornerPos = base + rayPos;

    *outBase  = base;
    *outPoint = RandomPointInTriangle(&base, &cornerPos, &cornerNeg);
}

// Трассирующие Refill щупают сцену вертикальным отрезком +-30 вокруг точки конуса;
// наземному нужна только нижняя точка (outTop == nullptr)
void BuildProbeSegment(const Vector3& point, Vector3* outTop, Vector3* outBottom) {
    const Vector3 u = gWorldUp * kProbeHalfHeight;
    *outBottom      = point - u;
    if (outTop) {
        *outTop = u + point;
    }
}

// Комната берётся у аргумента game; вторая индирекция не проверяется
BlockRoom* QueryRoomRoot(TheGame* game) {
    Room* const room = game->mCurrentRoom;
    return room ? room->GetRoom() : nullptr;
}

// 0x4C1E00 - сравнение индекса беззнаковое
int DropZoneList::PickRandom(Vector3* outPos, Vector3* outNormal) {
    if (!mCount) {
        return 0;
    }

    int32 span = 49;
    if (static_cast<uint32>(mCount) <= 49u) {
        span = mCount - 1;
    }

    const int32 idx =
        static_cast<int32>(static_cast<double>(VisualRand()) * static_cast<double>(span) * kKingRandScale);

    return Sample(idx, outPos, outNormal);
}

int DropZoneList::Sample(int32 idx, Vector3* outPos, Vector3* outNormal) {
    (void)idx;
    (void)outPos;
    (void)outNormal;
    return 0;
}
