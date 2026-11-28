#pragma once
#include "core/common.h"
#include "game/vehicle/copter/CopterPilot.h"
#include "game/vehicle/copter/CopterWay.h"
#include "math/Matrix.h"

#include <stddef.h>

class BlockBase;
class MovingBox;
class Vehicle;

// Лётный объект вертолёта, висит на Vehicle. Не наследник Vehicle и не
// полиморфный класс; деструктор обязан остаться тривиальным.
class VehicleCopterData {
public:
    Matrix mPose;                  // поза вертолёта
    Matrix mPoseInv;               // её обратная
    BlockBase* mRoom {};           // комната (блок); Init0 читает mRoom->mName
    Vector3 mVelocity;             // линейная скорость (SetVelocity)
    Vector3 mAngularVelocity;      // угловая скорость; .z - рыскание
    float mPitchCmd {};            // команда тангажа (UpdatePose: pi/16 * mSpeed)
    CopterWay mWay;                // маршрут (0xBBC)
    int32 mOnRoute {};             // кадр ведения по маршруту (FollowRoute: 1)
    float mBlinkTime {};           // начало вспышки мигалки
    int32 mBlinkOn {};
    BlockBase* mSearchLightKey {}; // узлы модели (BindKeys)
    BlockBase* mBlinkLightKey {};
    BlockBase* mStaticLightKey {};
    Vector3 mGroundPoint; // точка пробы вниз (collision_protection)
    Vector3 mObstaclePoint;
    Vector3 mObstacleNormal;
    int32 mAvoidTurnSign {}; // -1/0/1
    // Коэффициенты затухания скоростей, каждый кадр пересчитывает
    // collision_protection; ResetFlightState ставит 0.99f.
    float mDecayLateral {0.99f}; // 0.9^(10dt)
    float mDecayForward {0.99f}; // 0.99^(10dt)
    float mDecayVertical {0.99f};
    float mDecayAngular {0.99f}; // 0.92^(10dt)
    float mDecayPitch {0.99f};
    float mPitch {};             // угол тангажа (UpdatePose)
    // Значения mBehaviourState и mResumeState. Значение 2 встречается только
    // вместе с kCopterStartup, его смысл не установлен
    enum : int32 {
        // Набор крейсерской высоты после Init0
        kCopterStartup = 1,
        // Зависание и поиск разыскиваемой цели
        kCopterHover = 3,
        // Возврат к дороге по маршруту
        kCopterToRoad   = 4,
        kCopterApproach = 5,
        kCopterChase    = 6,
        kCopterArrest   = 7,
        kCopterAttack   = 10,
        // Возврат по маршруту с зависанием в конце
        kCopterReturn = 11,
    };
    int32 mBehaviourState {kCopterHover}; // режим поведения; Reset: kCopterHover, Init0: kCopterStartup.
                                          //         Уходит в запись выгрузки (~Vehicle)
    int32 mResumeState {};                // режим погони, в который вернуться,
                                          //         когда цель снова видна (kCopterChase/kCopterAttack)
    int32 mAttackPass {};                 // kCopterAttack: 0 - заход, 1 - проход
    Vehicle* mTarget {};                  // цель; ~Vehicle валидирует её
                                          //         через FindVehicleInList
    Vehicle* mTargetTrailer {};           // полуприцеп цели
    Vector3 mHomePos;                     // Init0: позиция позы (pose->pos)
    float mStreamRadius;                  // радиус стриминга и поводка от mHomePos:
                                          // Reset ставит 300.0f, ctor - аргумент
                                          // (в Copter_load 600.0f)
    int32 mRoomId {-1};                   // ctor: -1, Init0: id домашней комнаты
    // Значения mVisibility и результата CheckTargetVisible
    enum : int32 {
        kVisibilityNoTarget = -1,
        kVisibilitySeen     = 0,
        // Не видна дольше 60 с
        kVisibilityLostLong = 1,
        kVisibilityLost     = 2,
    };
    int32 mVisibility {};      // кэш CheckTargetVisible
    float mLastSeenTime {};    // GetGameTickCount последней видимости
                               //         цели; вход в kCopterChase/kCopterAttack тоже ставит его
    int32 mFiring {};
    float mLeftGunTime {};     // время выстрела ствола GunLeftKey
    float mRightGunTime {};    // время выстрела ствола GunRightKey
    int32 mMuzzleFlash {};     // фаза вспышки 0..3
    BlockBase* mGunLeftKey {}; // узлы модели (BindKeys)
    BlockBase* mGunRightKey {};
    float mYawWanderPhase {};  // блуждание в патруле (collision_protection)
    float mYawWanderRate {};
    float mLiftWanderPhase {};
    float mLiftWanderRate {};
    // Значения mPursuitPhase
    enum : int32 {
        kPursuitPhaseNone = 0,
        // Цель выбрана, ждём её видимости
        kPursuitPhaseAcquire = 1,
        // Погоня с приказом остановиться
        kPursuitPhaseOrderStop = 2,
        // Погоня с предупреждением о стрельбе
        kPursuitPhaseWarn = 3,
        // Ожидание перед атакой
        kPursuitPhaseEscalate = 4,
        kPursuitPhaseAttack   = 5,
        kPursuitPhaseArrest   = 6,
    };
    int32 mPursuitPhase {kPursuitPhaseNone};
    float mPursuitPhaseTime {}; // GetGameTickCount входа в фазу
    float mTargetStopTime {};   // gViewProvider->mTimePassed, пока цель
                                //         не стоит
    CopterPilot mPilot;
    int32 mInitFailed {};       // Reset: 0; Init0 ставит 1, если точка
                                //         спавна не легла ни на дорогу, ни на
                                //         комнату. Copter_load читает его сразу
                                //         после ctor'а и сносит объект

