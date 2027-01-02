#pragma once
#include "core/SelfListItem.h"
#include "core/common.h"
#include "game/items/MovingBox.h"
#include "game/vehicle/NetVehIn.h"
#include "game/vehicle/TyreSmoke.h"
#include "game/vehicle/VehicleBase.h"
#include "game/vehicle/VehicleCargoState.h"
#include "game/vehicle/VehicleFire.h"
#include "game/vehicle/VehicleParamSlots.h"
#include "game/vehicle/carv/ResponseCurve.h"
#include "game/vehicle/copter/VehicleCopterData.h"
#include "game/vehicle/wear/VehicleWearWeights.h"
#include "math/Matrix.h"

#include <new>
// PlayerId - псевдоним итератора списка игроков, форвард-объявить его нельзя.
#include "game/ai/PlayerId.h"

#include <stddef.h>

class BlockBase;
class BlockContainer;
class BlockSpace;
struct RenderView;
class CarVBase;
class Car_V;
class Sound;
class TheGame;
class Vehicle;
struct ShapeParams;
struct VehicleLight;
struct VehicleWearSnapshot;

// Смещения четырёх подобъектов-с-таблицей у любой машины ветки.
inline const uint32 kVehicleVmtOffsets[4] = {0x000, 0x010, 0x110, 0x188};

