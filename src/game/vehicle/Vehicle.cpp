#include "game/vehicle/Vehicle.h"

#include "audio/Sound.h"
#include "core/GameClock.h"
#include "core/GameHeap.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "core/StringCompare.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/TaskEffectAnim.h"
#include "game/effects/particles/CrashDebrisParticle.h"
#include "game/effects/traces/TraceManager.h"
#include "game/items/ItemBenzo.h"
#include "game/items/VrItems.h"
#include "game/ovl/OvlBase.h"
#include "game/vehicle/VehicleFire.h"
#include "game/vehicle/VehicleFrame.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/copter/CopterSpawn.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/vehicle/wear/VehicleRepair.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vehicle/wear/VehicleWearRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/CollisionQuery.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "math/EngineAxes.h"
#include "math/dVector3.h"
#include "net/InetMessage.h"
#include "ui/menu/MenuControls.h"

#include <cmath>
#include <cstdio>
#include <cstring>

// Имя комнаты в буфер фиксированного размера; длинное имя обрезается
template <size_t N>
static void CopyRoomName(char (&dst)[N], const char* src) {
    std::snprintf(dst, N, "%s", src);
}

namespace {

// Узел, по которому альт-конструктор строит базу MovingBox: переданный узел подменяет узел
// техники и как carNode задачи, и как источник радиуса. Функция чистая, поэтому конструктор
// зовёт её дважды
BlockBase* PickCarNode(int32 techId, BlockBase* carNodeOverride) {
    return carNodeOverride ? carNodeOverride
                           : static_cast<BlockBase*>(gVehicleNodes[techId].mCarNode);
}

} // namespace

// --- Конструкторы Vehicle и его подобъектов ---

// 0x5560A0 - масса и габариты кузова в виртуальный SetupMassData уровня ниже
int Vehicle::SetupMassData() {
    const TechData& td = gTechData[mTechId];
    SetMassData(td.mBodyMass, td.mBodyHeight, td.mBodySquare);
    return 0;
}

// 0x555FD0 - пересчёт загрузки кузова. Оба вызова квалифицированы: у тягача они должны
// прийти в базовые тела, а не в его переопределения
void Vehicle::UpdateCargoLoad(int32 mode) {
    if (mTechId < gTechClassFirst[1] || mTechId >= gTechClassFirst[3]) {
        return; // не грузовик
    }
    if (mode == 1) {
        if (mCargo.mHasMassData == 0) {
            Vehicle::SetupMassData();
        }
        // Одно значение в два поля; 0.14285715f = 1/7
        const float share   = (float)(mCargo.mMassCapacity * 0.14285715f);
        mCargo.mMinLoadMass = share;
        mCargo.mBallastMass = share;
        Vehicle::ApplyCargoTransfer(&mCargo.mLoadedVolume, &mCargo.mLoadedMass);
    } else if (mode == 0 && mCargo.mHasMassData != 0) {
        mCargo.mMinLoadMass = 0.0f;
        mCargo.mBallastMass = 0.0f;
        Vehicle::ApplyCargoTransfer(&mCargo.mLoadedVolume, &mCargo.mLoadedMass);
    }
}

// 0x5469C0 - ровно девять зон
void Vehicle::MakeWearSnapshot(VehicleWearSnapshot* out) {
    for (int32 i = 0; i < 9; ++i) {
        out->mZoneWear[i] = mWearRecords[i].mFraction;
    }
    for (int32 i = 0; i < 4; ++i) {
        out->mUpgradeCurves[i] = static_cast<float>(mResponseCurves[i].GetFraction());
    }
    out->mCargoValue = GetCargoReservedSnapshotValue();
    if (mCarData == nullptr) {
        out->mCarV = {};
        return;
    }
    mCarData->GetStateSnapshot(&out->mCarV);
}

// 0x545C70 - порядок записи слотов: netId, подтип 8, kind, затем ветвление по kind.
// Отправляется 12 или 16 байт; при kind вне {1, 2} четвёртый dword не инициализирован, но не уходит
void Vehicle::SendClassChangedMsg(int32 kind) {
    int32 payload[4];
    payload[0] = GetTask()->mNetMessageId;
    payload[1] = kItemMsgVehicleClass;
    payload[2] = kind;

    int32 size = 12;
    if (kind == kClassChangeVrSlot) {
        payload[3] = mVrSlot;
        size       = 16;
    } else if (kind == kClassChangeCarClassSlot) {
        payload[3] = mCarClassSlot;
        size       = 16;
    }

    // Тип блока читается со знаком
    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, payload, size);
    gViewProvider->SendMsgToAllPlayers(&msg);
}

// 0x53FC80
void Vehicle::SetVrSlot(int32 slot) {
    mVrSlot = slot;
    SendClassChangedMsg(kClassChangeVrSlot);
}

// 0x546890 - применить снимок износа. Ровно девять зон, mWearRecordCount не читается.
// Несовпадение итога с 0x31 пишется в лог
void Vehicle::SetState(const VehicleWearSnapshot* state) {
    for (int32 i = 0; i < 9; ++i) {
        mWearRecords[i].SetFraction(state->mZoneWear[i]);
    }
    for (int32 i = 0; i < 4; ++i) {
        mResponseCurves[i].SetFractionClamped(state->mUpgradeCurves[i]);
    }
    SetCargoReservedSnapshotValue(state->mCargoValue);
    if (mCarData == nullptr) {
        return;
    }

    mCarData->SetStateSnapshot(&state->mCarV);
}

// 0x543DB0
Vehicle::Vehicle(TheGame* game, CarVBase* cv, PlayerId playerId, int32 mode)
    : VehicleBase(&gVehicleListHead)
      // Вторая база - MovingBox; две отдельные копии cv->mMatrix, rubber идёт перед slide
      ,
      MovingBox(game, cv->mPoseRoot, gVehicleNodes[cv->mTechId].mCarNode, gVehicleNodes[cv->mTechId].mCenterMassMatrixInv * Matrix(cv->mMatrix), Matrix(cv->mMatrix), gVehicleNodes[cv->mTechId].mCarNode->mPos.radius, 100, gTechData[cv->mTechId].mRubberCollisionCoeff, gTechData[cv->mTechId].mSlideCollisionCoeff, gVehicleNodes[cv->mTechId].mCarNode->mName, mode),
      mCargo(cv->mTechId) {
    ConstructMembers();

    if (!cv) {
        WriteLogError("_Vehicle::_Vehicle()  cv==NULL");
    }

    mPlayerId = playerId;
    mTechId   = cv->mTechId;
    mCarData  = cv;
    mCopter   = nullptr;
    mCarClass = TechClassOfRecord(cv->mTechId);

    SetupFromTechData(game);

    mCarData->mCabState.mQueryOwner = GetTask();
    // NaN тоже даёт 1
    mCarData->mCabState.mSurfaceMode = !(gTechData[mTechId].mMass >= 2000.0f) ? 1 : 0;
    if (CompareNoCaseN("bmwM5", gVehicleNodes[mTechId].mCarNode->mName, 4) == 0) {
        mCarData->mCabState.mSurfaceMode = 2;
    }

    mVehinMode = kVehinCarV;
    mPoseRoot  = cv->mPoseRoot;
    mInPose    = cv->mMatrix;

    UpdateCargoLoad(1);
}

// 0x53FA10 / 0x548E00 - вычисляемые значения подобъектов; константы стоят в объявлениях полей
void Vehicle::ConstructMembers() {
    mPlayerId = gPlayersPool.end();
    mGravity  = -gWorldUp * 9.8f;
}

// 0x544390 - альт-конструктор вертолёта
Vehicle::Vehicle(TheGame* game, VehicleCopterData* copter, BlockContainer* carNode, int32 techId, int32 mode)
    : VehicleBase(&gVehicleListHead)
      // Вторая база - MovingBox. Обе матрицы - копии позы вертолёта, множитель - единичная матрица
      ,
      MovingBox(game, static_cast<BlockBase*>(copter->mRoom), carNode, gIdentityMatrix * Matrix(copter->mPose), Matrix(copter->mPose), carNode->mPos.radius, 100, gTechData[techId].mRubberCollisionCoeff, gTechData[techId].mSlideCollisionCoeff, carNode->mName, mode),
      mCargo(techId) {
    ConstructMembers();

    mCopter = copter;
    if (!copter) {
        WriteLogError("_Vehicle::_Vehicle()  hc==NULL");
    }

    // Модель берётся у блока, к которому привязана задача (TaskTouch::mAttachBlock),
    // а не у встроенного блочного подобъекта
    copter->BindKeys(static_cast<BlockAnmObj*>(GetTask()->mAttachBlock)->mModel);
    copter->ResetFlightState();
    copter->mPilot.mVehicleTask = GetTask();

    mPoseRoot = static_cast<BlockBase*>(copter->mRoom);
    mInPose   = copter->mPose;
    mCarData  = nullptr;
    mTechId   = techId;
    // Результат не нужен: класс техники у вертолёта задан жёстко
    TechClassOfRecord(techId);
    mCarClass = kTechClassHelicopters;

    SetupFromTechData(game);

    GetTask()->mBoxFlags |= MovingItem::kBoxKeepTilt;
    mFeatureFlags &= ~(kFeatureWear | kFeatureFire);
    mVehinMode = kVehinCopter;

    // Оба массива зануляются после InitFromTechData, которая их заполняла
    for (int32 i = 0; i < 4; ++i) {
        mWheelIndexMap[i]       = 0;
        mLampReflectionPhase[i] = 0.0;
    }
}

// 0x5448D0 - альт-конструктор машины без Car_V. carNode нужен дважды (аргумент и источник
// радиуса), отсюда чистый хелпер PickCarNode, вызванный дважды
Vehicle::Vehicle(TheGame* game, int32 techId, BlockBase* room, const Matrix* rawPose, const Matrix* massPose, int32 netId, int32 mode, BlockBase* carNodeOverride)
    : VehicleBase(&gVehicleListHead)
      // Вторая база - MovingBox, гостевой оверлоад (десятый аргумент - netId, а не имя): узлы уходят
      // в альтернативный список игры SyncGame::mNetSyncRegistry; rubber идёт перед slide
      ,
      MovingBox(game, room, static_cast<BlockContainer*>(PickCarNode(techId, carNodeOverride)), *rawPose, *massPose, PickCarNode(techId, carNodeOverride)->mPos.radius, 100, gTechData[techId].mRubberCollisionCoeff, gTechData[techId].mSlideCollisionCoeff, netId, mode),
      mCargo(techId) {
    ConstructMembers();

    mPoseRoot = room;

    mTechId   = techId;
    mInPose   = *massPose;
    mCarData  = nullptr;
    mCopter   = nullptr;
    mCarClass = TechClassOfRecord(techId);
    if (carNodeOverride) {
        mCarClass = kTechClassHelicopters;
    }

    InitFromTechData();

    // Хвост SetupFromTechData по месту: та же регистрация узла, но в альтернативном списке игры
    // (SyncGame::mNetSyncRegistry)
    MovingBox* const task  = GetTask();
    mNetVehIn.mNetRecordId = task->mNextSyncId;
    task->mNextSyncId      = task->mNextSyncId + 1;

    task->mRegNodes[task->mRegNodeCount] =
        game->mNetSyncRegistry.AddRecord(mNetVehIn.mNetRecordId, mNetVehIn.mData, mNetVehIn.mVipSize);
    task->mRegNodeCount = task->mRegNodeCount + 1;

    mVehinMode = kVehinNothing;
}

// 0x542530 - тензор инерции из габаритов кузова. Зовётся сразу после
// MovingItem::SetMassAndInertia и перезаписывает ту инерцию, что тот положил из techData;
// пишет две копии - task->mInertia и task->mBoxInertia. NaN в гейтах удвоения и ассертах
// уходит в ветку "меньше"; factor держится в double. У Ix/Iy квадраты складываются
// неокруглёнными, у Iz - уже округлённые до float
void Vehicle::makeVehI() {
    // 1/12: деление литералов даёт ровно нужные биты
    const float kInertiaScale = 1.0f / 12.0f;

    MovingBox* const task = GetTask();
    const TechData& td    = gTechData[mTechId];

    const float x = td.mBodyHalfWidth;         // живёт неокруглённым до ассерта
    float y       = td.mBodyHalfLength * 0.5f; // одно округление
    const float z = td.mBodyExtentZ;

    // Удвоение продольного полуразмера: короткий кузов, лёгкая машина или полуприцеп;
    // NaN тоже удваивает
    if (!(y >= 3.0f) || !(task->mMass >= 2000.0f) || (mTechId >= gTechClassFirstSemiTrailers && mTechId < gTechClassFirstTrailers)) {
        y = y + y;
    }

    if (!(x >= 1.0f) || !(y >= 1.0f) || !(z >= 1.0f)) {
        WriteLogError("_Vehicle::makeVehI():x<1||y<1||z<1");
    }

    // Поправка на груз: без масс-данных груза геттер отдаёт -1.0 и ветка выключается, factor = 1.0.
    // Вызовы квалифицированы: у тягача обычный виртуальный вызов ушёл бы в его переопределения
    double factor;
    const float a = Vehicle::GetCargoVolumeCapacity();
    if (!(a > 0.0f)) {
        factor = 1.0;
    } else {
        float b       = Vehicle::GetCargoVolume();
        const float c = Vehicle::GetCargoMass();
        const float d = Vehicle::GetCargoPickLoadCur();
        if (b > a) {
            b = a;
        }
        factor = (double)b / a * c / d * ((double)z - 1.0) + 1.0;
    }
    const double f2 = factor * factor;

    const double yy = (double)y * y;
    const float yyF = (float)yy; // округлённая копия для Iz
    const float ix  = (float)((yy + f2) * task->mMass * kInertiaScale);

    const double xx = (double)x * x;
    const float xxF = (float)xx;
    const float iy  = (float)((xx + f2) * task->mMass * kInertiaScale);

    // Iz складывает уже округлённые квадраты
    const float iz = (float)(((double)xxF + yyF) * task->mMass * kInertiaScale);

    task->mInertia.x = ix;
    task->mInertia.y = iy;
    task->mInertia.z = iz;
    // Вторая копия в блок физического состояния бокса
    task->mBoxInertia.x = ix;
    task->mBoxInertia.y = iy;
    task->mBoxInertia.z = iz;
}

