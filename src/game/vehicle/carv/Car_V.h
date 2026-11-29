#pragma once
#include "core/common.h"
#include "game/road/Road.h"
#include "game/vehicle/carv/CarVBase.h"
#include "math/Matrix.h"
// PlayerId - псевдоним итератора, форвард-объявить нельзя: хватает мини-заголовка хендла
#include "game/ai/PlayerId.h"

#include <stddef.h>

class BlockBase;
class Vehicle;

// Car_V (vtable 0x64D2F4) - полная машина: база плюс блок AI-вождения, тень и владелец; создаёт CreateVehicle.
// Полуприцеп - объект базы. Удаляется через указатель на базу без виртуального деструктора, поэтому собственный
// деструктор должен оставаться тривиальным
class Car_V : public CarVBase {
public:
    int mAiStuckArmed {};    // детект застревания взведён (Run: скорость < 2 и нет
    double mAiStuckTimer {}; // таймер застревания, сек (порог 5.0 -> реверс;
    double mAiTurnTarget {}; // снимок mAiLateralOffset при входе в разворот (знак руля)
    Vector3 mAiForward;      // горизонтальный нормализованный forward кузова
    int mAiLaneSlot;         // выбранная полоса-слот (out LaneDecision; run шлёт *0.5 в SetPlayerLaneSlot); ConstructFull -> 2*mShadowSegIndex
    int mAiStepCount {10};   // число продольных шагов = (int)((halfLane+sideMarginScaled)/(mShadowStep*0.5)) (TrafficAheadLimiter); ConstructFull -> 10
    int mAiTrafficMask {};   // 9-битная маска занятых слотов впереди (out ScanTrafficAheadLaneMask)
    // Биты mAiStopFlags; любой выставленный бит держит mAiState в kAiStateStop
    enum : int32 {
        // Погоня не ведётся или машина слишком повреждена
        kAiStopIdle = 0x1,
        // Преследователь подъехал к цели
        kAiStopNearTarget = 0x2,
        // Стоянка по флагу игрока kFlagTimedStop
        kAiStopTimed = 0x4,
    };
    int mAiStopFlags {};
    // Значения mAiState
    enum : int32 {
        kAiStateStop    = 0,
        kAiStateDrive   = 1,
        kAiStateReverse = 2,
        kAiStateTurn    = 3,
    };
    int mAiState {kAiStateStop};
    enum {
        kAiLaneChangeCommitted = 0x2,
        kAiBlocked             = 0x8,
        kAiLaneLocked          = 0x10,
    };
    int mAiLaneFlags {};         // флаги полосы AI (k*): пишут LaneDecision и гонка
    int mAiAgainstRoad {};
    int mAiObeysTraffic {};      // Run: = !(флаги игрока & 0x80)
    int mShadowSegIndex;         // кламп индекса тени (ctor: rand() % 4)
    double mPursuitEventTime {}; // ConstructFull -> 0.0
    double mGuiltTimestamp {};   // ConstructFull -> 0.0
    double mShadowStep {3.5};    // шаг сегмента тени вдоль дороги (t/count; пишет CalcShadowStep).
    double mAiStopDistance {};   // Run: -1.0 либо float-параметр узла Vehicle
    double mAiLateralOffset {};  // IsVehicleNearPlayer: |v| <= 0.5 для выхода из ближнего режима
    Vehicle* mOwnerVehicle {};   // владелец (читает CalcShadowStep)
    double mHornHeldAt {-1.0};   // игровое время, когда машина упиралась в последний раз, с
    bool mHornSounding {};       // гудок звучит (упирается или доигрывает хвост)