// Машина - класс множественного наследования: базы VehicleBase и MovingBox. У объекта четыре
// vptr:
//   +0x000 VehicleBase -> SelfListItem
//   +0x010 MovingBox   -> Task-сторона
//   +0x110 MovingBox   -> блочная ветка ItemNode : ..., BlockAnmObj
//   +0x188 MovingBox   -> MovingItem : ..., SelfListItem
// Подобъектов SelfListItem (а значит ListItem) два: машина вписана в
// список машин gVehicleListHead через VehicleBase и в реестр боксов gMovingBoxRegistry через
// MovingBox. Поэтому mPrev/mNext/mHeadPtr, Reset/Unlink/PutOnHead/PutOnTail и приведение
// Vehicle* -> ListItem* без квалификации неоднозначны: брать их через VehicleBase:: (список
// машин) либо через MovingBox (реестр боксов); для первой ветки есть VehicleToLink /
// VehicleFromLink в конце файла.
class Vehicle : public VehicleBase, public MovingBox {
public:
    // Собственные поля начинаются за обеими базами: 0x10 + 0x2538.
    int mVrSlot {};                  // 0x2548 - значение, которое та машина отдаёт в запись
    int mCarClass;                   // 0x254C - класс техники kTechClass*; деструктор ветвится по kTechClassHelicopters
    float mMassCopy {};              // 0x2550 - копия task->mMass
    VehicleCargoState mCargo;        // 0x2554
    BlockSpace* mWheelSpace[8] {};   // 0x2594 - копии VehicleNodes::mWheelSpace[i]
    Matrix mWheelMatrices[8];        // 0x25B4 - восемь матриц (ctor: Identity)
    NetVehIn mNetVehIn;              // 0x2764 - сетевой снимок состояния
    int mTechId;                     // 0x28B4 - индекс в techData (ctor копирует из Car_V)
    int mNumWheelSlots {};           // 0x28B8 - полное число колёсных слотов; по нему крутятся все колёсные циклы
    int mNumWheels {};               // 0x28BC - число "настоящих" колёс; слоты [mNumWheels, mNumWheelSlots) - доборные
    VehicleWearWeights mWearWeights; // 0x28C0
    int32 mVisibleInFrame {};        // 0x2954 - 1 = сфера блока в пирамиде главного вида или зеркала; ставит подготовка кадра, по нему строятся тень и блики
    double mDrawnTime {-1.0};        // время игры последнего кадра, где машина видна; по нему дымят шины (TyreSmoke)
    float mSuspTravelMax[8] {};      // 0x2958 - ход подвески колеса; доборные слоты копируют значение последнего настоящего колеса
    // Колёсные точки: сырые копии techData.mAuxWheelRs[i] и они же, переведённые матрицей
    // VehicleNodes::mCenterMassMatrixInv. Порядок слагаемых трансформа асимметричен по компонентам.
    Vector3 mAuxWheelPointsTech[8]; // 0x2978 - исходные точки
    Vector3 mAuxWheelPoints[8];     // 0x29D8 - они же в системе центра масс
    int mScrapeSparkPending {};     // 0x2A38 - боковой удар о статику (ApplyImpulse), кадр гасит искрами
    Vector3 mScrapeSparkPoint;      // 0x2A3C - мировая точка этого удара (ctor: нули)
    float mClodStartTime[8] {};     // 0x2A48 - метка GetGameTickCount начала комьев из-под колеса
    double mClodLastTime[8] {};     // метка GetGameTickCount последнего комка из-под колеса
    int mClodSurface[8] {};         // 0x2A68 - тип поверхности под колесом для комьев, -1 = нет
    BlockBase* mHitFlagsRoot {};    // 0x2AA8 - блок "hit_flags_object"
    // Значения mVehinMode (имена VEH_IN_MODE_* из отладочного дампа)
    enum : int32 {
        kVehinNothing = 0,
        // Детальная физика Car_V
        kVehinCarV = 1,
        // Дальний режим: движение по геометрическому центру
        kVehinGeomCenter = 2,
        // Готовая поза (NewPosReplay); этот режим никто не включает
        kVehinOther = 3,
        // Сцепка с перегрузом седла: пока он не снят, поза - готовая mInPose (NewPosSaddle)
        kVehinCarVLinkExpl = 4,
        kVehinCopter       = 5,
    };
    int mVehinMode;                      // 0x2AAC - режим vehin
    float mHistoryInterval {};           // 0x2AB0 - минимальный интервал записи истории; пишется только нулём
    float mHistoryLastTime {};           // 0x2AB4 - метка времени (SetupFromTechData)
    int mHistoryIndex {};                // 0x2AB8 - индекс колец истории, 0..49
    int mHistoryRunCount[50] {};         // 0x2ABC - кольцо истории: Task::mRunCount
    float mHistoryTime[50] {};           // 0x2B84 - кольцо истории: метка времени
    float mHistoryForwardSpeed[50] {};   // 0x2C4C - кольцо истории: проекция скорости на ось Y
    Vector3 mHistoryVelocity[50];        // 0x2D14 - (ctor: нули)
    Vector3 mHistoryAngularVelocity[50]; // 0x2F6C - (ctor: нули)
    Matrix mHistoryPose[50];             // 0x31C4 - (ctor: Identity)
    Matrix mHistoryInPose[50];           // 0x3B24 - (ctor: Identity)
    Vector3 mHistoryMovingZ[50];         // 0x4484 - (ctor: нули)
    int mHistoryVehinMode[50] {};        // 0x46DC - кольцо истории (обнуляется)
    // 0x486C - 50 записей по 33 байта: имена блока. В нулевую копируется имя mBlockA->mName без
    // проверки длины - длинное имя переполняет запись.
    char mHistoryRoomNames[50][33] {};          // 0x486C .. 0x4EDE
    int mGroundedFrames[5] {};                  // 0x4EE0 - обнуляется хвостом InitFromTechData
    Matrix mLastGoodPose;                       // 0x4EF4 - (ctor: Identity) = копия task->mPosMatrixA
    char mLastGoodRoomName[0x4F48 - 0x4F24] {}; // 0x4F24 - имя блока mBlockA
    int mIsDamageStateDirty {};                 // 0x4F50
    float mCabRoll {};                          // 0x4F54 - сглаженный крен кабины (UpdateLightsAndState)
    float mCabPitch {};                         // 0x4F58 - сглаженный тангаж кабины
    int mIsOnRoad {};                           // 0x4F5C - машина на дороге (-> бит 0x10)
    int mInLateralLimitZone {};                 // 0x4F60 - флаг зоны от OnShapeZone (-> бит 0x20)
    int mInNoSharpZone {};                      // 0x4F64 - флаг зоны от OnShapeZone (-> бит 0x40)
    enum {
        kLeadSaddleFront = 1,
        kLeadSaddleRear  = -1,
    };
    int mLeadSaddleSign {kLeadSaddleFront}; // 0x4F68 - ведущая седловая точка (k*)
    // 0x4F6C - четыре точки "седла": [0]/[1] - в системе матрицы кузова task->mBodyMatrixInv,
    // [2]/[3] - исходные, в системе центра масс; [0]/[2] - передняя ось (колёса 0,1), [1]/[3] -
    // задняя (колёса 2,3).
    Vector3 mSaddlePoints[4];          // 0x4F6C
    int mCarClassSlot {};              // 0x4FAC - индекс слота в VehicleNodes::mCarClassRes/mCarClassFlag
    int mWheelIndexMap[4] {};          // 0x4FB0 - карта "точка подвески -> индекс колеса": полуприцеп {2,2,0,1}, обычная {0,1,2,3}, шестиколёсная {0,1,4,5}
    double mLampReflectionPhase[4] {}; // 0x4FE8 - случайная фаза блика на фару
    BlockBase* mHeadLightKey {};       // 0x5014 - блок "HeadLightKey"
    BlockBase* mHornKey {};            // 0x5018 - блок "HornKey"
    float mSirenPhaseOffset {};        // 0x501C - случайная фаза rand() / 3276.8
    float mSirenPhase {};              // 0x5020 - фаза мигалки [0, 2pi)
    float mSirenPhaseSigned {};        // 0x5024 - та же фаза в (-pi, pi]
    int mIsSirenGlowOn {};             // 0x5028
    float mFireExposureStart {};       // 0x502C - метка времени GetGameTickCount() - 1000
    // 0x5030..0x5073 - снимок ввода кабины, позы и скоростей с последнего кадра, где машина не покоилась.
    float mSnapThrottleInput {};       // 0x5030 <- CarVCabState::mThrottleInput
    float mSnapSteerCenterSmoothed {}; // 0x5034 <- CarVCabState::mSteerCenterSmoothed
    float mSnapBrakeInput {};          // 0x5038 <- CarVCabState::mBrakeInput
    int32 mSnapThrottleKey {};         // 0x503C <- CarVCabState::mThrottleKey
    int32 mSnapBrakeKey {};            // 0x5040 <- CarVCabState::mBrakeKey
    Vector3 mSnapInPos;                // 0x5044 <- mInPose.pos
    Vector3 mSnapPos;                  // 0x5050 <- mPosMatrixA.pos
    Vector3 mSnapVelocity;             // 0x505C <- mVelocity
    Vector3 mSnapAngularVelocity;      // 0x5068 <- mAngularVelocity
    // 0x5074..0x5098 - запись столкновения, VehicleClassifyCollision.
    int32 mLastIncidentKind {};          // 0x5074 - вид нарушения 1..6 (0 - без нарушения)
    int32 mIncidentKind {};              // 0x5078 - то же, только в кадре столкновения
    int32 mIncidentSuppressed {};        // 0x507C - после столкновения без нарушения новые не разбираются mIncidentCooldown секунд
    int mHasNoRecentHardHit {1};         // 0x5080
    float mIncidentTime {};              // 0x5084 - mTimePassed столкновения
    float mIncidentCooldown {10.0f};     // 0x5088
    float mHardHitTime {};               // 0x508C - mTimePassed последнего удара с интенсивностью > 15
    float mHardHitRecoveryDelay {60.0f}; // 0x5090
    // 0x5094 - скаляр записи инцидента (штраф/ущерб)
    float mIncidentScale {}; // 0x5094
    // 0x5098 - объект инцидента (вторая машина или предмет)
    MovingItem* mIncidentObject {}; // 0x5098