// 0x542750

namespace {

// Payload блока 0x78, который шлёт SendNetPhysicsState: 0x48 байт
struct VehicleNetPhysicsState {
    int32 mNodeId;         // +0x00 - task->field_4A4 (номер регистрируемого узла)
    int32 mSubType;        // +0x04 - литерал 5
    float mMass;           // +0x08 - task->mMass
    Vector3 mInertia;      // +0x0C - task->mInertia
    Matrix mBodyMatrixInv; // +0x18 - task->mBodyMatrixInv
};
static_assert(sizeof(VehicleNetPhysicsState) == 0x48, "сетевой формат");

} // namespace

// 0x543BB0 - ресурс старого слота выгружается без проверки на null
void Vehicle::SetCarClassSlot(int32 slot) {
    if (mCarClass == kTechClassHelicopters) {
        return;
    }
    if (slot == mCarClassSlot || slot < 0 || slot >= 6) {
        return;
    }
    if (gVehicleNodes[mTechId].mCarClassRes[slot] == nullptr) {
        return;
    }
    --gVehicleNodes[mTechId].mCarClassFlag[mCarClassSlot];
    if (gVehicleNodes[mTechId].mCarClassFlag[mCarClassSlot] == 0) {
        gVehicleNodes[mTechId].mCarClassRes[mCarClassSlot]->Deinit();
    }
    mCarClassSlot = slot;
    if (GetTask()->mIsGuest == 0) {
        SendClassChangedMsg(kClassChangeCarClassSlot);
    }
    if (gVehicleNodes[mTechId].mCarClassFlag[mCarClassSlot] == 0) {
        gVehicleNodes[mTechId].mCarClassRes[mCarClassSlot]->Reinit();
    }
    ++gVehicleNodes[mTechId].mCarClassFlag[mCarClassSlot];
}

void Vehicle::InitFromTechData() {
    MovingBox* const task = GetTask();

    // --- P1: флаги, масса и тензор инерции -------------------------------
    mVrSlot        = 0;
    task->mBoxKind = MovingBox::kBoxKindVehicle;
    {
        const TechData& td = gTechData[mTechId];
        task->SetMassAndInertia(td.mMass, td.mInertia.x, td.mInertia.y, td.mInertia.z);
    }
    makeVehI();

    // --- P2: колёсные пространства и точки подвески -----------------------
    mNumWheelSlots = gTechData[mTechId].mNumWheelSlots;
    mNumWheels     = gTechData[mTechId].mNumWheels;
    for (int32 i = 0; i < mNumWheelSlots; ++i) {
        mWheelMatrices[i] = gIdentityMatrix;
        mWheelSpace[i]    = gVehicleNodes[mTechId].mWheelSpace[i];
        if (i >= mNumWheelSlots - mNumWheels) {
            continue;
        }
        mAuxWheelPointsTech[i] = gTechData[mTechId].mAuxWheelRs[i];
        mAuxWheelPoints[i]     = gVehicleNodes[mTechId].mCenterMassMatrixInv.TransformPoint(mAuxWheelPointsTech[i]);
    }

    // --- P3: пер-колёсный ход подвески и сброс состояний -------------------
    mCargo.mIsCabView = 0;
    for (int32 i = 0; i < mNumWheelSlots; ++i) {
        if (i >= mNumWheels) {
            // Доборный слот берёт значение последнего настоящего колеса; при mNumWheels == 0
            // индекс уходит за начало массива
            mSuspTravelMax[i] = mSuspTravelMax[mNumWheels - 1];
        } else {
            const TechData& td = gTechData[mTechId];
            mSuspTravelMax[i]  = (float)((double)td.mSuspension[i] - td.mSuspensionOffset[i]);
        }
        mInWheelSlip[i]   = 0;
        mClodStartTime[i] = 0.0f;
        mClodLastTime[i]  = 0.0f;
        mClodSurface[i]   = -1;
    }

    // --- P4: режимы бокса, "case"-переключатель коллизии --------------------
    task->mBoxCollisionDetail = MovingBox::kBoxDetailBox;
    task->mBoxDetailRequest   = 0;
    task->mBoxFlags |= MovingItem::kBoxAutoDetail;
    mVehinMode            = kVehinNothing;
    task->mSleepRequested = 0;
    SetCaseSwitch(gVehicleNodes[mTechId].mCollisionKey, 1);
    mHitFlagsRoot       = nullptr;
    task->mContactFlags = 0;
    mIsDamageStateDirty = 0;
    mScrapeSparkPending = 0;
    mScrapeSparkPoint   = gZeroVector;

    // --- P5: матрицы центра масс ---------------------------------------------
    task->mBodyMatrix    = gVehicleNodes[mTechId].mCenterMassMatrix;
    task->mBodyMatrixInv = gVehicleNodes[mTechId].mCenterMassMatrixInv;

    // --- P6: точки Corner_Mark_W -> основания лучей бокса --------------------
    for (int32 i = 0; i < gTechData[mTechId].mCornerMarkWCount; ++i) {
        Vector3 pt = task->mBodyMatrixInv.TransformPoint(gTechData[mTechId].mCornerMarkW[i]);
        task->AddBoxPoint(1, &pt, 0);
    }

    // --- P7: точки Corner_Mark -> точки столкновения + габарит по X ----------
    float minX = 10000.0f;
    float maxX = -10000.0f;
    for (int32 i = 0; i < gTechData[mTechId].mCornerMarkCount; ++i) {
        Vector3 pt     = task->mBodyMatrixInv.TransformPoint(gTechData[mTechId].mCornerMark[i]);
        const float ex = pt.x;
        task->AddBoxPoint(0, &pt, MovingBox::kColPointKindCorner);
        // В max уходит и NaN
        if (minX > ex) {
            minX = ex;
        }
        if (!(maxX >= ex)) {
            maxX = ex;
        }
    }

    // --- P8: точки AddColPnts -> колёсные точки столкновения ----------------
    for (int32 i = 0; i < gTechData[mTechId].mAddColPntsCount; ++i) {
        Vector3 pt     = task->mBodyMatrixInv.TransformPoint(gTechData[mTechId].mAddColPnts[i]);
        const float ex = pt.x;
        task->AddBoxPoint(0, &pt, MovingBox::kColPointKindWheel);
        if (minX > ex) {
            minX = ex;
        }
        if (!(maxX >= ex)) {
            maxX = ex;
        }
    }

    // --- P9: габарит, центр коллизии, седловые точки -------------------------
    {
        const double span    = (double)maxX - minX;
        task->mPointWalkMode = MovingBox::kWalkColPoints;
        task->mBoxHalfBase   = 0.5f;
        const float half     = (float)(span * 0.5);
        task->mBoxHalfLenA   = half;
        task->mBoxHalfLenB   = half;
    }
    task->mBoxCenter = task->mBodyMatrixInv.TransformPoint(gVehicleNodes[mTechId].mCollisionCenter);
    // Две седловые точки: X = 0, Y = среднее высот пары колёс, Z = высота точки
    // подвески rs[0], поднятой на (1 - радиус колеса) вдоль мировой вертикали и
    // переведённой ПРЯМОЙ матрицей центра масс. Обе считаются одинаково, отличие
    // только в паре колёс (0/1 и 2/3) и слоте-приёмнике.
    for (int32 pair = 0; pair < 2; ++pair) {
        const TechData& td = gTechData[mTechId];
        // mBoxHalfBase берётся дважды как слагаемое
        const double lift      = ((double)task->mBoxHalfBase + task->mBoxHalfBase) - td.mWheelRadius;
        const Vector3 base     = td.mRs[0] + (dVector3(gWorldUp) * lift).ToVector3();
        const Matrix* const wm = gVehicleNodes[mTechId].mWheelMatrix;
        const double axle      = (double)wm[2 * pair + 1].pos.y + wm[2 * pair].pos.y;
        Vector3& dst           = mSaddlePoints[2 + pair];
        dst.x                  = 0.0f;
        dst.y                  = (float)(axle * 0.5);
        dst.z                  = task->mBodyMatrix.TransformPoint(base).z;
    }
    mSaddlePoints[0]        = task->mBodyMatrixInv.TransformPoint(mSaddlePoints[2]);
    mSaddlePoints[1]        = task->mBodyMatrixInv.TransformPoint(mSaddlePoints[3]);
    task->mSaddlePointLocal = mSaddlePoints[0];
    mLeadSaddleSign         = kLeadSaddleFront;

    // --- P10: плоскости столкновения ----------------------------------------
    int32 planeCount = 0;
    for (; planeCount < gTechData[mTechId].mCollisionPlaneCount; ++planeCount) {
        MovingBox::SetColPlane(task->mColPlanes[planeCount],
            gTechData[mTechId].mCollisionPlane[planeCount]);
    }
    task->mColPlaneCount = planeCount;

    // --- P11: метка огня, массив износа ---------------------------------------
    task->Sub58D230();
    task->UpdateBoxBounds();
    mFireExposureStart = (float)(GetGameTickCount() - 1000.0);
    BuildWearRecords(&task->mWearRecords, &task->mWearRecordCount);
    mFeatureFlags |= kFeatureWear;
    for (int32 i = 0; i < task->mWearRecordCount; ++i) {
        mDamageLevels[i] = task->mWearRecords[i].mValue;
    }
    for (int32 i = 0; i < 8; ++i) {
        mDamageLevels[17 + i]                     = 0;
        mDamageLevels[task->mWearRecordCount + i] = 0;
    }

    // --- P12 ------------------------------------------------------------------
    mMassCopy = task->mMass;
    ApplyLoad(0.0f, &task->mBodyMatrix.pos);

    // --- P13: кольцо из 11 записей с "протухшими" метками времени -------------
    for (int32 i = 0; i < kImpactSlotCount; ++i) {
        mImpactEventActive[i]    = 0;
        mImpactEventStrengths[i] = 0;
        mImpactEventPoints[i]    = gZeroVector;
        mImpactEventTimes[i]     = (float)(GetGameTickCount() - 1000.0);
    }

    // --- P14: карта колёс, точки подвески бокса, случайные фазы ---------------
    mDashRedlineRpm = gTechData[mTechId].mTachWithMaxPower;
    if (mTechId >= gTechClassFirstSemiTrailers && mTechId < gTechClassFirstTrailers) {
        mWheelIndexMap[0] = 2;
        mWheelIndexMap[1] = 2;
        mWheelIndexMap[2] = 0;
        mWheelIndexMap[3] = 1;
    } else {
        mWheelIndexMap[0] = 0;
        mWheelIndexMap[1] = 1;
        mWheelIndexMap[2] = 2;
        mWheelIndexMap[3] = 3;
        if (mNumWheels == 6) {
            mWheelIndexMap[2] = 4;
            mWheelIndexMap[3] = 5;
        }
    }
    {
        const TechData& td     = gTechData[mTechId];
        mNetVehIn.mContactRefZ = (float)((double)td.mRs[0].z - td.mSuspensionOffset[0]);
    }
    for (int32 i = 0; i < 4; ++i) {
        mNetVehIn.mSupportOnSolid[i] = 0;
        const TechData& td           = gTechData[mTechId];
        const int32 wi               = mWheelIndexMap[i];
        mNetVehIn.mContactPoints[i]  = td.mRs[wi] - gWorldUp * td.mSuspensionOffset[wi];
        mNetVehIn.mContactNormals[i] = gWorldUp;
        // Случайная фаза в [0, gVehicleRandRange)
        mLampReflectionPhase[i] = (double)VisualRand() * gVehicleRandRange * kKingRandScale;
    }

    // --- P15: начальный сетевой снимок машины (_NetVehIn) ---
    // Короткий пакет = 24 + 3*wheelSlots = mComSize, полный = 34 + 3*wheelSlots = mVipSize
    mCabRoll              = 0;
    mCabPitch             = 0;
    mNetVehIn.mSteerByte  = 0;
    mNetVehIn.mWheelCount = mNumWheelSlots;
    for (int32 i = 0; i < mNumWheelSlots; ++i) {
        mNetVehIn.mSuspTravelByte[i] = 0;
        mNetVehIn.mWheelSpinAngle[i] = 0;
    }
    mNetVehIn.mCollisionDetail = (uint8)task->mBoxCollisionDetail;
    mNetVehIn.mFlags           = 0;
    mNetVehIn.mContactMask     = 0;
    {
        const int32 n      = 3 * (mNumWheelSlots + 8);
        mNetVehIn.mComSize = n;
        mNetVehIn.mVipSize = n + 10;
    }
    mNetVehIn.Put();

    // --- P16: счётчик ссылок на ресурс класса машины --------------------------
    {
        const int32 carClass = mCarClass;
        mCarClassSlot        = 0;
        if (carClass == kTechClassHelicopters) {
            if (gUnk6EF210 == 0 && gK50CarClassRes) {
                gK50CarClassRes->Reinit();
            }
            ++gUnk6EF210;
        } else {
            VehicleNodes& nodes = gVehicleNodes[mTechId];
            // Условие всегда проверяет нулевой слот, поэтому выбранный слот - 0: либо он найден сразу,
            // либо цикл добегает до 6 и запись пропускается
            int32 slot = 0;
            while (!nodes.mCarClassRes[0] || !nodes.mCarClassFlag[0]) {
                if (++slot >= 6) {
                    break;
                }
            }
            if (slot < 6) {
                mCarClassSlot = slot;
            }
            if (gVehicleNodes[mTechId].mCarClassFlag[mCarClassSlot] == 0) {
                OvlBase* const res = gVehicleNodes[mTechId].mCarClassRes[mCarClassSlot];
                if (res) {
                    res->Reinit();
                }
            }
            ++gVehicleNodes[mTechId].mCarClassFlag[mCarClassSlot];
        }
    }

    // --- P17: ключи фар/гудка и восемь кривых отклика -------------------------
    mHeadLightKey = BlockContainer::FindBlockByName(nullptr, "HeadLightKey");
    mHornKey      = BlockContainer::FindBlockByName(nullptr, "HornKey");
    mResponseCurves[Vehicle::kCurveReinforcedChassis].SetSegment(0, 1.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveReinforcedChassis].SetSegment(1, 0.3f, 0.3f, 1.0f);
    mResponseCurves[Vehicle::kCurveSuspension].SetSegment(0, 1.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveSuspension].SetSegment(1, 0.3f, 0.3f, 1.0f);
    mResponseCurves[Vehicle::kCurveBulletproofGlass].SetSegment(0, 2.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveBulletproofGlass].SetSegment(1, 1.0f, 0.2f, 1.0f);
    mResponseCurves[Vehicle::kCurveHorn].SetSegment(0, 0.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveHorn].SetSegment(1, 0.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveExtinguisher].SetSegment(0, 0.0f, 0.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveExtinguisher].SetSegment(1, 0.0f, 4.0f, 4.0f);
    mResponseCurves[Vehicle::kCurveAbs].SetSegment(0, 0.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveAbs].SetSegment(1, 0.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveAntiRadar].SetSegment(0, 0.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveAntiRadar].SetSegment(1, 0.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveHeadlightProtection].SetSegment(0, 0.0f, 1.0f, 1.0f);
    mResponseCurves[Vehicle::kCurveHeadlightProtection].SetSegment(1, 0.0f, 1.0f, 1.0f);
    {
        const int32 r     = VisualRand();
        mSirenPhase       = 0;
        mSirenPhaseSigned = 0;
        mIsSirenGlowOn    = 0;
        // 10.0f/32767.0f: литерал даёт точные биты, вывод от kKingRandScale дал бы другие
        mSirenPhaseOffset = (float)((double)r * 3.0518509e-04);
    }
    mFire.Reset(this);

    // --- P18: таблица весов износа, гейт массы, кольца истории на 50 кадров ---
    {
        const int32 wheelCount   = mNumWheelSlots;
        task->mForceColPointWalk = 0;
        mIncidentSuppressed      = 0;
        mHasNoRecentHardHit      = 1;
        mIncidentTime            = 0.0f;
        mIncidentKind            = 0;
        mIncidentCooldown        = 10.0f;
        mHardHitTime             = 0;
        mHardHitRecoveryDelay    = 60.0f;
        mLastIncidentKind        = 0;
        mIncidentScale           = 0.0f;
        mIncidentObject          = nullptr;
        mWearWeights.Setup(wheelCount);
    }
    // NaN уходит мимо
    if (gTechData[mTechId].mMass > 4000.0f && CompareNoCaseN(gDafPrefix, gTechData[mTechId].mResourcePrefix, 3) != 0) {
        mFeatureFlags |= kFeatureExhaustSmoke;
    }

    mHistoryInterval = 0;
    mHistoryIndex    = 0;
    for (int32 i = 0; i < 50; ++i) {
        mHistoryRunCount[i]        = 0;
        mHistoryTime[i]            = 0;
        mHistoryMovingZ[i]         = gWorldUp;
        mHistoryPose[i]            = gIdentityMatrix;
        mHistoryInPose[i]          = gIdentityMatrix;
        mHistoryVehinMode[i]       = 0;
        mHistoryRoomNames[i][0]    = 0;
        mHistoryVelocity[i]        = task->mVelocity;
        mHistoryAngularVelocity[i] = task->mAngularVelocity;
    }

    mLastGoodPose = task->mPosMatrixA;
    CopyRoomName(mLastGoodRoomName, mBlockA->mName);
    mHistoryPose[0] = task->mPosMatrixA;

    CopyRoomName(mHistoryRoomNames[0], mBlockA->mName);
    for (int32 i = 0; i < 5; ++i) {
        mGroundedFrames[i] = 0;
    }
}