    // 0x4D2810 - полный конструктор: базовый ctor и инициализация хвоста; порядок аргументов другой, чем у базы
    Car_V(int32 techId, BlockBase* room, Matrix pose);
    // 0x4D46A0 - индекс сегмента тени вдоль дороги: count = (int)((t+1.75)*2/7), mShadowStep = t/count, возврат
    // count-1 (+1 при флагах игрока 0x80000/0x8000000; кламп mShadowSegIndex; при флаге 0x4000 - ShadowIndexFromParity)
    int CalcShadowStep(double t);
    // 0x4D5FD0 - руление к точке пути: err = mAiPathPos - mAiPathTarget; команда = |err|*errGain - латеральный член
    // (curv*0.9|1.3 / mShadowStep, кламп +-0.5, мёртвая зона 0.05, при !(mAiLaneFlags&2) *= clamp(1-angle^2,>=0)*0.5,
    // / (2*max(0.1*speed, 0.5))) - угловой член (angle, мёртвая зона 0.1) -> SetAiSteerCommand
    void SteerTowardPoint(double errGain, double lateral, double roadAngle);
    // 0x4D6140 - регулятор скорости AI: зануляет mBrakeInput/mThrottleInput; desired = DesiredSpeed(...);
    // desired < 0.1 -> mBrakeInput = 1; перескор -> mBrakeInput = min((speed-desired)*0.2, 1)*TractionRatio;
    // разгон (desired*0.9 > speed) -> mThrottleInput = (desired-speed)*0.2*ClutchCapRatio, при speed < 10 и подъёме
    // roadPitch > 0.15707963 -> 1.0, иначе при контакте колёс 0..3, |руль| > 0.1 и добавке > 0.1 -> 0.1 (антибукс
    // в повороте). pos не читается
    void ThrottleBrakeGovernor(PositionId pos, double speedLimit, double roadAngle, double roadPitch);
    // 0x4D63C0 - лимитер дистанции до трафика впереди и гудок:
    // mAiStepCount = (int)((halfLane+sideMarginScaled)/(mShadowStep*0.5)); LaneDecision(...) с outs mAiLaneSlot/
    // mAiTrafficMask/mAiLaneFlags (её возврат отбрасывается); возврат = followDist из Scan (дефолт -1.0).
    // При (mAiLaneFlags&8) && !(mAiStopDistance >= 0) - гудок в позиции машины относительно камеры
    // (GetHornSound -> PlayPositionalHorn(точка, 20.0, 1.0, 2))
    double TrafficAheadLimiter(int lane, double halfLane, double sideMarginScaled, uint8 roadFlags, float lateralOffset);
    // Гудок машины, упёршейся в затор (held), и его хвост после освобождения пути (hornTail); зовётся каждый кадр
    void UpdateHorn(bool held);
    // Забывает, кто гудит: заявки живут в игровом времени сессии
    static void ResetHornClaims();
    // 0x4D6590 (слот 0) - покадровый драйвер машины: ветка локального игрока (RoadLateralOffset -> gPlayerLaneExcess),
    // ветка ручного газа (флаг игрока 4), AI-вождение (замеры дороги, стейт-машина 0-3 в mAiState, руление и газ,
    // стоп по флагу 0x8000000, застревание -> реверс); все выходы через RunPhysicsSubsteps
    void Run() override;
};

// 0x4D4420 - индекс тени по чётности: нечётная -> 0, чётная -> -1 (для a < 4 - чётность a+1 знаковым %2).
// CalcShadowStep возвращает его при флаге игрока 0x4000
int ShadowIndexFromParity(int a);
// 0x4D4780 - целевая скорость AI. Клампы по флагам игрока (0x4000/0x1000000 + reduceFlag -> 20); флаг 0x80 - буст
// догона лидера (d = (лидер.field_1F8 - свой.field_1F8)*0.002, d*|d|, кламп [-0.25(+хальв)..0.5], множитель 1+d
// на speedLimit и refSpeed); маска LookaheadPathCurvature (окно speedLimit*5): бит0 -> кап sqrt(|5/curv|) min 8;
// спуск outPitchRate < -0.015707963000000002 -> делитель fabs(rate)*63.661978322714404 (~200/pi, обе константы на 1 ULP
// от наивных); бит2 -> *consumed*0.02+1; крен или склон upAlignment < 0.8 -> квадратичный спад к полу 5; увод
// с полосы или угол (|roadAngle| > 0.1 | |lateralOffset| > 2.1) при v > 10 -> *0.6; чистая дорога и !reduceFlag
// -> refSpeed. Тормозной профиль по brakeDist: <= 0 -> без изменений, < 10 -> 0, иначе
// min(speedLimit, max(sqrt((d-10)*10), 5))
double DesiredSpeed(PlayerId player, int reduceFlag, double speedLimit, double roadAngle, double upAlignment, double lateralOffset, int invert, double refSpeed, double brakeDist);

