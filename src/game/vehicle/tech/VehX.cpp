#include "game/vehicle/tech/VehX.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/core/GameBase.h"
#include "game/items/MovingBox.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/GameModule.h"

VehX::VehX(TheGame* game, int32 techId, BlockBase* room, const Matrix* rawPose, const Matrix* massPose, int32 netId, int32 mode, BlockBase* carNodeOverride)
    : Vehicle(game, techId, room, rawPose, massPose, netId, mode, carNodeOverride) {}

// 0x573CA0 - снять состояние машины без физики в запись реестра модулей.
// Без Car_V снимок износа нулевой, а имя блока и поза уходят в запись всегда.
// Наличие модуля сцены не проверяется.
// Реестр берётся у игры, которой принадлежит задача.
VehX::~VehX() {
    MovingBox* const task = GetTask();

    VehicleWearSnapshot wear = {};

    const float totalWear = static_cast<float>(Vehicle::GetTotalWear());

    const Matrix pose = task->GetPosMatrix();
    char* const name  = task->GetBlock()->mName;

    VehicleStateRecord rec(mTechId + 1000 * mCarClassSlot, mVrSlot, name, &pose, mPlayerId, &wear, totalWear, 0, 0);

    task->mGame->mModuleRegistry.SetObjData(
        mVrIndex, GetEmbeddedBlock()->mModule->mModuleName, sizeof(rec), &rec);
}
