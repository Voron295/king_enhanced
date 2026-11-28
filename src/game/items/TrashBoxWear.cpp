#include "game/items/TrashBoxWear.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/items/TBCluster.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/wear/VehicleWearRecord.h"

namespace {

} // namespace

// 0x52D2D0 / 0x52D400 / 0x52D370 / 0x52D4A0

TrashBoxWear::TrashBoxWear(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 mode)
    : TrashBox(game, carNode, techId, subNum, mode) {
    BuildWearRecords(&mWearRecords, &mWearRecordCount);
}

TrashBoxWear::TrashBoxWear(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 mode)
    : TrashBox(game, poseRoot, carNode, pose, techId, subNum, mode) {
    BuildWearRecords(&mWearRecords, &mWearRecordCount);
}

TrashBoxWear::TrashBoxWear(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 netId, int32 mode)
    : TrashBox(game, carNode, techId, subNum, netId, mode) {
    BuildWearRecords(&mWearRecords, &mWearRecordCount);
}

TrashBoxWear::TrashBoxWear(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 netId, int32 mode)
    : TrashBox(game, poseRoot, carNode, pose, techId, subNum, netId, mode) {
    BuildWearRecords(&mWearRecords, &mWearRecordCount);
}

// Слот 41, 0x52D560
void TrashBoxWear::ApplyImpulse(Vector3* dir, Vector3* impulse) {
    TrashBox::ApplyImpulse(dir, impulse);
}

// Слот 58, 0x52D540
void TrashBoxWear::ApplyWearRecords() {
    ApplyWearRecordsTable(mWearRecords, mWearRecordCount);
}

// Блочный слот 12, 0x52D5C0
int TrashBoxWear::Render(int renderFlags, Renderer* renderer) {
    return TrashBox::Render(renderFlags, renderer);
}

// Блочный слот 13, 0x52D580
int TrashBoxWear::ProcessColPoint(int flags, ColPoint& point) {
    SetCaseSwitch(gTBClusterRows[mTechId].mCaseNode, 1);
    return BlockAnmObj::ProcessColPoint(flags, point);
}
