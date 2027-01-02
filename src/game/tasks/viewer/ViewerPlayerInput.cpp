#include "game/tasks/viewer/Viewer.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "core/SelfListItem.h"
#include "game/ai/AiNameIndex.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/core/TheGame.h"
#include "game/effects/blasts/TaskBlowProcessTank.h"
#include "game/items/MovingBox.h"
#include "game/items/MovingItem.h"
#include "game/road/PositionId.h"
#include "game/road/Road.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/Trailer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleFire.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/copter/VehicleCopterData.h"
#include "graphics/GfxSurface.h"
#include "input/AxisSettings.h"
#include "input/InputDevices.h"
#include "input/InputManager.h"
#include "input/TouchControls.h"
#include "io/AdaptiveTriggers.h"
#include "math/EngineAxes.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {

// Семь флагов кодов, набранных на клавиатуре (в релизе все строки кодов пустые, набрать код
// нельзя). Флаги 1..4 ставят ещё чит-коды SLTURBINE, SLRECOVER, SLREPAIR, SLFILLUP.
int32& gCodeAllCheats   = gCodeFlags[0];
int32& gCheatTurbine    = gCodeFlags[1];
int32& gCheatRecover    = gCodeFlags[2];
int32& gCheatRepair     = gCodeFlags[3];
int32& gCheatFillUp     = gCodeFlags[4];
int32& gCodeDevMode     = gCodeFlags[5];
int32& gCodeDevModeFull = gCodeFlags[6];

// Коды gKeyEntries - виртуальные коды клавиш Windows (цифры и буквы - ASCII).
constexpr int32 kKeyBackspace = 0x08;
constexpr int32 kKeyShift     = 0x10;
constexpr int32 kKeyCtrl      = 0x11;
constexpr int32 kKeyPlus      = 0xBB;
constexpr int32 kKeyMinus     = 0xBD;

bool IsKeyDown(int32 code) {
    return gKeyEntries[code].pressed != 0;
}

void ReleaseKey(int32 code) {
    gKeyEntries[code].pressed = 0;
}

bool IsCtrlKeyDown(int32 code) {
    return IsKeyDown(code) && IsKeyDown(kKeyCtrl);
}

float CutDeadZone(float value, double zone) {
    const double magnitude = std::fabs(value);
    return magnitude <= zone ? 0.0f : static_cast<float>(std::copysign((magnitude - zone) / (1.0 - zone), value));
}

// 0x530050 - значение оси действия: среднее основной и альтернативной привязки, либо та, что есть.
double GetActionAxis(int32 action) {
    const AxisEntry* const main = gCurrentInputDevice.mAxisBind[action];
    const AxisEntry* const alt  = gCurrentInputDevice.mAxisBindAlt[action];
    if (main) {
        if (alt) {
            return ((double)alt->value + main->value) * 0.5;
        }
        return main->value;
    }
    if (alt) {
        return alt->value;
    }
    return 0.0f;
}

// 0x5300A0
int32 IsShifterWheelWithoutAuto(int32 autoGear) {
    if (gInputDeviceType != 1) {
        return 0;
    }
    return autoGear == 0;
}

// Запись кольца истории машины (заполняет Vehicle::make_new_Pos каждый кадр).
struct VehicleHistoryFrame {
    int32 frame {};
    float time {};
    Matrix pose;
    Vector3 movingZ;
    Matrix inPose;
    int32 vehinMode {};
    char room[36] {};
    Vector3 velocity;
    Vector3 angularVelocity;
    float velocityY {};
};

