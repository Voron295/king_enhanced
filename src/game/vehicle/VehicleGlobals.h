#pragma once
#include "core/DoubleLinkedNode.h"
#include "core/common.h"
#include "math/Vector3.h"

class OvlBase;

class BlockBase;
class Sound;
class TheGame;
class Vehicle;
class VrStateObj;
struct ListItem;
struct ShapeParams;
struct TechData;

// 0x6EF218 - голова глобального списка машин: link-часть первого узла или null.
inline ListItem* gVehicleListHead = nullptr;

// 0x6EF220 - назначение не установлено: только обнуление при завершении сессии
// и одно сравнение в обновлении огней тягача.
inline int32 gDword6EF220 = 0;

// Спавн машин из записей реестра модулей.

// 0x6F3438 - прежний ModuleRegistry::mLoadCb, сохранённый перед установкой
// CreateVehicle; тот зовёт его первым и при ненулевом результате выходит.
typedef int (*ModuleLoadCallback)(VrStateObj*, int);
inline ModuleLoadCallback gPrevModuleLoadCb = nullptr;
// 0x6F343C - прежний ModuleRegistry::mUnloadCb.
inline ModuleLoadCallback gPrevModuleUnloadCb = nullptr;

// 0x67F878 - id записи реестра, которую CreateVehicle разворачивает прямо
// сейчас; его читают конструкторы машин.
inline int32 gCreatingVehicleVrId = -1;

// 0x696C7C - truck.ini [CAR] "helicopters" (по умолчанию "on"): гейтит и
// InitHelicopters, и каждый AddHelicopter.
inline int gUseHelicopters = 0;

// 0x6F34CC - счётчик живых машин классов 100/101.
inline int32 gLiveVehicleCount = 0;

// 0x696360 - машина игрока.
inline Vehicle* gPlayerVehicle = nullptr;

// Две опции из потока "stat" сохранённой игры: rec[0] % 2 и rec[1] % 3; смысл
// не установлен. Читаются только при PlayerData::mRole == 1: gSaveStatOpt0 (0/1)
// задаёт стартовый mCabState.mSteerFsm (0 либо 2), gSaveStatOpt1 (0..2) кладётся
// в Vehicle+0x51B8.
inline int32 gSaveStatOpt0 = 0; // 0x6F3330
inline int32 gSaveStatOpt1 = 0; // 0x6F3334

// 0x697888 - таблица tech-параметров (80 записей)
extern TechData* const gTechData;

// 0x6CE350 - границы классов техники (индекс первой записи класса): [0] CARS,
// [1] LORRIES, [2] TRACTORS, [3] SEMI-TRAILERS, [4] TRAILERS, [5] HELICOPTERS,
// [6] копия счётчика
inline int gTechClassFirst[7] = {};

// 0x4E4279 - свёртка угла в (-pi, pi]. Константы - double с 7 знаками (не pi),
// промежуточное значение округляется до float на каждой итерации.
inline double WrapAnglePi(float a) {
    if (a >= 0.0f) {
        while ((double)a > 3.1415926) {
            a = (float)((double)a - 6.2831852);
        }
    } else {
        while ((double)a < -3.1415926) {
            a = (float)((double)a + 6.2831852);
        }
    }
    return a;
}
inline float gCoplanarThreshCoeff        = 0.0446804278f; // 0x6749F0 - множитель порога компланарности колёс
inline const float gSuspTravelFraction   = 0.75f;         // 0x674414 - доля хода подвески для опорной точки геометрии
inline const float gSteerLimit           = 0.785398185f;  // 0x674408 - предельный угол поворота руля
inline const float gEngineStopFadeTime   = 2.98000002f;   // 0x67440C - затухание звука остановки двигателя и окно сцепления
inline const float gTireLateralGripScale = 2.0f;          // 0x674404 - множитель боковой силы шины при аркадной управляемости
inline float gSinTable[360]              = {};            // 0x696EE0 - табличный синус с шагом 1 градус, наполняет SetupSinTableAndOthers
inline const float gRadToDegIndex        = 57.2957802f;   // 0x6735D0 - 180/pi: радианы в индекс gSinTable