// 0x543CC0 - обёртка ctor над InitFromTechData
BlockBase* Vehicle::SetupFromTechData(TheGame* game) {
    InitFromTechData();

    MovingBox* const task  = GetTask();
    mNetVehIn.mNetRecordId = task->mNextSyncId;
    task->mNextSyncId      = task->mNextSyncId + 1;

    task->mRegNodes[task->mRegNodeCount] =
        game->mNetSyncSendList.AddRecord(mNetVehIn.mNetRecordId, mNetVehIn.mData, mNetVehIn.mVipSize);
    task->mRegNodeCount = task->mRegNodeCount + 1;

    mHistoryLastTime = (float)GetGameTickCount();
    mHitFlagsRoot    = BlockContainer::FindBlockByName(nullptr, "hit_flags_object");
    return mHitFlagsRoot;
}

// 0x556140 - перенос нагрузки и применение результата
int32 Vehicle::ApplyCargoTransfer(float* pA, float* pB) {
    if (mCargo.mHasMassData == 0) {
        return -2;
    }
    const int32 limited = mCargo.TransferLoad(pA, pB);

    const float total = (float)((double)mCargo.mBallastMass + mCargo.mBodyMass + mCargo.mLoadedMass);

    const Vector3& cbc = mCargo.mCargoBottomCenter;
    const double wA    = (double)mCargo.mBallastMass + mCargo.mLoadedMass;
    const double wB    = mCargo.mBodyMass;

    Vector3 loadCenter = (dVector3(cbc) * ((wA + wB) / total)).ToVector3();

    ApplyLoad(total, &loadCenter);
    return limited;
}

// 0x542230 - опорная точка бокса в системе кузова. Затравки min/max - нули,
// поэтому начало координат всегда попадает в габарит
void Vehicle::UpdateSupportPoint() {
    MovingBox* const task = GetTask();

    float minX = 0.0f;
    float maxX = 0.0f;
    float minY = 0.0f;
    float maxY = 0.0f;

    Vector3 pt {};
    while (task->NextBoxPoint(&pt) != 0) {
        // NaN уходит в минимум
        if (!(pt.x >= minX)) {
            minX = pt.x;
        }
        if (maxX < pt.x) {
            maxX = pt.x;
        }
        if (!(pt.y >= minY)) {
            minY = pt.y;
        }
        if (maxY < pt.y) {
            maxY = pt.y;
        }
    }

    const int32 slots   = mNumWheelSlots;
    const double cx     = ((double)minX + maxX) * 0.5f;
    const float centerY = (float)(((double)minY + maxY) * 0.5f);

    double sum = 0.0;
    for (int32 i = 0; i < slots; ++i) {
        sum += (double)mSuspTravelMax[i] * 0.5f;
    }
    // Одно и то же среднее во все слоты; счётчик перечитывается каждый виток
    for (int32 i = 0; i < mNumWheelSlots; ++i) {
        mInSuspTravel[i] = (float)(sum / (double)mNumWheelSlots);
    }

    // Z точки подвески rs[0], переведённой матрицей кузова
    const TechData& td = gTechData[mTechId];
    const double z     = task->mBodyMatrixInv.TransformPoint(td.mRs[0]).z;

    mSupportPoint.x = (float)cx;
    mSupportPoint.y = centerY;
    mSupportPoint.z = (float)-((sum / (double)mNumWheelSlots + td.mWheelRadius) - z);
}

// 0x54C7B0 - раздать новую позу и комнату трём подобъектам
void Vehicle::DistributePose(void* room, const Matrix* pose) {
    // Матрица неконстантная: SetPoseSafe правит ей высоту на месте
    Matrix* const posePtr = const_cast<Matrix*>(pose);
    // Вызов квалифицирован обязательно: переопределение SetPoseSafe у Vehicle - другое тело
    GetTask()->MovingItem::SetPoseSafe(room, posePtr);

    VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter);
    if (copter) {
        copter->SetPose(room, pose);
    }
    if (mCarData) {
        // Car_V получает свою копию матрицы, режим 2
        Matrix poseCopy = *pose;
        mCarData->SetPose(2, static_cast<BlockBase*>(room), &poseCopy);
    }
}

// 0x54C810 - отличий от DistributePose два: Car_V получает режим 1 и исходный указатель на матрицу
void Vehicle::DistributePoseNoCarData(void* room, const Matrix* pose) {
    Matrix* const posePtr = const_cast<Matrix*>(pose);
    // Квалифицирован по той же причине, что и в DistributePose
    GetTask()->MovingItem::SetPoseSafe(room, posePtr);

    VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter);
    if (copter) {
        copter->SetPose(room, pose);
    }
    if (mCarData) {
        mCarData->SetPose(1, static_cast<BlockBase*>(room), posePtr); // режим 1
    }
}

// 0x545580 - применить груз: новая масса и центр масс, затем пересчёт всего производного.
// Кластер груза зовёт её после каждой погрузки и разгрузки, InitFromTechData - один раз с нулевым грузом
void Vehicle::ApplyLoad(float loadMass, const Vector3* loadCenter) {
    MovingBox* const task = GetTask();

    // Поза кузова до пересчёта центра масс
    const Matrix out = task->mBodyMatrixInv * task->mPosMatrixA;

    // --- новая масса и центр масс ---
    // Взвешенное среднее: тарный ЦМ с весом mMassCopy и центр груза с весом loadMass
    const float tare     = mMassCopy;
    const float total    = (float)((double)tare + loadMass);
    const Vector3& cm    = gVehicleNodes[mTechId].mCenterMassMatrix.pos;
    const Vector3 center = (cm * tare + *loadCenter * loadMass) / total;

    task->mMass    = total;
    task->mBoxMass = total;
    makeVehI(); // пересчёт тензора инерции из новой массы

    // Матрицы кузова - трансляция в новый ЦМ и её обратная
    task->mBodyMatrix    = Matrix::Translation(center.x, center.y, center.z);
    task->mBodyMatrixInv = task->mBodyMatrix.GetInverse();

    const Matrix& m = task->mBodyMatrixInv;

    // --- центр сферы столкновения и седловые точки ---------------------------
    task->mBoxCenter        = m.TransformPoint(gVehicleNodes[mTechId].mCollisionCenter);
    mSaddlePoints[0]        = m.TransformPoint(mSaddlePoints[2]);
    mSaddlePoints[1]        = m.TransformPoint(mSaddlePoints[3]);
    task->mSaddlePointLocal = mLeadSaddleSign != 0 ? mSaddlePoints[0] : mSaddlePoints[1];

    // --- точки Corner_Mark_W ---
    // Граница приёмника mObstacleRayCorners[4] здесь не проверяется
    for (int32 i = 0; i < gTechData[mTechId].mCornerMarkWCount; ++i) {
        task->mObstacleRayCorners[i] = m.TransformPoint(gTechData[mTechId].mCornerMarkW[i]);
    }

    // --- точки Corner_Mark и AddColPnts -------------------------------------
    const int32 cornerCount = gTechData[mTechId].mCornerMarkCount;
    for (int32 i = 0; i < cornerCount; ++i) {
        task->mColPoints[i] = m.TransformPoint(gTechData[mTechId].mCornerMark[i]);
    }
    for (int32 i = 0; i < gTechData[mTechId].mAddColPntsCount; ++i) {
        // Индекс приёмника берётся с перечитанным mCornerMarkCount
        const int32 dst       = gTechData[mTechId].mCornerMarkCount + i;
        task->mColPoints[dst] = m.TransformPoint(gTechData[mTechId].mAddColPnts[i]);
    }

    // --- доборные колёсные точки: mAuxWheelPoints[i] = mBodyMatrixInv * mAuxWheelPointsTech[i]
    for (int32 i = 0; i < mNumWheelSlots - mNumWheels; ++i) {
        mAuxWheelPoints[i] = m.TransformPoint(mAuxWheelPointsTech[i]);
    }

    task->UpdateBoxBounds();
    UpdateSupportPoint();
    if (mCarData) {
        mCarData->SetMassAndBody(total, &task->mBodyMatrix, &task->mInertia);
    }

    // --- новая поза, комната бокса и перестановка ---------------------------
    Matrix pose                = task->mBodyMatrix * out;
    BlockContainer* const root = static_cast<BlockContainer*>(mBlockA);
    BlockRoom* room            = ResolveRoomForBoxSegment(root, &task->mPosMatrixA.pos, &pose.pos);
    if (!room) {
        room = static_cast<BlockRoom*>(root);
        task->Destroy();
    }
    DistributePose(room, &pose);

    // Машина, состояние которой приходит извне (сетевой пир или проигрывание реплея),
    // ничего не рассылает - её ведёт NetVehIn::Get
    if (task->mIsGuest == 0) {
        SendNetPhysicsState();
    }
}

// 0x545DD0 - рассылка новой массы, инерции и матрицы кузова всем игрокам;
// тип блока читается со знаком
void Vehicle::SendNetPhysicsState() {
    MovingBox* const task = GetTask();

    VehicleNetPhysicsState state;
    state.mNodeId        = task->mNetMessageId;
    state.mSubType       = kItemMsgVehiclePhysics;
    state.mMass          = task->mMass;
    state.mInertia       = task->mInertia;
    state.mBodyMatrixInv = task->mBodyMatrixInv;

    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, &state, static_cast<int32>(sizeof(state)));
    gViewProvider->SendMsgToAllPlayers(&msg);
}

// 0x544DA0
Vehicle::~Vehicle() {
    MovingBox* const task = GetTask();

    if (mCallback51DC) {
        mCallback51DC(0);
    }

    if (mCarClass == kTechClassHelicopters) { // выгрузка состояния в реестр модулей
        CopterStateRecord rec {};
        rec.mBehaviourState = VehicleCopterData::kCopterHover;
        rec.mTargetOwnerId  = 0;
        rec.mStreamRadius   = 600.0f;

        const int32 recordId            = mCopterSlot;
        VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter);
        if (copter) {
            rec.mBehaviourState  = copter->mBehaviourState;
            Vehicle* const other = FindVehicleInList(copter->mTarget);
            // mStreamRadius читается после FindVehicleInList и повторно через поле объекта
            rec.mStreamRadius = static_cast<VehicleCopterData*>(mCopter)->mStreamRadius;
            if (other && other->mIsViewerAttached == 0) {
                rec.mTargetOwnerId = other->mVrSlot;
            }
        }

        char* const blockName2 = task->mModel->mName;
        char* const blockName1 = task->GetBlock()->mName;
        rec.mNetId             = task->mNetId;
        rec.mNetControlled     = task->mIsGuest;
        rec.mTechId            = mTechId;
        rec.mVelocity          = task->mVelocity;
        rec.mAngularVelocity   = task->mAngularVelocity;
        rec.mPose              = task->mPosMatrixA;
        strncpy(rec.mBlockName, blockName1, 0x1F);
        strncpy(rec.mBlockName2, blockName2, 0x1F);

        gViewProvider->mModuleRegistry.SetObjData(recordId + 300000,
            GetEmbeddedBlock()->mModule->mModuleName,
            0xA0,
            &rec);

        if (mCopter) {
            delete static_cast<VehicleCopterData*>(mCopter);
        }
        mCopter = nullptr;
        if (--gUnk6EF210 == 0) {
            gK50CarClassRes->Deinit();
        }
    } else {
        CarVBase* const carData = mCarData;
        if (carData) {
            delete static_cast<Car_V*>(carData);
        }
        mCarData = nullptr;

        // Счётчик ссылок на ресурс класса машины; mTechId/mCarClassSlot перечитываются перед каждым обращением
        --gVehicleNodes[mTechId].mCarClassFlag[mCarClassSlot];
        if (gVehicleNodes[mTechId].mCarClassFlag[mCarClassSlot] == 0) {
            OvlBase* const res = gVehicleNodes[mTechId].mCarClassRes[mCarClassSlot];
            if (res) {
                res->Deinit();
            }
        }
    }

    // Дальше dtor баз: сперва ~MovingBox, затем ~VehicleBase (расцепление звена в gVehicleListHead)
}