    // 0x561640
    VehicleCopterData(BlockBase* room, const Matrix* pose, float streamRadius);

    // 0x5614C0 - привести объект в исходное состояние (позы =
    // Identity, комната = 0, параметры по умолчанию) + ResetFlightState.
    void Reset();

    // 0x561580 - лётное состояние в исходное: обе скорости в ноль,
    // десяток счётчиков в ноль, пять коэффициентов = 0.99f.
    void ResetFlightState();

    // 0x561790 - привязать вертолёт к комнате и дороге.
    void Init0(BlockBase* room, const Matrix* pose);

    // 0x561CA0 - принять новую позу и комнату (room - указатель на блок).
    void SetPose(void* room, const Matrix* pose);

    // 0x561AE0 - привязать ключевые узлы: "SearchLightKey",
    // "BlinkLightKey", "StaticLightKey", "GunLeftKey", "GunRightKey" ищутся в
    // модели, следом ставятся стартовые векторы ориентации.
    void BindKeys(BlockBase* model);

    // 0x561D00 - линейная скорость.
    void SetVelocity(const Vector3* v);

    // 0x561CE0 - угловая скорость.
    void SetAngularVelocity(const Vector3* w);

    // 0x566310 - включить режим state, если нашлась цель:
    // targetId == 0 - любая разыскиваемая машина, иначе машина с этим владельцем.
    // Режим 11 включается и без цели.
    void TrySetBehaviourState(int32 state, int32 targetId);

    // 0x566280 - смена режима поведения.
    void SetBehaviourState(int32 state);

    // 0x565FB0 - ближайшая машина-цель: при anyWanted - с
    // флагом розыска задачи, иначе с владельцем ownerId (0 - любая); nullptr - нет.
    Vehicle* FindTarget(int32 anyWanted, int32 ownerId);
    // FindTarget(1, 0).
    Vehicle* FindWantedTarget() { return FindTarget(1, 0); }
    // FindTarget(0, ownerId).
    Vehicle* FindTargetByOwner(int32 ownerId) { return FindTarget(0, ownerId); }
    // FindTarget(0, 0).
    Vehicle* FindNearestTarget() { return FindTarget(0, 0); }

    // 0x568740 - кадр вертолёта; при mVehinMode == 5 зовёт Vehicle::make_new_Pos.
    void Run();

    // 0x568020 - автомат фаз погони по полицейской стадии цели.
    void UpdatePursuit();

    // 0x566350 - видимость цели: -1 нет цели, 0 видна,
    // 1 не видна дольше 60 с, 2 потеряна. Проверка лучом не чаще раза в секунду.
    int32 CheckTargetVisible();

    // 0x5661E0 / 0x566220 / 0x566250 - взять цель и
    // включить режим 6 (погоня) / 10 (атака) / 7 (арест); nullptr - ничего.
    void StartChase(Vehicle* target);
    void StartAttack(Vehicle* target);
    void StartArrest(Vehicle* target);

    // 0x567D50 - вести маршрут; дальше 200 м от дороги - телепорт
    // на 10 м над дорогой, дальше ~548 м от дома - телепорт домой.
    void KeepNearRoad();

    // 0x568610 - огонь и вспышки стволов.
    void UpdateGuns();

    // 0x567B40 - выстрел по цели с кулдауном 0.14 с, стволы по очереди.
    void Fire();

