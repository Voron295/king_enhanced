#pragma once
#include "core/common.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/Filter.h"
#include "game/vehicle/carv/CarVCabState.h"
#include "game/vehicle/carv/CarVFailureTimerList.h"
#include "game/vehicle/carv/ResponseCurve.h"
#include "game/vehicle/carv/WheelContact.h"
#include "math/Matrix.h"

class BlockBase;
class BlockContainer;
class BlockRoom;
class BlockSpace;
struct CarVWearState;

// Позиция + углы Эйлера (выход CMatrix::GetPosAndRot / вход InitMatrix). 6 double.
struct dPosition {
    double x, y, z;    // 0x00/0x08/0x10 - позиция
    double rX, rY, rZ; // 0x18/0x20/0x28 - углы Эйлера
};

// Запись таблицы распада параметров машины (Car_V::mMaterialDecayTable @0x3CA0, 27 записей,
// страйд 0x14). Каждая запись хранит один int-параметр: mSource - исходное (полное) значение,
// mValue - текущее деградированное; RecordMaterialDecay пишет
// mValue = (int)(mSource * mFraction). Именованные записи - аксессоры Car_V (DriveMode/
// SteerIndex/SteerIndexCount/WheelDamageRec/DriveDamageRec).
struct MaterialDecayRec {
    int mValue;      // +0x00 - текущее (деградированное) значение параметра
    int mSource;     // +0x04 - исходное (полное) значение параметра, верхняя граница mValue
    int mLowerBound; // +0x08 - нижняя граница mValue (кламп и делитель отрицательной
                     //         ветки StepDamageLevel)
    float mFraction; // +0x0C - доля [-1,1] последней записи распада
    float mRate;     // +0x10 - шаг распада за единицу удара (ctor: 1/60, 1/90 или 0.05);
                     //         читатели - ApplyCollisionDamage и
                     //         AccumWheelDamage
};

// Car_V+0x2224 - scratch-состояние итеративного суб-шагового солвера коллизий/подвески
// (predictor). Продюсер SetupSolverState; консюмеры SolverIterationStep (импульсный
// солвер) и form_position1 (pose-коммит).
struct CarVSolverState {
    float mSuspSpringForce[8] {};  // 0x000 - per-wheel нормальная сила пружины подвески субшага (нелинейная)
    Matrix mPoseWheel0;            // 0x020 - транслятор к позиции колеса[0] (SetupSolverState)
    Matrix mInvPoseWheel0;         // 0x050 - инверсия mPoseWheel0
    Matrix mWorkingPose;           // 0x080 - рабочая поза кузова (интегрируется на месте каждый субшаг)
    Matrix mWorkingPoseScratch;    // 0x0B0 - scratch-копия mWorkingPose для MatrixMultiply
    Matrix mWorkingInvPose;        // 0x0E0 - инверсия mWorkingPose
    Vector3 mLinVelocity;          // 0x110 - линейная скорость кузова
    Vector3 mRotVelocity;          // 0x11C - угловая скорость (мир; init = mPrevRotationVelocity)
    Vector3 mWorldAngVel;          // 0x128 - угл.скорость в мире (pose * localAngVel * mAngScale)
    Vector3 mLocalAngVel;          // 0x134 - угл.скорость в локале (/mAngScale)
    Vector3 mAngVelDelta;          // 0x140 - дельта угл.скорости пред.субшага (midpoint: mLocalAngVel-0.5*mAngVelDelta)
    Vector3 mNetForce;             // 0x14C - чистая линейная сила (world) итог -> /mass -> accel
    Vector3 mNetForceSnapshot;     // 0x158 - снимок-копия mNetForce
    Vector3 mBodyForceSnapshot;    // 0x170 - снимок mBodyForceAccum (phase0), rot mIncrRotMatrix
    Vector3 mSuspForceAccum;       // 0x17C - аккумулятор нормальной силы подвески (world)
    Vector3 mFrictionForceAccum;   // 0x188 - аккумулятор силы трения/тяги (world)
    Vector3 mNetTorque;            // 0x194 - чистый момент (world) итог -> /mAngScale -> angAccel
    Vector3 mTorqueAccum;          // 0x1A0 - рабочий момент-аккумулятор (+= mTorqueSnapshot)
    Vector3 mTorqueSnapshot;       // 0x1AC - снимок момента (phase0 = Car_V.mFrameTorqueSnapshot)
    Vector3 mSuspTorqueAccum;      // 0x1D0 - момент-аккумулятор подвески
    Vector3 mFrictionTorqueAccum;  // 0x1DC - момент трения (+ аэро-момент mAeroMoment)
    Vector3 mLongTorqueAccum;      // 0x1E8 - продольный момент (повреждение/тяга)
    float mPrevVelMag {};          // 0x1F4 - |mLinVelocity| (SetupSolverState)
    float mSuspTravel[8] {};       // 0x1F8 - ход/проникновение подвески субшага
    float mPrevSuspTravel[8] {};   // 0x218 - копия mSuspTravel пред.субшага (компрессия = (cur-prev)/dt)
    Vector3 mWheelWorldPosA[8];    // 0x238 - per-wheel мировая позиция колеса A (конец сегмента пробы)
    Vector3 mWheelWorldPosB[8];    // 0x298 - per-wheel мировая позиция колеса B
    float mFrameDt {0.1f};         // 0x2F8 - dt кадра (ClampedFrameDt)
    float mIntegratedTime {0.1f};  // 0x2FC - аккумулятор интегрированного времени (+= mSubstepDtLin)
    float mSubstepDtAng {0.1f};    // 0x300 - dt субшага (угловая интеграция/нормировки)
    float mSubstepDtLin {0.1f};    // 0x304 - dt субшага (линейная интеграция/компрессия)
    float mSubstepCountF {0.1f};   // 0x308 - (float)mSubstepCount
    int mSubstepCount {1};         // 0x30C - число суб-шагов N (budget цикла)
    int mIterCounter {};           // 0x310 - счётчик итераций (1-based; ++ в конце)
    Vector3 mWheelContactPoint[8]; // 0x314 - per-wheel разрешённая точка контакта (выход ResolveWheelContactPoint)
    Vector3 mMovingZLocal;         // 0x374 - mMovingZVector в лок.кадре интегр.позы
    Vector3 mSaddleWeightForce;    // 0x3B0 - saddleMassCoeff (масса*гравитация; вклад в силу)
    Matrix mIncrRotMatrix;         // 0x3C0 - инкрементальное вращение субшага (angVel*dt; RotationAboutAxis)
    Vector3 mAeroForce;            // 0x3F0 - аэродинамическая сила (drag)
    Vector3 mAeroMoment;           // 0x3FC - аэродинамический момент
    int mSolverPhase0Result {1};   // 0x408 - результат IntegrateStep (-1/0/1; пишет вызыватель RunPhysicsStep)

    // 0x4F6D80
    CarVSolverState() = default;
};

// Базовые значения машины, снятые при настройке; система повреждений
// пересчитывает от них текущие
struct CarVDamageBase {
    float mSuspRefHeight[8] {}; // mSuspRefHeight целой подвески
    float mWheelRadius1[8] {};  // TechData.mWheelRadius1; mSuspRefHeight полностью повреждённой подвески
    int32 mGearsCount;          // m_dwGearsCount целой коробки
    float mShiftTimeManual;     // длительности переключения целой коробки
    float mShiftTimeAuto;
    float mShiftTimeNeutral;
    float mWheelBrakeForceMax[8] {}; // макс. тормозная сила колеса целой машины
};