// Отклик поверхности и материала под колесом.
inline int gSurfaceCfgFlag            = 0;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       // 0x69786C - конфиг качества (1 - режим дождя и грязи)
inline float gSurfaceRespMul          = 0.0f;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    // 0x696BFC - финальный множитель сцепления
inline const float gMaterialCoeff[28] = {0.0f, 0.100000001f, 0.200000003f, 0.300000012f, 0.300000012f, 0.100000001f, 0.200000003f, 0.200000003f, 0.300000012f, 0.400000006f, 0.100000001f, 0.200000003f, 5.0f, 5.0f, 0.0f, 0.0500000007f, 1.5f, 3.0f, 0.600000024f, 0.0500000007f, 1.0f, 0.600000024f, 0.600000024f, 1.0f, 0.0500000007f, 1.5f, 5.0f, 5.0f};                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     // 0x6976A8 - парная таблица коэффициентов по материалу ([mat] и [mat+14])
inline const float gMaterialTable[85] = {0.0f, 0.600000024f, 0.550000012f, 0.300000012f, 0.300000012f, 0.449999988f, 0.449999988f, 0.300000012f, 0.449999988f, 0.200000003f, 0.600000024f, 0.449999988f, 0.0f, 0.0f, 0.0f, 0.5f, 0.349999994f, 0.300000012f, 0.300000012f, 0.400000006f, 0.349999994f, 0.300000012f, 0.349999994f, 0.200000003f, 0.5f, 0.349999994f, 0.0f, 0.0f, 0.0f, 0.800000012f, 0.600000024f, 0.200000003f, 0.300000012f, 0.800000012f, 0.449999988f, 0.300000012f, 0.449999988f, 0.200000003f, 0.699999988f, 0.699999988f, 0.0f, 0.0f, 0.0f, 0.699999988f, 0.349999994f, 0.200000003f, 0.300000012f, 0.699999988f, 0.349999994f, 0.300000012f, 0.349999994f, 0.200000003f, 0.5f, 0.25f, 0.0f, 0.0f, 0.0f, 0.600000024f, 0.800000012f, 0.400000006f, 0.300000012f, 0.5f, 0.5f, 0.300000012f, 0.449999988f, 0.200000003f, 0.5f, 0.800000012f, 0.0f, 0.0f, 0.0f, 0.5f, 0.800000012f, 0.400000006f, 0.400000006f, 0.449999988f, 0.5f, 0.300000012f, 0.5f, 0.200000003f, 0.5f, 0.800000012f, 0.0f, 0.0f, 0.0f}; // 0x697718 - таблица коэффициентов сцепления ([28*row + 14*cfg + mat])
inline TheGame* gViewProvider         = nullptr;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 // 0x6EF21C - TheGame сессии машин (кладёт InitGameSessionVehicles), отдельный от gTheGame
inline int gClutchConfigFlag          = 0;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       // 0x696C6C - альтернативный режим сцепления, truck.ini [CAR] "ASTS"
inline float gSteeringTuning          = 0.200000003f;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            // 0x67484C - множитель отклика руля (UpdateSteering пишет 2.0 или 0.66 за кадр)