    // 0x561BC0 - ночной свет и мигалка; зовёт Vehicle::Render.
    void UpdateLights();

    // 0x562BB0 - тормозной путь: шаги тангажа против
    // хода по 3*dt, пока продольная скорость выше 0.1 (не больше 1000 шагов).
    // mPitchCmd на время симуляции подменяется и восстанавливается.
    double StopDistance(const Vector3* forward);

    // 0x563420 - окружность разворота от pos (курс dir, ось
    // turnAxis со знаком yawRate, радиус |speed / yawRate|) против плоскости
    // planePoint/planeNormal. Возврат - число точек пересечения, 0 - нет или
    // нет поворота; outPoint - точка, outArc - длина дуги до неё, outDir -
    // касательная в ней.
    static int32 CrossPlaneCircle(const Vector3* planePoint, const Vector3* planeNormal, const Vector3* pos, const Vector3* dir, float speed, const Vector3* turnAxis, float yawRate, Vector3* outPoint, float* outArc, Vector3* outDir);

private:
    static constexpr float kHalfPi = 1.5707963705062866f;
    // Предел скорости рыскания
    static constexpr float kMaxYawRate = 2.094395160675049f;

    // Результаты проб одного кадра collision_protection.
    struct AvoidContext;

    // 0x563590 - автопилот: затухания, высота над землёй, курс на
    // цель-точку, облёт препятствий симуляцией поворота, удержание высоты.
    void CollisionProtection();
    // Проба земли вниз (до 4 удлинений) -> mGroundPoint.
    void ProbeGround(const AvoidContext& ctx);
    // Руль на цель-точку с мёртвой зоной и блужданием.
    void SteerToGoal(const AvoidContext& ctx);
    // Блуждание оси по KingRand.
    static void WanderAxis(float& phase, float& rate, float& axis);
    // Тормозной путь, проба вперёд, масштабы, уклон.
    void ProbeAhead(AvoidContext& ctx);
    // Пробы под +-45 град, окружности разворота, выбор
    // ближайшего препятствия. 1 - препятствие ближе дальней границы.
    int32 ProbeSides(AvoidContext& ctx);
    // Плоскость препятствия, сдвинутая к
    // вертолёту, против окружности разворота.
    int32 CrossObstacleCircle(const AvoidContext& ctx, const Vector3& point, const Vector3& normal, Vector3* outPoint, float* outArc, Vector3* outDir) const;
    // Выбор стороны объезда по симуляции поворотов.
    void AvoidObstacle(AvoidContext& ctx, float crossZ);
    // Симуляция поворота влево (dir > 0) / вправо до
    // пересечения плоскости препятствия; *dist - путь до него.
    int32 SimulateAvoidTurn(const AvoidContext& ctx, int32 dir, float rateCap, int32 maxSteps, float* dist) const;
    // Удержание запомненного объезда без препятствия.
    void HoldAvoidTurn(const AvoidContext& ctx);
    // Газ подъёма на высоту крейсера над mGroundPoint.
    void HoldCruiseHeight(float dt);

    // 0x562E40 - пересечение плоскости с окружностью вокруг
    // center с осью axis, проходящей через pos (ось - вертикаль).
    static int32 GetCrossPlaneCircle(const Vector3* planePoint, const Vector3* planeNormal, const Vector3* center, const Vector3* axis, const Vector3* pos, Vector3* outPoint, float* outArc, Vector3* outDir);

    // 0x566900 - мозг: по режиму выставляет оси пульта и цель-точку.
    // 1/2 - ручное управление, 3 - зависание, 4 - маршрут домой, 5 - над целью,
    // 6/7/10 - погоня / арест / атака, 11 - патруль.
    void Think();

    // 0x566550 - лететь по маршруту к дому; 1 - дом ближе
    // тормозного пути.
    int32 FollowRoute();

    // 0x566850 - гасить продольную скорость, цель-точка - ближайшая
    // машина.
    void HoverAndWatch();

    // 0x5664E0 - без цели и вне режимов 5/6/10 взять разыскиваемую
    // машину с полицейской стадией.
    void AcquireWantedTarget();

    // Горизонтальная проекция курса, нормированная.
    Vector3 FlatForward() const;

    // 0x561EC0 - интегратор позы по осям пульта: тангаж, рыскание,
    // крен от сноса, скорости с клампами и затуханием, новая поза и комната.
    void UpdatePose();

    // 0x561D50 - новый угол тангажа; thrust - тяга
    // вдоль курса.
    double PitchStep(float dt, float pitch, const Vector3& forward, float& thrust) const;
};