class CarVBase {
public:
    // 0x0000..0x0007 - vptr и 4 байта добивки: выравнивание класса 8 (в нём есть double).
    // Поле на 0x04 объявлять нельзя - класс сдвинется на 8 байт. Деструктор не
    // виртуальный: vtable оригинала однослотовая.
    float mStepPrevTime;              // 0x0008 - таймстамп прошлого шага (GetGameTickCount, сек);
    float mStepElapsedTime;           // 0x000C - прошедшее время шага = GetGameTickCount - mStepPrevTime (IntegrateStep I0)
    Matrix mMatrix;                   // 0x0010 - ориентация/поза кузова (right/front/up/pos)
    Vector3 mVelocity;                // 0x0040 - целевая линейная скорость (SetVelocity: = *arg)
    Vector3 mRotationVelocity;        // 0x004C - угловая скорость в мире (SetAngularVelocity)
    Vector3 mAngVelocityLocal;        // 0x0058 - угловая скорость в локале (вход SetAngularVelocity)
    Vector3 mWheelWorldPos[8];        // 0x0064 - мировые позиции колёс (ApplyPoseMatrix)
    Vector3 m_vTopVector;             // 0x00C4 - верхний вектор седла (ProcessWheelSuspension/SetPose)
    Vector3 mMovingZVector;           // 0x00D0 - up-вектор движения (кроссится со скоростью в UpdateVelocityDerived)
    Vector3 mSteerLateralDir;         // 0x00DC - направление боковой силы руления = RotationZ(mBodySlipAngle)*mForwardVector * ratio
                                      //          (UpdateSteerResponse); нормируется как боковая ось в ClampAeroDragForces
    Vector3 mSteerAngularDir;         // 0x00E8 - угл. направление руления = mInvMatrix*(sin(steer)*ratio/mWheelbase*mMovingZVector)
                                      //          (UpdateSteerResponse); опорная ось момента в ClampAeroDragForces
    BlockBase* mPoseRoot;             // 0x00F4 - корневой блок пробы позы (ApplyPoseMatrix root = SetPose root;
                                      //          полиморфный - читается как BlockRoom* в mRoomHint)
    WheelContact mWheels[8];          // 0x00F8 - контакт/подвеска по колёсам
    int mWheelsCoplanar {};           // все 4 ребра колёс компланарны (жёсткая опора; UpdateWheelPlaneFlags)
    int mWheelEdgeCoplanar[4] {};     // компланарны ли рёбра колёс (0,2)/(0,1)/(1,3)/(2,3)
    int mTechId;                      // индекс в techData
    Matrix mPrevMatrix;               // снимок mMatrix прошлого шага (SetPose); .pos @0x8F4 = старт сегмента запроса комнаты колеса (ProbeWheelRoom)
    Matrix mInvMatrix;                // обратная матрица позы (GetInverse(mMatrix), DeriveBodyFrame)
    Matrix mPrevInvMatrix;            // снимок mInvMatrix прошлого шага (SetPose)
    Matrix mYawRotMatrix;             // yaw-вращение кузова вокруг mBodyRotPivot (IntegrateStep; RotationAboutAxis)
    Vector3 mPlanarVelocity;          // скорость, спроецированная перпендикулярно up (mZ x (v x mZ))
    Vector3 mMoveDirection;           // нормализованное направление движения; на месте равно mForwardVector
    Vector3 mPrevVelocity;            // снимок mVelocity прошлого кадра (SavePrevState)
    Vector3 mForwardVelocity;         // проекция mPlanarVelocity на mForwardVector
    Vector3 mScreenForwardLocal;      // gWorldFront в локале кузова (DeriveBodyFrame)
    Vector3 mForwardVector;           // продольная ось кузова в плоскости движения
    Vector3 mWheelHeadingSigned[8];   // per-wheel боковая ось тяги (dot с mForwardVector -> знак; DistributeWheelForces)
    Vector3 mWheelHeading[8];         // per-wheel вектор (dot с mWheelContactVelocity -> угл. скорость колеса; WheelSpinIntegrate loop1)
    Vector3 mWheelSideForceDir[8];    // per-wheel направление боковой силы = cross(mMovingZVector, +-mWheelHeadingSigned[i]),
                                      // знак по field_1A5C[i] < 0 (UpdateWheelKinematics); множитель mWheelSideForce в make_frs
    Vector3 mWheelLateralAxis[8];     // per-wheel направление, вдоль которого make_frs строит mWheelCorneringForce[i]
    Vector3 mLateralForce;            // боковая/центробежная сила (run1; =0 в ProjectVelocityAndBasis)
    Vector3 mPrevRotationVelocity;    // снимок mRotationVelocity прошлого кадра (SavePrevState)
    Vector3 mTotalBodyForce;          // суммарная сила кузова = mBodyForceAccum + saddleMassCoeff (IntegrateStep)
    Vector3 saddleMassCoeff;          // m_fMass * mGravityForce (run1; масса-взвешенная опора седла)
    Vector3 mBodyForceAccum;          // аккумулятор сил точек кабины/колёс (run1);
                                      // (mBodyForceAccum + mTractionForceAccum) / m_fMass = ускорение (run1, CalcTippingPoseMatrix airborne)
    Vector3 mTractionForceAccum;      // аккумулятор силы тяги колёс (make_frs: += mWheelCorneringForce[i]; run1)
    Vector3 mSaddleTangentForce;      // тангенциальная сила сцепки седла (UpdateSaddleGravity; обнуляется при скачке/малой скорости)
    Vector3 mDriveForceSum;           // аккумулятор силы (обнуляется в SetPose)
    Vector3 mTotalTorque;             // суммарный момент кузова (копия mBodyTorqueAccum, интегрируется; IntegrateStep)
    Vector3 mBodyTorqueAccum;         // аккумулятор (обнуляется вместе с mBodyForceAccum в run1)
    Vector3 mTractionTorqueAccum;     // аккумулятор момента тяги колёс (make_frs: += cross(mWheelLocalPos, mInvMatrix*mWheelCorneringForce))
    Vector3 mSaddleAngularForce;      // угловая сила сцепки седла (UpdateSaddleGravity; обнуляется вместе с mSaddleTangentForce)
    Vector3 mDriveTorqueSum;          // аккумулятор силы (обнуляется в SetPose)
    float mSaddleTangentCoeff;        // коэф. тангенциальной силы сцепки (UpdateSaddleGravity)
    float mSaddleAngularCoeff;        // коэф. угловой силы сцепки (UpdateSaddleGravity)
    float mWheelLoadGrip[8] {};       // per-wheel = mWheelLoad[i] * mWheelGrip[i] (UpdateWheelKinematics);
                                      // масштаб силы в make_frs
    float mWheelLoad[8] {};           // нагрузка колеса = вес * масса * 10 (ApplyPoseMatrix)
    Vector3 mGravityForce;            // гравитационная сила 9.8*(-saddleCoeff) (UpdateSaddleGravity)
    Vector3 mApparentGravity;         // опорный вектор (SnapshotPose: поворот mInvMatrix -> mApparentGravityLocal)
    Vector3 mGravResidualAlongZ;      // остаточная гравитация вдоль mMovingZVector (mApparentGravityNormal * mMovingZVector; IntegrateStep)
    float mSpeed;                     // модуль скорости прошлого кадра (= |mVelocity|)
    float mPlanarSpeed;               // |mPlanarVelocity| (длина проекции скорости)
    float mForwardSpeed {};           // скорость вдоль кузова со знаком; минус - задний ход
    float mCgSpeedFromFront;          // параметр кривой отклика (= .../cos(mBodySlipAngle));
                                      // второй аргумент Curve7 в make_frs
    float mCgSpeedFromRear;           // скорость-подобный скаляр (make_frs: mCgSpeedFromRear^2 в альт. величине тяги)
    int mWheelsCount;                 // число колёс (ApplyVelocities копирует по нему)
    float mSuspTravel[8] {};          // ход подвески по колесу (кламп [0, mSuspTravelMax])
    float mPrevSuspTravel[8] {};      // история хода подвески прошлого кадра (= mSuspTravel; SavePrevState)
    float mSuspTravelCopy[8] {};      // копия хода подвески по колесу (макс первых 4 -> mSuspTravelPeak; ProcessWheels)
    float mSuspTravelPeak;            // макс из контактов колёс (ProcessWheels; гейт UpdateMovingPlaneNormal)
    float mWheelSkidAccum[8] {};      // per-wheel: скид-аккумулятор выноса контакта вдоль нормали
                                      // (пишет WheelSurfaceResponse; ProcessWheels читает mWheelSkidAccum[i])
    float mWheelSkidVel[8] {};        // per-wheel: скорость скид-аккумулятора (WheelSurfaceResponse)
    float mWheelSpinAngle[8] {};      // per-wheel угол вращения колеса (интеграл mWheelSpinVel в WheelSpinIntegrate;
                                      // демпф-угол в WheelDamageAndDrivetrain; снимок - mCurrentWheelSpinAngle)
    float mWheelSpinVel[8] {};        // угловая скорость вращения колеса (WheelSpinIntegrate)
    double mMaterialTravelAccum;      // аккумулятор пройденной по земле дистанции
                                      // (горизонтальная, перп. mMovingZVector; двойной крест
                                      // в FinalizeStep); затухает mMaterialCurve; снимок mCurrentMaterialTravel
    float mWheelTractionForce[8] {};  // сила тяги колеса (скаляр вдоль mWheelVelocityDir; PerWheelTraction)
    Vector3 mWheelForceAccum[8];      // per-wheel вектор (=0 в ApplyPoseMatrix)
    Vector3 mMovingZLocal;            // mMovingZVector в локальных осях кузова (mInvMatrix.TransformDir; run1)
    WheelContact mWheelsSnapshot[8];  // снимок mWheels[i] при отсутствии контакта
    float mThrottlePressStartTime;    // время, когда газ был отпущен (mThrottle < 0.1)
    float mBrakePressStartTime;       // время, когда тормоз был отпущен (mBrake <= 0.001)
    float mSpawnTime;                 // время создания машины (GetGameTickCount в ctor); mTimeSinceSpawn = GetGameTickCount - mSpawnTime
    Vector3 mPrevWheelWorldPos[8];    // обнуляется при отсутствии контакта колеса
    Vector3 mWheelLocalPos[8];        // локальные позиции колёс (CalcWheelWeights, ApplyPoseMatrix)
    Vector3 mWheelContactVelocity[8]; // per-wheel вектор оси/скорости качения (dot с mWheelHeading; WheelSpinIntegrate loop1)
    Vector3 mWheelVelocityDir[8];     // направление силы тяги колеса (PerWheelTraction)
    float mWheelContactSpeed[8] {};   // скорость проскальзывания колеса (кламп 10; PerWheelTraction)
    float mWheelRollSpeed[8] {};      // опорная нагрузка/сцепление колеса (PerWheelTraction)
    int16 mWheelAirborne[8] {};       // флаг колеса на упоре (ход подвески уперся в mSuspTravelMax)
    uint8 mAirborneFlags[4] {};       // байт-флаги упора колёс: [0] все колёса, [1] колёса 0&1,
                                      // [2] колёса 0&2(&4), [3] колёса 2&3(&4&5)
    uint8 mAirborneFlags2[4] {};      // [0] колёса 1&3(&5), [1] любая из пар, [2] любое колесо,
                                      // [3] любое колесо скользит
    uint8 mAllWheelsContact {};       // AND-контакт всех колёс (AggregateContactFlags)
    uint8 mAllWheelsContactCopy {};   // копия mAllWheelsContact
    uint8 mFrontPairContact {};       // контакт передней пары (колёса 0&&1)
    uint8 mRearPairContact {};        // контакт задней пары (колёса 2&&3, при >=4 колёс)
    uint8 mLeftPairContact {};        // контакт левой пары (колёса 0&&2, при >=4)
    uint8 mRightPairContact {};       // контакт правой пары (колёса 1&&3, при >=4)
    uint8 mFrontGroupContact {};      // передняя группа: (контакт0|флаг0) && (контакт1|флаг1)
    uint8 mRearGroupContact {};       // задняя группа: (контакт2|флаг2) && (контакт3|флаг3), при >=4
    uint8 mWheelSliding[8] {};        // per-wheel байт-флаг (привод/блок; WheelSurfaceResponse; контакт колеса - AggregateContactFlags)
    int mWheelSlipFlag[8] {};         // per-wheel флаг проскальзывания (WheelSurfaceResponse)
    int mFrontGroupTimer {};          // таймер/счётчик передней группы (=0 при контакте; AggregateContactFlags)
    int mRearGroupTimer {};           // таймер/счётчик задней группы (=0 при контакте; AggregateContactFlags)
    Vector3 mBodyRotPivot;            // точка поворота кузова = серед. передней оси (mRearGroup&&!mFrontGroup, иначе 0); .z всегда зануляется (IntegrateStep)
    float mColSweepRadius;            // радиус заметаемой сферы запроса коллизии кузова
                                      // (ResolveRolloverPenetration -> ColPoint.mRadius)
    BlockRoom* mRoomHint;             // комната-подсказка для поиска комнаты колеса (ProbeWheelRoom)
    float mSteerTan;                  // tan(mSteerAngle), sentinel 100000.0f (0x47C35000) при |steer-pi/2|<=0.01 (IntegrateStep)
    float mSteerAngle;                // текущий угол поворота руля (выход CalcSteerTarget; run1)
    float mBodySlipAngle;             // угол увода руля Аккермана = atan2(tan(steer)*(mRearAxleDist/mWheelbase),1); cos() входит в mCgSpeedFromFront (UpdateSteerGeometry)
    float mFrontAvgSlip;              // средний увод передней пары 0.5*(mWheelSlipAngle[0]+[1])
    float mRearAvgSlip {};            // средний увод задней пары 0.5*(mWheelSlipAngle[2]+[3])
    float mWheelSlipAngle[8] {};      // per-wheel угол увода/скольжения (порог 0.174533; WheelSurfaceResponse)
    float mSinSteer;                  // коэф. (make_frs: гейт |.|<=0.01 для выбора отношения тяги)
    float mSinBodySlip;               // коэф. (make_frs: множитель силы тяги; отношение mSinBodySlip/mSinSteer)
    float mSinSteerMinusSlip;         // коэф. (make_frs: множитель альт. силы тяги с mCgSpeedFromRear)
    float mWheelLateralSlip[8] {};    // per-wheel боковое проскальзывание (порог 0.2; WheelSurfaceResponse)
    float mWheelLongSlip[8] {};       // per-wheel продольное проскальзывание (WheelSurfaceResponse)
    int mIsBrakeApplied {};           // тормоз нажат (mBrake > 0.1); гейт хвоста WheelSpinIntegrate
    BlockBase* mRoomBlock;            // блок комнаты машины (attach -> Viewer.mRoomBlock)
    Matrix mCameraMatrix;             // матрица (attach -> Viewer.mCameraMatrix)
    int mPrevNoKbd;                   // предыдущее mCabState.mNoKbd - детект смены источника ввода (UpdateSteering)

    // Ветка сил колеса в DistributeWheelForces: катится, тяга сильнее сцепления (буксует), тормоз
    // сильнее сцепления (заблокировано). Читает дым из-под шин
    enum WheelForceArm : uint8 {
        kWheelRolling,
        kWheelSpinning,
        kWheelLocked
    };
    WheelForceArm mWheelForceArm[8] {};