// 0x554A20 - кадр истории i шагов назад (0..49). Индекс вне диапазона - выходы не трогаются.
void ReadVehicleHistoryFrame(Vehicle* veh, int32 i, VehicleHistoryFrame& out) {
    if (i < 0 || i >= 50) {
        return;
    }
    int32 idx = veh->mHistoryIndex - i;
    if (idx < 0) {
        idx += 50;
    }
    out.frame     = veh->mHistoryRunCount[idx];
    out.time      = veh->mHistoryTime[idx];
    out.pose      = veh->mHistoryPose[idx];
    out.movingZ   = veh->mHistoryMovingZ[idx];
    out.inPose    = veh->mHistoryInPose[idx];
    out.vehinMode = veh->mHistoryVehinMode[idx];
    strcpy(out.room, veh->mHistoryRoomNames[idx]);
    out.velocity        = veh->mHistoryVelocity[idx];
    out.angularVelocity = veh->mHistoryAngularVelocity[idx];
    out.velocityY       = veh->mHistoryForwardSpeed[idx];
}

void WriteMatrixRows(char* dest, const char* firstRowFormat, const Matrix& m) {
    sprintf(dest, firstRowFormat, m.right.x, m.right.y, m.right.z);
    WriteWarnLogRaw(dest);
    sprintf(dest, "\n     %10f %10f %10f ", m.front.x, m.front.y, m.front.z);
    WriteWarnLogRaw(dest);
    sprintf(dest, "\n     %10f %10f %10f ", m.up.x, m.up.y, m.up.z);
    WriteWarnLogRaw(dest);
    sprintf(dest, "\n     %10f %10f %10f ", m.pos.x, m.pos.y, m.pos.z);
    WriteWarnLogRaw(dest);
}

const char* VehinModeName(int32 mode) {
    switch (mode) {
        case Vehicle::kVehinNothing:
            return "\n   VEH_IN_MODE_NOTHING      ";
        case Vehicle::kVehinCarV:
            return "\n   VEH_IN_MODE_CARV         ";
        case Vehicle::kVehinGeomCenter:
            return "\n   VEH_IN_MODE_GEOMCENTER   ";
        case Vehicle::kVehinOther:
            return "\n   VEH_IN_MODE_OTHER        ";
        case Vehicle::kVehinCarVLinkExpl:
            return "\n   VEH_IN_MODE_CARV_LNK_EXPL";
        case Vehicle::kVehinCopter:
            return "\n   VEH_IN_MODE_COPTER       ";
        default:
            return "\n   VEH_IN_MODE UNNOUN";
    }
}

// 0x53EC90 - поза, прошлая поза и скорости всех движущихся предметов реестра в warn-лог.
void DumpMovingItemsLog() {
    if (!gTheGame || !gViewerInstance) {
        return;
    }
    OpenWarnLog();
    char dest[200];
    for (ListItem* link = gMovingBoxRegistry; link != nullptr;) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) {
            break;
        }
        MovingItem* const item = static_cast<MovingItem*>(node);
        sprintf(dest, "\n\nMItem=%s (%08X) frame=%d ", static_cast<BlockAnmObj*>(item)->mModel->mName, static_cast<uint32>(reinterpret_cast<uintptr_t>(item)), item->mRunCount);
        WriteWarnLogRaw(dest);
        sprintf(dest, "\n   room=%s", item->GetBlock()->mName);
        WriteWarnLogRaw(dest);
        WriteMatrixRows(dest, "\n   M=%10f %10f %10f ", item->GetPosMatrix());
        WriteMatrixRows(dest, "\n   Ml=%10f %10f %10f ", item->GetPrevPosMatrix());

        const Vector3 v      = item->mVelocity;
        const Matrix inverse = item->GetPoseInverse();
        sprintf(dest, "\n   iVy=%f", inverse.TransformDir(v).y);
        WriteWarnLogRaw(dest);
        sprintf(dest, "\n   V=%10f %10f %10f ", v.x, v.y, v.z);
        WriteWarnLogRaw(dest);
        const Vector3 w = item->mAngularVelocity;
        sprintf(dest, "\n   iW=%10f %10f %10f ", w.x, w.y, w.z);
        WriteWarnLogRaw(dest);
        link = node->mNext;
    }
    CloseWarnLogFile();
}

} // namespace

