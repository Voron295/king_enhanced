#include "game/effects/drops/DropZoneTraceRayAlt.h"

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

// 0x4C19E0 - в кольцо идёт любое попадание луча, без фильтра по типу поверхности
void DropZoneTraceRayAlt::Refill(TheGame* game) {
    Vector3 cameraPos;
    Vector3 point;
    SampleViewConePoint(&cameraPos, &point);

    char transition[256];
    transition[0]         = 0;
    BlockRoom* const room = FindRoomForSegment(QueryRoomRoot(game), &cameraPos, &point, transition);
    if (transition[0]) {
        return;
    }

    ColPoint contact;
    Vector3 segTop;
    Vector3 segBottom;
    BuildProbeSegment(point, &segTop, &segBottom);

    if (!ProbeSceneSegment(room, &segTop, &segBottom, &contact)) {
        return;
    }

    StoreContact(contact, room);
}