    // Значения mEngineState
    enum : int32 {
        kEngineOff      = 0,
        kEngineStarting = 1,
        kEngineRunning  = 2,
        kEngineStopping = 3,
    };
    int mEngineState;             // состояние двигателя; снимается в mCurrentEngineState
    float mEngStateTimerA;        // таймер состояния двигателя A (make_inner: таймаут работа->глохнет)
    float mEngStateTimerB;        // таймер состояния двигателя B (make_inner: перезапуск после глохнет)
    Filter mFilterEngineAccel;    // фильтр сглаживания крутящего момента mEngineTorque (make_inner LABEL_207)
    Filter mFilterEngineTach;     // фильтр сглаживания оборотов тахо (CorrectTach -> mEngineRpm)
    float mSaddleOffset;          // смещение точки седла (UpdateSaddleGravity)
    float mSuspRefHeight[8] {};   // опорная высота подвески колеса (вычитается из хода)
    float mWheelRadius1[8] {};    // TechData.mWheelRadius1; mSuspRefHeight полностью повреждённой подвески
    int mWheelDriven[8] {};       // per-wheel флаг ведущего колеса (гейт тяги; WheelSpinIntegrate #1)
    int mWheelSteered[8] {};      // per-wheel флаг выбора величины тяги (make_frs: mWheelSteered[i] ? steeredTraction : unsteeredTraction)
    int mWheelContactValid[8] {}; // пер-колёсный флаг валидности контакта для plane-fallback
    int mIsAutoGearbox;           // 1 - автоматическая коробка (настройка autgb), 0 - ручная
    int m_dwGearsCount;           // число передач (WheelDamageAndDrivetrain: от mDamageBase.mGearsCount по уровню повреждения коробки)
    // Значения mGearIndex и mTargetGear; выше kGearFirst - следующие передачи вперёд
    enum : int32 {
        kGearReverse = 0,
        kGearNeutral = 1,
        kGearFirst   = 2,
    };
    int mGearIndex;                  // индекс текущей передачи в m_aGearsData (1 = нейтраль, 0 = задний ход -
                                     // знак в WheelSpinIntegrate; setNeutralGearBox ставит 1); снимается в mCurrentGearIndex
    int mTargetGear;                 // целевая передача при переключении (make_inner auto-shift)
    int mShiftPending;               // флаг активного переключения передачи (make_inner)
    float mShiftStartTime;           // время старта переключения передачи (make_inner)
    float mShiftTimeManual;          // длительность переключения ручной коробки, с учётом повреждения
    float mShiftTimeAuto;            // длительность переключения автомата, с учётом повреждения
    float mShiftTimeNeutral;         // длительность перехода в нейтраль, с учётом повреждения
    float mStallCheckTime;           // таймер fuel-cut/охлаждения после сдвига (make_inner: сброс в 0)
    float mStallCheckDelay;          // порог таймера mStallCheckTime (make_inner: >= порог -> fuel-cut флаг)
    float m_aGearsData[14] {};       // передаточные числа передач (WheelSpinIntegrate #1: /m_aGearsData[mGearIndex])
    float mRearAxleCoeff;            // главная пара / коэф. заднего моста
    float mEngineRpm;                // текущие обороты (снимок -> mCurrentEngineRpmRaw/mCurrentEngineRpm, кламп к TachScale.x)
    float mRedlineRpm;               // опорные обороты (redline): делитель RPM*6 (WheelSpinIntegrate loop2), redline в EngineTorqueCurveEval/CorrectTach/PredictedRpmAtGear; снимок raw -> mCurrentRedlineRpm
    float mEngineDragCoeff;          // коэф. сопротивления двигателя (EngineDragEval: -(rpm*mEngineDragCoeff) - ...)
    float mShiftStartRpm {};         // снимок mEngineRpm на старте переключения передачи (make_inner: интерполяция оборотов при сдвиге)
    float mEngineTorque;             // суммарный крутящий момент двигателя (распределяется по весу колеса; DistributeWheelForces)
    float mWheelBrakeForceMax[8] {}; // per-wheel макс. тормозная сила с учётом износа (WheelDamageAndDrivetrain)
    float mTachSlipFactor;           // фактор проскальзывания тахо [0.3..1] (пишет CorrectTach)
    Vector3 mWheelBasePos[8];        // позиции колёс для распределения весов (made_fsm)
    float mWheelBaseLen[8] {};       // длина mWheelBasePos[i] (SetMassAndBody)
    float mSuspDampC[8] {};          // демпфирование пружины подвески по колесу (SolverIterationStep)
    // Значения на момент настройки машины: повреждения считаются от них
    CarVDamageBase mDamageBase {};
    // mSuspDampC[7] на момент настройки; порог компланарности ребра колёс (0,2) в IsWheelPairCoplanar
    float mCoplanarThreshEdge0;
    Vector3 mAngScale;                   // масштаб угловой скорости по осям (SetAngularVelocity, techScaleVectorI); переиспользуется как пороги рёбер (0,1)/(1,3)/(2,3) в IsWheelPairCoplanar
    Vector3 mLocalAngVelScale;           // Vector3-масштаб лок. угл. скорости (GetScaled в UpdateWheelKinematics)
    float mWheelbase;                    // делитель (make_frs: mRearAxleDist/mWheelbase при малом mSinSteer)
    float mRearAxleDist;                 // нормировочный делитель величины тяги (make_frs)
    float mSuspSpringRestLen[8] {};      // per-wheel опорное значение (усредняется *0.25 и вычитается из min-хода
                                         // угла в CalcTippingPoseMatrix grounded-центроиде)
    float mSuspTravelMax[8] {};          // максимальный ход подвески по колесу (верхний кламп mSuspTravel)
    float mSuspSpringK[8] {};            // жёсткость пружины подвески по колесу (SolverIterationStep)
    CarVFailureTimerList mFailureTimers; // планировщик случайных отказов: голова списка
                                         // узлов + обратная ссылка на эту машину (0x2000)
    Matrix mSteerRotMatrix;              // RotationAboutAxis(mMovingZVector, mSteerAngle), вход UpdateWheelKinematics (IntegrateStep/SolverIterationStep)
    Vector3 mWheelDriveForceOnGround[8]; // per-wheel проекция mWheelDriveForce на плоскость контакта
                                         // = cross(cross(mContactNormal, mWheelDriveForce), mContactNormal); аккум в mBodyForceAccum (run1)
    Vector3 mWheelDriveForce[8];         // per-wheel сила тяги/торможения (DistributeWheelForces)
    Vector3 mWheelSideForce[8];          // per-wheel сила (боковая/скольжение; DistributeWheelForces)
    Vector3 mWheelCorneringForce[8];     // per-wheel сила (DistributeWheelForces)
    Vector3 mWheelBrakeForce[8];         // per-wheel сила (продольная от повреждения/момента; DistributeWheelForces)
    Vector3 mContactCentroid;            // центроид мировых позиций контактов колёс (среднее mWheelWorldPos контактных; вход CalcTippingPoseMatrix)
    float mRideHeight;                   // скаляр смещения позы вдоль mMovingZVector (airborne-ветка CalcTippingPoseMatrix)
    CarVSolverState mSolverState;        // scratch итеративного солвера
    int mSolverPhaseCounter;             // счётчик фаз солвера (0->run1/IntegrateStep, >0->iterate, <0->finalize; пишет RunPhysicsStep)
    // Значения mVehinState (в отладочном дампе - "hi_fi")
    enum : int32 {
        kVehinStateOff = 0,
        // Один шаг run1 без итеративного солвера, полное сцепление
        kVehinStateSimple = 1,
        // Итеративный солвер; в коде не ставится
        kVehinStateSolverAlt = 2,
        // Итеративный солвер, физика размещена в позе
        kVehinStateSolver = 3,
    };
    int mVehinState;                    // состояние vehin-физики (пишут только
                                        // ResetVehinState/SetVehinState: kVehinStateOff сброс, kVehinStateSimple, kVehinStateSolverAlt/kVehinStateSolver - размещена в позе)
    float mApparentGravityNormal;       // составляющая кажущейся гравитации вдоль -mMovingZVector (ctor: |mGravityForce.z|);
                                        // делитель весов колёс и множитель авто-подруливания UpdateSteering
    float m_fMass;                      // масса машины
    float mAirPressCoeff;               // аэродинамика: прижим
    float mAirResistCoeff;              // аэродинамика: лобовое сопротивление
    float mAirSideResistCoeff;          // аэродинамика: боковое сопротивление
    float mWheelWeights[8] {};          // веса колёс (выход CalcWheelWeights)
    float mWheelGrip[8] {};             // per-wheel (=0.5; копир. в mCurrentWheelGrip - ApplyVelocities)
    float mWheelRollResistCoeff[8] {};  // per-wheel (=0.01 в ApplyPoseMatrix)
    float mAvgContactGrip;              // сумма весов контактных колёс / число контактов (ProcessWheels)
    Vector3 mAeroCenterOffset;          // локальная точка приложения аэро-силы: момент аэро =
                                        // cross(mAeroCenterOffset, dragForceLocal) в SetupSolverState (писатель не разобран)
    int mWheelDeflating[8] {};          // колесо спускает
    float mWheelDeflateStartTime[8] {}; // время начала спуска колеса (длится 2 секунды)
    CarVCabState mCabState;             // посадка/cab-состояние (0x2D8)
    float mThrottle;                    // педаль газа [0,1]: множитель момента двигателя, расход топлива
    float mBrake;                       // тормоз [0,1]: 1 при ручнике, у отцепленного прицепа и при пустом сиденье
    float mSteerInput;                  // активный угол руля (выход UpdateSteering: сглаживание/интеграция по нажатиям L/R; вход CalcSteerTarget)
    int mSteerEngaged;                  // флаг активного авто-возврата руля к центру (UpdateSteering: 1 при рулении, 0 при достижении центра)
    Matrix mCurrentMatrix;              // снимок mMatrix прошлого кадра (SnapshotPose)
    Matrix mCurrentInvMatrix;           // снимок mInvMatrix прошлого кадра
    Vector3 mCurrentVelocity;           // снимок mVelocity (ApplyVelocities)
    Vector3 mCurrentPlanarVelocity;     // снимок mPlanarVelocity
    Vector3 mCurrentForwardVelocity;    // снимок mForwardVelocity
    Vector3 mCurrentRotationVelocity;   // снимок mAngVelocityLocal (ApplyRotVelocities)
    Vector3 mCurrentWheelWorldPos[8];   // снимок мировых позиций колёс (= mWheelWorldPos)
    Vector3 mCurrentWheelBasePos[8];    // снимок позиций весов колёс (= mWheelBasePos)
    Vector3 mCurrentMovingZVector;      // снимок mMovingZVector (SnapshotFrameState)
    BlockBase* mCurrentPoseRoot {};     // снимок mPoseRoot
    WheelContact mCurrentWheels[8];     // снимок mWheels[i] прошлого кадра (SnapshotFrameState)
    Vector3 mGravityForceCopy;          // копия mGravityForce (UpdateSaddleGravity)
    float mCurrentEulerX {};            // снимок углов Эйлера позы (rX)
    float mCurrentEulerY {};            // (rY)
    float mCurrentEulerZ {};            // (rZ)
    float mCurrentSpeed {};             // снимок mSpeed
    float mCurrentPlanarSpeed {};       // снимок mPlanarSpeed
    float mCurrentForwardSpeed {};      // снимок mForwardSpeed
    double mCurrentMaterialTravel;      // снимок mMaterialTravelAccum (ApplyVelocities)
    int mCurrentWheelsCount;            // снимок mWheelsCount
    int mSaddleOverload;                // флаг перегруза седла (UpdateSaddleGravity)
    float mCurrentSuspTravel[8] {};     // снимок хода подвески (= mSuspTravel; SnapshotFrameState)
    float mCurrentSteerAngle {};        // снимок угла руля mSteerAngle (SnapshotFrameState)
    float mCurrentWheelSpinAngle[8];    // снимок mWheelSpinAngle (SnapshotFrameState)
    float mCurrentWheelSlipAngle[8];    // снимок угла увода mWheelSlipAngle (SnapshotFrameState)
    Vector3 mApparentGravityLocal;      // mInvMatrix * mApparentGravity (SnapshotPose)
    Vector3 mLocalAngAccel;             // лок.угл.ускорение = (пред.mAngVelocityLocal - mSolverState.mLocalAngVel)/ClampedFrameDt (form_position1)
    // Копии mWheelBasePos и их длин; SteerTowardPoint строит по ним вектор колёсной базы
    Vector3 mWheelBasePosSnapshot[8];   // копии mWheelBasePos
    float mWheelBaseLenSnapshot[8] {};  // копии mWheelBaseLen
    int mCurrentWheelAtLimit[8] {};     // снимок флага упора mWheelAirborne (SnapshotFrameState)
    int mCurrentAllWheelsAirborne {};   // снимок mAirborneFlags.b0 (SnapshotFrameState)
    int mCurrentAnyWheelAirborne {};    // снимок mAirborneFlags2.b2 (SnapshotFrameState)
    int mCurrentWheelContactFlag[8] {}; // снимок контакта колеса mWheelSliding (SnapshotFrameState)
    int mCurrentWheelSlipFlag[8] {};    // снимок слип-флага mWheelSlipFlag (SnapshotFrameState)
    int mCurrentIsPlayerDriven {};      // снимок mCabState.mIsPlayerDriven (SnapshotFrameState)
    float mCurrentMass {};              // снимок m_fMass (SnapshotFrameState)
    float mWheelNormalForceCoeff;       // коэф. нормальной силы колеса (material case 4/7/9; PerWheelTraction)
    Vector3 mCurrentAngScale;           // снимок mAngScale/techScaleVectorI (SnapshotFrameState)
    int mIsBraking {};                  // снимок (mBrake > 0.01): стоп-сигналы
    int mIsReversing {};                // снимок (mGearIndex == kGearReverse): фонари заднего хода
    int mEngLoadSoundFlag;              // флаг "двигатель под нагрузкой" для звука (make_inner: dt-gate + mForwardSpeed<10 + clutch>0.5)
    int mWheelSkidState[8] {};          // per-wheel состояние скид-следа (0/1/2; WheelSurfaceResponse)
    float mWheelWidth[8] {};            // per-wheel толщина колеса: [0..1] передняя, [2..7] задняя
    ColPoint mWheelProbeCache[8];       // кэш ColPoint последней пробы колеса (страйд 0xD0; ground-probe)
    float mWheelSkidAccumCopy[8] {};    // per-wheel: копия mWheelSkidAccum[i] на конец кадра (WheelSurfaceResponse)
    float mCurrentWheelGrip[8] {};      // per-wheel копия mWheelGrip (ApplyVelocities)
    float mCurrentBrake;                // снимок mBrake
    float mTimeSinceSpawn;              // таймер "только что заспавнен/сброшен" (run1 = tick-mSpawnTime; make_inner: <0.6 -> нейтраль+сцепление 0.05)
    int mCurrentGearIndex;              // снимок mGearIndex
    int mTechGearsCount;                // число передач из техданных (без учёта повреждения коробки)
    int mWheelImpulseLog[8] {};         // телеметрия величины импульса по колесу (int-from-float; SolverIterationStep)
    int mSuspOvertravelLog {};          // метрика перепробега подвески (SolverIterationStep)
    int mSubStepIndex {};               // индекс текущего суб-шага (SolverIterationStep пишет = снимок mSolverState.mIterCounter; form_position1 читает как гейт < mSubstepCount)
    enum {
        kWheelVaporNone   = 0,
        kWheelVaporNormal = 1,
        kWheelVaporStrong = 2,
    };
    // Пар из-под колёс при торможении на ходу (знак InterpCurve(mWheelSpinCurve));
    // Vehicle переносит его в флаги NetVehIn и сбрасывает
    int mWheelVaporLevel;
    Vector3 mEngineSoundEmitterA;   // мировая позиция эмиттера звука двигателя A (mMatrix*(mWheelLocalPos[0]+gWorldUp*mSuspRefHeight[0]))
    Vector3 mEngineSoundEmitterB;   // мировая позиция эмиттера звука двигателя B (колесо 1)
    int mCurrentShiftDir;           // HUD: коммит переключения (= mShiftPending при завершении сдвига)
    bool mAbsActive {};             // ABS держит колёса на последнем шаге
    float mCurrentThrottle;         // снимок mThrottle; уходит в сеть и в звук нагрузки двигателя
    float mCurrentEngineRpmRaw;     // снимок mEngineRpm без клампа
    float mCurrentEngineRpm;        // обороты, клампленные к TachScale.x
    float mCurrentRedlineRpm {};    // снимок mRedlineRpm
    float mSaddleSinkDepth {};      // глубина погружения точки седла под землю |z| (0 при обычной гравитации)
    int mSaddleLoadActive {};       // флаг активной нагрузки сцепки прицепа (UpdateSaddleGravity)
    int mIsHandbrakeOn;             // ручник затянут
    int mStuckFlag;                 // флаг застревания: комната колеса потеряна (ProbeWheelRoom)
    int mMineHitId;                 // мина под колесом: id записи ModuleRegistry (ShapeParams::mValues[0]; WheelSurfaceResponse case 8)
    Vector3 mMineImpulse;           // импульс взрыва мины (нормаль*4000 либо mValues[1], * масса); make_vehIn ещё * 25
    Vector3 mMineHitPos;            // точка взрыва мины (= точка контакта колеса)
    int mCurrentEngineState;        // снимок mEngineState
    int mTirePunctureEvent;         // в этом кадре колесо начало спускать (покрытие 13)
    int mBreakdownEvent;            // в этом кадре таймер случайных поломок поднял уровень повреждения узла
    int mPhysicsSkipLatch;          // защёлка "физика кадра пропущена" (RunPhysicsSubsteps пишет
                                    // снимок mCabState.mSkipPhysicsOnce каждый вызов; читатель не разобран)
    int mCurrentGearboxDamageLevel; // снимок GearboxDamageLevel(): 0 цела, 1 потеряна одна передача, 2 потеряны три
    int mActiveWheelsMask;          // битовая маска активных колёс (WheelDamageRec(i).mValue != 0)
    int mCurrentSteerIndex;         // снимок SteerIndex()
    // Индексы mMaterialDecayTable; для колёсных групп - база, к ней прибавляется номер колеса
    enum : int32 {
        kDecayEngine     = 0,
        kDecayDriveMode  = 1,
        kDecaySteering   = 2,
        kDecayWheels     = 3,
        kDecayDrivetrain = 11,
        // Повреждение привода колеса
        kDecayDrive = 19,
    };
    MaterialDecayRec mMaterialDecayTable[27]; // таблица распада параметров (RecordMaterialDecay); именованные записи - аксессоры GearboxDamageLevel()/SteerIndex()/SteerIndexCount()/WheelDamageRec()/DriveDamageRec()
    ResponseCurve mRotMomentumCurve;          // кривая момента вращения/инерции
    ResponseCurve mFuelCurve;                 // кривая расхода топлива
    ResponseCurve mMaterialCurve;             // кривая отклика материала (InterpCurve; mIndex @0x3F4C = индекс строки таблицы)
    ResponseCurve mBrakeDamageCurve;          // множитель эффективности тормозов по их износу (InterpCurve; WheelDamageAndDrivetrain)
    ResponseCurve mWheelSpinCurve;            // кривая эффекта вращения колёс (BlendCurveDown/InterpCurve; WheelSpinIntegrate хвост)
    ResponseCurve mTorqueScaleCurve;          // кривая-делитель момента (EngineTorqueAtRpm: scaleDen в EngineTorqueCurveEval)
    ResponseCurve mDragThrottleCurve;         // кривая газозависимого сопротивления (EngineDragAtRpm)