    // --- Вход MakeNewPos ("in" в строках оригинала "in.main#N"), 0x509C..0x51DF. Поля mIn*
    //     наполняет MakeVehIn из снимка Car_V; у дальних машин (режим 2) позу и скорость кладёт
    //     Vehicle_Run. ---
    PlayerId mPlayerId;            // 0x509C - игрок-владелец (gPlayersPool.end() = машина без игрока)
    Matrix mInPose;                // 0x50A0 - in.main: поза кадра
    Vector3 mInVelocity;           // 0x50D0 - in.V (Run: тангенс дороги * 18)
    Vector3 mWorldVelocity;        // 0x50DC - Car_V::mCurrentPlanarVelocity (длина - скорость, разности - относительная скорость)
    Vector3 mInAngularVelocity;    // 0x50E8 - in.W
    Vector3 mGravity;              // 0x50F4 - in.gravity (ctor: -gWorldUp * 9.8f)
    float mInSteerAngle {};        // 0x5100 - угол руля
    float mInSuspTravel[8] {};     // 0x5104 - ход подвески по слоту (доборные - от плоскости опоры)
    float mInWheelSpinAngle[8] {}; // 0x5124 - угол поворота колеса
    BlockBase* mPoseRoot {};       // 0x5148 - in.room (ctor: = carData->mPoseRoot)
    int mInContactValid {};        // 0x514C - плоскость опоры по колёсам посчитана
    Vector3 mInContactCenter;      // 0x5150 - среднее точек контакта
    Vector3 mInContactNormal;      // 0x515C - нормаль по трём точкам контакта
    Vector3 mInEulerYZX;           // 0x5168 - углы Эйлера Car_V в порядке Y, Z, X
    int mInPhysicsFresh {};        // 0x5174 - 2 в кадре шага физики Car_V, дальше убывает до 0
    int mIsBraking {};             // 0x5178 <- Car_V::mIsBraking
    int mIsReverseLightOn {};      // 0x517C <- Car_V::mIsReversing
    int mInWheelSlip[8] {};        // 0x5180 - слип-флаг колеса при контакте
    int mIsEngineUnderLoad {};     // 0x51A0 <- Car_V::mEngLoadSoundFlag
    // Биты mFeatureFlags
    enum : uint32 {
        // Проба флажков "hit_flags_object"
        kFeatureHitFlags = 0x1,
        // Дым выхлопа под нагрузкой (тяжёлые машины, кроме DAF)
        kFeatureExhaustSmoke  = 0x2,
        kFeatureWheelClods    = 0x4,
        kFeatureContactShadow = 0x8,
        kFeatureSkidTraces    = 0x10,
        // Ставится вместе с остальными битами kFeaturesViewer, читателей нет
        kFeatureViewerAttached = 0x20,
        kFeatureWheelVapor     = 0x40,
        // Износ зон кузова от ударов
        kFeatureWear = 0x80,
        // Возгорание и частицы дыма повреждений
        kFeatureFire = 0x100,
        // Биты, которые включает присоединённый наблюдатель
        kFeaturesViewer = kFeatureWheelClods | kFeatureSkidTraces | kFeatureViewerAttached,
    };
    uint32 mFeatureFlags {kFeatureContactShadow | kFeatureWheelVapor | kFeatureFire}; // 0x51A4
    int mIsMarkerLightsOn {};                                                         // 0x51B4
    // Значения mHeadlightMode
    enum : int32 {
        kHeadlightsOff  = 0,
        kHeadlightsLow  = 1,
        kHeadlightsHigh = 2
    };
    int mHeadlightMode {kHeadlightsOff}; // 0x51B8 - режим фар. У машин трафика Vehicle_Run включает ближний свет ночью (время суток > 22 или < 6, без флага &4); машине главного игрока кладётся опция сейва gSaveStatOpt1 (0..2).
    // Пятна фар на земле: пробы сцены в шаге сцены
    struct HeadlightSpot {
        Vector3 mHitPoint;
        Vector3 mHitNormal;
        float mLight {}; // видимость пятна с камеры, <= 0 - лампа погашена
    };
    HeadlightSpot mHeadlightSpots[2] {};
    // GameBase::mPreparedFrame последнего обхода света вида с эффектами, дошедшего до машины
    uint32 mLightPassFrame {};
    int mIsUncoupled {1}; // 0x51C8 - = 1
    // Значения mWantedState: 1..9 - погоня, 11..19 - тревога полиции, 21..29 - мафия,
    // 31..39 - въезд в запретную зону; единицы - стадия внутри диапазона
    enum {
        kWantedNone          = 0,
        kWantedPoliceAlert   = 11,
        kWantedMafia         = 21,
        kWantedForbiddenZone = 34,
    };
    int mWantedState {kWantedNone}; // 0x51D0
    // 0x51D4 - номер записи реестра у вертолёта (id % 1000); у остальных машин -1000.
    int mCopterSlot {-1000};         // 0x51D4
    float mRadarSignal {};           // 0x51D8 - пишет PassCar::OnPhysics
    void (*mCallback51DC)(int32) {}; // 0x51DC - callback (dtor зовёт с 0); attach - DetachViewerVehicleCb, детач - nullptr

    // --- Состояние для приборов и звука, 0x51E0..0x522F. ---
    // 0x51E0 - mInSteerAngle / gSteerLimit
    float mDashSteer {}; // 0x51E0
    float mDashSpeed {}; // 0x51E4 - скорость (fallback для входа в ближний режим)
    // 0x51E8 - обороты двигателя для тахометра HUD
    float mDashRpm {}; // 0x51E8
    // 0x51EC - бит-копия float
    float mDashTachRpm {};         // 0x51EC
    float mDashRedlineRpm {20.0f}; // 0x51F0
    // 0x51F4 - (float)Car_V::mCurrentMaterialTravel
    float mDashOdometer {}; // 0x51F4
    float mDashThrottle {}; // 0x51F8 - <- NetVehIn::mThrottle (RunFromNetState)
    // Накопленный угол колёс машины, которую ведёт другая станция
    float mSlaveWheelSpin = 0.0f;
    float mDashFuel {1.0f}; // 0x51FC
    // 0x5200 - износ 0..1
    float mDashTotalWear {};        // 0x5200
    int mDashGear {};               // 0x5204
    int mIsShiftingGear {};         // 0x5208
    int mBreakdownEvent {};         // 0x520C
    int mTirePunctureEvent {};      // 0x5210
    int mDashEngineState {};        // 0x5214 - CarVBase::kEngine*
    int mDashGearboxDamageLevel {}; // 0x5218
    int mIsParkingBrakeOn {};       // 0x521C
    int mIsAutoGearbox {1};         // 0x5220
    int mHasTrailerCoupled {};      // 0x5224
    float mDashSkidPitch {};        // 0x5228 - <- NetVehIn::mSkidPitch
    float mDashSkidIntensity {};    // 0x522C - <- NetVehIn::mSkidIntensity

