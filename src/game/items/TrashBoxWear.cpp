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
    InitWear();
}

TrashBoxWear::TrashBoxWear(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 mode)
    : TrashBox(game, poseRoot, carNode, pose, techId, subNum, mode) {
    InitWear();
}

TrashBoxWear::TrashBoxWear(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 netId, int32 mode)
    : TrashBox(game, carNode, techId, subNum, netId, mode) {
    InitWear();
}

TrashBoxWear::TrashBoxWear(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 netId, int32 mode)
    : TrashBox(game, poseRoot, carNode, pose, techId, subNum, netId, mode) {
    InitWear();
}

// Коллизия ящика идёт по списку 1 узла кластера
void TrashBoxWear::InitWear() {
    BuildWearRecords(&mWearRecords, &mWearRecordCount);
    mModelState.SetList(gTBClusterRows[mTechId].mCaseNode, 1);
}

// Слот 41, 0x52D560
void TrashBoxWear::ApplyImpulse(Vector3* dir, Vector3* impulse) {
    TrashBox::ApplyImpulse(dir, impulse);
}

// Слот 58, 0x52D540
void TrashBoxWear::ApplyWearRecords() {
    ApplyWearRecordsTable(mModelState, mWearRecords, mWearRecordCount);
}