    // 0x4EBD90 - базовый конструктор.
    CarVBase(BlockBase* room, Matrix pose, int32 techId);
    virtual ~CarVBase() = default;

    // 0x4FF800 - mIsAutoGearbox = (value == 1); возвращает этот же bool.
    int SetAutoGearbox(int value);

    // 0x4FF820 - поставить КПП в
    // нейтраль: индекс передачи 1, снять флаг сдвига, взвести таймер и задать
    // обороты как удвоенное произведение сцепления на redline, пропустив их
    // через фильтр тахометра.
    // Обороты = удвоенное произведение сцепления на redline с одним округлением во float
    // (удвоение - сложение с собой).
    void setNeutralGearBox();

    // --- Velocity-путь физики ---

    // 0x4F1E60 - задать линейную скорость: Check_V_len (кламп-варнинг 100),
    // mVelocity = *v, UpdateVelocityDerived, ApplyVelocities. Возврат - результат
    // ApplyVelocities.
    float* SetVelocity(Vector3* v);
    // 0x4F1F80 - задать угловую скорость: mAngVelocityLocal = *v, масштаб по
    // mAngScale, поворот mMatrix -> mRotationVelocity, ApplyRotVelocities.
    void SetAngularVelocity(Vector3* v);
    // 0x4F1EB0 - близнец SetAngularVelocity, принимающий
    // мировую угловую скорость: mRotationVelocity = *w, mAngVelocityLocal =
    // (mInvMatrix * w) ./ mAngScale, ApplyRotVelocities.
    void SetWorldAngularVelocity(const Vector3* worldAngVel);
    // 0x4EED10 - нагрузка
    // на седло по направлению dir.
    float GetSemiTrailerSaddleLoad(const Vector3* dir);
    // 0x4F07B0 - зафиксировать "текущие" снимки скоростей/скорости + per-wheel
    // копия mWheelGrip -> mCurrentWheelGrip. Возврат - указатель за последней записью
    // (0 колёс -> nullptr).
    float* ApplyVelocities();
    // 0x4F0870 - mCurrentRotationVelocity = mAngVelocityLocal.
    void ApplyRotVelocities() { mCurrentRotationVelocity = mAngVelocityLocal; }
    // 0x4F05C0 - пересчёт производных скорости: модуль скорости
    // (сброс аккумуляторов при скачке > 5 или скорости < 1), проекция скорости
    // перпендикулярно up (mPlanarVelocity = mZ x (v x mZ)), нормализация в mMoveDirection.
    void UpdateVelocityDerived();

    // --- SetPose apply-математика ---

    // 0x4F0890 - пересчёт производных из mMatrix: mInvMatrix = GetInverse(mMatrix);
    // mAngVelocityLocal = (mRotationVelocity в локале) / mAngScale; mScreenForwardLocal =
    // gWorldFront, повёрнутый mMatrix; mForwardVector = mMovingZVector x
    // (mScreenForwardLocal x mMovingZVector) с нормализацией.
    void DeriveBodyFrame();

    // 0x4EF510 - распределение весов нагрузки по колёсам в
    // mWheelWeights из позиций колёс mWheelBasePos, по числу колёс (3/4/5/6 -
    // аналитические формулы, иначе N-колёсная через произведения плеч). Для
    // < 3 колёс - диагностика в err.log + формула 3-колёсной. Возврат не используется.
    float* CalcWheelWeights();

    // 0x4F0E80 - применить позу: mMatrix = *pose; mInvMatrix = GetInverse;
    // mAngVelocityLocal (rotVel в локале) / mAngScale; mPoseRoot = root;
    // CalcWheelWeights; per-wheel: мировые позиции колёс mWheelWorldPos = mMatrix *
    // mWheelLocalPos, обнуление mWheelForceAccum/EE8/F68, mWheelRollResistCoeff = 0.01, mWheelGrip =
    // 0.5, нагрузка mWheelLoad = вес * масса * 10. Возврат не используется.
    int ApplyPoseMatrix(BlockBase* root, Matrix* pose);

    // 0x4F1050 - то же, что ApplyPoseMatrix, но без пересчёта весов (CalcWheelWeights не
    // зовётся) и без записи нагрузки mWheelLoad.
    void ApplyPoseNoWeights(BlockBase* root, Matrix* pose);

    // 0x4F81C0 - принять новую позу в
    // состояние солвера. При исчерпанном бюджете итераций сперва зовёт
    // ApplyPoseNoWeights, затем mWorkingPose = pose * mInvPoseWheel0,
    // mWorkingInvPose = GetInverse(mMatrix), mWorldAngVel = mWorkingInvPose ⊗
    // mRotVelocity и mLocalAngVel = mWorldAngVel ./ mAngScale.
    void CommitPoseToSolver(BlockBase* root, Matrix* pose);

    // 0x4F2030 - проба контакта подвески по каждому колесу. m_vTopVector/
    // mMovingZVector = *axis; для каждого колеса строит верхнюю/нижнюю седловые
    // точки (позиция колеса +/- saddleCoeff*100, трансформ mMatrix), нормаль их
    // разности; при достаточной сонаправленности с axis - точка контакта =
    // пересечение отрезка с плоскостью (planePoint, axis) -> mWheels[i], локальная
    // позиция mWheelLocalPos[i] = mInvMatrix * контакт, ход подвески mSuspTravel[i] (кламп
    // [0, mSuspTravelMax[i]], флаг упора mWheelAirborne[i]); иначе колесо обнуляется и
    // копируется в mWheelsSnapshot[i]. reset != 0 - сброс per-wheel аккумуляторов.
    // Возврат = mWheelsCount. axis (a4) - осевой вектор (верх седла); planePoint
    // (a3) - точка
    // опорной плоскости; оба берутся из результата коллиз-пробы в SetPose.
    int ProcessWheelSuspension(int reset, const Vector3* planePoint, const Vector3* axis);

    // 0x4FC9A0 - сброс состояния vehin-физики (единственный вызыватель -
    // Vehicle::SetVehinMode при уходе из режима 1).
    void ResetVehinState() { mVehinState = kVehinStateOff; }
    // 0x4FC9B0 - сырой сеттер поля: физику не размещает, в отличие от SetVehinState.
    // Зовут Vehicle-слот 28, сцепка прицепа и Tractor::RunTractorTick.
    void SetVehinStateRaw(int state) { mVehinState = state; }
    // 0x4FC970 - отладочный переключатель: 1 -> 3, любое другое -> 1.
    // Единственный вызыватель - Viewer::ProcessDevExtraKeys (Ctrl+0).
    void ToggleVehinState() { mVehinState = (mVehinState == kVehinStateSimple) ? kVehinStateSolver : kVehinStateSimple; }
    // 0x4FC9C0 (единственный вызыватель - Vehicle::SetVehinMode) - установка
    // состояния: 0/1 - только поле;
    // 2/3 - разместить физику в позе pose (SetPose - проба коллизии,
    // сброс аккумуляторов, колёса) + скорости (SetVelocity/
    // SetAngularVelocity), затем поле.
    void SetVehinState(int state, BlockBase* block, Matrix* pose, Vector3* vel, Vector3* angVel);
    // 0x4FCA40 - сменить vehin-состояние: 0 - только поле;
    // 1..3 при отличии от текущего - поле, затем SetPose(2), SetVelocity,
    // SetAngularVelocity; прочие значения игнорируются.
    void ChangeVehinState(int32 state, BlockBase* root, Matrix* pose, Vector3* vel, Vector3* angVel);

    // 0x4F0A80 - зафиксировать снимок позы+колёс на следующий кадр: копии
    // mMatrix->mCurrentMatrix / mInvMatrix->mCurrentInvMatrix / mPoseRoot->mCurrentPoseRoot,
    // углы Эйлера pose->mCurrentEulerX/3320/3324, mApparentGravityLocal = mInvMatrix * mApparentGravity,
    // снимки мировых позиций колёс (mCurrentWheelWorldPos=mWheelWorldPos) и позиций весов
    // (mCurrentWheelBasePos=mWheelBasePos), снимки КПП-полей (обороты кламп к TachScale.x) +
    // битовая маска активных колёс mActiveWheelsMask. Возврат не используется.
    int SnapshotPose(dPosition* pose);

    // 0x4F0CB0 - реортонормализация позы: разложить mMatrix в позицию+углы
    // (Matrix::GetPosAndRot), пересобрать чистую ортонормальную (FromPosAndRot),
    // затем SnapshotPose. Возврат = SnapshotPose.
    int ReorthonormalizePose();

    // 0x5067E0 - компланарна ли пара колёс ребра edge (0..3): оба имеют контакт,
    // нормали сонаправлены (dot > 0.999) и расстояние вне плоскости < порога.
    // Рёбра quad: 0=(0,2), 1=(0,1), 2=(1,3), 3=(2,3). Ловушка: дист-проверка
    // ребра 0 берёт нормаль колеса b (не a, как рёбра 1-3); пороги рёбер 1-3
    // переиспользуют mAngScale.x/y/z. < 4 колёс -> тривиально 1.
    int IsWheelPairCoplanar(int edge);

    // 0x506AF0 - пересчёт флагов компланарности 4 рёбер (mWheelEdgeCoplanar) +
    // агрегат mWheelsCoplanar (все 4 ребра). Возврат = mWheelsCoplanar (игнор).
    int UpdateWheelPlaneFlags();

    // 0x5062A0 - нормаль опорной (движущейся) плоскости mMovingZVector: среднее
    // нормалей 4 треугольников контактов колёс (комбинации 012/013/023/123 под
    // флагами контакта, нормализация + сумма). Только при 4 колёсах; иначе и в
    // ранних выходах копирует m_vTopVector. requireContacts - требовать валидные контакты
    // (зовётся с 1). Возврат Vector3* вызывателями игнорируется.
    Vector3* UpdateMovingPlaneNormal(int requireContacts);

    // 0x5049C0 - гравитация + перенос нагрузки на седло прицепа. Ищет колесо со
    // сцепкой (дескриптор mStoredHit.mHitShapeParams: type==1, subtype 7/4); если
    // сцепки нет или точка седла над землёй (world-z >= 0) - обычная гравитация
    // 9.8*(-saddleCoeff) в mGravityForce/mGravityForceCopy. Иначе (сцепка + седло погружено)
    // - демпфированная гравитация (1 - clamp(|z|*0.5)*0.8) + тангенц/угловые силы
    // (mSaddleTangentForce/CD8) по скорости. Возврат int игнорируется.
    int UpdateSaddleGravity();

    // 0x503A30 - поиск комнаты для точки пробы колеса. Строит запрос-отрезок
    // [mPrevMatrix.pos -> worldPt], гоняет ProcessColPoint (flags 0) по комнате-подсказке
    // mRoomHint: при геометрическом попадании worldPt перезаписывается точкой
    // контакта (возврат 0), иначе возвращает комнату/подсказку (возврат 1). При
    // "комната найдена, но mRoomBlock пуст" - взводит флаг застревания mStuckFlag.
    // Единственный вызыватель - ядро ProcessWheels.
    int ProbeWheelRoom(Vector3* worldPt, BlockRoom** outRoom);

    // 0x503B50 - синтез контакта из плоскости валидных колёс (plane-fallback,
    // когда прямая проба не дала попадания). Усредняет позиции/нормали колёс с
    // валидным контактом (mWheelContactValid[i] и mHasContact) в опорную плоскость, берёт
    // ColPoint первого валидного колеса как шаблон (или identity) и пересекает его
    // сегмент запроса с плоскостью -> mHitPoint/mHitNormal в out. Возврат 0 (нет
    // валидных колёс) / 1 (синтезирован результат). Единственный вызыватель -
    // ядро ProcessWheels.
    int PlaneFallbackColPoint(ColPoint* out);