    Vector3 mSupportPoint;          // 0x5230 - локальный офсет (Run/attach: .z в высоте посадки)
    // 0x523C - уровни повреждений: [0..9) - разосланные уровни зон кузова,
    // [9..17) - разосланные уровни колёс, [17..25) - текущие уровни колёс.
    // Начальные значения берутся из task->mWearRecords[i].mValue
    int mDamageLevels[25] {}; // 0x523C .. 0x52A0
    // Кривые апгрейдов СТО: наличие - mIndex != 0, отклик - Interp/GetFraction
    enum : int32 {
        kCurveReinforcedChassis   = 0,
        kCurveSuspension          = 1,
        kCurveBulletproofGlass    = 2,
        kCurveHorn                = 3,
        kCurveExtinguisher        = 4,
        kCurveAbs                 = 5,
        kCurveAntiRadar           = 6,
        kCurveHeadlightProtection = 7,
        kCurveCount
    };
    ResponseCurve mResponseCurves[kCurveCount];
    VehicleFire mFire; // 0x5440
    // Базовый тип: у полуприцепа здесь CarVBase, у машины - производный Car_V.
    CarVBase* mCarData; // 0x5460 - объект физики; dtor освобождает
    void* mCopter;      // 0x5464 - объект вертолётной ветки (dtor класса 5 его удаляет)

    // Дым из-под шин по проскальзыванию (EmitParticles)
    TyreSmoke mTyreSmoke;
    // Слоты кольца событий удара
    enum {
        kImpactFront           = 0,
        kImpactSide            = 1,
        kImpactRear            = 2,
        kImpactScrape          = 3,
        kImpactDamageOneZone   = 4,
        kImpactDamageManyZones = 5,
        kImpactFrontDamage     = 6,
        kImpactSuspension      = 7,
        kImpactSign            = 8,
        kImpactIronPillar      = 9,
        kImpactBullet          = 10,
        kImpactSlotCount       = 11,
    };
    int mImpactEventActive[kImpactSlotCount] {};      // 0x5468 (обнуляется)
    Vector3 mImpactEventPoints[kImpactSlotCount];     // 0x5494 - (ctor: нули)
    float mImpactEventStrengths[kImpactSlotCount] {}; // 0x5518 - сила события кольца (CollectImpactEvents)
    // События кольца ударов, накопленные между шагами сетевой рассылки
    uint8 mPendingImpactActive[kImpactSlotCount] {};
    Vector3 mPendingImpactPoint[kImpactSlotCount] {};
    float mPendingImpactStrength[kImpactSlotCount] {};
    float mImpactEventTimes[kImpactSlotCount] {}; // 0x5544 - время последнего звука удара слота (GetGameTickCount)
    VehicleParamSlots mParamSlots;                // 0x5570 - пара узлов-параметров (0x1D = float-параметр)

    // 0x556BF0 - 1: ввод кабины, поза и скорости совпадают со снимком mSnap*, и ни один сосед не
    // подходит ближе суммы радиусов.
    int IsAtRest();
    // 0x546CA0 - списки фонарей (стоп, задний ход, габариты, фары) по флагам кадра и износу задних
    // зон 6/7.
    void UpdateLampKeys();
    // 0x5546A0 - запись кадра в кольца истории (50 записей).
    void RecordFrameHistory();
    // 0x54EF60 - вид и скаляр последнего нарушения; возврат - объект инцидента.
    MovingItem* GetLastIncident(int32* kind, float* scale) const {
        *kind  = mLastIncidentKind;
        *scale = mIncidentScale;
        return mIncidentObject;
    }

    // Подобъект второй базы MovingBox.
    MovingBox* GetTask() { return this; }

    // Блочная ветка (третий vptr объекта): подобъект BlockAnmObj у машины один, апкаст однозначен.
    BlockBase* GetEmbeddedBlock() { return static_cast<BlockAnmObj*>(this); }

    // --- Жизненный цикл ---

    // 0x543DB0. mode - режим привязки предмета к узлу (уходит в ctor MovingBox -> MovingItem ->
    // NetItem); все известные вызыватели передают 0.
    Vehicle(TheGame* game, CarVBase* cv, PlayerId playerId, int32 mode);

    // Вычисляемая часть член-инициализации, общая для всех трёх конструкторов.
    void ConstructMembers();

    // 0x544DA0
    ~Vehicle() override;

    // --- Инициализация подобъектов, у которых нет отдельного типа ---

    // 0x542750 - (пере)инициализация машины из gTechData[mTechId] и gVehicleNodes[mTechId]:
    // масса и инерция, колёсные пространства и их точки, матрицы центра масс и наблюдателя,
    // геометрия MovingBox (точки столкновения, плоскости, габарит), седловые точки, ресурсы
    // Flame/Glow/HeadLight/Horn, кривые отклика, счётчик ресурса класса машины, кольца истории.
    void InitFromTechData();

    // 0x543CC0 - InitFromTechData, регистрация узла машины в SyncGame::mNetSyncSendList и поиск
    // блока "hit_flags_object". Возврат - результат последнего поиска.
    BlockBase* SetupFromTechData(TheGame* game);

    // 0x542530 - пересчёт тензора инерции из габаритов кузова: перезаписывает результат
    // SetMassAndInertia и пишет две копии (task->mInertia и task->mBoxInertia).
    void makeVehI();

    // 0x545580 - применить груз: масса = mMassCopy + loadMass, центр масс = взвешенное среднее
    // тарного ЦМ (вес mMassCopy) и центра груза (вес loadMass). Дальше пересчитывается всё
    // производное: тензор инерции, пара матриц кузова, центр сферы столкновения, седловые точки,
    // мировые точки Corner_Mark_W/Corner_Mark/AddColPnts, доборные колёсные точки, матрица
    // наблюдателя, комната бокса и рассылка нового состояния по сети.
    void ApplyLoad(float loadMass, const Vector3* loadCenter);