// 0x543B60 - выбор гудка машины: тяжёлый при mass >= 4000, NaN - обычный
Sound* Vehicle::GetHornSound() {
    if (mResponseCurves[Vehicle::kCurveHorn].mIndex != 0) {
        return gHornSoundSpecial;
    }
    if (gTechData[mTechId].mMass >= 4000.0f) {
        return gHornSoundHeavy;
    }
    return gHornSound;
}

// 0x54C9F0
void Vehicle::SetVehinMode(int mode) {
    if (mVehinMode == kVehinCarV && mode != kVehinCarV) {
        mCarData->ResetVehinState();
    }

    if (mode != kVehinCarV) {
        if (mode == kVehinGeomCenter) {
            mInVelocity        = gZeroVector;
            mInAngularVelocity = gZeroVector;
        }
        mVehinMode = mode;
        return;
    }

    // kVehinCarV: вход в детальный режим
    int cur = mVehinMode;
    if (cur == kVehinCarV) {
        mVehinMode = mode;
        return;
    }

    MovingBox* task = GetTask();
    if (cur == kVehinGeomCenter && Check_V(&task->mVelocity, 100.0f)) {
        // Скорость сломана (NaN или разлёт) - обнулить через виртуальный сеттер
        task->SetV(&gZeroVector, nullptr);
    }
    Check_V_len(&task->mVelocity, "_Vehicle::set_vehin_mode#2", 100.0f);
    mCarData->SetVehinState(CarVBase::kVehinStateSolver, task->mBlockA, &task->mPosMatrixA, &task->mVelocity, &task->mAngularVelocity);
    mVehinMode = kVehinCarV;
}

// --- Виртуалы Vehicle ---

// Слот 1 - всегда 0
int Vehicle::GetTowRole() {
    return kTowNone;
}

// --- Семейство износа ---
// У геттеров сумма до float не округляется и уходит вызывателю в double; единственное округление
// кластера - в RestoreWearEngine. Порядок слагаемых значим (у GetWearBody 1, 0, 3, 2).
// Счётчик колёсных циклов берётся из gTechData[mTechId].mNumWheels. mCarData и mWearRecords
// разыменовываются без проверки: машина без физики или без таблицы зон падает

// Смещения, на которых держатся тела семейства
static_assert(offsetof(TechData, mNumWheels) == 0x860,
    "TechData::mNumWheels - счётчик циклов 0x555B00/0x555BB0/0x555C10/0x555CA0");

namespace {

// |доля| * вес в double, без округления до float
inline double WeightedAbs(float fraction, float weight) {
    return std::fabs(static_cast<double>(fraction)) * static_cast<double>(weight);
}

// Тот же множитель без fabs: GetWearAllZones берёт долю со знаком
inline double Weighted(float fraction, float weight) {
    return static_cast<double>(fraction) * static_cast<double>(weight);
}

} // namespace

// 0x446F90 - ущерб игроку; общий переходник ApplyHitDamage у Vehicle и Trailer
void VehicleHitPlayer(PlayerId player, double amount, int32 kind) {
    HitPlayer(player, amount, kind);
}

// 0x555D30 - четыре зоны кузова в порядке 1, 0, 3, 2
int Vehicle::RestoreWearBody(float& budget) {
    VehicleWearRecord* recs = GetTask()->mWearRecords;
    recs[kWearZoneFrontCenter].Repair(&budget, mWearWeights.mGroupA[kWearZoneFrontCenter]);
    recs[kWearZoneMain].Repair(&budget, mWearWeights.mGroupA[kWearZoneMain]);
    recs[kWearZoneFrontLeft].Repair(&budget, mWearWeights.mGroupA[kWearZoneFrontLeft]);
    return recs[kWearZoneFrontRight].Repair(&budget, mWearWeights.mGroupA[kWearZoneFrontRight]);
}

// 0x555CF0 - запись распада 2 (SteerIndex)
int Vehicle::RestoreWearSteering(float& budget) {
    return mCarData->RepairDecayRecord(CarVBase::kDecaySteering, &budget, mWearWeights.mGroupB[CarVBase::kDecaySteering]);
}

// 0x555C10 - записи 3 + колесо, затем сброс кривой материала в 1.0; счётчик перечитывается каждую итерацию
int Vehicle::RestoreWearWheels(float& budget) {
    for (int32 k = 0; k < gTechData[mTechId].mNumWheels; ++k) {
        mCarData->RepairDecayRecord(CarVBase::kDecayWheels + k, &budget, mWearWeights.mGroupB[CarVBase::kDecayWheels + k]);
    }
    return CurveSetCursor(&mCarData->mMaterialCurve, 1.0f);
}

// 0x555B00 - пары записей 11 + колесо и 19 + колесо, затем сброс кривых износа тормозов
// и эффекта вращения колёс в 1.0; счётчик перечитывается каждую итерацию
int Vehicle::RestoreWearDrivetrain(float& budget) {
    for (int32 k = 0; k < gTechData[mTechId].mNumWheels; ++k) {
        mCarData->RepairDecayRecord(CarVBase::kDecayDrivetrain + k, &budget, mWearWeights.mGroupB[CarVBase::kDecayDrivetrain + k]);
        mCarData->RepairDecayRecord(CarVBase::kDecayDrive + k, &budget, mWearWeights.mGroupB[CarVBase::kDecayDrive + k]);
    }
    CurveSetCursor(&mCarData->mBrakeDamageCurve, 1.0f);
    return CurveSetCursor(&mCarData->mWheelSpinCurve, 1.0f);
}

// 0x555AC0 - запись распада 1 (DriveMode)
int Vehicle::RestoreWearDriveMode(float& budget) {
    return mCarData->RepairDecayRecord(CarVBase::kDecayDriveMode, &budget, mWearWeights.mGroupB[CarVBase::kDecayDriveMode]);
}

// 0x555A00 - запись распада 0, курсор кривой момента вращения по её режиму (mValue),
// необязательный пересчёт и запись метки в mFire. Возврат - результат последнего исполненного вызова
int Vehicle::RestoreWearEngine(float& budget) {
    mCarData->RepairDecayRecord(CarVBase::kDecayEngine, &budget, mWearWeights.mGroupB[CarVBase::kDecayEngine]);

    const int32 mode = mCarData->mMaterialDecayTable[CarVBase::kDecayEngine].mValue;
    int32 result     = mode;
    if (mode == 0 || mode == 1) {
        result = CurveDecayCursorFromOne(&mCarData->mRotMomentumCurve, 0.0f);
    } else if (mode == 2) {
        result = CurveDecayCursor(&mCarData->mRotMomentumCurve, -0.6f);
    }

    // Состояние огня читается дважды; тело чистое
    const int32 fireState = mFire.GetFireState();
    if (fireState == NetVehIn::kFireSmoulder || fireState == NetVehIn::kFireFlame) {
        ExtinguishFire(1);
    }
    result = fireState;
    return result;
}

// 0x555E70 - все девять зон кузова; единственный, кто клампит бюджет
int Vehicle::RestoreWearAllZones(float& budget) {
    // Кламп только при упорядоченном budget > 1.0f; NaN не клампится
    if (budget > 1.0f) {
        budget = 1.0f;
    }
    VehicleWearRecord* recs = GetTask()->mWearRecords;
    int32 result            = 0;
    for (int32 i = 0; i < 9; ++i) {
        result = recs[i].Repair(&budget, mWearWeights.mGroupA[i]);
    }
    return result;
}

// 0x555DA0 - порядок слагаемых 1, 0, 3, 2
double Vehicle::GetWearBody() {
    const VehicleWearRecord* recs = GetTask()->mWearRecords;
    return ((WeightedAbs(recs[kWearZoneFrontCenter].mFraction, mWearWeights.mGroupA[kWearZoneFrontCenter]) + WeightedAbs(recs[kWearZoneMain].mFraction, mWearWeights.mGroupA[kWearZoneMain])) + WeightedAbs(recs[kWearZoneFrontLeft].mFraction, mWearWeights.mGroupA[kWearZoneFrontLeft])) + WeightedAbs(recs[kWearZoneFrontRight].mFraction, mWearWeights.mGroupA[kWearZoneFrontRight]);
}

// 0x555D10
double Vehicle::GetWearSteering() {
    return WeightedAbs(mCarData->mMaterialDecayTable[CarVBase::kDecaySteering].mFraction, mWearWeights.mGroupB[CarVBase::kDecaySteering]);
}

// 0x555CA0 - одно слагаемое на колесо; счётчик снимается один раз
double Vehicle::GetWearWheels() {
    double acc        = 0.0f;
    const int32 count = gTechData[mTechId].mNumWheels;
    for (int32 k = 0; k < count; ++k) {
        acc = acc + WeightedAbs(mCarData->mMaterialDecayTable[CarVBase::kDecayWheels + k].mFraction,
                        mWearWeights.mGroupB[CarVBase::kDecayWheels + k]);
    }
    return acc;
}

// 0x555BB0 - два слагаемых на колесо, сперва 11 + k, затем 19 + k
double Vehicle::GetWearDrivetrain() {
    double acc        = 0.0f;
    const int32 count = gTechData[mTechId].mNumWheels;
    for (int32 k = 0; k < count; ++k) {
        acc = acc + WeightedAbs(mCarData->mMaterialDecayTable[CarVBase::kDecayDrivetrain + k].mFraction,
                        mWearWeights.mGroupB[CarVBase::kDecayDrivetrain + k]);
        acc = acc + WeightedAbs(mCarData->mMaterialDecayTable[CarVBase::kDecayDrive + k].mFraction,
                        mWearWeights.mGroupB[CarVBase::kDecayDrive + k]);
    }
    return acc;
}

// 0x555AE0
double Vehicle::GetWearDriveMode() {
    return WeightedAbs(mCarData->mMaterialDecayTable[CarVBase::kDecayDriveMode].mFraction, mWearWeights.mGroupB[CarVBase::kDecayDriveMode]);
}

// 0x555AA0
double Vehicle::GetWearEngine() {
    return WeightedAbs(mCarData->mMaterialDecayTable[CarVBase::kDecayEngine].mFraction, mWearWeights.mGroupB[CarVBase::kDecayEngine]);
}

// 0x555E10 - все девять зон, без fabs
double Vehicle::GetWearAllZones() {
    double acc                    = 0.0f;
    const VehicleWearRecord* recs = GetTask()->mWearRecords;
    for (int32 i = 0; i < 9; ++i) {
        acc = acc + Weighted(recs[i].mFraction, mWearWeights.mGroupA[i]);
    }
    return acc;
}

// 0x555E40 - целочисленная сумма |mValue| по девяти зонам
int Vehicle::GetTotalDamageLevel() {
    const VehicleWearRecord* recs = GetTask()->mWearRecords;
    int32 total                   = 0;
    for (int32 i = 0; i < 9; ++i) {
        const int32 v = recs[i].mValue;
        total += (v < 0) ? -v : v;
    }
    return total;
}

// 0x555DE0 - повреждена ли хоть одна из передних зон (записи 3, 2, 1 - FL, FR, FC); возврат 0/1
int Vehicle::IsFrontDamaged() {
    const VehicleWearRecord* recs = GetTask()->mWearRecords;
    int32 sum                     = (recs[kWearZoneFrontLeft].mValue < 0) ? -recs[kWearZoneFrontLeft].mValue : recs[kWearZoneFrontLeft].mValue;
    sum += (recs[kWearZoneFrontRight].mValue < 0) ? -recs[kWearZoneFrontRight].mValue : recs[kWearZoneFrontRight].mValue;
    sum += (recs[kWearZoneFrontCenter].mValue < 0) ? -recs[kWearZoneFrontCenter].mValue : recs[kWearZoneFrontCenter].mValue;
    return sum != 0 ? 1 : 0;
}

// 0x569270 - второй dword дескриптора записи реестра модулей, 0 без записи
static int32 GetVrPayloadWord1(int32 vrId) {
    const VrStateObj* const rec = gTheGame->mModuleRegistry.GetById(vrId);
    if (!rec) {
        return 0;
    }
    return static_cast<const int32*>(rec->mPayload)[1];
}