// 0x6796BC - верхняя граница случайной фазы колёс rand()*X/32768.
inline const float gVehicleRandRange = 5.0f; // 0x6796BC
// Биты gVehicleEnvFlags
enum : int32 {
    kVehicleEnvProcessing = 1,
    // Гасит бит "на дороге" в результате UpdateEnvStatusFlags
    kVehicleEnvIgnoreRoad = 2,
    // Бокс с детализацией kBoxDetailBox переводится в kBoxDetailBall
    kVehicleEnvForceBall = 4,
    // Каждый кадр возвращать машину в последнюю позу
    kVehicleEnvReturnToLastPose = 8,
};
// 0x6796B0 - флаги окружения машин UpdateEnvStatusFlags, по умолчанию
// kVehicleEnvProcessing | kVehicleEnvIgnoreRoad.
// kVehicleEnvProcessing переключают отладочные Ctrl+J / Ctrl+K.
inline int32 gVehicleEnvFlags = kVehicleEnvProcessing | kVehicleEnvIgnoreRoad;
// 0x6796C4 (=60.0f) - время горения машины до выгорания, с.
inline const float gVehicleFireDuration = 60.0f;
// 0x6F340C - звук всплеска при въезде в воду (грузит TheGame "splashSound")
inline Sound* gSplashSound = nullptr;
// 0x6796B4 (=3.0f) - ширина полосы и 0x6796B8 (=2.0f) - допуск к краю полосы
// в классификации столкновения.
inline const float gTrafficLaneWidth  = 3.0f;
inline const float gTrafficLaneMargin = 2.0f;
// 0x6796CC..0x6796DC - качка кабины UpdateLightsAndState: затухание за 0.1 c,
// пределы крена/тангажа (5 градусов), усиления по ускорению.
inline const float gCabRockDamping    = 0.600000024f;
inline const float gCabRollLimit      = 0.0872664601f;  // 0x6796D0
inline const float gCabPitchLimit     = 0.0872664601f;  // 0x6796D4
inline const float gCabRollAccelGain  = 0.00700000022f; // 0x6796D8
inline const float gCabPitchAccelGain = 0.00499999989f;
// 0x6EF2C0 / 0x6EF2C4 (BSS) - усиления качки кабины по угловому ускорению.
inline const float gCabRollSpinGain  = 0.0f;
inline const float gCabPitchSpinGain = 0.0f;

// 0x679EA0 - префикс "daf": гейт "тяжёлая техника, кроме DAF" в
// Vehicle::InitFromTechData.
inline const char* const gDafPrefix = "daf"; // 0x679EA0

// Профилировка: счётчик итераций пробы и накопленное время.
inline int gProbeIterCount = 0;      // 0x697680

inline double gProbeAccumTime = 0.0; // 0x697678

// Дефолтные ShapeParams при попадании в obj-стену без собственных параметров.
extern ShapeParams gDefaultObjShapeParams[1]; // 0x697698

inline int gConfTraceRoad = 0;                // 0x696C08 - verbosity дорожной трассировки

// 0x696C04 - "bolvan_show", отладочные оверлеи машин: 0/1 из ini, с клавиатуры
// перебирается {1,2,3}.
inline int32 gConfBolvanShow = 0;
// 0x696C0C - опция "trace_veh", 0x696C84 - "show_guilty"
inline int32 gConfTraceVeh = 0;
inline int32 gShowGuilty   = 0;

// 0x696BFA - опция "полная дорожная трассировка коллизии колеса"; копируется в
// CarVCabState::mUseRoadTrace.
inline int16 gWheelRoadTraceOption = 0;

// 0x696348 - гейт ветки локального игрока (!= 0 - ветка игрока в run
// пропускается; писатель не найден)
inline int32 gPlayerRunGate = 0;
// 0x696368 - боковой "вылет" игрока за полосу: fabs(смещение) - (halfLane + sideMarginScaled)
inline double gPlayerLaneExcess = 0.0;

// 0x696C00 - стартовая упругость удара MovingBox (ReadSomeOptions кладёт 0.5).
inline float gDefaultRubberCoeff = 0.0f;

// 0x6F63F8 - гравитация MovingBox по умолчанию. MovingBox::init0 перезаписывает
// ею mGravity, посчитанную SetMassAndInertia.
inline Vector3 gDefaultGravity = {0.0f, 0.0f, -9.80000019f};

// 0x6974C8 - числитель покомпонентного деления: Car_V::mLocalAngVelScale =
// gUnitVector / mAngScale.
inline Vector3 gUnitVector = {1.0f, 1.0f, 1.0f};

// Границы классов техники в gTechData (индекс первой записи класса).
// Полуприцепы - полуинтервал [gTechClassFirstSemiTrailers, gTechClassFirstTrailers).
inline int& gTechClassFirstSemiTrailers = gTechClassFirst[3]; // 0x6CE35C

// 0x6CE358 - тягачи: [gTechClassFirstTractors, gTechClassFirstSemiTrailers)
inline int& gTechClassFirstTractors = gTechClassFirst[2];