// 0x53F070 - поза камеры и 50 кадров истории каждой машины в warn-лог, затем дамп предметов.
// Вызыватель - фатальная ветка WriteLogError.
void DumpVehicleStatesLog() {
    if (!gTheGame || !gViewerInstance) {
        return;
    }

    VehicleHistoryFrame rec;
    OpenWarnLog();
    char dest[200];
    sprintf(dest, "\n\nGlobalTIME=%f frame=%d", gTheGame->mTimePassed, gTheGame->mTaskManager.mTickCount);
    WriteWarnLogRaw(dest);
    WriteMatrixRows(dest, "\n   Viewer_OM=\n     %10f %10f %10f ", gViewerInstance->mCameraWorldMatrix);

    for (ListItem* link = gVehicleListHead; link != nullptr;) {
        Vehicle* const veh = VehicleFromLink(link);
        if (!veh) {
            break;
        }
        sprintf(dest, "\n\nVEHICLE=%s (%08X)", static_cast<BlockAnmObj*>(veh->GetTask())->mModel->mName, static_cast<uint32>(reinterpret_cast<uintptr_t>(veh)));
        WriteWarnLogRaw(dest);
        if (veh->GetTask()->mIsViewerAttached) {
            WriteWarnLogRaw("  (VIP)");
        }
        for (int32 i = 0; i < 50; ++i) {
            ReadVehicleHistoryFrame(veh, i, rec);
            sprintf(dest, "\n%03d frame=%d time=%f", i, rec.frame, rec.time);
            WriteWarnLogRaw(dest);
            sprintf(dest, "\n   room=%s", rec.room);
            WriteWarnLogRaw(dest);
            WriteMatrixRows(dest, "\n   M=%10f %10f %10f ", rec.pose);
            WriteMatrixRows(dest, "\n   in.main=\n     %10f %10f %10f ", rec.inPose);
            sprintf(dest, "\n   V=%10f %10f %10f ", rec.velocity.x, rec.velocity.y, rec.velocity.z);
            WriteWarnLogRaw(dest);
            sprintf(dest, "\n   iW=%10f %10f %10f ", rec.angularVelocity.x, rec.angularVelocity.y, rec.angularVelocity.z);
            WriteWarnLogRaw(dest);
            sprintf(dest, "\n   N4=%10f %10f %10f ", rec.movingZ.x, rec.movingZ.y, rec.movingZ.z);
            WriteWarnLogRaw(dest);
            sprintf(dest, "\n   iVy=%f", rec.velocityY);
            WriteWarnLogRaw(dest);
            WriteWarnLogRaw(VehinModeName(rec.vehinMode));
        }
        link = VehicleToLink(veh)->mNext;
    }
    CloseWarnLogFile();
    DumpMovingItemsLog();
}