    // 0x503590 - пер-колёсная тяга/сила по material-id поверхности. Считает
    // скалярную силу mWheelTractionForce[wheelIdx] по типу материала (hit->mHitShapeParams+4
    // либо materialOverride, switch 1..13) и масштабирует направлением
    // mWheelVelocityDir[wheelIdx] в аккумулятор mWheelForceAccum[wheelIdx] (+ анти-компонент по
    // записи WheelDamageRec(wheelIdx) при mSuspRefHeight > 0).
    // Вызыватели: ядро ProcessWheels и SolverIterationStep.
    void PerWheelTraction(ColPoint* hit, int wheelIdx, int materialOverride);

    // 0x502810 - отклик поверхности/материала под колесом: по дескриптору
    // формы контакта (ColPoint::mHitShapeParams) выбирает материал, детектит зоны
    // луж (WheelInPuddleZone -> material 13), обновляет per-wheel скид-аккумуляторы
    // (mWheelSkidAccum/E5C) и состояние скид-следа (mWheelSkidState), при подходящем материале
    // (мина) добавляет внешнюю силу (AddExtForce), масштабирует коэффициент сцепления
    // (mWheelGrip) по кривой отклика (InterpCurve). Возврат - эффективный material-id
    // (13 при попадании в лужу, иначе sp[1]). Зовёт только ProbeWheelGround.
    int WheelSurfaceResponse(ColPoint* hit, int wheelIdx);

    // 0x503EC0 - ядро пробы земли под колесом. Строит седловый отрезок пробы вдоль
    // ориентации кузова (saddleCoeff*mMatrix), расширяет его 1..3 раза (по скорости
    // и dt), пробует коллизию (plane-fallback / ProcessColPoint / road+obj трасса),
    // при попадании пишет контакт в mWheels[wheelIdx] (+кэш mWheelProbeCache[wheelIdx]),
    // а при queryOnly==0 - разносит пятно контакта по толщине колеса вдоль gWorldRight,
    // вызывает surface-эффекты WheelSurfaceResponse (отдаёт material-id)
    // и PerWheelTraction. Возврат: 2 - вне мира, 1 - контакт, 0 - нет контакта.
    // Вызыватели: ProcessWheels и ResolveWheelContacts.
    int ProbeWheelGround(int queryOnly, Vector3* worldPt, BlockContainer* root, int wheelIdx);

    // 0x504DC0 - оркестратор пробы земли по всем колёсам. Для каждого
    // колеса строит седловую точку (mWheelBasePos[i] - saddleCoeff*mSuspRefHeight[i]),
    // переводит в мир матрицей позы -> ProbeWheelGround; при контакте копит
    // контактную позицию/нормаль (m_vTopVector += нормаль), нагрузку колеса и ход
    // подвески (кламп [0, mSuspTravelMax[i]], флаг упора mWheelAirborne[i]), при промахе -
    // "дальнюю" позицию. mStuckFlag (застревание) -> ранний return 0. Пост-цикл:
    // mSuspTravelPeak = макс хода первых 4 колёс; нормализация m_vTopVector (или =saddleCoeff
    // если контактов нет); UpdateSaddleGravity/UpdateWheelPlaneFlags; упакованные
    // флаги осей mAirborneFlags/19B8 (по count==6 vs иначе); UpdateMovingPlaneNormal(1).
    // Возврат = число колёс в контакте. Вызыватели SetPose / IntegrateStep.
    int ProcessWheels_();

    // 0x5055C0 - разрешение контакта колёс с землёй для заданной позы (вход
    // CalcTippingPoseMatrix). Считает обратную матрицу позы,
    // выбирает крайнюю по продольной оси (mWheelBasePos.y) пару колёс для дорогой
    // пробы ProbeWheelGround (остальным колёсам копирует ближайший результат +
    // проецирует контакт на его плоскость), затем per-wheel коммитит контакт:
    // ход подвески mSuspTravel (кламп [0, mSuspTravelMax]), нагрузку mWheelLoad =
    // |нормаль.z|*масса/N*9.8, нормаль опоры m_vTopVector += нормаль, центроид
    // mContactCentroid += позиция; при промахе - "дальняя" позиция. mWheelProbeCache
    // застревание не проверяется (в отличие от ProcessWheels). Пост-цикл: mSuspTravelPeak
    // = макс хода первых 4 колёс; нормализация m_vTopVector + усреднение центроида/
    // mAvgContactGrip (или m_vTopVector=saddleCoeff при 0 контактов); компланарность рёбер
    // 1&3 (IsWheelPairCoplanar) + mWheelsCoplanar; упакованные байт-флаги осей
    // mAirborneFlags (спец-ветка при 3 колёсах и mTechId полуприцепа);
    // UpdateMovingPlaneNormal(0). Возврат = число колёс в контакте. Вызыватели
    // run1 и SettlePoseOnGround.
    int ResolveWheelContacts(Matrix* pose);

    // 0x4FCAA0 - корректирующая матрица позы кузова "укладки" (body-sway, по результату
    // ResolveWheelContacts). Гейт по
    // mAirborneFlags.b0: если !=0 - out = текущая mMatrix (без коррекции). Иначе две ветки:
    //  * AIRBORNE (mAirborneFlags2.b2==0 либо mSuspTravelPeak < 1.0): демпфер свободной
    //    ориентации - разложить mMatrix (GetPosAndRot), сместить углы pitch/roll к
    //    целевым (из аккумулированных сил (mBodyForceAccum+mTractionForceAccum)/масса + правого вектора)
    //    экспоненциальным демпфером pow(0.5, dt*10), yaw = -atan2(mScreenForwardLocal.x/.y);
    //    позиция = проекция pos на плоскость (mContactCentroid, mMovingZVector) + смещение
    //    вдоль mMovingZVector; FromPosAndRot.
    //  * GROUNDED: усреднить центроид базы колёс (mWheelBasePos[i] - опорная высота *
    //    gWorldUp), выбрать ребро/угол/тройку контакта (диспатч по байт-флагам осей
    //    mAirborneFlags.b1/b2/b3, mAirborneFlags2.b0 и mWheelAirborne[0..3]) - его нормаль-серединка
    //    и ось поворота (mForwardVector/крест/±трансформ) -> повернуть mMatrix вокруг оси
    //    (RotationAboutAxis через центроид) на угол ~clampMax*dt*PI, сдвинуть позу;
    //    побочно при mSpeed<10 правит mVelocity = mPrevVelocity + смещение.
    // Вызыватели run1 / RunPhysicsStep / SettlePoseOnGround.
    Matrix* CalcTippingPoseMatrix(Matrix* out);

    // 0x4F12D0 - установка позы физики с коллиз-пробой.
    // Сбрасывает аккумуляторы сил; пробует коллизию по седловому отрезку вокруг
    // pose.pos с расширением бокса v^3+1 (v=1..3) через ProbeCollisionSegment; при
    // попадании (mode==2) строит поправочный поворот (RotationAboutAxis вокруг
    // cross(inv*hitNormal, saddleCoeff)), домножает позу и сдвигает её позицию к
    // точке контакта; применяет позу (ApplyPoseMatrix), сохраняет снимки
    // mMatrix/mInvMatrix (mPrevMatrix/mPrevInvMatrix), гоняет ProcessWheelSuspension по
    // плоскости контакта + ProcessWheels_ (mode 1/2). При промахе - применяет позу
    // как есть + подвеска по седловой оси. Хвост: DeriveBodyFrame + возврат
    // ReorthonormalizePose.
    int SetPose(int mode, BlockBase* root, Matrix* pose);

    // 0x4F1830 - близнец SetPose для сцепленного
    // полуприцепа: уложить машину в заданную позу с опорой на землю.
    // Снимает состояние прошлого кадра (SavePrevState), обнуляет четыре силовых
    // аккумулятора седла, ищет землю тем же расширяющимся отрезком v^3+1 (v=1..3)
    // через ProbeCollisionSegment. При попадании: поднимает позу на глубину
    // подвески вдоль нормали контакта, доворачивает её вокруг cross(gWorldUp,
    // нормаль_в_локале_позы), применяет (ApplyPoseMatrix + DeriveBodyFrame),
    // прогоняет подвеску и контакты колёс, агрегирует "любое колесо на упоре"
    // (mAirborneFlags2[2]) и укладывает кузов через CalcTippingPoseMatrix ->
    // ResolveRoomForBoxSegment -> ApplyPoseMatrix. При промахе всех трёх проб -
    // применяет позу как есть + подвеска по седловой оси. Хвост общий:
    // DeriveBodyFrame, ReorthonormalizePose, реортонормализация mMatrix через
    // разложение в углы Эйлера (GetPosAndRot -> FromPosAndRot) и SnapshotFrameState.
    // Третий аргумент не используется.
    void SettlePoseOnGround(BlockBase* root, Matrix* pose, Vector3* unusedArg);

    // 0x4EE5D0 - принять новые массу, матрицу кузова и тензор
    // инерции и пересчитать всё производное: mLocalAngVelScale, обратную матрицу в
    // mCabState, позиции колёс mWheelBasePos (из techData.mRs через обратную
    // матрицу) с их длинами и снимками, mWheelLocalPos (сдвиг на 0.4 вдоль
    // gWorldUp), mRearAxleDist, mRideHeight, снимки массы/масштаба,
    // CalcWheelWeights, saddleMassCoeff и per-wheel жёсткости подвески.
    void SetMassAndBody(float mass, const Matrix* bodyMatrix, const Vector3* inertia);

    // 0x4EEA10 - настроить опорную точку последнего колеса.
    // Всё тело под гейтом mCabState.mHitchMode == kHitchSaddleWheel. quick != 0 - только
    // перенести z из mWheelBasePos[0]; quick == 0 - пересчитать точку из
    // techData.mTopSaddle через mCabState.mBodyMatrixInv, положить z =
    // mWheelBasePos[0].z + 0.9 и скопировать в mWheelBasePos[последнее].
    void SetupSaddleWheel(int32 quick);

    // 0x4EEB80 - перераспределить нагрузку по колёсам с учётом
    // добавочной нагрузки: CalcWheelWeights, saddleMassCoeff, затем тот же
    // per-wheel пересчёт жёсткостей, что в хвосте SetMassAndBody, но у колёс с
    // индексом > 1 к весу прибавляется load/(mWheelsCount-2).
    void SetExtraAxleLoad(float load);

    // 0x4EEB60 - режим 1 седла: нагрузка полуприцепа
    // раскладывается по колёсам тягача
    void SetSaddleAxleLoadMode(float load);
    // 0x4EE990 - режим 2 седла: седельное колесо добавляется к
    // колёсам техники
    void SetupSaddleWheelMode();
    // 0x4F1210 - при перегрузе седла выпрямить кузов (из углов
    // позы остаётся только rx) и попробовать снять перегруз. 1 - перегруза не было
    int32 LevelPoseForCoupling();
    // 0x4F7F90 - принять локальную угловую скорость солвера:
    // mWorldAngVel = local .* mAngScale, mRotVelocity - поворот mWorldAngVel
    // рабочей позой
    void SetSolverLocalAngVel(float x, float y, float z);

    // 0x4EECB0 - снять седельное состояние при расцепке: обнулить добавочную нагрузку
    // mCabState.mSaddleLoad, отменить режим, который поставила сцепка
    // (mCabState.mHitchMode: kHitchSaddleLoad - разложенная по колёсам нагрузка,
    // kHitchSaddleWheel - седельное колесо, kHitchThrottleOnly - только газ), обнулить сам
    // режим и вернуть mCabState.mBodyMatrixInv в единичную.
    void ResetHitchState();

    // --- Per-frame интегратор run1 - leaf-хелперы ---

    // 0x4F0090 - предикат опрокидывания/крутого продольного уклона: dot(gWorldUp,
    // z-компоненты осей кузова) НЕ >= 0.17 (кузов завален набок; NaN тоже "да")
    // или |front.z| > 0.94. Возврат int.
    int IsRollingOver();
    // 0x4F00E0 - снять перегруз седла, если машина не
    // опрокидывается: mSaddleOverload = 0, mCabState.mControlsResetPending = 1, возврат 1;
    // при перегрузе и опрокидывании - 0.
    int32 TryReleaseSaddleOverload();

    // 0x4F0120 - целевой угол руля по дискретному индексу SteerIndex() относительно
    // числа позиций SteerIndexCount(): центр/крайние позиции дают +/-gSteerLimit*0.5,
    // промежуточные - смешение текущего угла mSteerInput с шагом +/-gSteerLimit*0.2
    // (кламп +/-gSteerLimit); индекс 0 -> плавно к нулю (gSteerLimit*mSteerInput).
    // Возврат - угол руля (потребляет run1).
    double CalcSteerTarget();

    // 0x4F04E0 - сохранить состояние прошлого кадра в теневые слоты: mPrevMatrix =
    // mMatrix, mPrevInvMatrix = mInvMatrix, mRoomHint = mPoseRoot (raw root), mPrevVelocity =
    // mVelocity, mPrevRotationVelocity = mRotationVelocity; по колёсам mWheelsSnapshot[i] =
    // mWheels[i], mPrevWheelWorldPos[i] = mWheelWorldPos[i], mPrevSuspTravel[i] = mSuspTravel[i]. Возврат
    // this (вызыватели игнорируют).
    CarVBase* SavePrevState();

