#include "game/world/PlayerVehicleFocus.h"

#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"

Vehicle* FocusedPlayerVehicle() {
    Vehicle* const attached = gViewerInstance ? gViewerInstance->mAttachedVehicle : nullptr;
    if (!attached) {
        return nullptr;
    }
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        if (VehicleFromLink(link) == attached) {
            return attached;
        }
    }
    return nullptr;
}

Vector3 VehicleBoxCenter(Vehicle* vehicle) {
    const MovingBox* box = vehicle->GetTask();
    Vector3 local;
    local.x = (box->mBoxMinX + box->mBoxMaxX) * 0.5f;
    local.y = (box->mBoxMinY + box->mBoxMaxY) * 0.5f;
    local.z = (box->mBoxMinZ + box->mBoxMaxZ) * 0.5f;
    return box->mPosMatrixA.TransformPoint(local);
}