// 0x53B470
void Viewer::ProcessPlayerInput() {
    if (mAttachedVehicle) {
        mAttachedVehicle = FindVehicleInList(mAttachedVehicle);
    }
    if (!mAttachedVehicle) {
        return;
    }
    CarVBase* const car = mAttachedVehicle->mCarData;
    if (!car) {
        return;
    }
    car->mCabState.mUseRoomHint = 1;
    if (!mRunCount) {
        return;
    }

    ReadCabControls(car);
    if (car->mCabState.mSeatMode == 2) {
        ReadShiftCommand(car);
    }

    if (GetActionKeyState(kActionStartEngine)) {
        CarVBase* const engine           = mAttachedVehicle->mCarData;
        engine->mCabState.mStartStallCmd = (engine->mCurrentEngineState == CarVBase::kEngineRunning) ? CarVCabState::kStartStallStop : CarVCabState::kStartStallStart;
    }
    mAttachedVehicle->mCarData->mCabState.mHandbrakeKey = static_cast<int16>(GetActionKeyState(kActionHandbrake));
    mDebugCopter                                        = FindVehicleInList(mDebugCopter);

    if (gCheatTurbine || gCodeDevMode || gCodeAllCheats) {
        ProcessTurbineKeys();
    }

    if ((gCheatRecover || gCodeDevMode || gCodeAllCheats) && IsCtrlKeyDown('5')) {
        ReleaseKey('5');
        JumpToEvent(1);
    }
    if ((gCheatRepair || gCodeDevMode || gCodeAllCheats) && IsKeyDown(kKeyBackspace)) {
        RepairAttachedVehicle(1.0f);
        mAttachedVehicle->mFire.Reset(mAttachedVehicle);
        mAttachedVehicle->mResponseCurves[Vehicle::kCurveExtinguisher].SetFractionClamped(1.0f);
    }
    if (gCheatFillUp) {
        mAttachedVehicle->mCarData->mCabState.mConsumesFuel = 0;
        mAttachedVehicle->mCarData->mFuelCurve.SetFractionClamped(1.0f);
    }

    // Переключатели отладочных оверлеев не сбрасывают клавишу и щёлкают каждый кадр, пока она нажата
    if (gConfTraceRoad && IsKeyDown(kKeyMinus) && IsKeyDown(kKeyShift)) {
        gConfTraceRoad = gConfTraceRoad % 2 + 1;
    }
    if (gConfTraceVeh && IsKeyDown(kKeyMinus) && IsKeyDown(kKeyCtrl)) {
        gConfTraceVeh = gConfTraceVeh % 2 + 1;
    }
    if (gConfBolvanShow && IsKeyDown(kKeyPlus) && IsKeyDown(kKeyCtrl)) {
        gConfBolvanShow = gConfBolvanShow % 3 + 1;
    }

    if (gCodeDevMode || gCodeAllCheats) {
        ProcessDevKeys();
    }
    if (gCodeDevModeFull) {
        ProcessDevExtraKeys();
    }
}