    // 0x4F0D70 - пост-интеграция: DeriveBodyFrame + UpdateVelocityDerived, затем по
    // колёсам: колесо без контакта -> ход подвески mSuspTravel[i] = максимум mSuspTravelMax[i],
    // флаг упора mWheelAirborne[i] = 1; агрегирует упакованные байт-флаги осей (все/любое
    // упёрты -> mAirborneFlags.b0 / mAirborneFlags2.b2, передняя/задняя пара -> mAirborneFlags.b1/b3).
    // Возврат = передняя пара упёрта (0/1).
    int PostIntegrateWheelFlags();

    // 0x4F2520 - агрегация булевых флагов контакта колёс (mWheelSliding[i]) по группам
    // и парам осей: AND/OR всех колёс (mAllWheelsContact / mAirborneFlags2.BYTE3), передняя/задняя/
    // левая/правая пары (mFrontPairContact/BF/C0/C1), передняя/задняя группы с учётом слип-
    // флагов mWheelAirborne (mFrontGroupContact/C3); сбрасывает таймеры групп mFrontGroupTimer/19F8 при
    // контакте. Возврат = задняя группа в контакте (mRearGroupContact).
    int AggregateContactFlags();

    // 0x4F6C00 - снимок состояния кадра в теневые слоты
    // перед следующей интеграцией: масса/mAngScale/руль/mMovingZVector, снимки поз
    // (SnapshotPose) и скоростей (ApplyVelocities/ApplyRotVelocities), по колёсам -
    // ход подвески/углы увода/контакт/слип/WheelData, флаги осей и предикаты
    // (mBrake > 0.01, mGearIndex == 0). Возврат = mGearIndex (нейтраль;
    // вызыватели игнорируют).
    int SnapshotFrameState(dPosition* pose);

    // --- Per-frame интегратор run1 - средние CLEAN-LEAF ---

    // 0x4EFCA0 - проекция движения на плоскость + пересборка базиса кузова (тормоз-
    // ветка run1): проецирует mVelocity на mMovingZVector, mRotationVelocity -
    // перпендикулярно (двойной крест); обнуляет силовой аккумулятор mLateralForce,
    // per-wheel флаги mWheelSliding/19D4, флаги осей mAirborneFlags; пересобирает mScreenForwardLocal
    // (gWorldFront в локале), m_vRightVector, mPlanarVelocity/mMoveDirection (перп-скорость),
    // mForwardSpeed/mForwardVelocity (проекция на правый), mApparentGravity = mGravityForce. Возврат
    // игнорируется.
    int ProjectVelocityAndBasis();

    // 0x5019C0 - смешивание опорной высоты подвески по состоянию повреждения колеса
    // (WheelDamageRec(i) mValue/mSource: целое/полу/сломано -> mSuspRefHeight[i] из mDamageBase (mSuspRefHeight / mWheelRadius1)
    // через табличный синус демпф-угла mWheelSpinAngle) + расчёт тормозной силы mWheelBrakeForceMax
    // (InterpCurve(mBrakeDamageCurve) * mDamageBase.mWheelBrakeForceMax, x0.2 при повреждении привода DriveDamageRec(i)) +
    // число передач и длительности переключения по уровню повреждения коробки
    // GearboxDamageLevel() (0/1/2) от mDamageBase (x1/x2/x5). Возврат игнорируется.
    int WheelDamageAndDrivetrain();

    // 0x4F3680 ("Car_V:run2") - интеграция вращения колёс. loop1: угловая скорость
    // mWheelSpinVel[i] = -(mWheelHeading[i]·mWheelContactVelocity[i] / mSuspRefHeight[i] * dt), кламп |.|<=8pi,
    // свёртка WrapAnglePi; для колёс на упоре (mWheelAirborne[i]!=0) - либо тяга ведущего
    // (mWheelDriven[i] && mGearIndex!=1: dt*mEngineRpm/m_aGearsData[mGearIndex]), либо
    // затухание (pow(0.9,dt*10)*mWheelSpinVel[i]). Между циклами - torque-распределение
    // DistributeWheelForces. loop2: для проскальзывающих колёс (mWheelSlipFlag[i]!=0)
    // тормозной момент RPM*6/mRedlineRpm/mSuspRefHeight[i]; интеграл угла mWheelSpinAngle[i] +=
    // mWheelSpinVel[i], всё через WrapAnglePi. Хвост: эффект вращения в кривые mBrakeDamageCurve/
    // mWheelSpinCurve (BlendCurveDown) по гейту mIsBrakeApplied.
    void WheelSpinIntegrate();

    // 0x4F3090 - распределение крутящего момента/сил тяги по колёсам. Пишет
    // mIsBrakeApplied (двигатель активен = mBrake > 0.1). Цикл A: обнуление
    // per-wheel сил mWheelDriveForce/21B4 + mWheelSlipFlag. Цикл B: вес привода drivenWeightSum =
    // 0.01 + сумма mWheelGrip[i]*mWheelLoad[i] по ведущим (mWheelDriven[i]) колёсам
    // с контактом (mWheelAirborne[i]==0). Цикл C (для колёс с контактом): доля тяги
    // drivenShare = вес*mEngineTorque/drivenWeightSum, момент повреждения torqueMag =
    // sign(mWheelLongSlip[i])*mWheelBrakeForceMax[i]*mBrake (знак ещё по направлению
    // mWheelVelocityDir отн. mMatrix.front); распределение в 4 вектора сил mWheelDriveForce/
    // 20F4/2154/21B4 по осям mWheelHeadingSigned/mWheelHeading/mWheelVelocityDir (ветки по |drivenShare|
    // vs |torqueMag|, скольжение mWheelContactSpeed/mForwardSpeed). Возврат = сумма вкладов
    // (потребляет WheelSpinIntegrate). Две ветки читают неинициализированные локали
    // (CVector::Scale). Вызыватели WheelSpinIntegrate, SolverIterationStep.
    float DistributeWheelForces();

    // Колесо скользит: снос с углом увода больше 10 градусов или проскальзывание привода и тормоза.
    // Одно условие для следа на дороге и дыма из-под шин
    bool IsWheelSkidding(int32 w) const;

    // 0x4F4FF0 (make_frs) - первичный расчёт сил трения колёс. Аргумент wheelLoadAbs -
    // источник нагрузок колёс (Car_V+0xD20 mWheelLoad от IntegrateStep / предиктор-
    // состояние от SolverIterationStep). Цикл 1: боковая сила mWheelSideForce[i] =
    // f * mWheelSideForceDir[i], где f = TireLateralFrictionCurve(|mWheelSlipAngle[i]|, |mCgSpeedFromFront|)
    // * mWheelLoadGrip[i] (гейт колеса на упоре mWheelAirborne -> f=0; Ловушка: 0*NaN=NaN, гейт
    // от NaN в mWheelSideForceDir не защищает - терминус NaN-цепочки при перевороте). Цикл 2:
    // friction-circle кламп величины тяги к mWheelLoadGrip[i] (по mWheelSteered[i] выбор steeredTraction/unsteeredTraction).
    // Цикл 3: продольная сила тяги mWheelCorneringForce[i] вдоль mWheelLateralAxis[i]; аккумуляция mTractionForceAccum
    // (сила) + mTractionTorqueAccum (момент cross(mWheelLocalPos, mInvMatrix*mWheelCorneringForce)); Check_V
    // "make_frs#2" по mWheelSideForce[i] (порог m_fMass*1000). Возврат = AggregateContactFlags.
    // Вызыватели IntegrateStep, SolverIterationStep.
    int MakeFrictionForces(float* wheelLoadAbs);

    // 0x4F2700 - producer per-wheel кинематических векторов (mWheelHeadingSigned,
    // mWheelHeading, mWheelSideForceDir, mWheelLateralAxis, mWheelContactVelocity, mWheelVelocityDir, mWheelContactSpeed,
    // mWheelRollSpeed, mWheelSlipAngle, mWheelLateralSlip, mWheelLongSlip, mWheelLoadGrip).
    // Аргументы - матрицы/векторы позы: extMatrix внешняя матрица (только для не-управляемых
    // помеченных колёс при mVehinState>1), pose=mMatrix, invPose=mInvMatrix, planarVel=mPlanarVelocity,
    // rotVel=mRotationVelocity, fwdSpeed=mForwardSpeed (по значению), fwdVector=mForwardVector (фасад
    // 0x4F26C0 передаёт их из this). две ветки: mVehinState>1 (размещение/reset - через
    // контактные нормали колёс, серия cross + asin угла увода) и mVehinState<=1 (обычная
    // езда - оси из mForwardVector напрямую). Возврат игнорируется вызывателями.
    // Вызыватели: фасад <- run1/IntegrateStep, прямой <- SolverIterationStep.
    int UpdateWheelKinematics(Matrix* extMatrix, Matrix* pose, Matrix* invPose, Vector3* planarVel, Vector3* rotVel, float fwdSpeed, Vector3* fwdVector);
    // 0x4F26C0 - тонкий фасад: UpdateWheelKinematics с матрицами/векторами this.
    int UpdateWheelKinematicsFacade(Matrix* extMatrix);

    // --- leaf-хелперы суб-шагового IntegrateStep ---

    // 0x4F01F0 - геометрия руления Аккермана: mBodySlipAngle = atan2(tan(mSteerAngle)*
    // (mRearAxleDist/mWheelbase), 1); синусы руля/увода/разности -> mSinSteer/54/58 (вход make_frs).
    void UpdateSteerGeometry();
    // 0x4F0240 - отклик руления: моменты увода mCgSpeedFromFront/DD0 = cos(steer)*DotD(mWheelContactVelocity/AA4)
    // колёс 0/2, делённые на cos(slip) (или *1000 при cos<=0.001); mSteerLateralDir =
    // RotationZ(slip)*mForwardVector * min-abs отношение;
    // mSteerAngularDir = mInvMatrix*(sin(steer)*ratio/mWheelbase * mMovingZVector). Возврат игнор.
    void UpdateSteerResponse();
    // 0x4F04A0 / - средний угол увода передней/задней пары колёс -> mFrontAvgSlip/
    // mRearAvgSlip.
    double FrontAvgSlip();
    double RearAvgSlip();
    // 0x4F3980 - сумма сил/моментов подвески по колёсам в 2 аккумулятора (сила forceOut,
    // момент torqueOut). Две ветки по mCabState.mIsRealisticHandling: с ним - из mWheelForceAccum/
    // mWheelSideForce/mWheelBrakeForce с плечом mWheelLocalPos[i]; без - те же поля со сдвигом,
    // второй проход по mWheelSideForce с делением на gTireLateralGripScale². Только контактные
    // колёса (mWheelAirborne[i]==0). Без сравнений (нет NaN-полярностей). Возврат игнор.
    void SumSuspensionForces(Vector3* forceOut, Vector3* torqueOut);
    // 0x501830 - запись распада материала: mMaterialDecayTable[idx].mValue =
    // (int)(mSource * frac), .mFraction = frac. Гейт mCabState.mMaterialRecEnable +
    // idx in [0,26] + frac in [0,1]. Возврат игнор.
    void RecordMaterialDecay(uint32 idx, float frac);
    // Расходчики бюджета ремонта/повреждения записи mMaterialDecayTable[index]:
    // положительный *budget чинит, отрицательный ломает.
    // 0x501C20 - возврат 1: бюджет израсходован полностью.
    int32 RepairDecayRecord(int32 index, float* budget, float weight);
    // 0x501EC0 - откат на одну ступень уровня; возврат 1:
    // ступень пройдена, бюджет ещё есть. Индекс не проверяется.
    int32 RepairDecayStep(int32 index, float* budget, float weight);

    // Доли износа Car_V в снимке износа машины
    // 0x501540
    void GetStateSnapshot(CarVWearState* out) const;
    // 0x5016C0
    void SetStateSnapshot(const CarVWearState* state);
    // 0x5017C0 - "новая машина": распад и дистанция 0, доли кривых 1.0f
    static void ResetStateSnapshot(CarVWearState* out);

    // 0x501900 - шаг деградации параметра mMaterialDecayTable[idx] на единицу.
    // Гейт mCabState.mMaterialRecEnable + знаковый idx в [0, 26]. Знак текущего
    // mValue выбирает ветку: >= 0 - вверх (+1, кламп сверху mSource, доля
    // v/mSource), < 0 - вниз (-1, кламп снизу field_C, доля v/field_C, а при
    // field_C == 0 - mFraction = 0).
    // Деление на mSource без проверки на 0 (-> inf/NaN в mFraction); ветка "вниз"
    // нормируется на нижнюю границу, а не на mSource.
    void StepDamageLevel(int idx);

    // 0x5018A0 - задать параметру mMaterialDecayTable[idx] значение val.
    // Те же гейты, плюс val обязан лежать в [mLowerBound, mSource] (иначе no-op).
    // mFraction = val/mSource - тоже без проверки нуля.
    void SetDamageLevel(int idx, int val);

    // 0x5010A0 - повреждение машины от удара. hitLocal -
    // точка контакта в осях кузова, dir - направление импульса в мире (ещё НЕ
    // нормированное), impulse - его величина. Гейты входа:
    // mCabState.mMaterialRecEnable, impulse >= 2 и |hit.y| >= hit.z либо
    // |hit.x| >= hit.z. Тело делает три вещи: (1) по каждому колесу копит
    // повреждение колеса/привода через AccumWheelDamage с весом
    // (impulse-1)*0.5/(d2+0.5) * выравниванием импульса по оси кузова;
    // (2) при mCabState.mIsPlayerDriven и близком сильном ударе снизу разыгрывает
    // порчу руля (запись 2) - StepDamageLevel/SetDamageLevel(+-1);
    // (3) по знаку |hit.x| против hit.y*0.36 выбирает одну из двух веток
    // деградации кузова (записи 0 и 1) - "лобовая" ветка ещё роняет кривую
    // момента mRotMomentumCurve.
    // Единственный вызыватель - Vehicle::ApplyImpulse.
    void ApplyCollisionDamage(const Vector3* hitLocal, const Vector3* dir, float impulse);