// 0x54D7D0
int Vehicle::OnShapeZone(ShapeParams* zone) {
    if (!zone) {
        return 0;
    }
    switch (zone->mFlags) {
        case 4:
            mInLateralLimitZone            = 1;
            GetTask()->mRoadObjHeightLimit = static_cast<float>(zone->mParam * 0.1);
            return 1;
        case 9:
            mInNoSharpZone = 1;
            return 1;
        case 12:
            if (zone->mParam == 0) {
                mIsOnRoad = 0;
            } else {
                GetTask()->mForceColPointWalk = 1;
            }
            return 1;
        case 31: {
            if (!mCarData || !GetVrPayloadWord1(zone->mParam) || zone->mValueCount * 4 != 0x1C) {
                return 1;
            }
            int32 count = mCarData->mCabState.mPuddleCount;
            if (count >= 4 || count < 0) {
                char text[100];
                // Строка в cp1251: "слишком много событий в одном месте"
                std::sprintf(text, "_Vehicle::checkEvent #%d (\xE4\xEB\xFF \xE5\xE6\xE0) - \xF1\xEB\xE8\xF8\xEA\xEE\xEC \xEC\xED\xEE\xE3\xEE \xF1\xEE\xE1\xFB\xF2\xE8\xE9 \xE2 \xEE\xE4\xED\xEE\xEC \xEC\xE5\xF1\xF2\xE5 %d", zone->mFlags, count + 1);
                WriteLogError(text);
            }
            const float* values = reinterpret_cast<const float*>(zone->mValues);
            const Vector3 p1    = {values[0], values[1], values[2]};
            const Vector3 p2    = {values[3], values[4], values[5]};
            Vector3 dir         = p2 - p1;
            const float len     = static_cast<float>(dir.Length());
            const float width   = values[6];
            if (!(width >= 0.01) || width > 1.5 || len > 100.0f || !(len >= 0.1)) {
                char head[128];
                char body[512];
                char msg[640];
                std::sprintf(head, "_Vehicle::checkEvent #%d (for hedgehog) - incorrect 2nd parameter ", zone->mFlags);
                std::sprintf(body, "\nP1=%f %f %f  \nP2= %f %f %f   \nWIDTH=%f", p1.x, p1.y, p1.z, p2.x, p2.y, p2.z, static_cast<double>(width));
                std::sprintf(msg, "%s%s%s", head, body, "");
                WriteLogError(msg);
            }
            // Индекс не ограничен: при count >= 4 запись идёт за массивы
            count                                         = mCarData->mCabState.mPuddleCount;
            (&mCarData->mCabState.mPuddleWidth[0])[count] = width;
            dir *= static_cast<float>(1.0 / len);
            const Vector3 side = Matrix::RotationZ(1.5707964f).TransformPoint(dir);
            Vector3* corners   = mCarData->mCabState.mPuddleCorners[count];
            corners[0]         = p1 - side * 0.5f;
            corners[1]         = p1 + side * 0.5f;
            corners[2]         = p2 + side * 0.5f;
            corners[3]         = p2 - side * 0.5f;
            ++mCarData->mCabState.mPuddleCount;
            return 1;
        }
        case 32: {
            // По два бита на колонку, 1 - взорвана
            const int32 mask = GetBenzoBlownMask(zone->mParam);
            int32 pump       = -1;
            if ((mask & ItemBenzo::kPumpMask) == ItemBenzo::kPumpBlown) {
                pump = 0;
            }
            if (((mask >> 2) & ItemBenzo::kPumpMask) == ItemBenzo::kPumpBlown) {
                pump = 1;
            }
            if (((mask >> 4) & ItemBenzo::kPumpMask) == ItemBenzo::kPumpBlown) {
                pump = 2;
            }
            if (pump == -1) {
                return 0;
            }
            Vector3 pumpPos {};
            if (pump == 0) {
                pumpPos = Matrix().TransformPoint(gWorldRight * -9.0f);
            } else if (pump == 1) {
                pumpPos = Matrix().TransformPoint(gWorldRight * -1.0f);
            } else if (pump == 2) {
                pumpPos = Matrix().TransformPoint(gWorldRight * 8.0f);
            }
            const Vector3 flame = GetTask()->mPosMatrixA.TransformPoint(gTechData[mTechId].mFlamePlace);
            const Vector3 delta = flame - pumpPos;
            if (!(delta.DotD(delta) >= 49.0f)) {
                const int32 state = mFire.GetFireState();
                if (state != NetVehIn::kFireSmoulder && state != NetVehIn::kFireFlame && state != NetVehIn::kFireBurntOut) {
                    mFire.Ignite();
                }
            }
            return 0;
        }
        default:
            return 0;
    }
}
// 0x557320 - развилка по mCarData; третий аргумент не читается. Ветка без физики
// зовёт SetPoseSafe задачи виртуально: у Vehicle он переопределён
void Vehicle::PlaceAtPose(void* room, const Matrix* pose, int32 a3) {
    (void)a3;
    if (mCarData) {
        Vehicle::DistributePose(room, pose);
        mCarData->setNeutralGearBox();
    } else {
        GetTask()->SetPoseSafe(room, const_cast<Matrix*>(pose));
    }
}
// 0x557370
void Vehicle::RestoreAllWear(float fraction) {
    RestoreAllWearBody(fraction);
}
// 0x557380
double Vehicle::GetTotalWear() {
    if (mCarData == nullptr) {
        return 0.0f;
    }
    VehicleWearSnapshot snapshot;
    MakeWearSnapshot(&snapshot);
    return mWearWeights.WeightedSum(&snapshot);
}

// 0x557020 - NaN уходит в ветку "меньше". Кандидат зоны сравнивается с минимумом
// неокруглённым, а в минимум попадает его float-копия
double Vehicle::GetConditionFactor() {
    static const double kZoneWeight[9] = {0.1, 0.5, 0.5, 0.5, 0.6, 0.6, 0.3, 0.3, 0.3};

    float bound      = 1.0f;
    float chain      = static_cast<float>(mHasNoRecentHardHit);
    const float tilt = GetTask()->mPosMatrixA.up.z;
    if (!(tilt >= 0.5)) {
        if (!(tilt >= 0.0f)) {
            chain = 0.0f;
        } else {
            chain = static_cast<float>((double)tilt + (double)tilt);
        }
    }
    if (mFire.GetFireState() != NetVehIn::kFireNone) {
        bound = 0.0f;
    }

    double best                   = !(bound >= chain) ? bound : chain;
    const VehicleWearRecord* recs = mWearRecords;
    for (int32 i = 0; i < 9; ++i) {
        const double zone =
            1.0 - std::fabs((double)recs[i].mValue / (double)recs[i].mSource) * kZoneWeight[i];
        bound = static_cast<float>(zone);
        if (!(zone >= best)) {
            best = bound;
        }
        const double next = (i == 0) ? ((double)bound + 1.0f) * 0.5
                                     : (((double)bound + 1.0f) * chain) * 0.5;
        chain             = static_cast<float>(next);
        if (i == 8 && !(next >= best)) {
            best = chain;
        }
    }
    if (!(best >= 0.0f)) {
        best = 0.0f;
    }
    return best;
}
// 0x5558A0 - откат износа на одну ступень по четырём группам параметров, пока хватает бюджета.
// Первая запись (индекс 2, руление) чинится RepairDecayRecord безусловно, результат игнорируется;
// остальные три группы идут через ступенчатый хелпер и связаны логическим "И".
// Гейт каждой группы - mValue == mSource: сбить полностью целые параметры на одну ступень вниз.
// Счётчик колёс перечитывается каждую итерацию
int Vehicle::RestoreWearStep(float& budget) {
    if (mCarData == nullptr) {
        return 0;
    }

    int32 ok = 1;
    mCarData->RepairDecayRecord(CarVBase::kDecaySteering, &budget, mWearWeights.mGroupB[CarVBase::kDecaySteering]);

    for (int32 k = 0; k < gTechData[mTechId].mNumWheels; ++k) {
        // Потолок цикла - две записи, а не число колёс: на одну ступень сбиваются ровно две первые
        // колёсные записи, на третьей цикл выходит целиком
        if (k >= 2) {
            break;
        }
        const MaterialDecayRec& rec = mCarData->mMaterialDecayTable[CarVBase::kDecayWheels + k];
        if (rec.mValue == rec.mSource) {
            ok = ok && (mCarData->RepairDecayStep(CarVBase::kDecayWheels + k, &budget, mWearWeights.mGroupB[CarVBase::kDecayWheels + k]) != 0);
        }
    }

    const MaterialDecayRec& engine = mCarData->mMaterialDecayTable[CarVBase::kDecayEngine];
    if (engine.mValue == engine.mSource) {
        ok = ok && (mCarData->RepairDecayStep(CarVBase::kDecayEngine, &budget, mWearWeights.mGroupB[CarVBase::kDecayEngine]) != 0);
    }

    const MaterialDecayRec& driveMode = mCarData->mMaterialDecayTable[CarVBase::kDecayDriveMode];
    if (driveMode.mValue == driveMode.mSource) {
        ok = ok && (mCarData->RepairDecayStep(CarVBase::kDecayDriveMode, &budget, mWearWeights.mGroupB[CarVBase::kDecayDriveMode]) != 0);
    }

    return ok;
}
// 0x557390
void Vehicle::SetVelocity(Vector3* v) {
    GetTask()->SetV(v, "_Vehicle::V_set_V:\n");
}
// 0x5573B0
void Vehicle::SetAngularVelocity(Vector3* w) {
    GetTask()->SetIW(w, nullptr);
}
// 0x5573D0 - признак обнуляется и когда вызова не было
void Vehicle::LeaveCabView() {
    if (mCargo.mIsCabView != 0) {
        DrawShadowAndLightFlares();
    }
    mCargo.mIsCabView = 0;
}
// 0x5573E0
void Vehicle::EnterCabView() {
    mCargo.mIsCabView = 1;
}
// 0x5573F0
void Vehicle::SetViewerAttached(int32 a1) {
    GetTask()->SetViewerAttachedFlag(a1);
}
// 0x557410 - сырой сеттер vehin-состояния физики
void Vehicle::SetVehinStateRaw(int32 a1) {
    if (mCarData) {
        mCarData->SetVehinStateRaw(a1);
    }
}
// 0x557430 / 0x557450
void Vehicle::ResetMaterialCurve() {
    if (mCarData) {
        CurveSetCursor(&mCarData->mMaterialCurve, 1.0f);
    }
}
void Vehicle::ResetBrakeDamageCurve() {
    if (mCarData) {
        CurveSetCursor(&mCarData->mBrakeDamageCurve, 1.0f);
    }
}

// 0x5560E0 - принять масс-данные кузова. ClearCargoLoad зовётся виртуально: у тягача он
// переопределён и сбрасывает ещё и груз полуприцепа
void Vehicle::SetMassData(float mass, float height, float square) {
    ClearCargoLoad();
    mCargo.SetMassDataFields(mass, height, square);

    Vector3 loadCenter = mCargo.mCargoBottomCenter;
    ApplyLoad(mCargo.mBodyMass, &loadCenter);
}
// 0x556070 - сбросить груз
void Vehicle::ClearCargoLoad() {
    if (mCargo.mHasMassData != 0) {
        mCargo.ClearLoad();
        ApplyLoad(0.0f, &gZeroVector);
    }
}

// 0x556270 - близнец ApplyCargoTransfer на mCargo.TransferLoadB
int32 Vehicle::ApplyCargoTransferAdd(float* pA, float* pB) {
    if (mCargo.mHasMassData == 0) {
        return -2;
    }
    const int32 limited = mCargo.TransferLoadB(pA, pB);

    const float total = (float)((double)mCargo.mBallastMass + mCargo.mBodyMass + mCargo.mLoadedMass);

    const Vector3& cbc = mCargo.mCargoBottomCenter;
    const double wA    = (double)mCargo.mBallastMass + mCargo.mLoadedMass;
    const double wB    = mCargo.mBodyMass;

    Vector3 loadCenter = (dVector3(cbc) * ((wA + wB) / total)).ToVector3();

    ApplyLoad(total, &loadCenter);
    return limited;
}

// 0x5563A0 - тот же каркас на mCargo.TransferLoadFraction; возврат 0
int32 Vehicle::ApplyCargoUnloadFraction(float fraction, float* pB, float* pC) {
    if (mCargo.mHasMassData == 0) {
        return 0;
    }
    mCargo.TransferLoadFraction(fraction, pB, pC);

    const float total = (float)((double)mCargo.mBallastMass + mCargo.mBodyMass + mCargo.mLoadedMass);

    const Vector3& cbc = mCargo.mCargoBottomCenter;
    const double wA    = (double)mCargo.mBallastMass + mCargo.mLoadedMass;
    const double wB    = mCargo.mBodyMass;

    Vector3 loadCenter = (dVector3(cbc) * ((wA + wB) / total)).ToVector3();

    ApplyLoad(total, &loadCenter);
    return 0;
}

// 0x5564D0
float Vehicle::GetTrainCargoWeight() {
    return Vehicle::GetCargoMass();
}
// 0x5564E0 / 0x556500 / 0x556520 - вызовы квалифицированы
int32 Vehicle::ApplyTrainCargoTransfer(float* pA, float* pB) {
    return Vehicle::ApplyCargoTransfer(pA, pB);
}
int32 Vehicle::ApplyTrainCargoTransferAdd(float* pA, float* pB) {
    return Vehicle::ApplyCargoTransferAdd(pA, pB);
}
int32 Vehicle::ApplyTrainCargoUnloadFraction(float fraction, float* pB, float* pC) {
    return Vehicle::ApplyCargoUnloadFraction(fraction, pB, pC);
}
// 0x554B40 - ущерб получает игрок самой машины, величина домножается на отклик кривой
// mResponseCurves[kCurveSuspension]. Length()/mMass округляется до float, произведение с откликом -
// до double. Без игрока тело выходит, но частное к тому моменту уже посчитано. a1 не читается
void Vehicle::ApplyHitDamage(Vector3* /*a1*/, Vector3* a2) {
    const float ratio = static_cast<float>(a2->Length() / GetTask()->mMass);
    if (mPlayerId == gPlayersPool.end()) {
        return;
    }
    const double amount = mResponseCurves[Vehicle::kCurveSuspension].Interp() * ratio;
    VehicleHitPlayer(mPlayerId, amount, 0);
}
// 0x556540 / 0x556550 - геттер и сеттер mCargo.mReservedSnapshotValue
float Vehicle::GetCargoReservedSnapshotValue() {
    return mCargo.mReservedSnapshotValue;
}
void Vehicle::SetCargoReservedSnapshotValue(float v) {
    mCargo.mReservedSnapshotValue = v;
}

// --- переопределения Task-стороны ---

