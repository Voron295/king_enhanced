#include "game/vehicle/wear/VehicleStateRecord.h"

#include <cstring>

VehicleStateRecord::VehicleStateRecord(int32 techAndClass, int32 vrSlot, const char* roomName, const Matrix* pose, PlayerId playerId, const VehicleWearSnapshot* wear, float totalWear, int32 netId, int32 spawnKind) {
    mTechAndClass = techAndClass;
    mVrSlot       = vrSlot;
    strncpy(mRoomName, roomName, 0x20);
    mPose      = *pose;
    mPlayerId  = playerId;
    mNetId     = netId;
    mSpawnKind = spawnKind;
    mTotalWear = totalWear;
    if (wear != nullptr) {
        mWear = *wear;
    } else {
        mWear.Reset();
    }
}