// Педали, руль и кнопки действий в cab-состояние.
void Viewer::ReadCabControls(CarVBase* car) {
    mAttachedVehicle->mCarData->TractionRatio();
    car->mCabState.mBrakeInput    = 0.0f;
    car->mCabState.mThrottleInput = 0.0f;
    car->mCabState.mThrottleLimit = CarVCabState::ThrottleLimit::Default;

    const int32 accel           = GetActionKeyState(kActionAccel) != 0;
    const int32 brake           = GetActionKeyState(kActionBrake) != 0;
    const int32 accel2          = GetActionKeyState(kActionAccel2) != 0;
    car->mCabState.mThrottleKey = static_cast<int16>(accel);
    if (accel2 && mAttachedVehicle->mCarData->mCabState.mThrottleKey) {
        car->mCabState.mThrottleKey = 2;
    }
    car->mCabState.mBrakeKey = static_cast<int16>(brake);
    if (accel2 && brake) {
        car->mCabState.mBrakeKey = 2;
    }

    // У геймпада мёртвые зоны вырезаны при опросе
    const bool gamepad     = IsGamepadRecord(gCurrentInputDevice);
    const double pedalZone = gamepad ? 0.0 : gAxisSettings.pedalDeadZone;
    if (gSteerAxesDiffer) {
        // Отпущенная педаль - -1
        const auto readPedal = [pedalZone](int32 action) {
            return CutDeadZone(static_cast<float>((GetActionAxis(action) + 1.0) * 0.5), pedalZone) * 2.0f - 1.0f;
        };
        const float pedalA = readPedal(2);
        const float pedalB = readPedal(1);
        mThrottleAxisFilter.AddVal(pedalA, "injoyfilterA");
        car->mCabState.mThrottleInput = static_cast<float>((mThrottleAxisFilter.Calculate() + 1.0f) * 0.5);
        car->mCabState.mBrakeInput    = static_cast<float>(((double)pedalB + 1.0f) * 0.5);
        if (gAdaptiveTriggers.HasGasWall()) {
            const bool pastWall           = car->mCabState.mThrottleInput >= gAdaptiveTriggers.GasFreeTravel();
            car->mCabState.mThrottleLimit = pastWall ? CarVCabState::ThrottleLimit::None : CarVCabState::ThrottleLimit::Grip;
        }
    } else {
        const float pedal = CutDeadZone(static_cast<float>(GetActionAxis(2)), pedalZone);
        mThrottleAxisFilter.AddVal(pedal, "injoyfilterA");
        const double value = mThrottleAxisFilter.Calculate();
        // NaN уходит в ветку тормоза
        if (!(value >= 0.0f)) {
            car->mCabState.mThrottleInput = 0.0f;
            car->mCabState.mBrakeInput    = static_cast<float>(-(value * value * value));
        } else {
            car->mCabState.mThrottleInput = static_cast<float>(value);
            car->mCabState.mBrakeInput    = 0.0f;
        }
    }
    if (gTouchControls.IsEnabled()) {
        mTouchThrottleFilter.AddVal(gTouchControls.GetThrottle(), "touchthrottle");
        car->mCabState.mThrottleInput = std::max(car->mCabState.mThrottleInput, static_cast<float>(mTouchThrottleFilter.Calculate()));
        car->mCabState.mBrakeInput    = std::max(car->mCabState.mBrakeInput, gTouchControls.GetBrake());
    }
    if (car->mCabState.mSeatMode == 0) {
        car->mCabState.mBrakeKey   = 1;
        car->mCabState.mBrakeInput = 1.0f;
    } else {
        gAdaptiveTriggers.Drive(car->mAbsActive);
    }
    car->mCabState.mNoKbd = static_cast<uint8>(GetActionKeyState(kActionAccel2) != 0);

    // Руль: смесь сырого и сглаженного значения оси с долей сырого по рывку, затем кривая отклика
    float steer = CutDeadZone(static_cast<float>(GetActionAxis(0)), gamepad ? 0.0 : gAxisSettings.wheelDeadZone);
    // Ось действия положительна влево, экранный руль - вправо
    if (std::fabs(gTouchControls.GetSteer()) > std::fabs(steer)) {
        steer = -gTouchControls.GetSteer();
    }
    mSteerAxisFilter.AddVal(steer, "injoyfilterS");
    const double smooth = mSteerAxisFilter.Calculate();
    double rawShare     = std::sqrt(std::fabs(steer - smooth)) * 3.0 + 0.1;
    if (rawShare > 1.0f) {
        rawShare = 1.0f;
    }
    const float mixed                   = static_cast<float>((1.0f - rawShare) * smooth + rawShare * steer);
    car->mCabState.mSteerCenterSmoothed = static_cast<float>(std::copysign(AxisSettings::SteerCurve(gAxisSettings.steerResponse, std::min(std::fabs(mixed), 1.0f)), mixed));
    car->mCabState.mSteerLeftPressed    = static_cast<uint8>(GetActionKeyState(kActionSteerLeft) != 0);
    car->mCabState.mSteerRightPressed   = static_cast<uint8>(GetActionKeyState(kActionSteerRight) != 0);
}