    // 0x4EBC70 - разыграть случайный отказ вида kind (0 - колесо 3+rand%2,
    // 1 - запись 0, 2 - привод DriveMode (запись 1), 3 - запись 19+rand%колёс).
    // Возврат: 1 - отказ применён (был вызван StepDamageLevel), 2 - параметр уже
    // на пределе, 0 - неизвестный вид. case 3 делит на mWheelsCount без проверки на 0.
    // Значения kind TriggerRandomFailure
    enum : int32 {
        kFailureWheel     = 0,
        kFailureEngine    = 1,
        kFailureDriveMode = 2,
        kFailureDrive     = 3,
    };
    int TriggerRandomFailure(int kind);

    // Именованные записи таблицы mMaterialDecayTable:
    int GearboxDamageLevel() const { return mMaterialDecayTable[kDecayDriveMode].mValue; } // режим привода 0/1/2 (WheelDamageAndDrivetrain); снимается в mCurrentGearboxDamageLevel
    int SteerIndex() const { return mMaterialDecayTable[kDecaySteering].mValue; }          // дискретный индекс руля (CalcSteerTarget); снимается в mCurrentSteerIndex
    int SteerIndexCount() const { return mMaterialDecayTable[kDecaySteering].mSource; }    // число позиций дискретного индекса руля (CalcSteerTarget)
    // Доля ресурса записи режима привода. Возврат шире поля: панель F3 считает
    // `1.0 - доля` в double.
    double DriveModeDecayFraction() const { return mMaterialDecayTable[kDecayDriveMode].mFraction; }
    const MaterialDecayRec& WheelDamageRec(int wheel) const { // повреждение колеса (mValue==mSource целое; 2/1 - степени повреждения)
        return mMaterialDecayTable[kDecayWheels + wheel];
    }
    const MaterialDecayRec& DriveDamageRec(int wheel) const { // повреждение привода (mValue != 0 - демпфирование силы)
        return mMaterialDecayTable[kDecayDrive + wheel];
    }
    // 0x4EF6B0 - сброс движения у near-stop (ClampAeroDragForces): зануляет velocity-регион,
    // mMoveDirection = mForwardVector, mApparentGravity = mGravityForce. Проекция читает
    // уже занулённый mPlanarVelocity и даёт 0. Возврат игнор.
    void ResetNearStopMotion();
    // 0x4EF850 - пересборка базиса при малом вращении (анти-спин; зеркало ProjectVelocityAndBasis).
    // Гейт mVehinState: mRotationVelocity = mMatrix * (mAngVelocityLocal .* mAngScale) [.z=0] или 0;
    // mPrevRotationVelocity снимок; зануление аккумуляторов; mScreenForwardLocal/mForwardVector/
    // mPlanarVelocity/mMoveDirection/mForwardVelocity как в ProjectVelocityAndBasis. Возврат игнор.
    void UpdateAntiSpinBasis();
    // 0x4F41A0 - кламп аэро-сил: раскладывает силу торможения dragForce и момент dragTorque на
    // базис по mPlanarVelocity(linVel)/угл.вектору и клампит, чтобы не развернуть скорость/угл.
    // скорость за dt; при |linVel|=0 и mass²*0.1 > |mDriveForceSum|² - зануляет движение (near-stop).
    // Гейт mAirborneFlags. Возврат игнор.
    void ClampAeroDragForces(Vector3* dragForce, Vector3* dragTorque, Vector3* linVel, const Vector3& angVel, float dt);

    // Движок/КПП: final-drive геттеры.
    // 0x4FF1E0 - предсказанный RPM двигателя для передачи gear (гейт нейтрали gear==1 и
    // отсутствия ведущих контактных колёс -> 0). RPM = mForwardSpeed / средний радиус колеса
    // (mSaddleOffset по ведущим mWheelDriven контактным mWheelAirborne==0 колёсам) *
    // m_aGearsData[gear] / (2*pi); floor = mRedlineRpm*0.05.
    double PredictedRpmAtGear(int gear);
    // Ни одно ведущее колесо не касается земли (по mWheelAirborne).
    bool DrivenWheelsAirborne() const;
    // 0x4FF600 - драйвтрейн-сила для передачи gear = TechDriveForce(mTechId, x, gear).
    double DriveForceAtGear(float x, int gear);
    // 0x4FF5E0 - то же для текущей передачи mGearIndex.
    double DriveForceCurGear(float x);
    // 0x4FF620 - как DriveForceAtGear, но аргумент gear игнорируется: берётся mGearIndex.
    double DriveForceAtGearArg(float x, int gearUnused);
    // 0x4FF5C0 - текущая передача через лишний слой DriveForceAtGearArg (= DriveForceCurGear).
    double DriveForceCurGear2(float x);
    // 0x4FF6A0 - сумма mWheelLoad[i]*mWheelGrip[i] по ведущим контактным колёсам.
    double SumDrivenWheelGrip();

    // Движок/КПП: цепочка крутящего момента. Мат. листья EngineTorqueCurveEval /
    // EngineDragEval / ClampedLerp - file-static.
    // 0x4FF4F0 - крутящий момент двигателя для оборотов rpm: EngineTorqueCurveEval(rpm, mRedlineRpm,
    // InterpCurve(mRotMomentumCurve), InterpCurve(mTorqueScaleCurve)).
    double EngineTorqueAtRpm(float rpm);
    // 0x4FF470 - момент сопротивления/торможения двигателя для rpm: EngineDragEval(rpm, mEngineDragCoeff,
    // InterpCurve(mDragThrottleCurve), mBrake).
    double EngineDragAtRpm(float rpm);
    // 0x4FF530 - момент двигателя для текущих оборотов = EngineTorqueAtRpm(mEngineRpm).
    double EngineTorqueCurRpm();
    // 0x4FF540 - момент на колесе: лерп сопротивление<->момент по сцеплению clutch:
    // ClampedLerp(mTechId[игнор], EngineTorqueAtRpm(rpm), EngineDragAtRpm(rpm), clutch).
    double EngineTorqueBlended(float rpm, float clutch);
    // 0x4FF590 - отношение сопротивления к чистому моменту: -(B/(A-B)), A=EngineTorqueAtRpm(rpm),
    // B=EngineDragAtRpm(rpm). При A == B - деление на ноль (NaN).
    double EngineDragTorqueRatio(float rpm);
    // 0x4FF6F0 - коэффициент ограничения сцепления (clutch cap) в [0, 0.9] по балансу drive-силы,
    // проскальзывания и сцепления ведущих колёс.
    double ClutchCapRatio();
    // 0x4FF2A0 - коррекция тахометра: целевые обороты по режиму (нейтраль/проскальзывание/газ) ->
    // mFilterEngineTach.AddVal -> mEngineRpm. VOID.
    void CorrectTach(float* target);

    // 0x4FF890 - per-frame обновление двигателя/КПП: газ (mBrake) и сцепление
    // (mThrottle) из ввода cab; автопереключение передач (сравнение предсказанных драйв-сил
    // по кандидат-передачам, регистр команды mCabState.mShiftCommand); стейт-машина двигателя
    // (mEngineState старт/работа/глохнет) через кривую зажигания mFuelCurve; фильтры оборотов/момента;
    // 2 позиции эмиттеров звука двигателя.
    // Зовётся только из steering-tick UpdateSteering.
    void make_inner_EngineGearboxUpdate();

    // 0x5008E0 ("steering-tick") - per-substep обновление руля: сброс таймеров
    // при смене источника ввода; коэф. сглаживания по mCabState.mSteerDamp; авто-возврат к
    // центру (mCabState.mSteerCenterSmoothed -> mSteerInput) или интеграция угла по нажатиям L/R
    // (mCabState.mSteerLeftPressed/mSteerRightPressed, подтяжка от сцепки/скорости/gSteeringTuning);
    // снимки угла+таймеров по направлению; FSM руления mCabState.mSteerFsm; затем
    // make_inner_EngineGearboxUpdate + сброс попадания мины. Зовут IntegrateStep / run1.
    void UpdateSteering();

    // Техдата-скорости для AI-вождения Car_V::run.
    // 0x4FF670 - опорная максимальная скорость машины: BestGearTopSpeed(mTechId, m_fMass, ...)
    // с выброшенными out'ами.
    double RefSpeed();
    // 0x4FF640 - GearTopSpeed(mTechId, gear, m_fMass) с выброшенными оборотами.
    // Единственный вызыватель - Viewer::UpdateHudGauges.
    double GearTopSpeedAt(int32 gear);
    // 0x4F2FF0 - доля доступного сцепления в [0, 1]: mVehinState==1 -> 1.0; иначе min по колёсам
    // (гейт mWheelAirborne[i]==0) из |mWheelLoad*mWheelGrip*mWheelLongSlip| / mWheelBrakeForceMax
    // (кламп 1).
    double TractionRatio();
    // 0x4D7540 - поза кузова mMatrix по значению.
    Matrix GetPose();

    // Руление AI.
    // 0x4D7560 - команда руления AI: v = clamp(angle*4/pi, +-1); лимитер по скорости
    // при mCabState.mAbsSteerAssist==0 && mCurrentPlanarSpeed >= 10: в полосе [10, 0.7*RefSpeed) -
    // v *= 1 - (speed-10)*0.5/(0.7*RefSpeed-10) (RefSpeed зовётся дважды), выше полосы -
    // v *= 0.5; в обоих случаях кламп +-0.4 (NaN -> -0.4); знак-флип при
    // !(mCurrentForwardSpeed >= 0) -> mCabState.mSteerCenterSmoothed.
    void SetAiSteerCommand(double angle);

    // 0x4FDD10 (главный per-frame интегратор физики, ~4.7KB, 17 фаз) - аккумулятор
    // сил -> интегратор скорости/позы -> коллизия/укладка -> снимки. Единственный
    // вызыватель - RunPhysicsStep. Возврат int вызывателем игнорируется.
    int run1();

    // 0x4F68F0 - финализатор физического суб-шага: реортонормировка mMatrix
    // (разложение в позицию+углы Эйлера и пересборка, как ReorthonormalizePose, но pose
    // переиспользуется для снимка), определение комнаты вдоль пройденного отрезка
    // (ProbeSegmentForRoom -> mPoseRoot), накопление горизонтальной дистанции кадра для
    // затухания mMaterialCurve, PostIntegrateWheelFlags + SnapshotFrameState, ветка
    // опрокидывания (сброс хода подвески к максимуму) / сброс колец внешних сил.
    // Возврат void (оба сайта вызова игнорируют). Единственный вызыватель -
    // RunPhysicsStep.
    void FinalizeStep();

    // 0x4FC940 - диспетчер итерации импульсного солвера по mVehinState:
    // 2 -> SolverIterationStep(0), 3 -> SolverIterationStep(1), иначе 0. Возврат =
    // результат солвера/0. Единственный вызыватель - RunPhysicsStep (>0-ветка).
    int SolverIterationDispatch();

    // 0x4F7410 - продюсер mSolverState (predictor-состояние итеративного суб-шагового
    // солвера). Строит опорные позы от снимка предыдущего кадра (translator к колесу[0], инверсии,
    // рабочая поза кузова), переносит скорости (mPrevVelocity/mPrevRotationVelocity), считает число
    // суб-шагов N = floor(dt*33.333)+1 (либо floor(dt*100)+1 при (сцепка && mass<2500) || surfaceMode)
    // и dt суб-шага, инициализирует силовые/моментные аккумуляторы, аэродинамическую силу/момент
    // (quadratic drag по относительной скорости ветра, блендинг лобового/бокового сопротивления по
    // выравниванию с mForwardVector). multiSubstep!=0 (из RunPhysicsStep) -> обычный многосуб-шаговый режим;
    // multiSubstep==0 (из ctor) -> один суб-шаг (N=1, dt суб-шага = полный dt, кроме rigid-случаев упора колёс).
    void SetupSolverState(int multiSubstep);

    // 0x4FB500 - pose-коммит физического суб-шага (debug-строка "_Car_V::form_position1").
    // Фаза 1 (mSubStepIndex < mSubstepCount): инкрементальное вращение midAngVel*dt (RotationAboutAxis) +
    // трансляция mLinVelocity*dt -> mWorkingPose = incrRot*workingScratch*transM, пересчёт
    // mMovingZLocal/mWorldAngVel/mLocalAngVel. Фаза 2 (skipOrientDamper==0, мёртвая - вызыватель шлёт 1): демпфер
    // ориентации (GetPosAndRot -> WrapAnglePi(yaw)+acos(pitch)-демпфер pow(0.5,dt*10) -> FromPosAndRot).
    // Фаза 3 (всегда): коммит mVelocity=mLinVelocity, mMatrix=mWorkingPose*mPoseWheel0, mInvMatrix,
    // mLocalAngAccel=(mAngVelocityLocal-mLocalAngVel)/dt, mAngVelocityLocal/mRotationVelocity, per-wheel
    // (mSuspTravel, mWheelWorldPos=mPoseWheel0*mWheelContactPoint, mWheelLoad, mWheelWeights).
    // Возврат int = mWheelsCount, игнорится вызывателем.
    // Единственный вызыватель - RunPhysicsStep (<0-ветка).
    int form_position1(int skipOrientDamper);