// 0x556BF0
int Vehicle::IsAtRest() {
    MovingBox* const task = GetTask();
    if (task->mIsViewerAttached != 0) {
        return 0;
    }
    if (mCarData != nullptr) {
        const CarVCabState& cab = mCarData->mCabState;
        if (cab.mThrottleInput > 0.01) {
            return 0;
        }
        if (mCarData->mCurrentAnyWheelAirborne != 0) {
            return 0;
        }
        // NaN считается равенством
        if (mSnapThrottleInput < cab.mThrottleInput || mSnapThrottleInput > cab.mThrottleInput) {
            return 0;
        }
        if (mSnapSteerCenterSmoothed < cab.mSteerCenterSmoothed || mSnapSteerCenterSmoothed > cab.mSteerCenterSmoothed) {
            return 0;
        }
        if (mSnapBrakeInput < cab.mBrakeInput || mSnapBrakeInput > cab.mBrakeInput) {
            return 0;
        }
        if (mSnapThrottleKey != cab.mThrottleKey) {
            return 0;
        }
        if (mSnapBrakeKey != cab.mBrakeKey) {
            return 0;
        }
    }
    Vector3 d = mSnapInPos - mInPose.pos;
    if (d.DotD(d) > 0.001) {
        return 0;
    }
    d = mSnapPos - task->mPosMatrixA.pos;
    if (d.DotD(d) > 0.001) {
        return 0;
    }
    d = mSnapVelocity - task->mVelocity;
    if (d.DotD(d) > 0.01) {
        return 0;
    }
    d = mSnapAngularVelocity - task->mAngularVelocity;
    if (d.DotD(d) > 0.004) {
        return 0;
    }
    if (task->mVelocity.DotD(task->mVelocity) > 0.01) {
        return 0;
    }
    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const nb = task->mNeighbours[i];
        if (nb == nullptr || nb->mIsViewerAttached == 0) {
            continue;
        }
        const Vector3 dp = nb->mBoxPosMatrix.pos - task->mPosMatrixA.pos;
        // x-разность не округляется до float, y и z округляются; dt без клампа
        const double dvx = static_cast<double>(nb->mBoxVelocity.x) - task->mVelocity.x;
        const float dvy  = nb->mBoxVelocity.y - task->mVelocity.y;
        const float dvz  = nb->mBoxVelocity.z - task->mVelocity.z;
        const float dt   = static_cast<float>(gViewProvider->mGlobalRate);
        const Vector3 dv {static_cast<float>(dvx * dt),
            static_cast<float>(static_cast<double>(dvy) * dt),
            static_cast<float>(static_cast<double>(dvz) * dt)};
        const float dist = static_cast<float>(dp.Length());
        if ((dv.Length() + nb->mBoxRadius) + task->mBoxRadius > dist) {
            return 0;
        }
    }
    return 1;
}

// 0x5546A0
void Vehicle::RecordFrameHistory() {
    MovingBox* const task = GetTask();
    if (!(GetGameTickCount() - mHistoryLastTime > mHistoryInterval)) {
        return;
    }
    const double now      = GetGameTickCount();
    const int32 idx       = (mHistoryIndex + 1) % 50;
    mHistoryLastTime      = static_cast<float>(now);
    mHistoryIndex         = idx;
    mHistoryTime[idx]     = static_cast<float>(now);
    mHistoryRunCount[idx] = task->mRunCount;
    mHistoryPose[idx]     = task->mPosMatrixA;
    if (mCarData != nullptr) {
        mHistoryMovingZ[idx] = mCarData->mCurrentMovingZVector;
    }
    mHistoryInPose[idx]    = mInPose;
    mHistoryVehinMode[idx] = mVehinMode;
    CopyRoomName(mHistoryRoomNames[idx], task->mBlockA->mName);
    mHistoryVelocity[idx]        = task->mVelocity;
    mHistoryAngularVelocity[idx] = task->mAngularVelocity;
    const Vector3& v             = task->mVelocity;
    const Matrix& inv            = task->mPosMatrixInv;
    mHistoryForwardSpeed[idx]    = static_cast<float>(
        (static_cast<double>(inv.up.y) * v.z + static_cast<double>(v.y) * inv.front.y) + static_cast<double>(inv.right.y) * v.x);

    switch (mVehinMode) {
        case kVehinCarV: {
            for (int32 i = 4; i > 0; --i) {
                mGroundedFrames[i] = mGroundedFrames[i - 1];
            }
            mGroundedFrames[0] = 0;
            // mCarData без проверки на null
            if (mCarData->mSaddleOverload != 0) {
                return;
            }
            int32 allWheelsDown = 1;
            for (int32 k = 0; k < mNumWheels; ++k) {
                if (mCarData->mCurrentWheels[k].mHasContact == 0) {
                    allWheelsDown = 0;
                }
            }
            if (allWheelsDown != 0 && mCarData->mCurrentAnyWheelAirborne == 0) {
                mGroundedFrames[0] = 1;
            }
            for (int32 k = 0; k < 5; ++k) {
                if (mGroundedFrames[k] == 0) {
                    return;
                }
            }
            const int32 old = (mHistoryIndex + 45) % 50;
            mLastGoodPose   = mHistoryPose[old];
            CopyRoomName(mLastGoodRoomName, mHistoryRoomNames[old]);
            break;
        }
        case kVehinGeomCenter:
        case kVehinCopter:
            for (int32 k = 0; k < 5; ++k) {
                mGroundedFrames[k] = 0;
            }
            mLastGoodPose = task->mPosMatrixA;
            CopyRoomName(mLastGoodRoomName, task->mBlockA->mName);
            break;
        default:
            for (int32 k = 0; k < 5; ++k) {
                mGroundedFrames[k] = 0;
            }
            break;
    }
}

// 0x556A00 - тик голого Vehicle; наследники зовут его квалифицированно. Сцепленный
// полуприцеп засыпает: его ведёт тягач
void Vehicle::OnPhysics() {
    if (mIsUncoupled == 0) {
        Suspend();
        return;
    }
    MovingBox* const task = GetTask();
    if (IsAtRest() != 0) {
        if (mCarData != nullptr) {
            mCarData->mCabState.mSkipPhysicsOnce = 1;
            mCarData->Run();
        }
        if (task->mBoxCollisionDetail != MovingBox::kBoxDetailBox) {
            MovingItem* const neighbor = task->mNeighbours[0];
            if (neighbor != nullptr) {
                // dx и dy округляются до float, dz - нет
                const float dx = static_cast<float>(
                    static_cast<double>(neighbor->mBoxPosMatrix.pos.x) - task->mPosMatrixA.pos.x);
                const float dy = static_cast<float>(
                    static_cast<double>(neighbor->mBoxPosMatrix.pos.y) - task->mPosMatrixA.pos.y);
                const double dz =
                    static_cast<double>(neighbor->mBoxPosMatrix.pos.z) - task->mPosMatrixA.pos.z;
                const double d = (static_cast<double>(dx) * dx + static_cast<double>(dy) * dy) + dz * dz;
                // NaN проходит в проверку
                if (!(d >= 10000.0)) {
                    if (task->FindTouchingNeighbour() == nullptr) {
                        task->mBoxCollisionDetail = MovingBox::kBoxDetailBox;
                    }
                }
            }
        }
        MovingItem::OnPhysics();
    } else {
        UpdateEnvAndLights();
        if (mCarData != nullptr) {
            const CarVCabState& cab  = mCarData->mCabState;
            mSnapThrottleInput       = cab.mThrottleInput;
            mSnapSteerCenterSmoothed = cab.mSteerCenterSmoothed;
            mSnapBrakeInput          = cab.mBrakeInput;
            mSnapThrottleKey         = cab.mThrottleKey;
            mSnapBrakeKey            = cab.mBrakeKey;
            mSnapInPos               = mInPose.pos;
            mSnapPos                 = task->mPosMatrixA.pos;
            mSnapVelocity            = task->mVelocity;
            mSnapAngularVelocity     = task->mAngularVelocity;
        }
    }
    if (mVisibleInFrame != 0) {
        DrawShadowAndLightFlares();
        mVisibleInFrame = 0;
    }
    RecordFrameHistory();
}
// 0x54C660 - запрос коллизии отрезком "поза прошлого кадра -> поза текущая", как у
// MovingItem::TraceMoveSegment, но со своим источником радиуса (ItemBase::mCollisionRadius)
// и развилкой по режиму трассировки колеса. В mQueryObject уходит сама Vehicle: self-ignore
// сравнивается по указателю на машину. Вызов базы квалифицирован - иначе рекурсия
int Vehicle::TraceMoveSegment(ColPoint* ctx) {
    // Без физики Car_V и при перегруженном седле машина ведёт себя как обычный MovingItem
    if (mCarData == nullptr || mCarData->mSaddleOverload != 0) {
        return GetTask()->MovingItem::TraceMoveSegment(ctx);
    }

    ColPoint q;
    q.mMatrix         = gIdentityMatrix;
    q.mSegStart       = GetTask()->mPrevPosMatrix.pos; // поза прошлого кадра
    q.mSegEnd         = GetTask()->mPosMatrixA.pos;    // поза текущая
    q.mQueryObject    = this;
    q.mHitOwner       = nullptr;
    q.mHitShapeParams = nullptr;
    q.mRadius         = GetTask()->mCollisionRadius;

    int result;
    if (mCarData->mCabState.mUseRoadTrace != 0) {
        // Оркестратор поддерева "obj": блок прошлого кадра идёт корнем, а не приёмником слота
        result = TraceObjCollision(
            static_cast<BlockContainer*>(GetTask()->mPrevBlock), kColQueryGeometry | kColQuerySweep, q);
    } else {
        // Комната прошлого кадра
        result = GetTask()->mPrevBlock->ProcessColPoint(kColQueryGeometry | kColQuerySweep, q);

        // Комната найдена, но mRoomBlock пуст: машина подставляет корень сама и ставит свою задачу на удаление
        if ((result & kColHitRoom) != 0 && q.mRoomBlock == nullptr) {
            q.mRoomBlock = static_cast<BlockRoom*>(GetTask()->mPrevBlock);
            GetTask()->Destroy();
        }
    }

    // Хвост общий для обеих веток
    *ctx = q;
    return result;
}

// 0x548E50
void Vehicle::UpdateVehinStateByNeighbour() {
    MovingBox* const task = GetTask();
    // Берётся только первый сосед
    MovingItem* nb = task->mNeighbours[0];
    if (nb == nullptr) {
        mCarData->ChangeVehinState(1, task->mBlockA, &task->mPosMatrixA, &task->mVelocity, &task->mAngularVelocity);
        return;
    }
    CarVBase* const car = mCarData;
    const Vector3& pos  = task->mPosMatrixA.pos;
    const Vector3 local = nb->GetPoseInverse().TransformPoint(pos);
    // x^2 удвоен, z не входит
    const float d2 = (float)((double)local.x * local.x * 2.0 + (double)local.y * local.y);

    int32 slip = 0;
    // NaN -> в цикл
    if (car->mVehinState == CarVBase::kVehinStateSolver && !(local.LengthSq() >= 6400.0)) {
        for (int32 i = 0; i < car->mCurrentWheelsCount; ++i) {
            slip = (slip != 0 || (car->mCurrentWheelContactFlag[i] != 0 && car->mCurrentWheelSlipFlag[i] == 0) || car->mCurrentWheelAtLimit[i] != 0) ? 1 : 0;
        }
    }
    // NaN -> 3
    const bool nearDetailed = nb->mIsViewerAttached != 0 && !(d2 >= 900.0f);
    const int32 state       = (nearDetailed || slip != 0 || car->mMineHitId != 0) ? 3 : 1;
    car->ChangeVehinState(state, task->mBlockA, &task->mPosMatrixA, &task->mVelocity, &task->mAngularVelocity);

    nb = task->mNeighbours[0];
    if (nb->mIsViewerAttached != 0) {
        if (d2 >= 900.0f) {
            return;
        }
    } else {
        double r         = (double)nb->mBoxRadius + task->mBoxRadius;
        const float rf   = (float)r;
        const Vector3 dv = task->mVelocity - nb->mBoxVelocity;
        const Vector3 dp = pos - nb->mBoxPosMatrix.pos;
        // При сближении (и NaN) радиус растёт на путь за кадр; без поправки - неокруглённая сумма,
        // с поправкой - от float-копии
        if (!(dv.DotD(dp) >= 0.0)) {
            r = dv.Length() * gViewProvider->mGlobalRate + rf;
        }
        // NaN -> выход
        if (!(r * r * 1.5 > dp.LengthSq())) {
            return;
        }
    }
    if ((gVehicleEnvFlags & kVehicleEnvForceBall) == 0 && task->mBoxCollisionDetail != MovingBox::kBoxDetailBox && task->FindTouchingNeighbour() == nullptr) {
        task->mBoxCollisionDetail = MovingBox::kBoxDetailBox;
    }
}

// 0x549180
int32 Vehicle::LimitMotionState() {
    MovingBox* const task = GetTask();
    Matrix pose           = task->GetPosMatrix();
    if (Check_V(&pose.pos, 15000.0f) != 0) {
        pose = task->GetPrevPosMatrix();
        if (Check_V(&pose.pos, 15000.0f) != 0) {
            WriteLogError("limit: #1");
        }
    }
    // Комната прошлого кадра
    BlockBase* const room = task->mPrevBlock;

    Vector3 v = task->mVelocity;
    if (Check_V(&v, 100.0f) != 0) {
        v = task->mPrevVelocity;
        if (Check_V(&v, 100.0f) != 0) {
            if (Check_V(&v, 100000.0f) != 0) {
                v = gZeroVector;
            } else {
                v = v.Normalized() * 50.0f;
            }
        }
    }

    Vector3 w = task->mAngularVelocity;
    // Угловая скорость в (30, 1e5] остаётся как есть
    if (Check_V(&w, 30.0f) != 0 && Check_V(&w, 100000.0f) != 0) {
        w = task->GetPrevAngularVelocity();
        if (Check_V(&w, 30.0f) != 0) {
            if (Check_V(&w, 10000.0f) != 0) {
                w = gZeroVector;
            } else {
                w = w.Normalized() * 10.0f;
            }
        }
    }

    task->SetPoseSafe(room, &pose);
    task->SetV(&v, "limit#2");
    task->SetIW(&w, "limit#3");
    return 0;
}

// 0x54A2C0
double Vehicle::SkidSpeedFactor(float speed) {
    // NaN -> 0.3f
    if (!(speed >= 5.0f)) {
        return 0.3f;
    }
    if (speed > 20.0f) {
        return 1.0f;
    }
    return ((double)speed - 5.0f) * 0.04666666666666666 + 0.3;
}

// 0x6F34D8 - общая на все машины сглаженная громкость
static double gWheelSplashVolume = 0.0;