// Команда переключения передачи по кнопкам КПП.
void Viewer::ReadShiftCommand(CarVBase* car) {
    int16& command = car->mCabState.mShiftCommand;
    if (mAttachedVehicle->mCarData->mIsAutoGearbox) {
        int32 up;
        int32 down;
        // У руля с КПП вверх/вниз - кнопки третьей и четвёртой передач
        if (gInputDeviceType == 1) {
            up   = GetActionKeyState(kActionGear3);
            down = GetActionKeyState(kActionGear4);
        } else {
            up   = GetActionKeyState(kActionGearUp);
            down = GetActionKeyState(kActionGearDown);
        }
        if (GetActionKeyState(kActionGearReverse)) {
            down = 2;
        }
        if (up) {
            command = down ? CarVCabState::kShiftNeutral : CarVCabState::kShiftDrive;
        } else if (down) {
            command = CarVCabState::kShiftReverse;
        } else if (GetActionKeyState(kActionGearNeutral)) {
            command = CarVCabState::kShiftNeutral;
        } else if (gInputDeviceType == 1) {
            command = CarVCabState::kShiftNeutral;
        } else {
            command = CarVCabState::kShiftNone;
        }
        return;
    }

    const int32 up = GetActionKeyState(kActionGearUp);
    int32 down     = GetActionKeyState(kActionGearDown);
    if (GetActionKeyState(kActionGearReverse)) {
        down = 2;
    }
    if (up) {
        if (down) {
            command = CarVCabState::kShiftNeutral;
        } else {
            command = CarVCabState::kShiftUp;
            if (up == 2) {
                command = CarVCabState::kShiftFirst;
            }
        }
        return;
    }
    if (down) {
        command = CarVCabState::kShiftDown;
        if (down == 2) {
            command = CarVCabState::kShiftReverse;
        }
        return;
    }
    if (GetActionKeyState(kActionGearNeutral)) {
        command = CarVCabState::kShiftNeutral;
        return;
    }
    int32 gear = 0;
    if (mAttachedVehicle->mCarData->mTechGearsCount - 1 > 0) {
        do {
            if (GetActionKeyState(gear + kActionGear1)) {
                command = static_cast<int16>(gear + CarVCabState::kShiftFirst);
                break;
            }
            ++gear;
        } while (gear < mAttachedVehicle->mCarData->mTechGearsCount - 1);
    }
    if (gear != mAttachedVehicle->mCarData->mTechGearsCount - 1) {
        return;
    }
    if (GetActionKeyState(kActionGearReverse)) {
        command = CarVCabState::kShiftReverse;
    } else if (IsShifterWheelWithoutAuto(mAttachedVehicle->mCarData->mIsAutoGearbox)) {
        command = CarVCabState::kShiftNeutral;
    } else {
        command = CarVCabState::kShiftNone;
    }
}

// Скорость машины в осях кузова (mBoxPosMatrixInv - обратная к позе бокса).
Vector3 Viewer::GetAttachedLocalVelocity() {
    const MovingBox* const box = mAttachedVehicle->GetTask();
    return box->mBoxPosMatrixInv.TransformDir(box->mBoxVelocity);
}

// К скорости добавляется толчок, заданный в осях кузова.
void Viewer::PushAttachedVehicle(const Vector3& localImpulse) {
    MovingBox* const box   = mAttachedVehicle->GetTask();
    const Vector3 velocity = box->mBoxPosMatrix.TransformDir(localImpulse) + box->mBoxVelocity;
    box->SetV(&velocity, nullptr);
}

// К угловой скорости добавляется мировой вектор.
void Viewer::SpinAttachedVehicle(const Vector3& delta) {
    MovingBox* const box  = mAttachedVehicle->GetTask();
    const Vector3 angular = box->mBoxAngularVelocity + delta;
    box->SetIW(&angular, nullptr);
}

// Толчок "турбины": при топливе (или в режиме разработчика) списать 0.1 бака,
// развернуть выброс дыма и подтолкнуть машину.
void Viewer::FireTurbine(const Vector3& smokeDir, const Vector3& localImpulse) {
    ResponseCurve& fuel = mAttachedVehicle->mCarData->mFuelCurve;
    if (!(fuel.GetFraction() > 0.0f) && !gCodeDevMode) {
        return;
    }
    fuel.SetFractionClamped(static_cast<float>(fuel.GetFraction() - 0.1));
    mSmokeEmitDir       = smokeDir;
    mSmokeEmitStartTime = static_cast<float>(GetGameTickCount());
    PushAttachedVehicle(localImpulse);
}

// Подъём/спуск "турбиной": машине без игрока - ниже 10 м над нулём мира,
// иначе - ниже 5 м над дорогой своей комнаты.
int32 Viewer::IsTurbineHeightAllowed(int32 speedAllowed, const Vector3& pos) {
    if (mAttachedVehicle->mPlayerId == gPlayersPool.end()) {
        return speedAllowed && !(pos.z >= 10.0f);
    }
    const RoomId room = GetRoomIdByName(mAttachedVehicle->GetTaskBlock()->mName);
    if (room == RoomId()) {
        return 0;
    }
    const PositionId roadPos = GetPositionIdInRoomF(room, pos);
    // NaN в mT считается пустой позицией
    if (roadPos.Equals(PositionId())) {
        return 0;
    }
    const Vector3 road = GetCoordinatesByPosId(roadPos);
    return speedAllowed && !((double)pos.z - road.z >= 5.0f);
}