    // 0x545DD0 - разослать всем игрокам новую массу, тензор инерции и матрицу кузова: блок 0x78 с
    // типом gInetMsgIdBase и payload 0x48 байт.
    void SendNetPhysicsState();

    // 0x54C7B0 - раздать новую позу и комнату трём подобъектам: MovingBox (SetPoseSafe),
    // вертолётный объект и Car_V (SetPose с режимом 2, по своей копии матрицы).
    void DistributePose(void* room, const Matrix* pose);

    // 0x54C810 - вариант DistributePose для позы извне: Car_V получает режим 1 и исходный
    // указатель на матрицу.
    void DistributePoseNoCarData(void* room, const Matrix* pose);

    // 0x542230 - опорная точка бокса в системе кузова: центр габарита по XY и Z из среднего
    // полухода подвески, радиуса колеса и точки rs[0], переведённой mBodyMatrixInv. Результат -
    // mSupportPoint; тот же средний полуход раскладывается по всем восьми слотам mInSuspTravel.
    void UpdateSupportPoint();

    // 0x555FD0 - пересчёт загрузки кузова при смене режима; только для классов
    // [LORRIES, SEMI-TRAILERS). mode 1 - загрузить (при незаданных масс-данных сперва
    // SetupMassData), mode 0 - разгрузить (только если масс-данные заданы).
    void UpdateCargoLoad(int32 mode);

    // 0x5469C0 - собрать снимок износа машины
    void MakeWearSnapshot(VehicleWearSnapshot* out);

    // 0x557020 - коэффициент работоспособности машины [0, 1]: минимум из крена (mPosMatrixA.up.z),
    // mHasNoRecentHardHit, признака mFire и цепочки по девяти зонам износа.
    double GetConditionFactor();

    // 0x5448D0 - конструктор машины по узлу техники без Car_V. Базу MovingBox строит гостевой
    // конструктор (регистрация в SyncGame::mNetSyncRegistry); mCarData и mCopter нули;
    // mVehinMode = 0. carNodeOverride != 0 подменяет узел техники и форсит техкласс 5 (вертолёт).
    // netId ложится в NetItem::mNetId.
    Vehicle(TheGame* game, int32 techId, BlockBase* room, const Matrix* rawPose, const Matrix* massPose, int32 netId, int32 mode, BlockBase* carNodeOverride);

    // 0x544390 - конструктор вертолёта: машина без Car_V, но с объектом вертолётной ветки. Поза,
    // комната и корень позы берутся у вертолёта; mCarClass и mVehinMode = 5; бокс получает флаг
    // 0x100, mFeatureFlags теряет kFeatureWear и kFeatureFire, колёсная карта и четыре фазы
    // подвески зануляются после InitFromTechData.
    Vehicle(TheGame* game, VehicleCopterData* copter, BlockContainer* carNode, int32 techId, int32 mode);

    // 0x543BB0 - сменить слот класса машины (mCarClassSlot): при mCarClass != 5 и slot в [0, 6)
    // пересчитать refcount gVehicleNodes[mTechId].mCarClassFlag со слотами 9/10 ресурса.
    void SetCarClassSlot(int32 slot);

    // 0x545C70 - объявить всем игрокам смену слота/индекса машины. Пакет - подтип 8 в ветке
    // gInetMsgIdBase: {netId, kItemMsgVehicleClass, kind} 12 байт, при kClassChange* - ещё
    // четвёртое поле (mVrSlot либо mCarClassSlot), размер 16.
    // Значения kind SendClassChangedMsg и первого слова ReceiveClassChange
    enum : int32 {
        kClassChangeVrSlot       = 1,
        kClassChangeCarClassSlot = 2,
    };
    void SendClassChangedMsg(int32 kind);

    // 0x53FC80 - записать mVrSlot и объявить смену в сеть.
    void SetVrSlot(int32 slot);

    // 0x546890 - применить снимок износа; часть Car_V - только при наличии mCarData
    void SetState(const VehicleWearSnapshot* state);

    // --- Виртуалы главной ветки (таблица VehicleBase, слоты 1..47 в порядке таблицы; слот 0 -
    //     деструктор). Слоты 9..15, 21, 34..37, 41, 46 возвращают значение с плавающей точкой. ---

    // Слот 1, 0x5C0670. Роль в сцепке:
    enum : int32 {
        kTowNone    = 0,
        kTowTractor = 1,
        kTowTrailer = 2,
    };
    virtual int GetTowRole();

    // --- Семь категорий износа расходников (список экрана СТО). Слоты 2..8 - "восстановить",
    //     9..15 - парные геттеры накопленного износа (у тягача - своё плюс прицеп). Веса-цены -
    //     mWearWeights. Аргумент восстановления - изменяемый бюджет: тела вычитают из него
    //     израсходованное, один бюджет проходит по всем строкам цикла оплаты. ---

    // Слот 2, 0x555D30 - первые 4 записи массива износа
    virtual int RestoreWearBody(float& budget);
    // Слот 3, 0x555CF0 - Car_V::mMaterialDecayTable[2] (SteerIndex)
    virtual int RestoreWearSteering(float& budget);
    // Слот 4, 0x555C10 - mMaterialDecayTable[3 + колесо] (WheelDamageRec)
    virtual int RestoreWearWheels(float& budget);
    // Слот 5, 0x555B00 - mMaterialDecayTable[11 + колесо] и [19 + колесо]
    virtual int RestoreWearDrivetrain(float& budget);
    // Слот 6, 0x555AC0 - mMaterialDecayTable[1] (DriveMode)
    virtual int RestoreWearDriveMode(float& budget);
    // Слот 7, 0x555A00 - mMaterialDecayTable[0]
    virtual int RestoreWearEngine(float& budget);
    // Слот 8, 0x555E70 - все 9 записей массива; единственный клампит входной бюджет сверху единицей
    virtual int RestoreWearAllZones(float& budget);

    // Слот 9, 0x555DA0 - сумма |mFraction| * вес по записям 1, 0, 3, 2
    virtual double GetWearBody();
    // Слот 10, 0x555D10
    virtual double GetWearSteering();
    // Слот 11, 0x555CA0 - цикл по gTechData[mTechId].mNumWheels
    virtual double GetWearWheels();
    // Слот 12, 0x555BB0 - то же, два слагаемых на колесо
    virtual double GetWearDrivetrain();
    // Слот 13, 0x555AE0
    virtual double GetWearDriveMode();
    // Слот 14, 0x555AA0
    virtual double GetWearEngine();
    // Слот 15, 0x555E10 - все 9 записей, без fabs
    virtual double GetWearAllZones();