// 0x56EEF0
void Vehicle::UpdateWheelSplashSound(Vector3 /*pos*/, Vector3 /*dir*/, double speed, int32 flags) {
    if ((flags & 2) == 0 || (flags & 1) == 0) {
        return;
    }
    // NaN -> выход
    if (!(speed > 5.0)) {
        return;
    }
    gWheelSplashVolume = speed * 0.05 * 0.05 + gWheelSplashVolume * 0.95;
    const float volume = (float)gWheelSplashVolume;
    gSplashSound->UpdateSoundVoice(volume, volume, 1);
}

namespace {

// 0x56F1D0 - колесо наехало на мину записи vrId: перевести её в состояние 2
// и запустить анимацию взрыва
void TriggerMine(int32 vrId) {
    if (gMinesOff != 0) {
        return;
    }
    VrStateObj* const obj = gMenuControls->GetTheGame()->mModuleRegistry.GetById(vrId);
    if (obj == nullptr) {
        return;
    }
    ItemMine* const mine = static_cast<ItemMine*>(obj->mSpawned);
    if (mine == nullptr) {
        return;
    }
    if (mine->mIsOutsidePlayback != 0 && mine->mState == ItemTrap::kTrapArmed) {
        RecordMineState(mine->mVrIndex, ItemTrap::kTrapArmed);
        mine->mState = ItemTrap::kTrapTriggered;
        RecordMineState(mine->mVrIndex, ItemTrap::kTrapTriggered);
        mine->Start();
    }
    // Позиция предмета: та же развилка mGeometrySpace / mPosPtr, что у GetMatrix
    Matrix pose;
    mine->ItemBase::GetMatrix(&pose);
    // Взрыв запускается и у уже сработавшей мины - каждый кадр с mMineHitId
    Task* const blast = new TaskEffectAnim(gMenuControls->GetTheGame(), static_cast<BlockAnmObj*>(mine)->GetRoot(), pose.pos, 2.0, "mineExplose", "mineSound", 3, 0.1);
    blast->Start();
}

// 0x5480C0 - средние точка и нормаль контакта по первым count колёсам; 0 - ни одного контакта
int32 AverageWheelContacts(const CarVBase* car, int32 count, Vector3* point, Vector3* normal) {
    *point     = gZeroVector;
    *normal    = gZeroVector;
    int32 hits = 0;
    for (int32 i = 0; i < count; ++i) {
        const WheelContact& wheel = car->mCurrentWheels[i];
        if (wheel.mHasContact != 0) {
            ++hits;
            *point += wheel.mContactPoint;
            *normal += wheel.mContactNormal;
        }
    }
    if (hits == 0) {
        return 0;
    }
    *point /= (float)hits;
    *normal /= (float)hits;
    return 1;
}

// 0x4E6530 - пересечение луча origin + t*dir с плоскостью (planePt, normal)
Vector3 IntersectRayPlane(const Vector3& planePt, const Vector3& normal, const Vector3& origin, const Vector3& dir) {
    const double t = normal.DotD(planePt - origin) / normal.DotD(dir);
    return origin + dir * (float)t;
}

} // namespace

// 0x5481E0
void Vehicle::MakeVehIn(CarVBase* car) {
    MovingBox* const task = GetTask();

    Vector3 contactSum = gZeroVector;
    Vector3 contactPoints[3];
    int32 contactCount = 0;
    int32 i            = 0;
    for (; i < mNumWheels; ++i) {
        const WheelContact& wheel = car->mCurrentWheels[i];
        if (wheel.mHasContact != 0) {
            contactSum += wheel.mContactPoint;
            if (contactCount < 3) {
                contactPoints[contactCount] = wheel.mContactPoint;
            }
            ++contactCount;
        }
        mInWheelSlip[i] = (wheel.mHasContact != 0 && car->mCurrentWheelSlipFlag[i] != 0) ? car->mCurrentWheelSlipFlag[i] : 0;
    }
    for (; i < mNumWheelSlots; ++i) {
        mInWheelSlip[i] = 0;
    }

    mInPose       = car->mCurrentMatrix;
    mInSteerAngle = car->mCurrentSteerAngle;
    for (i = 0; i < mNumWheels; ++i) {
        mInWheelSpinAngle[i] = car->mCurrentWheelSpinAngle[i];
        mInSuspTravel[i]     = car->mCurrentSuspTravel[i];
    }

    // Доборные слоты: ход подвески до плоскости, проведённой по контактам колёс
    Vector3 planePoint;
    Vector3 planeNormal;
    int32 havePlane = 0;
    if (mNumWheelSlots > mNumWheels) {
        havePlane = AverageWheelContacts(car, mNumWheels, &planePoint, &planeNormal);
    }
    for (int32 j = 0; j < mNumWheelSlots - mNumWheels; ++j) {
        const int32 slot = mNumWheels + j;
        if (havePlane == 0) {
            mInSuspTravel[slot] = mSuspTravelMax[slot];
            continue;
        }
        const Vector3& local = mAuxWheelPoints[j];
        const Vector3 hit    = IntersectRayPlane(planePoint, planeNormal, car->mCurrentMatrix.TransformPoint(local), car->mCurrentMatrix.TransformDir(gWorldUp));
        const double groundZ = car->mCurrentInvMatrix.TransformPoint(hit).z;
        mInSuspTravel[slot]  = (float)((double)local.z - car->mWheelNormalForceCoeff - groundZ);
        // NaN мимо верхнего клампа
        if (mInSuspTravel[slot] > mSuspTravelMax[slot]) {
            mInSuspTravel[slot] = mSuspTravelMax[slot];
        } else if (!(mInSuspTravel[slot] >= 0.0f)) { // NaN -> 0
            mInSuspTravel[slot] = 0.0f;
        }
    }

    mInVelocity        = car->mCurrentVelocity;
    mWorldVelocity     = car->mCurrentPlanarVelocity;
    mInAngularVelocity = car->mCurrentRotationVelocity;
    mPoseRoot          = car->mCurrentPoseRoot;

    // При перегрузе седла mInContactValid не трогается вовсе
    if (contactCount == 0) {
        mInContactValid = 0;
    } else if (car->mSaddleOverload == 0) {
        mInContactValid = 1;
        if (contactCount < 3) {
            mInContactNormal = car->mCurrentMovingZVector;
        } else {
            const Vector3 d1 = contactPoints[1] - contactPoints[0];
            const Vector3 d2 = contactPoints[2] - contactPoints[0];
            mInContactNormal = d1.Cross(d2).Normalized();
            // Разворот при <= 0 и NaN
            const float sign = mInContactNormal.DotD(car->mCurrentMovingZVector) > 0.0 ? 1.0f : -1.0f;
            mInContactNormal *= sign;
        }
        // NaN - плоскость не принята
        if (!(mInContactNormal.z >= 0.5)) {
            mInContactValid = 0;
        } else {
            mInContactCenter = contactSum / (float)contactCount;
            mInEulerYZX      = {car->mCurrentEulerY, car->mCurrentEulerZ, car->mCurrentEulerX};
        }
    }

    if ((mFeatureFlags & kFeatureSkidTraces) != 0 && gTraceManager != nullptr) {
        for (i = 0; i < mNumWheels; ++i) {
            if (car->mWheelSkidState[i] == 0) {
                continue;
            }
            ColPoint& probe   = car->mWheelProbeCache[i];
            float width       = car->mWheelWidth[i];
            const float other = car->mWheelWidth[(i + 2) % 4];
            // NaN без усреднения
            if (width > other) {
                width = (width + other) * 0.5f;
            }
            gTraceManager->AddPoint(&probe, width, i, car->mWheelSkidState[i] - 1);
            car->mWheelSkidState[i] = 0;
        }
    }

    if (car->mWheelVaporLevel != CarVBase::kWheelVaporNone && (mFeatureFlags & kFeatureWheelVapor) != 0) {
        mNetVehIn.mFlags |= car->mWheelVaporLevel == CarVBase::kWheelVaporStrong ? NetVehIn::kFlagWheelVaporStrong : NetVehIn::kFlagWheelVapor;
        car->mWheelVaporLevel = CarVBase::kWheelVaporNone;
    } else {
        mNetVehIn.mFlags &= ~NetVehIn::kFlagWheelVapor;
    }
    // Бит kFlagWheelVaporStrong гасится в том же кадре, в котором его ставят
    mNetVehIn.mFlags &= ~NetVehIn::kFlagWheelVaporStrong;

    mIsBraking         = car->mIsBraking;
    mIsReverseLightOn  = car->mIsReversing;
    mIsEngineUnderLoad = car->mEngLoadSoundFlag;
    if (mInPhysicsFresh > 2) {
        mInPhysicsFresh = 2;
    }
    const int32 fresh = car->mSubStepIndex != 0 ? 2 : mInPhysicsFresh - 1;
    mInPhysicsFresh   = fresh < 0 ? 0 : fresh;
    mGravity          = car->mGravityForceCopy;

    // Четыре опоры в системе кузова для сетевого снимка
    mNetVehIn.mContactMask = 0;
    for (i = 0; i < 4; ++i) {
        const WheelContact& wheel = car->mCurrentWheels[mWheelIndexMap[i]];
        Vector3& point            = mNetVehIn.mContactPoints[i];
        Vector3& normal           = mNetVehIn.mContactNormals[i];
        bool reset                = true;
        if (wheel.mHasContact != 0) {
            mNetVehIn.mContactMask |= (uint8)(1 << i);
            const ShapeParams* const params = wheel.mStoredHit.mHitShapeParams;
            mNetVehIn.mSupportOnSolid[i]    = (params != nullptr && params->mFlags == 1) ? 1 : 0;
            point                           = task->mBodyMatrix.TransformPoint(task->mPosMatrixInv.TransformPoint(wheel.mContactPoint));
            normal                          = task->mBodyMatrix.TransformDir(task->mPosMatrixInv.TransformDir(wheel.mContactNormal));
            // NaN - опора остаётся
            reset = std::fabs((double)point.z - mNetVehIn.mContactRefZ) > 3.14159;
        }
        if (reset) {
            mNetVehIn.mSupportOnSolid[i] = 0;
            point                        = gZeroVector;
            normal                       = gWorldUp;
        }
    }

    if (car->mMineHitId != 0) {
        TriggerMine(car->mMineHitId);
        Vector3 impulse = car->mMineImpulse * 25.0f;
        task->ApplyImpulse(&car->mMineHitPos, &impulse);
    }

    for (i = 0; i < 8; ++i) {
        mDamageLevels[17 + i] = mCarData->WheelDamageRec(i).mValue;
    }
}
// 0x54C860 - тот же квалифицированный вызов базы и раздача подобъектам, что у DistributePose,
// но с двумя развилками по состоянию машины; после Car_V::SetPose - ранний возврат. Возврат 0
int32 Vehicle::SetPoseSafe(void* room, Matrix* pose) {
    GetTask()->MovingItem::SetPoseSafe(room, pose);

    VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter);
    if (copter) {
        copter->SetPose(room, pose);
    }

    if (mCarData && mVehinMode == kVehinCarV) {
        if (GetTask()->mContactFlags || GetTask()->IsOverlapShifted()) {
            // Режим 1 и исходный указатель на матрицу
            mCarData->SetPose(1, static_cast<BlockBase*>(room), pose);
            return 0;
        }
        if (mCarData->mSaddleOverload) {
            mCarData->ApplyPoseNoWeights(GetTask()->mBlockA, &GetTask()->mPosMatrixA);
        }
    }
    return 0;
}
// --- Раздача скоростей трём подобъектам машины ---
// Вызов базы квалифицирован - иначе бесконечная рекурсия через наш же override

// 0x54C8E0 - диагностическая строка "%s%s_Vehicle::set_V:" собирается здесь и уходит базе.
// При непустом context печатается (context, gPoolFreeLists как строка), при пустом -
// (gPoolFreeLists, "\n"): вместо пустой строки читается память пула
void Vehicle::SetV(const Vector3* v, const char* context) {
    const char* first;
    const char* second;
    if (context != nullptr) {
        first  = context;
        second = gPoolFreeListsText;
    } else {
        first  = gPoolFreeListsText;
        second = "\n";
    }

    char message[0x190];
    std::sprintf(message, "%s%s_Vehicle::set_V:", first, second);

    GetTask()->MovingItem::SetV(v, message);

    VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter);
    if (copter) {
        copter->SetVelocity(&GetTask()->mVelocity);
    }
    if (mCarData) {
        // Аргумент не мутируется, но параметр неконстантный
        mCarData->SetVelocity(const_cast<Vector3*>(v)); // исходный указатель
    }
}

// 0x54C960 - context уходит базе как есть
void Vehicle::SetIW(const Vector3* w, const char* context) {
    GetTask()->MovingItem::SetIW(w, context);

    VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter);
    if (copter) {
        copter->SetAngularVelocity(&GetTask()->mAngularVelocity);
    }
    if (mCarData) {
        // Car_V получает не аргумент, а момент импульса mAngularMomentum, который база только что
        // пересчитала (в SetWMP - аргумент)
        mCarData->SetWorldAngularVelocity(&GetTask()->mAngularMomentum);
    }
}