    // 0x506B70 - разрешение проникновения при перевороте/перегрузке (rollover-recovery).
    // Зовётся из IntegrateStep, когда IsRollingOver() -> mSaddleOverload=1 -> сюда -> return -1.
    // Заметает сегмент [mMatrix.pos .. +(mMatrix.pos-mPrevMatrix.pos)] сферой mColSweepRadius по
    // комнате-подсказке mRoomHint (ProcessColPoint flags=6, слот 13); при геом. попадании до 3 раз
    // отражает движение вдоль поверхности (скольжение (n x d) x n + push-out 0.25*iter*len*n), иначе
    // фиксирует новую позицию и корректирует mPrevMatrix.pos. Возврат 0 (abort,
    // поза сброшена в prev) / 1 (resolved), вызывателем игнорируется.
    int ResolveRolloverPenetration();

    // 0x4F58B0 (~4KB, sibling run1) - суб-шаговый интегратор-предиктор физики: тик списка
    // затухающих эффектов + распад материала колёс, аккумулятор сил/моментов колёс+подвески+аэро,
    // интеграл линейной/угловой скорости, одна интеграция ориентации (без коллизии run1). Возврат
    // int: -1 (перегрузка/переворот -> ResolveRolloverPenetration), 0 (SetupSolverState потом), 1 (ок).
    // Единственный вызыватель - RunPhysicsStep (фаза 0 суб-шага vehin 2/3).
    int IntegrateStep();

    // --- Аксессоры mSolverState: единственный доступ внешнего кода
    // (RunCoupledTrailerPhysics, UnTangleSemiTrailer, Vehicle::make_new_Pos) к
    // scratch-состоянию солвера ---

    // 0x4F7EA0 - mSolverState.mLinVelocity = (x,y,z); аргументы копируются побитово.
    void SetSolverLinVelocity(float x, float y, float z) {
        mSolverState.mLinVelocity.x = x;
        mSolverState.mLinVelocity.y = y;
        mSolverState.mLinVelocity.z = z;
    }

    // 0x4F7EC0 - mSolverState.mRotVelocity = (x,y,z) плюс
    // две производные величины. Тело в Car_V.cpp: там FP-порядок сложений.
    void SetSolverRotVelocity(float x, float y, float z);

    // 0x4F8060 - out = mSolverState.mLinVelocity, возврат out.
    Vector3* GetSolverLinVelocity(Vector3* out) {
        *out = mSolverState.mLinVelocity;
        return out;
    }

    // 0x4F8090 - out = mSolverState.mLocalAngVel, возврат out.
    Vector3* GetSolverLocalAngVel(Vector3* out) {
        *out = mSolverState.mLocalAngVel;
        return out;
    }

    // 0x4F80C0 - out = mSolverState.mRotVelocity, возврат out.
    Vector3* GetSolverRotVelocity(Vector3* out) {
        *out = mSolverState.mRotVelocity;
        return out;
    }

    // 0x4F80F0 - out = mWorkingPose * mPoseWheel0
    Matrix* GetSolverWheel0Pose(Matrix* out) {
        *out = mSolverState.mWorkingPose * mSolverState.mPoseWheel0;
        return out;
    }

    // 0x4F8120 - out = mInvPoseWheel0 * mWorkingInvPose.
    Matrix* GetSolverWheel0InvPose(Matrix* out) {
        *out = mSolverState.mInvPoseWheel0 * mSolverState.mWorkingInvPose;
        return out;
    }

    // 0x4F8150 - out = mSolverState.mNetForceSnapshot.
    Vector3* GetSolverNetForce(Vector3* out) {
        *out = mSolverState.mNetForceSnapshot;
        return out;
    }

    // 0x4F8180 - out = mSolverState.mNetTorque.
    Vector3* GetSolverNetTorque(Vector3* out) {
        *out = mSolverState.mNetTorque;
        return out;
    }

    // 0x4F81B0
    float GetSolverSubstepDtAng() const { return mSolverState.mSubstepDtAng; }

    // 0x4FABB0 - интегратор скорости суб-шагового солвера коллизий (консюмер mSolverState).
    // Интегрирует линейную (mLinVelocity += linAccel*mSubstepDtLin, с near-stop снапом к mMovingZVector
    // при малой планарной скорости < mFrameDt*5 + активном двигателе + сброшенном флаге плоскости) и
    // угловую (mWorldAngVel += (angAccel*mSubstepDtAng).*mAngScale) скорость предиктора; выводит
    // mLocalAngVel = mWorldAngVel/mAngScale, дельту mAngVelDelta = new-old и
    // mRotVelocity = mWorkingPose.TransformDir(mWorldAngVel). Пишет mPlanarSpeed.
    void IntegrateSolverVelocity(const Vector3* linAccel, const Vector3* angAccel);

    // 0x4FBE60 - геометрия контакта колеса для импульсного солвера. Проецирует базовую
    // позицию колеса mWheelBasePos[wheel] в мир матрицей pose (cpWorld) + нисходящее направление
    // пробы probeDir, строит опорную нормаль плоскости clipDir (сегмент невырожден ->
    // cross(cross(seg,snapNormal),seg); вырожден -> усреднённая контактная нормаль + смещение
    // точки контакта), пересекает пробу с плоскостью и клампит точку к сегменту [segA..segB] с
    // fallback-нормалью (snapNormal при выходе за segB, curNormal за segA); вырожденная clipDir ->
    // рёберный клип к вершинам сегмента, нормаль = (snapNormal+curNormal)/2. Выход outPoint/outNormal.
    // Возврат BOOL (в разрешённых ветках = dot(probeDir,outNormal)<0, иначе 1).
    // Единственный вызыватель - SolverIterationStep.
    int ResolveWheelContactPoint(Vector3* outPoint, Vector3* outNormal, const Matrix* pose, const Vector3* segA, const Vector3* segB, int wheel);

    // 0x4F82F0 (~10.4KB) - одна итерация импульсного суб-шагового солвера
    // (потребитель mSolverState; зовётся из SolverIterationDispatch, пока
    // mIterCounter <= mSubstepCount). Фазы: S0 (только с 2-й итерации) - полный
    // refresh сил: кинематика колёс/руления, трение (MakeFrictionForces по
    // fabs-нагрузкам либо прямым), тяга (DistributeWheelForces/PerWheelTraction),
    // подвеска+аэро (SumSuspensionForces/ClampAeroDragForces), суммирование в
    // mBodyForceAccum/mBodyTorqueAccum + снимки в солвер; S1 - интеграция инкрементального
    // поворота/трансляции mWorkingPose (midpoint angVel, как form_position1 Ф1);
    // S2 per-wheel - контакт (ResolveWheelContactPoint), нелинейная пружина
    // 1-exp2(-x^2*log2e), демпфер по скорости сжатия/отбоя, при глубоком
    // проникании - выталкивание позы + импульс PerformSmoothCollision + лог
    // mWheelImpulseLog/mSuspOvertravelLog; S3 - аккумуляция нормальных/фрикционных
    // сил (фрикционная ветвь мертва: множитель-локаль всегда 0); S4 - внешние
    // силы/моменты (демпфер угл.скорости вдоль оси демпфирующих сил); S5 - сборка моментов
    // с двухступенчатым гейтом разворота; S6 - интеграция скоростей
    // (IntegrateSolverVelocity) при !mHitchMode. Возврат int:
    // 1 пока итерации в бюджете (++mIterCounter <= mSubstepCount), иначе 0.
    // Аргумент placementMode (0/1 от диспетчера) телом НЕ используется (сверено).
    // Единственный вызыватель - SolverIterationDispatch.
    int SolverIterationStep(int placementMode);

    // 0x4FEFB0 - диспетчер одного вызова физики по стейт-машине mSolverPhaseCounter.
    // Гейт mCabState.mSkipPhysicsOnce (сброс + return 0). Обычная езда (!gSubstepSolverEnabled
    // или mVehinState <= 1): run1() + счётчик 0. Суб-шаговый режим (vehin 2/3): фаза 0 ->
    // IntegrateStep -> mSolverState.mSolverPhase0Result (-1: return 0, счётчик не растёт -
    // следующий вызов повторит; >0: SetupSolverState(1)); счётчик > 0 -> при phase0Result
    // SolverIterationDispatch (успех: ++счётчик; отказ: счётчик = -1, return -1 - цикл
    // продолжается, следующий вызов финализирует), при phase0Result == 0 - укладка позы без
    // итераций (mLocalAngAccel = 0, CalcTippingPoseMatrix -> mMatrix/mInvMatrix, rotVel в
    // локаль / mAngScale, CalcWheelWeights, нагрузки колёс, FinalizeStep); счётчик < 0 ->
    // form_position1(1) + FinalizeStep + счётчик 0. Возврат int: != 0 - продолжать цикл
    // суб-шагов, 0 - шаг кадра завершён.
    int RunPhysicsStep();

    // 0x4FAE40 - суб-шаг предиктора
    // для машины со взведённым mSaddleOverload: альтернатива RunPhysicsStep в
    // цикле Tractor::RunCoupledTrailerPhysics (P4). Полностью пересобирает
    // рабочую позу солвера из снимков прошлого шага, суммирует силу/момент по
    // внешним силам и моментам, интегрирует линейную и угловую скорость на dt,
    // продвигает mWorkingPose инкрементальным поворотом + трансляцией, инвертирует
    // её, коммитит скорости (SetVelocity + мировой сеттер) и позу
    // (mMatrix), доопределяет комнату по пройденному отрезку и заканчивает
    // ReorthonormalizePose + ApplyVelocities + ApplyRotVelocities.
    // dt - шаг суб-шага второй машины пары (GetSolverSubstepDtAng).
    void RunSaddleOverloadSubstep(float dt);

    // 0x4FEF70 - обёртка кадра физики: защёлкивает mPhysicsSkipLatch = снимок
    // mCabState.mSkipPhysicsOnce; при взведённом флаге сбрасывает его и возвращает снимок
    // (!= 0), иначе крутит RunPhysicsStep, пока тот != 0 (fixed-timestep цикл суб-шагов),
    // возврат 0.
    // Слот 0 базовой vtable.
    virtual void Run();
};

// --- Валидаторы векторов физики (ловушки NaN/разлёта) ---

// 0x4E2950 - вектор "сломан": какая-либо компонента вне [-t, t] либо NaN.
int Check_V(const Vector3* v, float t);
// 0x4E28C1 - проверка по XY (локальная копия с z = 0); при нарушении в
// err.log уходит "%s\nCheck_V: lenVxy>..." с оригинальными x/y/z. Возврат -
// результат Check_V.
int Check_V_len(const Vector3* v, const char* tag, float t);
// 0x4E79EF - мягкий кламп модуля скорости столкновения.
void ClampCollisionVelocity(Vector3* v);
// 0x4E6402) - проекция start на плоскость (planePoint, normal).
Vector3 ProjectPointOntoPlane(const Vector3& planePoint, const Vector3& normal, const Vector3& start);
// 0x4E645E) - пересечение отрезка с плоскостью; при отрезке короче 0.001 - проекция.
Vector3 IntersectSegmentPlane(const Vector3& planePoint, const Vector3& normal, const Vector3& segStart, const Vector3& segEnd);

// 0x5073C0 - кривая сопротивления качению: speed - скорость, coeff - коэффициент;
// speed/(speed+20) * (speed+6) / (2*(speed+3)) * coeff (лист PerWheelTraction).
double RollingResistanceCurve(float speed, float coeff);
// 0x507520 - драйв-сила по techData: reverse_trans_coeff[gear] *
// rear_axle_coeff * x / rwheel.
double TechDriveForce(int techId, float x, int gear);
// 0x507560 - сила сопротивления движению на скорости speed: RollingResistanceCurve(speed, 0.1)*mass*10 *
// (1 + min(speed*air_press_coeff*0.033, 1)) + speed^2*air_resist_coeff.
double ResistanceForce(int techId, float speed, float mass);
// 0x5075E0 - максимальная скорость на передаче gear: итерация rpm от 0.5*tach до 3.0*tach
// шагом 0.1*tach; speed = rpm * rwheel*2pi / |rear_axle*trans[gear]|; брейк, когда
// ResistanceForce > |TechDriveForce|; гейт выхода rpm >= 0.6*tach (иначе 0). outRpm - обороты
// на выходе. gear знаковый (проверки <0 / >=15).
double GearTopSpeed(int techId, int gear, float mass, float* outRpm);
// 0x5077A0 - максимум GearTopSpeed по передачам 2..gearsCount; outGear/outRpm - победитель
// (0/0 если передач < 2 или все нулевые).
double BestGearTopSpeed(int techId, float mass, int32* outGear, float* outRpm);
// Листья, общие с TechDataLoader.cpp.
// 0x5073F0 - момент сопротивления двигателя: -(rpm*dragCoeff) - sqrt(brake)*(rpm*throttleDrag).
double EngineDragEval(float rpm, float dragCoeff, float throttleDrag, float brake);
// 0x5074D0 - лерп с клампом t в [0,1]: (1-t)*valueAt0 + t*valueAt1. Первый аргумент телом НЕ используется.
double ClampedLerp(int techIdUnused, float valueAt1, float valueAt0, float blend);

// 0x4E7BED - импульсный солвер "мягкого" столкновения.
// Общий с item-коллизией PerformItemWallSmoothCollision.
void PerformSmoothCollision(const Vector3* colPoint, const Vector3* colNormal, const Matrix* bodyM, const Matrix* invBodyM, float mass, float bounce, float friction, const Vector3* linVel, const Vector3* angVel, const Vector3* invInertia, Vector3* outLinVel, Vector3* outAngVel);
