#include "game/vehicle/Trailer.h"

#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockRoom.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/tasks/Task.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/GameModule.h"
#include "math/EngineAxes.h"

#include <cstdio>

// Жизненный цикл

// 0x55EA70 - конструктор полуприцепа. SetupMassData и Task::Start вызываются
// квалифицированно - базовые тела, без виртуального диспатча.
Trailer::Trailer(TheGame* game, CarVBase* cv, PlayerId playerId)
    : Vehicle(game, cv, playerId, 0) {
    mIsUncoupled = 1;

    mCarData->SetAutoGearbox(0);
    mCarData->setNeutralGearBox();
    mCarData->mCabState.mBrakeKey   = 1;
    mCarData->mCabState.mBrakeInput = 1.0f;
    Vehicle::SetupMassData();

    GetTask()->Task::Start();
}

// 0x55ED20 - снять сцепку со стороны полуприцепа.
void Trailer::ReleaseTractor() {
    mIsUncoupled = 1;

    GetTask()->mHitchPartner = 0;

    mCarData->mCabState.mExtForces[0] = gZeroVector;
    mCarData->mCabState.mBrakeInput   = 1.0f;
    mCarData->mCabState.mBrakeKey     = 1;
    mCarData->ResetHitchState();

    mTractor = nullptr;

    BlockBase* const supportKey = gVehicleNodes[mTechId].mSupportKey;
    if (supportKey != nullptr) {
        SetCaseSwitch(supportKey, 0);
    }
}

// 0x55EC40 - сцепить со стороны полуприцепа.
void Trailer::AttachTractor(Tractor* tractor) {
    mTractor                 = tractor;
    GetTask()->mHitchPartner = tractor ? tractor->GetTask() : nullptr;
    mIsUncoupled             = 0;

    mCarData->mCabState.mExtForces[0] = gZeroVector;
    mCarData->mCabState.mHasEngine    = 0;
    mCarData->SetupSaddleWheelMode();
    mCarData->mCabState.mBrakeInput   = 0.0f;
    mCarData->mCabState.mBrakeKey     = 0;
    mCarData->mCabState.mHandbrakeFsm = CarVCabState::kHandbrakeOff;
    mCarData->mCabState.mHandbrakeKey = 0;

    BlockBase* const supportKey = gVehicleNodes[mTechId].mSupportKey;
    if (supportKey != nullptr) {
        SetCaseSwitch(supportKey, 0);
    }
}

// 0x4D0C40 + 0x55EBC0 - деструктор: запись состояния в реестр модулей, затем
// расцепка тягача.
Trailer::~Trailer() {
    StoreStateRecord();

    if (mTractor) {
        mTractor->ReleaseTrailer();
    }
    mTractor = nullptr;
    // Физика полуприцепа - объект базового класса; ~Vehicle удаляет свою как Car_V
    delete mCarData;
    mCarData = nullptr;
}

