#pragma once
#include "core/common.h"
#include "game/vehicle/tech/TechDataAdd.h"
#include "math/Matrix.h"

#include <stddef.h>

class BlockContainer;
class BlockSpace;

// Значения TechData::mTechClass и Vehicle::mCarClass (секции .tch)
enum : int32 {
    kTechClassCars         = 0,
    kTechClassLorries      = 1,
    kTechClassTractors     = 2,
    kTechClassSemiTrailers = 3,
    kTechClassTrailers     = 4,
    kTechClassHelicopters  = 5,
};

// Значения TechData::mTrailerType (tech "trailer_type")
enum : int32 {
    // Не прицеп
    kTrailerTypeNone     = 0,
    kTrailerTypeDefault  = 1,
    kTrailerTypePlatform = 2,
    kTrailerTypeTank     = 3,
};

// Пер-tech таблица параметров машин (techData 0x697888, страйд 0x970; счётчик
// techDataCount 0x6CE34C). Заполняется парсером .tch (ReadTch) либо читается целиком
// из бинарного кэша vehicle.tech (ReadTechCache). В комментариях - ключ .tch-файла,
// из которого поле берётся, и преобразование, если значение хранится не как в файле.
struct TechData {
    Matrix mMatrix;           // 0x000 - матрица центра масс (Identity + pos = tech "CenterMassInB3D")
    Matrix mMatrixInv;        // 0x030 - обратная к mMatrix (CMatrix::GetInverse)
    float mMass;              // 0x060 - масса (tech "mass")
    float mWheelRadius;       // 0x064 - радиус колеса (tech "rwheel")
    float mWheelRadius1;      // 0x068 - радиус колеса (второй, tech "rwheel1")
    float mFuelTank;          // 0x06C - объём бака (tech "tank")
    float mFuelTimeEndurance; // 0x070 - tech "fuelTimeEndurance"
    // 0x074..0x0A4 - выходы перф-калькулятора, считаются только парсером .tch. Кроме
    // mTopSpeedFuelConsumption, никем не читаются, но нужны раскладке кэша vehicle.tech
    float mLoadedTankTime;                  // 0x074 - mKilometrage * 1000 / mLoadedTopSpeed
    float mTopSpeedTankTime;                // 0x078 - mTopSpeedRange * 1000 / mTopSpeed
    float mTopSpeed;                        // 0x07C - максимальная скорость без груза
    float mLoadedTopSpeed;                  // 0x080 - максимальная скорость под нагрузкой
    float mTopSpeedRpm;                     // 0x084 - обороты на mTopSpeed
    float mLoadedTopSpeedRpm;               // 0x088 - обороты на mLoadedTopSpeed
    float mLoadedTopSpeedThrottle;          // 0x08C - газ на mLoadedTopSpeed
    int mGearsCount;                        // 0x090 - число передач (номер последней заданной gear_trans_coeff, кламп 11)
    int mTopSpeedGear;                      // 0x094 - передача на mTopSpeed (минус один)
    int mLoadedTopSpeedGear;                // 0x098 - передача под нагрузкой (минус один)
    float mTopSpeedFuelConsumption;         // 0x09C - расход на mTopSpeed; цена пробега для AI
    float mFuelConsumption;                 // 0x0A0 - расход (tech "fuelConsumption", хранится /10; потом перезаписывается расчётом)
    float mTopSpeedRange;                   // 0x0A4 - запас хода на mTopSpeed
    float mKilometrage;                     // 0x0A8 - запас хода (tech "kilometrage", дефолт 50; парсер .tch перезаписывает его запасом хода под нагрузкой)
    float mAirPressCoeff;                   // 0x0AC - прижим (tech "air_press_coeff")
    float mAirResistCoeff;                  // 0x0B0 - лобовое сопротивление (tech "air_resist_coeff")
    float mAirSideResistCoeff;              // 0x0B4 - боковое сопротивление (tech "air_side_resist_coeff")
    float mFrontWheelThickness;             // 0x0B8 - толщина переднего колеса (tech "front_wheel_thickness"; разнос пятна контакта)
    float mRearWheelThickness;              // 0x0BC - толщина заднего колеса (tech "rear_wheel_thickness")
    float mMaxRotMomentum;                  // 0x0C0 - макс. момент вращения (tech "maxrotmomentum"; источник mRotMomentumCurve)
    float mEngineDragCoeff;                 // 0x0C4 - производное сопротивление двигателя (maxrotmomentum*0.2 / (2*tach))
    float mBrakePower;                      // 0x0C8 - тормозная сила (tech "breakpower")
    float mRearAxleCoeff;                   // 0x0CC - главная пара (tech "rear_axle_coeff")
    float mReverseTransCoeff;               // 0x0D0 - передаточное реверса (tech "reverse_trans_coeff"); вместе с mGearTransCoeff - массив 15 float по gear (0 - реверс)
    float mGearTransCoeff[14];              // 0x0D4 - передаточные передач (tech "gear_trans_coeff"), gear 1..14
    float mTachWithMaxPower;                // 0x10C - обороты максимальной мощности (tech "tach_with_max_power"; опорная шкала rpm в GearTopSpeed)
    float mCargoPickLoad;                   // 0x110 - грузоподъёмность (tech "cargo_and_body_pick_load"; дефолт 400 у CARS, 6000 у прочих)
    float mBodyMass;                        // 0x114 - масса кузова (tech "body_mass"; у CARS = mass/1000)
    float mBodyHeight;                      // 0x118 - высота кузова (tech "body_height"; у CARS = bbox.z/3)
    float mBodySquare;                      // 0x11C - площадь кузова (tech "body_square"; у CARS = bbox.x*bbox.y/3)
    Vector3 mCargoBottomCenter;             // 0x120 - низ груза (tech "center_of_cargo_bottom"; у CARS = ЦМ)
    int mDrivingWheels[8];                  // 0x12C - ведущие колёса (tech "driving_wheels", дефолт все 1)
    int mSteeringWheels[8];                 // 0x14C - управляемые (tech "steering_wheels", дефолт 1 1 0 0 0 0 0 0)
    int mTouchingRoadWheels[8];             // 0x16C - касающиеся дороги (tech "touching_road_wheels", дефолт все 1)
    Vector3 mObserverOffset;                // 0x18C - смещение камеры наблюдателя (tech "OV")
    float mViewerTangent;                   // 0x198 - тангенс(поворот Y) камеры наблюдателя (tech "tangViewer")
    Vector3 mInertia;                       // 0x19C - тензор инерции (tech "I", дефолт 500/200/500)
    Vector3 mRs[8];                         // 0x1A8 - точки подвески (tech "rs0".."rs3" - только первые четыре)
    Vector3 mAuxWheelRs[8];                 // 0x208 - точки подвески AddWheel-слотов [mNumWheels, mNumWheelSlots), .tch их не заполняет
    Vector3 mUnusedWheelVectors[8];         // 0x268
    int mRsAllSet;                          // 0x2C8 - все четыре rs заданы (частичный набор - фатальная ошибка)
    float mSuspensionOffset[8];             // 0x2CC - вычитается из mSuspension и mRs.z; обнуляется memset'ом, из .tch не заполняется
    float mSuspension[8];                   // 0x2EC - ход подвески (tech "suspension", дефолт 0.3)
    float mKs[8];                           // 0x30C - жёсткость пружины (tech "ks", дефолт 12500)
    float mCs[8];                           // 0x32C - демпфирование (tech "cs", дефолт 1.0)
    float mCollisionRadius;                 // 0x34C - радиус сферы столкновения (tech "CollisionRadius", дефолт 1.0)
    Vector3 mCollisionCenter;               // 0x350 - центр сферы столкновения (tech "CollisionCenter")
    int mCenterMassSet;                     // 0x35C - ключ "CenterMassInB3D" задан (иначе фатальная ошибка)
    float mRubberCollisionCoeff;            // 0x360 - упругость удара (tech "rubber_collision_coeff"; вне [0,1] -> 0.2)
    float mSlideCollisionCoeff;             // 0x364 - скольжение при ударе (tech "slide_collision_coeff"; вне [0,1] -> 0.5)
    int mCornerMarkCount;                   // 0x368 - сколько Corner_Mark_N задано
    int mAddColPntsCount;                   // 0x36C - сколько AddColPnts задано
    Vector3 mCornerMark[20];                // 0x370 - габаритные точки (tech "Corner_Mark_1".."_20", 1-based)
    Vector3 mAddColPnts[20];                // 0x460 - доп. точки столкновения (tech "AddColPnts0".."19", 0-based)
    float mBodyHalfWidth;                   // 0x550 - боковой полуразмер кузова (полуширина слота Scan при выравнивании с дорогой)
    float mBodyHalfLength;                  // 0x554 - продольный полуразмер кузова (целевая точка run, дистанции Scan)
    float mBodyExtentZ;                     // 0x558 - третья компонента той же тройки
    Vector3 mBoundMax;                      // 0x55C - AABB по mCornerMark: максимум
    Vector3 mBoundMin;                      // 0x568 - минимум
    int mCornerMarkWCount;                  // 0x574 - число точек Corner_Mark_W
    Vector3 mCornerMarkW[4];                // 0x578 - tech "Corner_Mark_W1".."_W4"
    float mCollisionPlane[20][4];           // 0x5A8 - плоскости столкновения (tech "CollisionPlane0".."19"; шаг 0x10, конструируется только xyz)
    int mCollisionPlaneCount;               // 0x6E8 - сколько CollisionPlaneN задано
    float mMaxCornerDist;                   // 0x6EC - макс. расстояние Corner_Mark от mCollisionCenter
    float mMinPlaneDist;                    // 0x6F0 - мин. расстояние плоскости от mCollisionCenter
    Vector3 mTvCameraPos[5];                // 0x6F4 - tech "tvCameraPosition1".."5"
    int mTvCameraPosCount;                  // 0x730 - сколько позиций TV-камеры задано
    Vector3 mTvCameraRightCorner;           // 0x734 - tech "tvCameraRightConer"
    Vector3 mSmokePos;                      // 0x740 - tech "SmokePosition"
    Vector3 mSmokeDir;                      // 0x74C - tech "SmokeDirection" (нормируется)
    Vector3 mSmokePos2;                     // 0x758 - tech "SmokePosition2"
    Vector3 mSmokeDir2;                     // 0x764 - tech "SmokeDirection2" (нормируется)
    Vector3 mFlamePlace;                    // 0x770 - tech "flame_place"
    Vector3 mHeadlight[6];                  // 0x77C - фары: Fara_FL, FR, BLs, BRs, BL, BR
    int mHorsePower;                        // 0x7C4 - tech "horse_power" (дефолт 150)
    int mPrice;                             // 0x7C8 - tech "price" (дефолт 10000)
    int16 mGlowwing;                        // 0x7CC - tech "glowwing" (дефолт 1), пишется словом
    int16 gap7CE;                           // 0x7CE - старшую половину dword'а не пишет никто, кроме кэша
    Vector3 mLowSaddle;                     // 0x7D0 - нижнее седло (tech "lowSaddle")
    Vector3 mTopSaddle;                     // 0x7DC - верхнее седло (tech "topSaddle")
    Vector3 mTowHook;                       // 0x7E8 - фаркоп (tech "TowHook")
    Vector3 mCoupler;                       // 0x7F4 - сцепка (tech "Coupler")
    float mShiftSaddle;                     // 0x800 - tech "shiftSaddle" (дефолт 0)
    float mCouplerLength;                   // 0x804 - tech "CouplerLength" (дефолт 2.0)
    float mSpeedScaleX;                     // 0x808 - предел спидометра (tech "SpeedScale"[0], хранится /3.6 = м/с)
    float mSpeedScaleY;                     // 0x80C - угол разворота стрелки (SpeedScale[1] * deg2rad)
    float mTachScaleX;                      // 0x810 - предел тахометра (tech "TachScale"[0], хранится *5/3)
    float mTachScaleY;                      // 0x814 - угол разворота стрелки (TachScale[1] * deg2rad)
    float mFuelScale;                       // 0x818 - шкала топлива: (FuelScale[1] / FuelScale[0]) * deg2rad
    Vector3 mCabRWindow;                    // 0x81C - правое окно кабины (tech "CabRWindow")
    Vector3 mCabLWindow;                    // 0x828 - левое окно кабины (tech "CabLWindow")
    float mCabFrontWindow[4];               // 0x834 - границы лобового окна кабины (tech "CabFrontWindow")
    float mDriversNeckAngles[7];            // 0x844 - углы поворота головы водителя, ГРАДУСЫ (tech "Drivers_neck_Angles")
    int mNumWheels;                         // 0x860 - заполняется позже, из .b3d (InitVehicleNodes)
    int mNumWheelSlots;                     // 0x864 - колёса плюс AddWheel-слоты, там же
    char mCockpitSpace[30];                 // 0x868 - имя пространства кабины (tech "cockpit_space")
    uint8 gap886[0x8A4 - 0x886];            // 0x886 - ни .tch, ни кэш сюда не пишут
    char mTechFile[30];                     // 0x8A4 - имя tech-файла (tech "techfile"; диагностика made_fsm)
    char mSection[30];                      // 0x8C2 - секция (tech "section")
    char mSectionTech[30];                  // 0x8E0 - tech-секция (tech "section_tech")
    char mResourcePrefix[0x912 - 0x8FE];    // 0x8FE - префикс ресурсов (tech "prefix", иначе "car_node"; диагностика ProcessWheels getGround)
    char mResourcePrefixCab[0x926 - 0x912]; // 0x912 - префикс кабины (tech "prefixCab", дефолт = mResourcePrefix)
    char mCarNode[20];                      // 0x926 - имя узла машины (tech "car_node")
    uint8 gap93A[0x944 - 0x93A];            // 0x93A - ни .tch, ни кэш сюда не пишут
    int mTechClass;                         // 0x944 - класс kTechClass*
    int mTrailerType;                       // 0x948 - tech "trailer_type" (только полуприцепы и прицепы), kTrailerType*
    Vector3 mFaraDir0;                      // 0x94C - направление фар (gWorldFront, повёрнутый на Fara_Dir[0])
    Vector3 mFaraDir1;                      // 0x958 - то же для Fara_Dir[1] (от -gWorldFront)
    Vector3 mFaraWidth;                     // 0x964 - tech "Fara_Width"
};