// 0x4D4B10 - скан трафика впереди: int-маска 9 бит (0..8) занятых продольных слотов (шаг spacing*0.5);
// outFollowDist/outNearestDist пишутся при находках (вызыватель задаёт дефолты -1.0/1000.0). Вызыватель - LaneDecision
int ScanTrafficAheadLaneMask(Vehicle* veh, double speed, int invert, int reduceFlag, double halfLane, double spacing, double* outFollowDist, double* outNearestDist, float lateralOffset);
// 0x4D5840 - выбор полосы по маске Scan: *ioFlags бит 2 - commit смены (ставится, когда занята своя пара слотов
// lane+4/lane+5), бит 8 - "упёрся" (все кандидаты заняты / follow > 5 при reduceFlag / бит 0x10); каскады
// кандидатов *outLane: вниз lane-1..lane-4 (свободна пара ниже), вверх lane+1..lane+4 (гейты (lane+3+k)*spacing*0.5
// vs halfLane: первый нестрогий <=, остальные строгие <), затем возвраты вниз при (roadFlags&0xC)==0 и followRef<0,
// затем дальний диапазон vs halfLane+sideMarginScaled (все строгие <, + followRef<0). Возврат = *outNearestDist
// (дефолт 1000.0). *outMask = маска
double LaneDecision(Vehicle* veh, int lane, double halfLane, double sideMarginScaled, double spacing, uint8 roadFlags, double followRef, double speed, int invert, int reduceFlag, double* outFollowDist, int* ioFlags, int* outMask, int* outLane, float lateralOffset);
// 0x4D5CD0 - целевая скорость (м/с) машины, заспавненной в VR-модуле vrId; без записи в поля AI. -1.0 - запроса
// не существует (нет записи реестра, заспавненной машины, Car_V или водителя); 0.0 - флаг игрока 0x8000000 (стоп).
// Побочный эффект - CalcShadowStep пишет mShadowStep/mShadowSegIndex. Вызыватель - prescribeAdvance: результат * dt
// тика даёт продвижение записи по маршруту, отрицательный - переход на абстрактную модель скорости
double SpawnedVehicleDesiredSpeed(int32 vrId);
// Биты результата ProbeObstacles
enum : int32 {
    kObstacleLeft  = 0x1,
    kObstacleRight = 0x2,
    kObstacleSides = kObstacleLeft | kObstacleRight,
    // Ближе дистанции упреждения speed^2*0.1+3
    kObstacleNear = 0x4,
    // Ближе 2 м
    kObstacleTouching = 0x8,
    kObstacleCenter   = 0x10,
};
// 0x4D3900 - AI-проба препятствий, свободная функция. Возврат - маска: 1 лево, 2 право, 4 близко (< lookahead =
// speed^2*0.1+3), 8 вплотную (< 2 м), 0x10 центр-луч; в конце центр без лево/право -> (& 0xEF) | 2. probeRear:
// 0 - перед (углы MovingBox::mObstacleRayCorners[0..1]), 1 - зад ([2..3]). Фаза 2: 3 луча через
// room->ProcessColPoint(4): хит чужой машины (гейт относительной скорости rel.y < 1, своя дальность
// rel.y^2*0.1+3) или стены (mHitNormal.z < 0.5). Фаза 3: sharp-узлы вокруг середины передних углов, коридор
// |x|<=2 && 0<=y<=lookahead
int32 ProbeObstacles(Car_V* car, int32 probeRear);