    // Слот 16, 0x555E40 - сумма |mValue| по всем 9 зонам. Порог "> 3" (лампа шасси) - у
    // вызывателя; у Tractor своё тело, вызов только через vtable.
    virtual int GetTotalDamageLevel();
    // Слот 17, 0x555DE0 - 0/1: повреждена хоть одна из зон FC/FR/FL ("перед"). У тягача прицеп не
    // опрашивается.
    virtual int IsFrontDamaged();

    // Слот 18, 0x54D7D0 - событие зоны, в которую попала машина, по коду mFlags: 4/9 - флаги
    // полосы, 12 - дорога, 31 - зона "ежа" в CarVCabState, 32 - пожар у взорванной колонки
    // заправки. Возврат 1 у кодов 4/9/12/31.
    virtual int OnShapeZone(ShapeParams* zone);
    // Слот 19, 0x557320 - при непустом mCarData - DistributePose(room, pose) и
    // Car_V::setNeutralGearBox; иначе - SetPoseSafe задачи. Третий аргумент не читается.
    virtual void PlaceAtPose(void* room, const Matrix* pose, int32 a3);
    // Слот 20, 0x557370 - "полное ТО": разослать долю восстановления по всем группам и записям
    // (значение > 1.0 клампится).
    virtual void RestoreAllWear(float fraction);
    // Слот 21, 0x557380 - суммарный взвешенный износ по всем записям распада (9 + 27, тягач +
    // прицеп).
    virtual double GetTotalWear();
    // Слот 22, 0x5558A0 - откат износа на одну ступень по четырём группам параметров распада, пока
    // хватает бюджета; группы связаны логическим "И". Возврат - 0/1 ("бюджет ещё есть").
    virtual int RestoreWearStep(float& budget);
    // Слот 23, 0x557390 - SetV задачи
    virtual void SetVelocity(Vector3* v);
    // Слот 24, 0x5573B0 - SetIW задачи, контекст nullptr
    virtual void SetAngularVelocity(Vector3* w);
    // Слот 25, 0x5573D0
    virtual void LeaveCabView();
    // Слот 26, 0x5573E0 - mCargo.mIsCabView = 1.
    virtual void EnterCabView();
    // Слот 27, 0x5573F0 - SetViewerAttachedFlag задачи; детач зовёт с 0, attach - с 1.
    virtual void SetViewerAttached(int32 a1);
    // Слот 28, 0x557410 - при непустом mCarData - Car_V::SetVehinStateRaw. Attach зовёт с 3.
    virtual void SetVehinStateRaw(int32 a1);
    // Слоты 29 (0x557430) и 30 (0x557450) - сброс доли повреждения кузовного материала и тормозов
    // в 1.0. Пустые без Car_V.
    virtual void ResetMaterialCurve();
    virtual void ResetBrakeDamageCurve();

    // Слот 31, 0x5560A0 - отдать массо-габариты кузова из gTechData в слот 32.
    virtual int SetupMassData();
    // Слот 32, 0x5560E0 - принять масс-данные груза: ClearCargoLoad через vtable (тягач его
    // перекрывает), затем mCargo.SetMassDataFields и ApplyLoad с массой mCargo.mBodyMass и
    // центром mCargoBottomCenter.
    virtual void SetMassData(float mass, float height, float square);
    // Слот 33, 0x556070 - сбросить груз: подготовка mCargo и ApplyLoad(0, gZeroVector).
    virtual void ClearCargoLoad();

    // --- Геттеры груза: общий гейт mCargo.mHasMassData, фолбэки разные. ---
    // Слот 34, 0x556560
    virtual bool WantsSiren() const {
        return false;
    }
    // Разбитая машина сирену не включает; NaN состояния её гасит
    bool IsSirenOn() {
        return WantsSiren() && GetConditionFactor() > 0.4;
    }
    virtual float GetCargoPickLoadCur() const {
        return mCargo.mHasMassData != 0 ? mCargo.mMassCapacity : -1.0f;
    }
    // Слот 35, 0x556580
    virtual float GetCargoVolumeCapacity() const {
        return mCargo.mHasMassData != 0 ? mCargo.mVolumeCapacity : -1.0f;
    }
    // Слот 36, 0x5565A0
    virtual float GetCargoMass() const {
        return mCargo.mHasMassData != 0 ? mCargo.mLoadedMass : 0.0f;
    }
    // Слот 37, 0x5565C0
    virtual float GetCargoVolume() const {
        return mCargo.mHasMassData != 0 ? mCargo.mLoadedVolume : 0.0f;
    }

    // Слот 38, 0x556140 - перенести нагрузку (mCargo.TransferLoad) и применить результат:
    // суммарная масса = mBallastMass + mBodyMass + mLoadedMass, центр = mCargoBottomCenter,
    // взвешенный этими долями, дальше ApplyLoad. Возврат - код ограничения из TransferLoad; при
    // mCargo.mHasMassData == 0 - -2.
    virtual int32 ApplyCargoTransfer(float* pA, float* pB);
    // Слот 39, 0x556270 - то же с TransferLoadB.
    virtual int32 ApplyCargoTransferAdd(float* pA, float* pB);
    // Слот 40, 0x5563A0 - тот же каркас, но доля приходит числом (TransferLoadFraction), pB/pC -
    // выходы. Возврат всегда 0.
    virtual int32 ApplyCargoUnloadFraction(float fraction, float* pB, float* pC);
    // Слот 41, 0x5564D0 - второй вход в тело слота 36.
    virtual float GetTrainCargoWeight();
    // Слоты 42/43/44 - форвардеры в тела слотов 38/39/40.
    virtual int32 ApplyTrainCargoTransfer(float* pA, float* pB);
    virtual int32 ApplyTrainCargoTransferAdd(float* pA, float* pB);
    virtual int32 ApplyTrainCargoUnloadFraction(float fraction, float* pB, float* pC);
    // Слот 45, 0x554B40 - ущерб игроку-владельцу машины: amount = Interp(kCurveSuspension) *
    // (|a2| / mMass), вид ущерба 0. У Trailer владелец берётся у тягача. a1 не читается.
    virtual void ApplyHitDamage(Vector3* a1, Vector3* a2);
    // Слоты 46 (0x556540) и 47 (0x556550) - геттер и сеттер mCargo.mReservedSnapshotValue.
    virtual float GetCargoReservedSnapshotValue();
    virtual void SetCargoReservedSnapshotValue(float v);