inline int& gTechClassFirstTrailers = gTechClassFirst[4]; // 0x6CE360

// Нормировки скорости демпфера подвески: v/gSuspDampVelRef - аргумент веток
// сжатия, v/gSuspReboundVelRef*mSuspDampC - сила ветки отбоя.
inline const float gSuspDampVelRef = 1.0f;            // 0x674454

inline const float gSuspReboundVelRef = 0.800000012f; // 0x674450

// Укладка кузова.
inline float gTippingDamperBase = 0.5f;          // 0x67445C - база экспоненциального демпфера

inline float gTippingRotStrength = 0.200000003f; // 0x674458 - база силы поворота укладки

// 0x697690 - дополнительный крен кузова на 10 градусов.
inline int gRun1ExtraTilt = 0;

// 0x674460 - включатель суб-шагового солвера: 0 - всегда run1 даже при vehin > 1.
inline const int gSubstepSolverEnabled = 1;

// Глобальные узлы .b3d и звуковые ресурсы техники, наполняет InitVehicleNodes.

// Гудки. Имена по роли у потребителя: обычный гудок - ресурс "carhornSound",
// тяжёлый - "hornSound".
inline Sound* gHornSound        = nullptr; // 0x6EF284 - обычный ("carhornSound")
inline Sound* gHornSoundHeavy   = nullptr; // 0x6EF288 - масса tech >= 4000 ("hornSound")
inline Sound* gHornSoundBig     = nullptr; // 0x6EF28C - "bighornSound"
inline Sound* gHornSoundSpecial = nullptr; // 0x6EF290 - улучшенный (mResponseCurves[kCurveHorn].mIndex != 0, "hornupgrSound")

inline Sound* gShieldSound = nullptr;      // 0x6EF280 - "shieldSound"

// Узел "k50" и его ресурс класса машины.
inline BlockBase* gK50Node      = nullptr; // 0x6EF228 - "k50"
inline OvlBase* gK50CarClassRes = nullptr; // 0x6EF224 - "k50_car_cl"

// 0x6EF210 - счётчик ссылок на ресурс класса машины для вертолётов
// (mCarClass == 5); у остальных классов ту же роль играет
// gVehicleNodes[techId].mCarClassFlag[slot]. Растёт в InitFromTechData,
// убывает в деструкторе Vehicle, на нуле ресурс выгружается.
inline int gUnk6EF210 = 0; // 0x6EF210

// Милицейские проблесковые узлы и факел выхлопа.
inline BlockBase* gCopGlowRed      = nullptr; // 0x6EF274 - "CopGlowRed"
inline BlockBase* gCopGlowBlue     = nullptr; // 0x6EF278 - "CopGlowBlue"
inline BlockBase* gSwitchFlameNode = nullptr; // 0x6EF27C - "SwitchFlame"
inline BlockBase* gFlameLampNode   = nullptr; // 0x6EF294 - "flame_lamp"
inline BlockBase* gFlameSpaceNode  = nullptr; // 0x6EF298 - "FlameSpace"

// Ресурсы-эффекты отражения света фар/стопов/задних огней.
inline void* gEffectHLReflection = nullptr; // 0x6EF29C - "effect_HLReflection"
inline void* gEffectSLReflection = nullptr; // 0x6EF2A0 - "effect_SLReflection"
inline void* gEffectBLReflection = nullptr; // 0x6EF2A4 - "effect_BLReflection"

// Ключевые узлы тех же отражений (общие для всей техники).
inline BlockBase* gHlrKeyL = nullptr; // 0x6EF2A8 - "HLRKeyL"
inline BlockBase* gHlrKeyR = nullptr; // 0x6EF2AC - "HLRKeyR"
inline BlockBase* gBlrKeyL = nullptr; // 0x6EF2B0 - "BLRKeyL"
inline BlockBase* gBlrKeyR = nullptr; // 0x6EF2B4 - "BLRKeyR"
inline BlockBase* gSlrKeyL = nullptr; // 0x6EF2B8 - "SLRKeyL"
inline BlockBase* gSlrKeyR = nullptr; // 0x6EF2BC - "SLRKeyR"