// 0x54C9B0 - момент импульса
void Vehicle::SetWMP(const Vector3* w, const char* context) {
    GetTask()->MovingItem::SetWMP(w, context);

    VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter);
    if (copter) {
        copter->SetAngularVelocity(&GetTask()->mAngularVelocity);
    }
    if (mCarData) {
        mCarData->SetWorldAngularVelocity(w); // исходный указатель
    }
}
// 0x54D5D0
void Vehicle::SetViewerAttachedFlag(int32 v) {
    GetTask()->mIsViewerAttached = v;
    if (!mCarData) {
        return;
    }
    if (v != 0) {
        mCarData->mCabState.mIsPlayerDriven = 1;
    } else {
        mCarData->mCabState.mIsPlayerDriven = 0;
    }
}
// 0x554BB0 - dir - мировая точка удара
void Vehicle::ApplyImpulse(Vector3* dir, Vector3* impulse) {
    MovingBox* const box = GetTask();
    if (!(mFeatureFlags & kFeatureWear) || box->mIsGuest != 0) {
        return;
    }
    ClassifyCollision();
    const double k   = mResponseCurves[Vehicle::kCurveReinforcedChassis].Interp();
    Vector3 scaled   = {static_cast<float>(k * impulse->x), static_cast<float>(k * impulse->y), static_cast<float>(k * impulse->z)};
    const double hit = scaled.Length() / box->mMass;
    const float hitF = static_cast<float>(hit);
    if (hit > 15.0f) {
        mHardHitTime        = static_cast<float>(gViewProvider->mTimePassed);
        mHasNoRecentHardHit = 0;
    }
    if (mCarData && hit > 0.1 && box->mLastContact.mHitOwner == nullptr && !(std::fabs(box->mLastContact.mHitNormal.z) >= 0.2) && mScrapeSparkPending == 0) {
        mScrapeSparkPending = 1;
        mScrapeSparkPoint   = *dir;
    }
    if (!(hit >= 2.0f)) {
        return;
    }
    ApplyHitDamage(dir, &scaled);

    float fireScale = 1.0f;
    if (gTechData[mTechId].mTrailerType == kTrailerTypeTank) {
        fireScale = 0.2f;
        if (box->mLastContact.mHitOwner != nullptr) {
            fireScale = 0.1f;
        }
    }
    // NaN поджигает
    if ((mFeatureFlags & kFeatureFire) && box->mContactFlags != 0 && box->mLastContact.mHitOwner == nullptr) {
        if (!(static_cast<double>(fireScale) * 35.0f >= hitF) || (!(static_cast<double>(fireScale) * 20.0f >= hitF) && !(box->mPosMatrixA.up.z >= 0.3))) {
            mFire.Ignite();
        }
    }

    const double load    = static_cast<double>(hitF) - 2.0f;
    const double bell    = (load - 10.0f) * 0.04f;
    const float severity = static_cast<float>((1.0 - std::exp(-(bell * bell)) * 0.96) * (load * 15.0f / (load + 5.0f) + 1.0f) * load);

    const Vector3 local = box->mPosMatrixInv.TransformPoint(*dir);
    const Vector3 n     = local.Normalized();
    if (mCarData) {
        mCarData->ApplyCollisionDamage(&local, &scaled, severity);
    }
    // Удар строго снизу пропускается
    if (!(std::fabs(local.y) >= local.z) && !(std::fabs(local.x) >= local.z)) {
        return;
    }

    // При mResponseCurves[kCurveHeadlightProtection].mIndex != 0 передние зоны 1..3 получают пятую часть
    const bool frontDamped = mResponseCurves[Vehicle::kCurveHeadlightProtection].mIndex != 0;
    auto frontAmount       = [&](double s) {
        float a = static_cast<float>(s * s * severity);
        if (frontDamped) {
            a = static_cast<float>(a * 0.2);
        }
        return a;
    };
    int32 changed   = 0;
    int32 completed = 0;
    if (n.y > 0.0f) {
        const float a = frontAmount(n.y);
        box->ApplyWearDamage(kWearZoneFrontCenter, a, &changed, &completed);
        box->ApplyWearDamage(kWearZoneFrontRight, a, &changed, &completed);
        box->ApplyWearDamage(kWearZoneFrontLeft, a, &changed, &completed);
    }
    const double frontRight = (n.x + n.y) * static_cast<double>(0.707f);
    if (frontRight > 0.0f) {
        box->ApplyWearDamage(kWearZoneFrontRight, frontAmount(frontRight), &changed, &completed);
    }
    const double frontLeft = n.y * static_cast<double>(0.707f) - n.x * static_cast<double>(0.707f);
    if (frontLeft > 0.0f) {
        box->ApplyWearDamage(kWearZoneFrontLeft, frontAmount(frontLeft), &changed, &completed);
    }
    const int32 changedFront = changed;
    if (changedFront > 0) {
        mImpactEventActive[kImpactFrontDamage]    = 1;
        mImpactEventPoints[kImpactFrontDamage]    = *dir;
        mImpactEventStrengths[kImpactFrontDamage] = 1.0f;
    }
    const double rear = -n.y;
    if (rear > 0.0f) {
        box->ApplyWearDamage(kWearZoneBackCenter, static_cast<float>(rear * rear * severity), &changed, &completed);
    }
    const double rearRight = n.x * 0.5 - n.y * static_cast<double>(0.866f);
    if (rearRight > 0.0f) {
        box->ApplyWearDamage(kWearZoneBackRight, static_cast<float>(rearRight * rearRight * severity), &changed, &completed);
    }
    const double rearLeft = n.y * static_cast<double>(-0.866f) - n.x * 0.5;
    if (rearLeft > 0.0f) {
        box->ApplyWearDamage(kWearZoneBackLeft, static_cast<float>(rearLeft * rearLeft * severity), &changed, &completed);
    }
    // Боковые зоны - без квадрата.
    if (n.x > 0.0f) {
        box->ApplyWearDamage(kWearZoneRight, static_cast<float>(n.x * severity), &changed, &completed);
    }
    const double left = -n.x;
    if (left > 0.0f) {
        box->ApplyWearDamage(kWearZoneLeft, static_cast<float>(left * severity), &changed, &completed);
    }
    if (changedFront < changed) {
        const int32 slot            = (changed - changedFront == 1) ? kImpactDamageOneZone : kImpactDamageManyZones;
        mImpactEventActive[slot]    = 1;
        mImpactEventPoints[slot]    = *dir;
        mImpactEventStrengths[slot] = 1.0f;
    }
    if (changed == 0) {
        return;
    }

    Vector3 debrisVelocity = box->mPosMatrixA.TransformDir(box->mAngularVelocity.Cross(local)) + box->mVelocity;
    int32 pieces           = changed >= 2 ? (changed >= 3 ? 10 : 7) : 4;
    if (completed) {
        pieces *= 2;
    }
    float pieceSize = 0.15f;
    float speed     = static_cast<float>(debrisVelocity.Length());
    if (completed) {
        pieceSize = 0.225f;
        speed     = static_cast<float>((std::sqrt(static_cast<double>(completed)) + 1.0) * speed);
    }
    debrisVelocity *= 0.5f;
    const double minRise = speed * 0.1;
    if (!(debrisVelocity.z >= minRise)) {
        debrisVelocity.z = static_cast<float>(minRise);
    }
    EmitCrashDebris(dir, &box->mLastContact.mHitNormal, &debrisVelocity, speed, pieces, pieceSize, 1);
}

// --- Приём сетевых и реплейных сообщений машины ---
// Пакет: {netId, тип, payload}; тела получают payload

namespace {

// Payload типа 5 - хвост записи VehicleNetPhysicsState за {netId, тип}
struct VehiclePhysicsPayload {
    float mMass;           // +0x00
    Vector3 mInertia;      // +0x04
    Matrix mBodyMatrixInv; // +0x10
};
static_assert(sizeof(VehiclePhysicsPayload) == 0x40, "сетевой формат");
// Payload типа 7 - кольцо событий удара, 11 записей по 17 байт без выравнивания
#pragma pack(push, 1)
struct VehicleImpactPayload {
    uint8 mKind;     // +0x00 -> mImpactEventActive[i]
    Vector3 mPoint;  // +0x01 -> mImpactEventPoints[i]
    float mStrength; // +0x0D -> mImpactEventStrengths[i]
};
#pragma pack(pop)
static_assert(sizeof(VehicleImpactPayload) == 17, "VehicleImpactPayload");

} // namespace

// 0x545EA0 - масса, инерция и матрица кузова извне: обратная матрица, копии блока
// физики бокса и точки столкновения по новой матрице
void Vehicle::ReceivePhysicsState(const char* data) {
    const VehiclePhysicsPayload* const rec = reinterpret_cast<const VehiclePhysicsPayload*>(data);
    MovingBox* const box                   = GetTask();
    box->mMass                             = rec->mMass;
    box->mInertia                          = rec->mInertia;
    box->mBodyMatrixInv                    = rec->mBodyMatrixInv;
    box->mBodyMatrix                       = box->mBodyMatrixInv.GetInverse();
    box->mBoxMass                          = box->mMass;
    box->mBoxInertia                       = box->mInertia;

    // mTechId перечитывается на каждой итерации
    for (int32 i = 0; i < gTechData[mTechId].mCornerMarkWCount; ++i) {
        box->mObstacleRayCorners[i] = box->mBodyMatrixInv.TransformPoint(gTechData[mTechId].mCornerMarkW[i]);
    }
    for (int32 i = 0; i < gTechData[mTechId].mCornerMarkCount; ++i) {
        box->mColPoints[i] = box->mBodyMatrixInv.TransformPoint(gTechData[mTechId].mCornerMark[i]);
    }
    for (int32 i = 0; i < gTechData[mTechId].mAddColPntsCount; ++i) {
        box->mColPoints[gTechData[mTechId].mCornerMarkCount + i] = box->mBodyMatrixInv.TransformPoint(gTechData[mTechId].mAddColPnts[i]);
    }
    box->UpdateBoxBounds();
}

// 0x5462B0 - уровни девяти зон износа (байты), восемь значений окна mDamageLevels[17..25)
// (байты) и mNetVehIn.mTotalWear (dword)
void Vehicle::ReceiveWearState(const char* data) {
    const uint8* const bytes = reinterpret_cast<const uint8*>(data);
    for (int32 i = 0; i < 9; ++i) {
        GetTask()->mWearRecords[i].mValue = bytes[i];
    }
    for (int32 i = 0; i < 8; ++i) {
        mDamageLevels[17 + i] = bytes[9 + i];
    }
    memcpy(&mNetVehIn.mTotalWear, data + 17, sizeof(mNetVehIn.mTotalWear));
}

// 0x546430 - кольцо событий удара целиком (11 записей)
void Vehicle::ReceiveImpactRing(const char* data) {
    const VehicleImpactPayload* const rec = reinterpret_cast<const VehicleImpactPayload*>(data);
    for (int32 i = 0; i < kImpactSlotCount; ++i) {
        mImpactEventActive[i] = rec[i].mKind;
        memcpy(&mImpactEventPoints[i], &rec[i].mPoint, sizeof(Vector3));
        memcpy(&mImpactEventStrengths[i], &rec[i].mStrength, sizeof(float));
    }
}

// 0x545D40 - смена класса: {1, obj-индекс записи реестра} либо {2, слот класса техники};
// прочие роды игнорируются
void Vehicle::ReceiveClassChange(const char* data) {
    const int32* const words = reinterpret_cast<const int32*>(data);
    if (words[0] == kClassChangeVrSlot) {
        mVrSlot = words[1];
    } else if (words[0] == kClassChangeCarClassSlot) {
        SetCarClassSlot(words[1]);
    }
}

// 0x545D70 - сообщение несёт {смещение, длина, байты} для записи прямо в память объекта.
// Отправителя у него нет, а запись по смещению из сети недопустима, поэтому оно только логируется
void Vehicle::ReceiveMember(const char* /*data*/) {
    WriteLogError("_Vehicle::receiveMember(): message ignored");
}

// 0x546490 - сперва общие роды предмета (база MovingItem), затем роды машины
int Vehicle::ReceiveNetMessage(void* msg) {
    if (MovingItem::ReceiveNetMessage(msg)) {
        return 1;
    }
    const int32* const words = static_cast<const int32*>(msg);
    if (words[0] != GetTask()->mNetMessageId) {
        WriteLogError("_Vehicle::receiveNetMessage():receivednetid!=netID");
    }
    const char* const payload = static_cast<const char*>(msg) + 8;
    switch (words[1]) {
        case kItemMsgVehiclePhysics:
            ReceivePhysicsState(payload);
            return 1;
        case kItemMsgVehicleImpacts:
            ReceiveImpactRing(payload);
            return 1;
        case kItemMsgVehicleClass:
            ReceiveClassChange(payload);
            return 1;
        case kItemMsgVehicleMember:
            ReceiveMember(payload);
            return 1;
        case kItemMsgVehicleWear:
            ReceiveWearState(payload);
            return 1;
        default:
            return 0;
    }
}
// 0x52D540 - общее тело девяти vtable семейства Vehicle
void Vehicle::ApplyWearRecords() {
    ApplyWearRecordsTable(GetTask()->mWearRecords, GetTask()->mWearRecordCount);
}

// --- переопределения блочной ветки ---

// 0x546A60 - переключить "case" узла CollisionKey модели по детализации коллизии бокса,
// затем BlockAnmObj::ProcessColPoint. Отображение детализации в номер case: 1 -> 2, 2 -> 0, 3 -> 1;
// прочие значения (в т.ч. 0) узел не трогают
int Vehicle::ProcessColPoint(int flags, ColPoint& point) {
    const uint8 detail = mNetVehIn.mCollisionDetail;
    if (detail == 1) {
        SetCaseSwitch(gVehicleNodes[mTechId].mCollisionKey, 2);
    } else if (detail == MovingBox::kBoxDetailBall) {
        SetCaseSwitch(gVehicleNodes[mTechId].mCollisionKey, 0);
    } else if (detail == MovingBox::kBoxDetailBox) {
        SetCaseSwitch(gVehicleNodes[mTechId].mCollisionKey, 1);
    }
    return BlockAnmObj::ProcessColPoint(flags, point);
}

// --- Диспетчеры по номеру категории износа ---

double Vehicle::GetWearAmount(int32 wearId) {
    switch (wearId) {
        case kWearBody:
            return GetWearBody();
        case kWearSteering:
            return GetWearSteering();
        case kWearWheels:
            return GetWearWheels();
        case kWearDrivetrain:
            return GetWearDrivetrain();
        case kWearDriveMode:
            return GetWearDriveMode();
        case kWearEngine:
            return GetWearEngine();
        default:
            return GetWearAllZones(); // kWearAllZones
    }
}

void Vehicle::RestoreWear(int32 wearId, float& budget) {
    switch (wearId) {
        case kWearBody:
            RestoreWearBody(budget);
            break;
        case kWearSteering:
            RestoreWearSteering(budget);
            break;
        case kWearWheels:
            RestoreWearWheels(budget);
            break;
        case kWearDrivetrain:
            RestoreWearDrivetrain(budget);
            break;
        case kWearDriveMode:
            RestoreWearDriveMode(budget);
            break;
        case kWearEngine:
            RestoreWearEngine(budget);
            break;
        default:
            RestoreWearAllZones(budget);
            break; // kWearAllZones
    }
}