// Ctrl+1..4: толчки вперёд, назад, вверх и вниз.
void Viewer::ProcessTurbineKeys() {
    if (IsCtrlKeyDown('1')) {
        ReleaseKey('1');
        if (!(GetAttachedLocalVelocity().y >= 30.0f)) {
            FireTurbine(-gWorldFront, gWorldFront * 10.0f);
        }
    }
    if (IsCtrlKeyDown('2')) {
        ReleaseKey('2');
        if (GetAttachedLocalVelocity().y > -30.0f) {
            FireTurbine(gWorldFront, -gWorldFront * 10.0f);
        }
    }
    if (IsCtrlKeyDown('3')) {
        ReleaseKey('3');
        const float upSpeed = GetAttachedLocalVelocity().z;
        const Vector3 pos   = mAttachedVehicle->GetTaskPosMatrix().pos;
        if (gCodeDevMode || IsTurbineHeightAllowed(!(upSpeed >= 15.0f), pos)) {
            FireTurbine(-gWorldUp, (gWorldFront * 0.1f + gWorldUp) * 10.0f);
        }
    }
    if (IsCtrlKeyDown('4')) {
        ReleaseKey('4');
        const float upSpeed = GetAttachedLocalVelocity().z;
        const Vector3 pos   = mAttachedVehicle->GetTaskPosMatrix().pos;
        if (gCodeDevMode || IsTurbineHeightAllowed(upSpeed > -15.0f, pos)) {
            FireTurbine(gWorldUp, gWorldUp * -10.0f);
        }
    }
}

// Клавиши режима разработчика.
void Viewer::ProcessDevKeys() {
    if (IsCtrlKeyDown('6')) {
        ReleaseKey('6');
        if (GetAttachedLocalVelocity().x > -50.0f) {
            PushAttachedVehicle(-gWorldRight * 10.0f);
        }
    }
    if (IsCtrlKeyDown('7')) {
        ReleaseKey('7');
        if (!(GetAttachedLocalVelocity().x >= 50.0f)) {
            PushAttachedVehicle(gWorldRight * 10.0f);
        }
    }
    if (IsKeyDown('F')) {
        mAttachedVehicle->mCarData->mFuelCurve.SetFractionClamped(1.0f);
    }
    if (IsKeyDown(kKeyPlus) && !gConfBolvanShow && IsKeyDown(kKeyCtrl)) {
        gConfBolvanShow = 2;
    }
    if (IsKeyDown(kKeyMinus)) {
        if (!gConfTraceRoad && IsKeyDown(kKeyShift) && !IsKeyDown(kKeyCtrl)) {
            gConfTraceRoad = 2;
        }
        if (!gConfTraceVeh && IsKeyDown(kKeyCtrl) && !IsKeyDown(kKeyShift)) {
            gConfTraceVeh = 2;
        }
    }
    if (IsKeyDown('E')) {
        if (IsKeyDown(kKeyCtrl)) {
            SpinAttachedVehicle(gWorldFront * 3.0f);
        }
        if (IsKeyDown('E') && IsKeyDown(kKeyShift)) {
            SpinAttachedVehicle(-(gWorldFront * 3.0f));
        }
    }
    if (IsKeyDown('R')) {
        if (IsKeyDown(kKeyCtrl)) {
            SpinAttachedVehicle(gWorldUp * 4.0f);
        }
        if (IsKeyDown('R') && IsKeyDown(kKeyShift)) {
            SpinAttachedVehicle(-(gWorldUp * 4.0f));
        }
    }
    if (IsKeyDown('W')) {
        if (IsKeyDown(kKeyCtrl)) {
            SpinAttachedVehicle(gWorldRight + gWorldRight);
        }
        if (IsKeyDown('W') && IsKeyDown(kKeyShift)) {
            SpinAttachedVehicle(-(gWorldRight + gWorldRight));
        }
    }
}