// Снять состояние машины в запись и положить её в реестр модулей. Ветвление -
// по принадлежности игроку:
//   * машина без игрока (mPlayerId == gPlayersPool.end()): в запись уходит имя
//     комнаты, найденной по отрезку между текущей позой бокса и позой,
//     приведённой к системе техданных, и сама эта приведённая матрица;
//   * машина игрока: запись обновляется только если объект уже числится в
//     реестре, а в неё уходят имя блока бокса и его текущая поза.
// Оба пути дальше сходятся в одну запись по mVrIndex. Реестры у двух
// обращений разные: GetById идёт в gTheGame, SetObjData - в игру, которой
// принадлежит задача (TaskTouch::mGame).
void Trailer::StoreStateRecord() {
    MovingBox* const task = GetTask();

    // Без модуля сцены запись состояния не собирается.
    if (!GetEmbeddedBlock()->mModule) {
        return;
    }

    VehicleWearSnapshot wear; // заполняется целиком
    MakeWearSnapshot(&wear);

    const char* roomName;
    Matrix recPose;
    float totalWear;
    if (mPlayerId == gPlayersPool.end()) {
        Matrix bodyInv = task->mBodyMatrixInv;

        const Matrix pose = task->GetPosMatrix();
        Matrix out        = gTechData[mTechId].mMatrix * bodyInv;
        Matrix world      = out * pose;

        const Matrix cur      = task->GetPosMatrix();
        BlockRoom* const room = ResolveRoomForBoxSegment(
            static_cast<BlockContainer*>(task->GetBlock()), &cur.pos, &world.pos);

        totalWear = static_cast<float>(Vehicle::GetTotalWear());
        roomName  = room->mName;
        recPose   = world;
    } else {
        if (!gTheGame->mModuleRegistry.GetById(mVrIndex)) {
            return;
        }
        totalWear = static_cast<float>(Vehicle::GetTotalWear());
        recPose   = task->GetPosMatrix();
        roomName  = task->GetBlock()->mName;
    }
    VehicleStateRecord rec(mTechId + 1000 * mCarClassSlot, mVrSlot, roomName, &recPose, mPlayerId, &wear, totalWear, 0, 0);

    task->mGame->mModuleRegistry.SetObjData(
        mVrIndex, GetEmbeddedBlock()->mModule->mModuleName, sizeof(rec), &rec);
}

// Переопределённые виртуалы прицепной ветки

// Главная ветка

// 0x4914E0
int Trailer::GetTowRole() {
    return kTowTrailer;
}

// 0x55EF20 - тягач "ничей" или нет -> выход; иначе hitPlayer(тягач->mPlayerId,
// Length(a2) / GetTask()->mMass, 1). Деление - double / float, результат в
// double. a1 тело не читает.
void Trailer::ApplyHitDamage(Vector3* /*a1*/, Vector3* a2) {
    if (mTractor == nullptr) {
        return;
    }
    if (mTractor->mPlayerId == gPlayersPool.end()) {
        return;
    }
    const double amount = a2->Length() / GetTask()->mMass;
    VehicleHitPlayer(mTractor->mPlayerId, amount, 1);
}

// Task-сторона

// 0x55EDC0 - два стора в Car_V и базовое тело Vehicle::OnPhysics. Квалификация
// обязательна: без неё вызов ушёл бы обратно сюда - бесконечная рекурсия.
Vehicle* Trailer::GetCoupledVehicle() {
    return mTractor;
}

void Trailer::OnPhysics() {
    mCarData->mCabState.mBrakeKey   = 1;
    mCarData->mCabState.mBrakeInput = 1.0f;
    Vehicle::OnPhysics();
}
// Task-слоты 36/37/38 - чистые форвардеры в базовые тела.
void Trailer::SetV(const Vector3* v, const char* context) {
    Vehicle::SetV(v, context);
}
void Trailer::SetIW(const Vector3* w, const char* context) {
    Vehicle::SetIW(w, context);
}
void Trailer::SetWMP(const Vector3* w, const char* context) {
    Vehicle::SetWMP(w, context);
}

// Блочная ветка

// 0x55EE10
int Trailer::Render(int renderFlags, Renderer* renderer) {
    if (mTractor) {
        const PlayerId owner = mTractor->mPlayerId;
        if (owner != gPlayersPool.end()) {
            BlockRef::SetActiveList(gVehicleNodes[mTechId].mIconKey, GetPlayerCompanyLogoSlot(owner) + 1);
        } else {
            BlockRef::SetActiveList(gVehicleNodes[mTechId].mIconKey, 0);
        }
        if (BlockBase* const supportKey = gVehicleNodes[mTechId].mSupportKey) {
            SetCaseSwitch(supportKey, 0);
        }
    } else if (BlockBase* const supportKey = gVehicleNodes[mTechId].mSupportKey) {
        SetCaseSwitch(supportKey, 1);
    }
    if (BlockBase* const mirrorKey = gVehicleNodes[mTechId].mTextureMirrorKey) {
        BlockRef::SetActiveList(mirrorKey, mCarClassSlot == 2 ? 1 : 0);
    }
    return Vehicle::Render(renderFlags, renderer);
}
