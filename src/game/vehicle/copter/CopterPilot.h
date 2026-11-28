#pragma once
#include "core/common.h"
#include "math/Matrix.h"

class MovingBox;

// Органы управления вертолёта и состояние автопилота: три оси (поворот,
// газ, подъём), крейсерская высота, цель и память об объезде препятствия.
// Мозг вертолёта пишет поля напрямую.
class CopterPilot {
public:
    int32 mPrevTurnDir {}; // прошлое направление оси
    int32 mPrevSpeedDir {};
    int32 mPrevLiftDir {};
    int32 mTurnEnabled {1}; // мозг выставляет по режиму
    int32 mSpeedEnabled {1};
    int32 mLiftEnabled {1};
    int32 mSpeedKeyPlus {}; // "клавиши" осей; кроме Reset писателей нет
    int32 mSpeedKeyMinus {};
    int32 mTurnKeyPlus {};
    int32 mTurnKeyMinus {};
    int32 mLiftKeyMinus {};
    int32 mLiftKeyPlus {};
    float mTurnDirTime {}; // время смены направления оси
    float mSpeedDirTime {};
    float mLiftDirTime {};
    int32 mTurnDir {}; // -1/0/1
    int32 mSpeedDir {};
    int32 mLiftDir {};
    float mTurn {};             // руль рыскания
    float mSpeed {};            // газ
    float mLift {};             // подъём
    int32 mCruiseHeight {120};  // высота над землёй в дециметрах
    int32 mHasGoal {};
    Vector3 mGoal {};           // цель-точка
    MovingBox* mVehicleTask {}; // задача машины-вертолёта (Vehicle+0x10);
                                //        писатель - ConstructForCopter
    int32 mRememberedTurn {};   // запомненный объезд (collision_protection)
    int32 mContactLatch {};     // защёлка контакта: VehicleFrame ставит 1 при
                                //        контакте задачи, UpdatePose снимает при малом угле
    Vector3 mRememberedObstacle {};

    // 0x5612A0; единственный вызыватель - ctor вертолёта.
    CopterPilot() = default;

    // 0x561320 - обнулить рабочую часть подобъекта.
    void Reset();

    // 0x561360 - ручные оси по "клавишам": направление -1/0/1,
    // газ и подъём плавно нарастают от момента смены направления.
    void UpdateControls();
};
