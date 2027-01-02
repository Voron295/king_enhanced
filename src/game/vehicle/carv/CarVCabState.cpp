#include "game/vehicle/carv/CarVCabState.h"

#include "core/GameClock.h"
#include "game/vehicle/VehicleGlobals.h"
#include "math/EngineAxes.h"

// 0x4EB800
CarVCabState::CarVCabState()
    : mUseRoadTrace(gWheelRoadTraceOption) {
    for (int i = 0; i < 5; ++i) {
        mExtForcePoints[i].x = gWorldUp.x * -2.5f;
        mExtForcePoints[i].y = gWorldUp.y * -2.5f;
        mExtForcePoints[i].z = gWorldUp.z * -2.5f;
    }
    Reset();
}

// 0x4EBB30 - int16-флаги "ввод не с клавиатуры" cab-состояния.
void CarVCabState::SetInputFlags(int a, int b) {
    if (a) {
        mAnalogPedals = 1;
    } else {
        mAnalogPedals = 0;
    }
    if (b) {
        mAnalogSteering = 1;
    } else {
        mAnalogSteering = 0;
    }
}

// 0x4EBB70 - добавить внешнюю силу (макс 5). При переполнении вернуть 0; иначе
// записать силу/демпфирующую силу/точку в слот mExtForceCount и инкрементировать
// счётчик. Возврат - индекс записанного слота (до инкремента).
int CarVCabState::AddExtForce(const Vector3& point, const Vector3& force, const Vector3& dampForce) {
    int slot = mExtForceCount;
    if (slot >= 5) {
        return 0;
    }
    mExtForces[slot]      = force;
    mExtDampForces[slot]  = dampForce;
    mExtForcePoints[slot] = point;
    mExtForceCount        = slot + 1;
    return slot;
}

// 0x4EBC00 - добавить внешний момент (макс 5).
// Сперва mExtTorques[slot], затем mExtDampTorques[slot], затем счётчик.
int CarVCabState::AddExtTorque(const Vector3& torque, const Vector3& dampTorque) {
    int slot = mExtTorqueCount;
    if (slot >= 5) {
        return 0;
    }
    mExtTorques[slot]     = torque;
    mExtDampTorques[slot] = dampTorque;
    mExtTorqueCount       = slot + 1;
    return slot;
}

// 0x4EBAA0 - сброс динамического состояния cab/эффект-трекера.
Vector3* CarVCabState::Reset() {
    mThrottleInput        = 0.0f;
    mThrottleLimit        = ThrottleLimit::Default;
    mBrakeInput           = 1.0f;
    mHandbrakeFsm         = kHandbrakeOff;
    mHandbrakeKey         = 0;
    mThrottleKey          = 0;
    mBrakeKey             = 0;
    mSteerCenterSmoothed  = 0.0f;
    mControlsResetPending = 0;
    mShiftCommand         = kShiftNone;
    double t              = GetGameTickCount();
    mSteerTimerB          = t;
    mSteerTimerA          = t;
    mSteerRightPressed    = 0;
    mSteerLeftPressed     = 0;
    mNoKbd                = 0;
    for (int i = 0; i < 5; ++i) {
        mExtForces[i] = gZeroVector;
    }
    mExtForceCount  = 0;
    mExtTorqueCount = 0;
    mStartStallCmd  = kStartStallNone;
    return &mExtForces[5];
}