    // --- Переопределения виртуалов MovingBox ---

    // Task-сторона
    void OnPhysics() override;                                   // 0x556A00
    int TraceMoveSegment(ColPoint* ctx) override;                // 0x54C660
    int MakeNewPos() override;                                   // 0x54A310
    int32 SetPoseSafe(void* room, Matrix* pose) override;        // 0x54C860
    void SetV(const Vector3* v, const char* context) override;   // 0x54C8E0
    void SetIW(const Vector3* w, const char* context) override;  // 0x54C960
    void SetWMP(const Vector3* w, const char* context) override; // 0x54C9B0
    // 0x54D5D0 - mIsViewerAttached = v, при непустом mCarData - mCabState.mIsPlayerDriven = (v != 0).
    void SetViewerAttachedFlag(int32 v) override;
    void ApplyImpulse(Vector3* dir, Vector3* impulse) override; // 0x554BB0
    int ReceiveNetMessage(void* msg) override;                  // 0x546490
    // Разбор входящих сообщений ReceiveNetMessage
    void ReceivePhysicsState(const char* data);
    void ReceiveWearState(const char* data);
    void ReceiveImpactRing(const char* data);
    void ReceiveClassChange(const char* data);
    void ReceiveMember(const char* data);
    void ApplyWearRecords() override; // 0x52D540
    void UpdateModelState() override;