VALIDATE_SIZE(TechData, 0x970);

// Контрольные смещения: VALIDATE_SIZE ловит только суммарный размер
static_assert(offsetof(TechData, mMass) == 0x60, "TechData::mMass");
static_assert(offsetof(TechData, mCargoPickLoad) == 0x110, "TechData::mCargoPickLoad");
static_assert(offsetof(TechData, mObserverOffset) == 0x18C, "TechData::mObserverOffset");
static_assert(offsetof(TechData, mSuspension) == 0x2EC, "TechData::mSuspension");
static_assert(offsetof(TechData, mCollisionCenter) == 0x350, "TechData::mCollisionCenter");
static_assert(offsetof(TechData, mCornerMark) == 0x370, "TechData::mCornerMark");
static_assert(offsetof(TechData, mCollisionPlane) == 0x5A8, "TechData::mCollisionPlane");
static_assert(offsetof(TechData, mSpeedScaleX) == 0x808, "TechData::mSpeedScaleX");
static_assert(offsetof(TechData, mCockpitSpace) == 0x868, "TechData::mCockpitSpace");
static_assert(offsetof(TechData, mTechFile) == 0x8A4, "TechData::mTechFile");
static_assert(offsetof(TechData, mTechClass) == 0x944, "TechData::mTechClass");
static_assert(offsetof(TechData, mFaraWidth) == 0x964, "TechData::mFaraWidth");