// Поставить машину в позу, погасив скорости (Ctrl+8 / Ctrl+9).
void Viewer::PlaceAttachedVehicle(Matrix& pose) {
    mAttachedVehicle->PlaceAtPose(mAttachedVehicle->GetTaskBlock(), &pose, 0);
    if (mAttachedVehicle->mCarData && mAttachedVehicle->GetTowRole() != Vehicle::kTowTractor) {
        mAttachedVehicle->DistributePoseNoCarData(mAttachedVehicle->GetTaskBlock(), &pose);
    }
    mAttachedVehicle->SetVelocity(&gZeroVector);
    mAttachedVehicle->SetAngularVelocity(&gZeroVector);
}

// Клавиши полного режима разработчика.
void Viewer::ProcessDevExtraKeys() {
    gCodeDevMode = 1;
    if (IsCtrlKeyDown('G')) {
        gShowGuilty      = gShowGuilty == 0;
        gRoadViewEnabled = gShowGuilty;
    }
    if (IsCtrlKeyDown('P')) {
        DumpVehicleStatesLog();
    }
    if (IsCtrlKeyDown('J')) {
        gVehicleEnvFlags |= kVehicleEnvProcessing;
    }
    if (IsCtrlKeyDown('K')) {
        gVehicleEnvFlags &= ~kVehicleEnvProcessing;
    }
    if (IsCtrlKeyDown('0')) {
        mAttachedVehicle->mCarData->ToggleVehinState();
    }
    if (IsCtrlKeyDown('8')) {
        ReleaseKey('8');
        mAttachedVehicle->mCarData->mSaddleOverload = 1;
        mAttachedVehicle->GetTask()->DropOnGround(0);
        Matrix pose = mAttachedVehicle->GetTaskPosMatrix();
        pose.pos += gWorldUp * 0.05f;
        PlaceAttachedVehicle(pose);
    }
    if (IsCtrlKeyDown('9')) {
        ReleaseKey('9');
        mAttachedVehicle->mCarData->mSaddleOverload = 1;
        const Matrix current                        = mAttachedVehicle->GetTaskPosMatrix();
        Matrix pose                                 = Matrix::RotationX(-1.5707964f) * current;
        PlaceAttachedVehicle(pose);
    }
    // Клавиши 7/8/9 здесь без Ctrl, и сброшенная выше клавиша уже не срабатывает
    if (mDebugCopter && mDebugCopter->mCopter) {
        if (IsKeyDown('7')) {
            static_cast<VehicleCopterData*>(mDebugCopter->mCopter)->SetBehaviourState(VehicleCopterData::kCopterHover);
        }
        if (IsKeyDown('8') && static_cast<VehicleCopterData*>(mDebugCopter->mCopter)->mBehaviourState != VehicleCopterData::kCopterChase) {
            static_cast<VehicleCopterData*>(mDebugCopter->mCopter)->StartChase(mAttachedVehicle);
        }
        if (IsKeyDown('9') && static_cast<VehicleCopterData*>(mDebugCopter->mCopter)->mBehaviourState != VehicleCopterData::kCopterAttack) {
            static_cast<VehicleCopterData*>(mDebugCopter->mCopter)->StartAttack(mAttachedVehicle);
        }
    }
    if (IsCtrlKeyDown('I')) {
        if (mAttachedVehicle->GetTowRole() == Vehicle::kTowTractor) {
            Trailer* const trailer = static_cast<Tractor*>(gViewerInstance->mAttachedVehicle)->mTrailer;
            if (trailer) {
                trailer->mFire.IgniteWithFlame();
            } else {
                mAttachedVehicle->mFire.IgniteWithFlame();
            }
        } else {
            CreateTankBlowTask(mAttachedVehicle, VehicleTankBlowCallback);
        }
    }
}