    // Блочная ветка
    int Render(int renderFlags, Renderer* renderer) override; // 0x546FC0
    void Collect(int renderFlags, RenderCollector& collector) override;
    void DrawDebugMarkers(Renderer* renderer) override;
    // Вид машину не рисует вовсе
    bool IsSkippedInPass(const RenderView& view) const;
    void SyncCollisionKey();          // 0x546A60
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix,
        Renderer* renderer) override; // 0x546AF0
    bool PartsIgnorePortalWindows() const override { return true; }

    // --- Диспетчеры по номеру категории износа (0..6) ---
    // Категории износа wearId GetWearAmount/RestoreWear
    enum : int32 {
        kWearBody       = 0,
        kWearSteering   = 1,
        kWearWheels     = 2,
        kWearDrivetrain = 3,
        kWearDriveMode  = 4,
        kWearEngine     = 5,
        kWearAllZones   = 6,
    };
    double GetWearAmount(int32 wearId);
    void RestoreWear(int32 wearId, float& budget);

    // Обёртки над геттерами встроенного MovingBox.
    Matrix GetTaskPosMatrix() { return GetTask()->GetPosMatrix(); }
    BlockBase* GetTaskBlock() { return GetTask()->GetBlock(); }

    // 0x543B60 - выбор гудка: mResponseCurves[kCurveHorn].mIndex != 0 -> gHornSoundSpecial; масса
    // tech >= 4000 -> gHornSoundHeavy; иначе gHornSound (туда же NaN массы).
    Sound* GetHornSound();

    // 0x54C9F0 - переключение режима vehin. mode != 1: сброс vehin-состояния Car_V (если были в
    // 1), для 2 - обнуление mInVelocity/mInAngularVelocity, запись режима. mode == 1: вход в
    // детальный режим; при выходе из 2 - проверка скорости (сломана - обнуляется) и размещение
    // физики Car_V::SetVehinState(3, блок, поза, скорости).
    void SetVehinMode(int mode);

    // --- Кадр машины (VehicleFrame.cpp) ---
    // 0x5569D0 - UpdateEnvStatusFlags, при успехе ResetRingsAndStep и UpdateLightsAndState.
    void UpdateEnvAndLights();
    // 0x54E110 - окружение машины за кадр: зоны под точкой, пожар, шаг позы, ведущая седловая
    // точка либо лучи оснований, дорога под машиной. Биты *outFlags: 8 - седло не перегружено,
    // 0x10 - на дороге, 0x20/0x40 - флаги зон, 0x100 - вертолёт. 0 - кадр пропущен (обработка
    // выключена либо состояние пришло по сети).
    int32 UpdateEnvStatusFlags(int32* outFlags);
    // 0x54D620 - кадр машины, чьё состояние приходит по сети или из реплея: распаковка NetVehIn в
    // поля машины, частицы и SlaveRun.
    void RunFromNetState();
    // Вращение колёс машины, которую ведёт другая станция: по её скорости
    void SpinSlaveWheels();
    // 0x54FF10 - визуальное состояние за кадр: уровень повреждений, искры удара, качка кабины,
    // флаги фар в NetVehIn, флажки трассы, события ударов, тряска колёс, частицы, мигалка.
    void UpdateLightsAndState();
    // 0x54EEB0 - сброс колец событий удара и шаг слота 20 бокса.
    void ResetRingsAndStep(int32 envFlags);
    // 0x5461F0 - разослать уровни повреждения 17 зон и общий износ (пакет 11); общий износ
    // попутно кладётся в NetVehIn::mTotalWear.
    void SendDamageState();
    // 0x546310 - разослать 11 событий удара (пакет 7).
    void SendImpactEvents();
    // 0x555370 - уровень повреждения зоны 0 по зонам 1..3.
    void UpdateDamageLevel();
    // 0x54CB20 - проба "hit_flags_object" от прошлой седловой точки.
    void UpdateHitFlags();
    // 0x54D040 - события кольца ударов за кадр детальной машины.
    void CollectImpactEvents();
    // 0x554600 - откат позы и скоростей на прошлый кадр.
    void ReturnToLastPose();
    // 0x551900 - частицы машины за кадр: выхлоп, пыль из-под колёс, дым пожара, пар у передних
    // колёс. В реплее - раз в 1/|скорость| кадров.
    void EmitParticles();
    // 0x5528D0 - тень по точкам контакта и, ночью либо в дождь, отложенные эффекты четырёх фар:
    // блик на мокрой дороге, ореол, пылинки.
    void BuildShadowAndLightFlares();
    // Шаг эффектов: тени и блики машин, видимых в кадре
    static void BuildVisibleShadowsAndFlares();
    // Лампы фар машин в виде этого кадра и тех, до кого в прошлом кадре дошёл обход света;
    // остальным - погашены
    static void UpdateAllHeadlightLamps();
    void UpdateHeadlightLamps();
    // Данные кадра: матрицы колёс машин-гостей по принятому состоянию
    static void UpdateGuestWheels();
    // Видимость машин в кадре: сфера машины против пирамид главного вида и зеркала
    static void UpdateFrameVisibility();
    // Вторая машина автопоезда: полуприцеп у тягача, тягач у полуприцепа
    virtual Vehicle* GetCoupledVehicle() { return nullptr; }
    // Лучи фар, стоп-сигналы и задний ход всех машин - источники главного вида
    // отложенного освещения; зовётся в начале G-фазы
    static void SubmitDeferredLights();
    static constexpr int32 kMaxLights = 6;
    // Огни машины в мире для отложенного освещения: лучи фар режима beamMode
    // (kHeadlightsOff - без лучей), стоп-сигналы и задний ход, если горят; огни
    // разбитых зон износа пропускаются. out - на kMaxLights, возврат - число огней
    int32 GatherLights(int32 beamMode, VehicleLight* out);
    // Машина, за которой следит камера (в повторе - просматриваемая)
    bool IsViewerVehicle() const;
    // Машина игрока или её прицеп
    bool IsOwnVehicle() const;
    // Огни машины подаются в кадр отложенного освещения: не вертолёт и не дальше
    // HeadlightSettings::mMaxDistance от камеры
    bool IsInDeferredLightRange();
    // Лучи фар подаются: машина камеры или включены фары чужих машин (gRemoteHeadlightsEnabled)
    bool HasDeferredBeams() const;

    // --- Столкновения и вина (VehicleGuilt.cpp) ---
    // 0x54EF90 - последнее нарушение: бокс второй машины, вид и масштаб.
    MovingBox* GetIncident(int32* outKind, float* outScale);
    // 0x54EFD0 - разбор свежего столкновения с предметом из field_390.mHitOwner: вид нарушения
    // 1..6 относительно полосы и второй машины в запись mIncident*. Возврат - бокс второй машины
    // либо nullptr.
    MovingBox* ClassifyCollision();

    // --- Ремонт и пожар (VehicleRepair.cpp, VehicleFire.cpp) ---
    // 0x555EC0 - ремонт всех 27 записей распада Car_V одним бюджетом.
    int32 RepairAllDecayRecords(float* budget);
    // 0x5554E0 - тело слота 20 "полное ТО".
    int32 RestoreAllWearBody(float fraction);
    // 0x549450 - потушить горящую машину. byRepair == 0 - огнетушителем (kCurveExtinguisher, без
    // зарядов не тушит, последний заряд - сообщение 100).
    void ExtinguishFire(int32 byRepair);

    // --- Листья MakeNewPos ---
    // 0x548E50 - выбор vehin-состояния Car_V по соседу field_DB4[0]: 3 (детальная физика) рядом
    // с детальным соседом, при проскальзывании колёс или попадании на мину, иначе 1; затем при
    // сближении бокс получает детализацию коллизии 3.
    void UpdateVehinStateByNeighbour();
    // 0x549180 - аварийный "limit": битые поза, скорость и угловая скорость заменяются снимком
    // прошлого кадра либо приводятся к пределу и раздаются задаче.
    int32 LimitMotionState();
    // 0x54A2C0 - коэффициент визга шин от скорости: 0.3 до 5, линейно до 1.0 к 20.
    static double SkidSpeedFactor(float speed);
    // 0x56EEF0 - громкость плеска колёс по луже. pos/dir не читаются; flags: бит 1 - field_4B4
    // бокса, бит 0 - поверхность 4/7/9.
    static void UpdateWheelSplashSound(Vector3 pos, Vector3 dir, double speed, int32 flags);
    // 0x5481E0 - снимок Car_V прошлого кадра в поля mIn*, точки и нормали четырёх опор в
    // mNetVehIn, следы шин, флаги переключения передач и мина под колесом.
    void MakeVehIn(CarVBase* car);

private:
    // --- Блоки тела MakeNewPos (VehicleNewPos.cpp) ---
    Matrix IntegrateBoxPose(float dt);
    void UpdateSpeedSnapshot(const Vector3& velocity);
    void UpdateAngularMomentum(const Matrix& pose);
    void NewPosFreeFlight(float dt, Matrix& pose);
    void NewPosCopter(Matrix& pose);
    void NewPosFarTraffic(Matrix& pose);
    void NewPosReplay(Matrix& pose);
    int32 NewPosSaddle(float dt, Matrix& pose);
    void LimitSaddlePitch();
    int32 NewPosCarV(float dt, Matrix& pose);
    int32 ComputeWalkMode(const Matrix& pose, float dt);
    void SnapshotCarVHud();
    void UpdateSkidIntensity();
    void NewPosCommit(float dt, const Matrix& pose);
    void EmitWheelClods();
    void UpdateWheelSplashes();
    void UpdateWheelVisuals();

    // Огни этой машины в список вида отложенного освещения
    void AddDeferredLights();
};

// Звено глобального списка машин (ветка VehicleBase). Промежуточный шаг через VehicleBase
// обязателен в обе стороны: прямое приведение Vehicle* <-> ListItem* неоднозначно.
inline ListItem* VehicleToLink(Vehicle* veh) {
    return static_cast<VehicleBase*>(veh);
}
inline Vehicle* VehicleFromLink(ListItem* link) {
    return static_cast<Vehicle*>(static_cast<VehicleBase*>(link));
}

// 0x446F90 - нанести игроку ущерб (репутация, деньги, сообщения).
void VehicleHitPlayer(PlayerId player, double amount, int32 kind);
