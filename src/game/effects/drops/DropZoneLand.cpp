#include "game/effects/drops/DropZoneLand.h"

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

// Блок точечного запроса наземной зоны: {зона, точка}
struct DropZoneLandProbe {
    DropZoneLand* mZone {};
    Vector3 mPoint;
};

// 0x4C0EE0 - callback обхода форм наземной зоны: XY от луча, Z - из первого
// значения параметров формы
int DropZoneLandShapeCallback(ShapeParams* params, void* arg) {
    DropZoneLandProbe* const probe = static_cast<DropZoneLandProbe*>(arg);
    if (params->mFlags != 16) {
        return 0;
    }

    const float x = probe->mPoint.x;
    const float y = probe->mPoint.y;
    const float z = *reinterpret_cast<const float*>(params->mValues);

    DropZoneLand* const zone = probe->mZone;
    Vector3& slot            = zone->mPoints[static_cast<uint32>(zone->mCount) % 50u];
    slot.x                   = x;
    slot.y                   = y;
    slot.z                   = z;
    ++zone->mCount;
    return 0;
}

} // namespace

// --- Наземное кольцо точек ---

// 0x4C3DF0
DropZoneLand::DropZoneLand() = default;

// 0x4C3E20 - джиттер разложен по gWorldRight/gWorldFront, Z из хранимой точки.
// Первый rand округляется до float, второй - нет; порядок слагаемых у X другой, чем у y и z
int DropZoneLand::Sample(int32 idx, Vector3* outPos, Vector3* outNormal) {
    *outNormal = gWorldUp;

    const float u  = static_cast<float>(static_cast<double>(VisualRand()) * kJitterScale);
    const double v = static_cast<double>(VisualRand()) * kJitterScale;

    *outPos = mPoints[idx] + gWorldRight * u + gWorldFront * static_cast<float>(v);
    return 1;
}

// 0x4C3F20 - точечный запрос по формам комнаты в точке "конус минус 30 по вертикали":
// XY от луча, Z из первого параметра формы. За кадр может добавиться несколько точек -
// по одной на каждую подходящую форму
void DropZoneLand::Refill(TheGame* game) {
    Vector3 cameraPos;
    Vector3 point;
    SampleViewConePoint(&cameraPos, &point);

    char transition[256];
    transition[0]         = 0;
    BlockRoom* const room = FindRoomForSegment(QueryRoomRoot(game), &cameraPos, &point, transition);
    if (transition[0]) {
        return;
    }

    // Сдвиг на 30 вниз; запрос точечный, верхней точки нет
    DropZoneLandProbe probe;
    probe.mZone = this;
    BuildProbeSegment(point, nullptr, &probe.mPoint);

    VisitShapesAtPoint(room, probe.mPoint.x, probe.mPoint.y, probe.mPoint.z, &DropZoneLandShapeCallback, &probe);
}
