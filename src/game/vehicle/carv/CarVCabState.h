#pragma once
#include "core/common.h"
#include "math/Matrix.h"

// Состояние кабины и посадки Car_V; комментарии полей дают смещение в подобъекте и в Car_V
struct CarVCabState {
    uint8 mSeatMode {2};         // +0x00 (0x2700) - режим посадки камеры (attach: 2 или 0)
    uint8 mNoKbd {};             // +0x01 (0x2701) - ввод не с клавиатуры (AI/прямое): мгновенный руль + gSteeringTuning=2.0 (UpdateSteering); снимок -> Car_V.mPrevNoKbd; гейт clutch-cap (make_inner)
    uint8 mSteerLeftPressed {};  // +0x02 (0x2702) - нажата "руль влево" (UpdateSteering)
    uint8 mSteerRightPressed {}; // +0x03 (0x2703) - нажата "руль вправо" (UpdateSteering)
    int16 mAnalogPedals {};      // +0x04 - флаг "ввод не с клавиатуры", канал A (SetInputFlags; make_inner: !mAnalogPedals -> газ с педали)
    int16 mAnalogSteering {};    // +0x06 - флаг "ввод не с клавиатуры", канал B (SetInputFlags; UpdateSteering: гейт авто-центрирования)
    int16 mUseRoadTrace;         // +0x08 (0x2708) - флаг полной road-трассировки коллизии колеса
    float mThrottleInput {};     // +0x0C (0x270C) - педаль газа [0,1]: положительная половина оси педалей; Reset -> 0
    // Предел газа с педали по сцеплению ведущих колёс: по настройкам машины, всегда или никогда
    enum class ThrottleLimit : uint8 {
        Default,
        Grip,
        None,
    };
    ThrottleLimit mThrottleLimit {ThrottleLimit::Default};
    float mBrakeInput {1.0f}; // +0x10 (0x2710) - педаль тормоза [0,1]: отрицательная половина оси педалей; Reset -> 1.0
    int16 mThrottleKey {};    // +0x14 (0x2714) - клавиша газа, уровень 0/1/2
    int16 mBrakeKey {};       // +0x16 (0x2716) - клавиша тормоза, уровень 0/1/2; при затянутом ручнике 1
    // Значения mHandbrakeFsm; от kHandbrakeOn и выше тормоз полный и ручник затянут
    enum : int16 {
        kHandbrakeOff = 0,
        // Ручник отпущен, клавиша ещё держится
        kHandbrakeReleasing = 1,
        kHandbrakeOn        = 2,
        // Ручник затянут, клавиша ещё держится
        kHandbrakeEngaging = 3,
    };
    int16 mHandbrakeFsm {kHandbrakeOff}; // +0x18 (0x2718) - автомат ручника kHandbrake*
    int16 mHandbrakeKey {};              // +0x1A (0x271A) - клавиша ручника
    float mSteerCenterSmoothed {};       // +0x1C (0x271C) - сглаженное центральное значение авто-возврата руля (UpdateSteering; Reset -> 0)
    float mSteerRate {0.4f};             // +0x24 (0x2724) - коэф. скорости отклика руля (настройка int16(+0x184)*0.01; множитель приращения UpdateSteering)
    float mSteerDamp {0.6f};             // +0x28 (0x2728) - коэф. демпфирования авто-возврата руля [0.05..0.95] (настройка int16(+0x186)*0.01; база pow UpdateSteering)
    double mSteerTimerA {};              // +0x30 (0x2730) - таймстамп удержания руля (netDir<=0; UpdateSteering; Reset -> GetGameTickCount)
    double mSteerTimerB {};              // +0x38 (0x2738) - таймстамп удержания руля (netDir>=0; UpdateSteering; Reset -> GetGameTickCount)
    int16 mIsPlayerDriven {};            // +0x40 (0x2740) - машиной управляет локальный игрок (привязана к Viewer); гейт перегруза седла UpdateSaddleGravity, UpdateSteering, WheelSurfaceResponse
    // Значения mShiftCommand
    enum : int16 {
        kShiftNone = 0,
        kShiftUp   = 1,
        kShiftDown = -1,
        // Включить передачу: kShiftToGear + индекс передачи (CarVBase::kGear*)
        kShiftToGear  = 20,
        kShiftReverse = 20,
        kShiftNeutral = 21,
        kShiftFirst   = 22,
        // Вперёд: первая передача, если включена передача ниже неё
        kShiftDrive = 100,
    };
    int16 mShiftCommand {kShiftNone}; // +0x46 (0x2746) - Reset -> kShiftNone; make_inner: регистр команды переключения передачи; UpdateSteering сбрасывает в kShiftNone
    int16 mControlsResetPending {};   // +0x48 (0x2748) - Reset -> 0
    int16 mMaterialRecEnable {1};     // +0x4A (0x274A) - гейт записи material-record decay в IntegrateStep
    int mAbsSteerAssist {};           // +0x4C (0x274C) - доп. гейт сброса таймеров руления (UpdateSteering: с mIsPlayerDriven разрешает сброс таймеров при смене источника ввода)
    int mAbsFitted {};                // ABS с СТО: тормоз не блокирует колёса
    int mAbsTractionLimit {1};        // +0x54 (0x2754) - гейт сцепления/тормоза двигателя (make_inner: != 0 или (dword_696C6C && mIsPlayerDriven) -> обход clutch-cap)
    int mUseRoomHint {};              // +0x5C (0x275C) - флаг передачи комнаты-подсказки в ColPoint (ground-probe)
    int mConsumesFuel {};             // +0x60 (0x2760) - гейт расхода топлива/зажигания (make_inner: != 0 -> BlendCurveDown mFuelCurve)
    int mIsRealisticHandling {1};     // +0x68 (0x2768) - !arcar_ini, перезаписывает Car_V::ConstructFull
    int mSurfaceMode {};              // +0x6C (0x276C) - режим поверхности 0/1/2 (масштаб пыли/скольжения; WheelSurfaceResponse)
    int mHasEngine {1};               // +0x74 (0x2774) - гейт двигателя (make_inner: == 0 -> двигатель выключен, mEngineState=0)
    enum {
        kHitchNone         = 0,
        kHitchSaddleLoad   = 1,
        kHitchSaddleWheel  = 2,
        kHitchThrottleOnly = 4,
    };
    // +0x78 (0x2778) - режим сцепки 0/1/2/4; != kHitchNone также отключает
    // интеграцию скорости солвера (SolverIterationStep)
    int mHitchMode {kHitchNone};
    // Значения mStartStallCmd
    enum : int32 {
        kStartStallStop  = -1,
        kStartStallNone  = 0,
        kStartStallStart = 1,
    };
    int mStartStallCmd {kStartStallNone}; // +0x7C (0x277C) - make_inner: команда запуска/глушения двигателя
    int mSkipPhysicsOnce {};              // +0x80 (0x2780) - одноразовый пропуск физики кадра (RunPhysicsStep: set->clear->return 0)
    int mEffectDecayActive {};            // +0x84 (0x2784) - гейт обхода timed-effect списка в IntegrateStep
    // +0x88 (0x2788) - добавочная нагрузка, которую SetExtraAxleLoad раскладывает по
    // колёсам с индексом > 1 (делится на mWheelsCount - 2)
    float mSaddleLoad {};
    float mTrailerMass {}; // +0x8C (0x278C) - добавка к массе в знаменателе body-force ускорения
    Matrix mBodyMatrixInv; // +0x90 (0x2790) - обратная к матрице кузова из Car_V::SetMassAndBody
    // Внешние точечные силы и моменты кадра для солвера (импульс мины, сцепка
    // тягача с прицепом); до 5 в каждом кольце, зануляются в FinalizeStep.
    int mExtForceCount {};         // +0xC0 (0x27C0) - число внешних сил (AddExtForce)
    int mExtTorqueCount {};        // +0xC4 (0x27C4) - число внешних моментов (AddExtTorque)
    Vector3 mExtForcePoints[5];    // +0xC8 (0x27C8) - точки приложения сил в осях кузова
    Vector3 mExtForces[5] {};      // +0x104 (0x2804) - сила в мировых осях
    Vector3 mExtDampForces[5] {};  // +0x140 (0x2840) - демпфирующая сила; в S4 задаёт ось демпфера угловой скорости
    Vector3 mExtTorques[5] {};     // +0x17C (0x287C) - внешний момент
    Vector3 mExtDampTorques[5] {}; // +0x1B8 (0x28B8) - демпфирующий момент (ось демпфера вместе с mExtDampForces)
    // +0x1F4 (0x28F4) - скорость ветра: аэро-drag в SetupSolverState считает
    // относительную скорость (mWindVelocity - mVelocity)
    Vector3 mWindVelocity {};
    Vector3 mPuddleCorners[4][4] {}; // +0x200 (0x2900) - до 4 зон луж/грязи (по 4 угла-Vector3; WheelInPuddleZone)
    float mPuddleWidth[4] {};        // +0x2C0 - ширина зоны (Vehicle::OnShapeZone, код 31)
    int mPuddleCount {};             // +0x2D0 (0x29D0) - число зон луж
    void* mQueryOwner {};            // +0x2D4 (0x29D4) - владелец коллиз-запроса (mQueryObject, self-ignore)

    // 0x4EB800
    CarVCabState();

    // 0x4EBB30 - mAnalogPedals/mAnalogSteering = (a != 0)/(b != 0)
    void SetInputFlags(int a, int b);

    // 0x4EBB70 - добавить внешнюю силу (точка, сила, демпфирующая сила); при
    // переполнении 0, иначе индекс записанного слота
    int AddExtForce(const Vector3& point, const Vector3& force, const Vector3& dampForce);

    // 0x4EBC00 - добавить внешний момент (ёмкость 5). При переполнении тоже
    // возвращает 0, а RunCoupledTrailerPhysics использует возврат как индекс:
    // при полном кольце затирается слот 0
    int AddExtTorque(const Vector3& torque, const Vector3& dampTorque);

    // 0x4EBAA0 - сброс динамического состояния: счётчики и флаги, mBrakeInput = 1.0,
    // таймеры руля = GetGameTickCount, mExtForces и mExtForceCount. Возвращает
    // &mExtForces[5]
    Vector3* Reset();
};
