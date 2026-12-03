#pragma once
#include "core/common.h"
#include "game/core/Filter.h"
#include "game/tasks/Task.h"
#include "game/tasks/TaskTrafficLight.h"
#include "math/Matrix.h"

#include <cstddef>
#include <memory>

class TheGame;

class BlockBase;

// 0x696CDC - имя комнаты, в которой сейчас камера
inline char gCurrentRoomName[52] = {};
// 0x696CD8 - блок комнаты, в которой камера была на прошлом кадре; смена значения -
// триггер перезаписи gCurrentRoomName
inline BlockBase* gCurrentRoomBlock = nullptr;
class GameApp;
class Font;
class Mask;
class BlockContainer;
class Vehicle;
class CarVBase;
class BlockBase;
class BlockSpace;

// 0x6969F0 - матрица камеры кадра (на старте нулевая); строка pos - мировая позиция камеры,
// её читают диагностические логи и отсев дальних предметов.
inline Matrix gCameraMatrix {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
inline const Vector3& gCameraPos = gCameraMatrix.pos;

// 0x6D20F8 - время последней стоянки для повтора шипения pss2 в MakeSounds (там - mTimePassed;
// AttachVehicle кладёт GetGameTickCount - другая шкала времени).
inline float gAirBrakeStopTime = 0.0f;
// 0x6D2100 - защёлка звука переключения передачи в make_sounds.
inline int32 gGearSoundLatch = 0;

inline Matrix gCameraMatrixInv {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}; // 0x6969C0
// 0x6D2104 / 0x6D2108 - кадр и игровое время последнего переключения вниз
inline int32 gGearDownFrame = 0;
inline float gGearDownTime  = 0.0f;

inline Matrix gCameraMatrixPrev {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}; // 0x696BB8

// 0x6CF3C8 - точки телепорта JumpToEvent из последнего события 11: группа
// (mParam / 10), их число (mParam % 10), позиции и направления, ближайшая к
// машине пара и имя комнаты за ними.
struct JumpEventPoints {
    int32 mGroup {};         // 0x000
    int32 mCount {};         // 0x004
    Vector3 mPos[10];        // 0x008
    Vector3 mNearestPos;     // 0x080
    Vector3 mDir[10];        // 0x08C
    Vector3 mNearestDir;     // 0x104
    char mRoomName[0x20] {}; // 0x110
};
inline JumpEventPoints gJumpEventPoints {};

// Точка, направление и имя комнаты события, к которому телепортирует
// JumpToEvent (Init кладёт позицию и курс камеры и пустое имя)
inline Vector3& gJumpEventPos     = gJumpEventPoints.mNearestPos;
inline Vector3& gJumpEventDir     = gJumpEventPoints.mNearestDir;
inline char* const gJumpEventRoom = gJumpEventPoints.mRoomName;

// Коды, набираемые на клавиатуре: семь строк (в релизе пустые) и параллельные
// массивы направления сверки (0 - с конца строки), флага набранного кода,
// прогресса и длины
inline constexpr int32 kKeyCodeCount           = 7;
inline const char* gCodeStrings[kKeyCodeCount] = {"", "", "", "", "", "", ""}; // 0x678748
inline const int32 gCodeForward[kKeyCodeCount] = {0, 1, 1, 1, 1, 0, 0};        // 0x678764
inline int32 gCodeFlags[kKeyCodeCount]         = {};                           // 0x6D20A4
inline int32 gCodeProgress[kKeyCodeCount]      = {};                           // 0x6D20C0
inline int32 gCodeLength[kKeyCodeCount]        = {};                           // 0x6D20DC

// 0x64F2F0 - камера и наблюдатель игрока плюс внутриигровая приборная панель (vtable).
// Единственный экземпляр - gViewerInstance, создаёт TheGame::InitInternalTasks.
class Viewer : public Task {
public:
    TheGame* mGameInstance;         // 0x20
    GameApp* mGameApp;              // 0x24
    std::unique_ptr<Font> mHudFont; // шрифт панели (d1.sft); пусто, если файла нет
    float mSaddleBlastStartTime {}; // 0x2C
    float mOffRoadFfbTime {};       // 0x30 - начало текущего периода вибрации FFB offRoad (attach: mTimePassed)
    Matrix mCameraMatrix;           // 0x34 - текущая матрица камеры (из TheGame::GetViewMatrix)
    // 0x64 - блок текущей комнаты
    BlockBase* mRoomBlock;
    int mVehTechId {-1};     // 0x68 - tech-id привязанной машины (-1 = нет)
    int mSideViewStepRun {}; // 0x6C
    int mFfbActive {1};      // 0x70 - force feedback не на паузе (0/1, make_sounds)
    int mAirBrakeOn {};      // 0x74 - прошлое состояние "газ/пневмо" для шипения pss/pss2 (attach: car->mIsHandbrakeOn)
    // Генератор шума FFB Driftage (MakeSounds): пробег колеса с прошлого толчка, порог пробега
    // до следующего, разброс и база порога, амплитуда толчка. Живые - элементы [0] и [1]
    // (передние колёса), [2]/[3] пишут только AttachVehicle и MakeSounds
    float mDriftNoiseTravel[4] {};        // 0x78
    float mDriftNoiseInterval[4] {};      // 0x88
    float mDriftNoiseIntervalScale[4] {}; // 0x98
    float mDriftNoiseIntervalBase[4] {};  // 0xA8
    float mDriftNoiseAmplitude[4] {};     // 0xB8
    float mViewerTangent {};              // 0xC8 - tan(FOV) наблюдателя
    Vector3 mCameraPos;                   // 0xCC - позиция камеры (Init: = mCameraMatrix.pos)
    // 0xD8 - направление "вперёд" привязанной машины в мировых осях: Process кладёт сюда
    // gWorldFront, повёрнутый базисом позы машины. Init/AttachVehicle заливают gWorldRight {1,0,0}.
    Vector3 mVehicleFrontWorld;
    // 0xE4 - имя комнаты машины.
    char mRoomName[0x34] {};
    Filter mThrottleAxisFilter; // 0x118 - фильтры сглаживания камеры (5 шт.)
    Filter mSteerAxisFilter;    // 0x138
    Filter mSteerDriftFilter;   // 0x158 - сглаживание перепробега подвески для FFB Driftage
    Filter mCamRollFilter;      // 0x178
    Filter mCamPitchFilter;     // 0x198
    // 0x1B8/0x1BC - прибор антирадара ("RD_Key", RD = Radar Detector, виден при установленном
    // апгрейде) и его лампа ("RD_LampKey", яркость 0..3)
    BlockContainer* mAntiRadarKey;
    BlockContainer* mAntiRadarLampKey;
    int mAntiRadarBlinkStart;      // 0x1C0 - тик начала фазы мигания лампы антирадара (ctor: тик создания)
    int mAntiRadarBlinkPeriod {2}; // 0x1C4 - период мигания в тиках задачи
    // 0x1C8 - направление выброса дыма машины: -gWorldFront, в EmitVehicleSmokePlume умножается
    // на 10 и поворачивается базисом машины.
    Vector3 mSmokeEmitDir;
    float mSmokeEmitStartTime; // 0x1D4 - метка времени (GetGameTickCount()-100)
    Matrix mEyeMatrix;         // 0x208
    Matrix mEyeBaseMatrix;     // 0x238
    // Насколько опущена базовая матрица высокой кабины, м
    float mHighCabinDrop {};
    // Машины, за которыми закреплены два голоса чужого двигателя; только сравниваются
    const Vehicle* mExtCarVoiceOwners[2] {};
    // Сглаженный множитель частоты этих голосов от эффекта Доплера
    float mExtCarVoicePitch[2] {1.0f, 1.0f};
    // Множитель частоты этих голосов по нагрузке двигателя их машин (Vehicle::mEngineVoicePitch)
    float mExtCarEnginePitch[2] {1.0f, 1.0f};
    // Множитель частоты, выставленный голосам в последний раз
    float mExtCarVoiceFreq[2] {1.0f, 1.0f};
    Vehicle* mAttachedVehicle {}; // 0x268 - привязанная машина игрока
    Vehicle* mDebugCopter {};     // 0x270 - чей вертолёт (+0x5464) слушает отладочные 7/8/9
    // 0x274..0x28C - плоские панели SW-HUD вида из кабины (DrawSoftwareHud):
    // mSideView == 0 - m_panel, 1/2 - lfase_2/lfase_4, -1/-2 - fase_2/fase_4.
    Mask* mMPanelMask;       // 0x274 - "m_panel"
    Mask* mLFase2Mask;       // 0x278 - "lfase_2"
    Mask* mLFase4MaskA;      // 0x27C - "lfase_4"
    Mask* mLFase4MaskB;      // 0x280 - "lfase_4"
    Mask* mFase2Mask;        // 0x284 - "fase_2"
    Mask* mFase4MaskA;       // 0x288 - "fase_4"
    Mask* mFase4MaskB;       // 0x28C - "fase_4"
    Mask* mFPanelMask {};    // 0x290 - "f_panel" (Init)
    Mask* mSmallMask[10] {}; // 0x294 - "small%d.msk" (Init)
    Mask* mBigMask[10] {};   // 0x2BC - "big%d.msk"
    Mask* mRpmMask[18] {};   // 0x2E4 - "rpm%02d.msk"
    // 0x32C - маски передачи: передача 0 - "gear_r.msk", передача N - "gear%02d.msk" с номером N-1.
    Mask* mGearMask[11] {};
    Mask* mSmallRMask[10] {}; // 0x358 - "smallr%d.msk"
    Mask* mAutogearMask {};   // 0x380 - "autogear.msk"
    Mask* mParkMask {};       // 0x384 - "park.msk"
    Mask* mRulMask[39] {};    // 0x388 - "m_rul_%02d.msk" [1..39]
    int mRulFrame {19};       // 0x424 - индекс кадра руля в mRulMask (0..38, 19 - прямо)
    // 0x428..0x4BC - стрелки приборов HW-HUD вида из кабины: пространства и их
    // исходные матрицы из пер-tech таблицы gVehicleNodes (SetupVehicleCab).
    BlockSpace* mTachoSpace {};      // 0x428
    BlockSpace* mSpeedSpace {};      // 0x42C
    BlockSpace* mFuelArrowSpace {};  // 0x430
    BlockBase* mGearKey {};          // 0x434 - блоки-ключи кабины (SetupVehicleCab)
    BlockBase* mAvtoKey {};          // 0x438
    BlockBase* mParkKey {};          // 0x43C
    BlockBase* mFuelLampKey {};      // 0x440
    BlockBase* mTrailerKey {};       // 0x444
    BlockBase* mKMeterKey[5] {};     // 0x448 - "KMeter%dKey"
    Matrix mTachoMatrix;             // 0x45C
    Matrix mSpeedMatrix;             // 0x48C
    Matrix mFuelArrowMatrix;         // 0x4BC
    float mTachScaleX {40.0f};       // 0x4EC
    float mTachScaleY {4.1887903f};  // 0x4F0
    float mSpeedScaleX {100.0f};     // 0x4F4
    float mSpeedScaleY {4.1887903f}; // 0x4F8
    float mFuelScale {};             // 0x4FC - копия TechData::mFuelScale (готовый угол стрелки в радианах)
    float mCabFrontWindow0 {};       // 0x500
    float mCabFrontWindow1 {};       // 0x504
    float mCabFrontWindow2 {};       // 0x508
    float mCabFrontWindow3 {};       // 0x50C
    // 0x558..0x56C - смещения HUD-панели в пикселях (UpdateHudSteerAndPan),
    // SetupHudViewport берёт SidePan при боковом обзоре, иначе Pan.
    int mHudSidePanX {};    // 0x558 - писателя нет
    int mHudSidePanY {};    // 0x55C
    int mHudPanX {};        // 0x560
    int mHudPanY {};        // 0x564
    int mHudPanLimitX {30}; // 0x568
    int mHudPanLimitY {30}; // 0x56C
    int mSideView {};       // 0x574
    // 0x578 - режим камеры: 0 - вид из кабины, != 0 - внешняя камера. Init берёт [EFFECTS] vmode
    // (по умолчанию "off" -> 1, игра стартует вне кабины). Боковой обзор (mSideView,
    // gCabViewAngle) работает только в кабине.
    enum : int32 {
        kCameraCab      = 0,
        kCameraExternal = 1
    };
    int mCameraMode {kCameraCab}; // 0x578

    // Биты mFlags
    enum : int32 {
        kViewerHostRaceSeat    = 0x1,
        kViewerAllowViewToggle = 0x2,
        kViewerSounds          = 0x10,
        kViewerHudFont         = 0x40,
        kViewerFollowHorizon   = 0x100,
        // Значение из ctor: все младшие биты, кроме kViewerHostRaceSeat; у 0x4, 0x8,
        // 0x20 и 0x80 читателей нет
        kViewerDefaultFlags = 0xFE,
    };
    int mFlags {kViewerDefaultFlags}; // 0x57C - биты 0x80/0x40/0x1 ставит SpawnViewerAndTasks
    int mIsZoneWarningShown {};       // 0x580
    // Значения mEventZone - зона камеры (событие kEventCameraZone): путь в
    // запретную зону идёт kZoneOutside -> kZoneBorder (предупреждение) -> kZoneForbidden
    enum : int {
        kZoneForbidden = 1,
        kZoneBorder    = 2,
        kZoneOutside   = 3
    };
    int mEventZone {};         // 0x584
    int mPrevEventZone {};     // 0x588
    int mPrevPrevEventZone {}; // 0x58C
    Matrix mCameraWorldMatrix; // 0x590
    // 0x5C0 - обратная к mCameraWorldMatrix
    Matrix mCameraWorldMatrixInv;
    Matrix mCabShakeMatrix;                 // 0x5F0
    Matrix mCabViewBasis;                   // 0x620
    float mSmoothedSkid {};                 // 0x650
    float mSmoothedAccelX {};               // 0x654
    float mSmoothedAccelY {};               // 0x658
    float mSmoothedAccelZ {};               // 0x65C
    TaskTrafficLight* mTaskTrafficLight {}; // 0x660

    // 0x5322D0
    double GetTangViewer() const { return mViewerTangent; }
    // Глаз водителя: точка наблюдателя или, по настройке camera.highCabinEye, опущенная
    // вместе с базовой матрицей
    Matrix GetEyeMatrix() const;

    // 0x531240
    Viewer(int taskid, TheGame* game, GameApp* gameApp);

    // 0x5323E0 - инициализация приборной панели: HUD-маски (цифры, rpm, руль, передачи), камера
    // и проекция в HUD-глобалы, шрифт, viewport, Activate. Зовётся сразу после конструктора.
    void Init();

    // 0x5322E0 - расчёт HUD-viewport (по размеру окна и полям смещений) и вызов
    // TheGame::InitGraphicsRect.
    void SetupHudViewport();

    // 0x531A70 - ключи, пространства и матрицы кабины по tech-у машины: блоки-ключи из пер-tech
    // таблицы, шкалы приборов и лобовое окно из techData, затем CabChan::InitCabSpaces.
    void SetupVehicleCab(Vehicle* veh);

    // 0x53B0E0 - применить к cab-состоянию привязанной машины флаги "ввод не с клавиатуры".
    void ApplyCabInputFlags();

    // 0x5319A0 - отцепить машину от камеры. Возврат: nullptr, если машины нет в списке, иначе она.
    Vehicle* DetachVehicle();

    // 0x531C70 - привязать машину к камере: детач старой, callback и флаги машины, режим посадки
    // из carData и настроек, матрицы наблюдателя из techData с поправкой высоты посадки,
    // инициализация кабины, сброс фильтров, курсора и глобалов камеры.
    void AttachVehicle(Vehicle* veh);

    // 0x533540 - телепорт машины игрока на дорогу (или в последнюю хорошую комнату) с перебором
    // 15 точек и полос. Возврат - код источника точки (1..6) + 10 за посадку на "obj" + 20, если
    // землю не нашли, +100 / -100 после аварийной посадки на месте.
    int32 JumpToEvent(int32 mode);

    // 0x53B470 - ввод игрока за кадр: педали, руль и КПП в cab-состояние машины, чит-клавиши и
    // клавиши режима разработчика.
    void ProcessPlayerInput();

    // 0x53B370 - "полное ТО" привязанной машины: звук repair с громкостью 0.4 и RestoreAllWear.
    void RepairAttachedVehicle(float fraction);

    // 0x535F30 - локальная матрица камеры для вида из кабины (имя исторически говорит "chase").
    // Наружу уходит mCabViewBasis; попутно HUD-viewport подгоняется под текущее окно.
    Matrix* GetCabCameraLocal(Matrix* out);

    // 0x535A20 - тряска кабины и камеры от ускорений и пробуксовки: экспоненциальное
    // сглаживание боковых ускорений в накопители CabChan (pow(0.8, dt * 10)), сумма нормалей
    // проскальзывания четырёх колёс, клампы и сборка mCabShakeMatrix из RotationX * RotationY *
    // Translation. Нет машины или carData -> identity.
    void UpdateCabShake();

    // 0x53B130 - записать "up"-вектор в gDeadUpVector (читателей у него нет).
    void UpdateDeadUpVector();

    // 0x531900
    ~Viewer() override;

    // 0x536310 - покадровая камера: валидация машины, боковой обзор и переключение вида,
    // saddle-таймер подрыва, поза камеры (интерьер / погоня), публикация gCameraMatrix*,
    // точка обзора -> мир и дорожные параметры, HUD и звуки, перепланирование. Debug-накладки
    // под флагами prn_* не реализованы.
    void Process() override;

    // 0x53D4E0 - показания приборов привязанной машины (скорость, одометр, обороты, передача,
    // топливо, лампы): крутит стрелки 3D-приборов.
    void UpdateHudGauges(int32 x, int32 y);

    // 0x53D980 - 2D-слой HUD кадра: отладочные надписи (нарушение ПДД при gShowGuilty, дампы
    // трассировки).
    void DrawSoftwareHud();

private:
    // 0x53D1A0 - стрелки 3D-приборов в виде из кабины. Читаются только speed, rpm и fuel.
    void UpdateGaugeNeedles(int32 x, int32 y, float speed, const int32* odoDigits, float rpm, int32 gear, int32 autoGear, int32 parkBrake, float fuel, int32 lowFuel, int32 trailer);
    // 0x53D870 - левый верхний угол плоской панели кабины по стороне бокового обзора; side вне
    // [-2, 2] выходы не трогает.
    void GetCabPanelOrigin(int32 side, int32* outX, int32* outY);

    // 0x538320 - звуки вида и force feedback руля за кадр.
    void MakeSounds();

    // Блоки MakeSounds в порядке тела. enginePos/vehPos - точка "1 м вперёд и вниз" от машины и
    // сама машина в системе слушателя (mCameraWorldMatrixInv).
    void UpdateAntiRadar(Vehicle* veh);
    void PlayEngineEvents(Vehicle* veh, const Vector3& enginePos);
    void PlayNeighbourSounds(Vehicle* veh);
    // Уровень голоса k чужого двигателя по нагрузке двигателя машины car; сглаживание хранит сама машина
    float UpdateExtCarLevel(int32 k, Vehicle* car);
    // Голосам без машины - частота оригинала
    void ReleaseExtCarVoices();
    // Высота голоса k чужого двигателя по скорости сближения машины car с машиной игрока veh (Доплер) и по нагрузке двигателя;
    // pos - точка car в системе слушателя, fresh - голос только что перешёл к car
    void UpdateExtCarPitch(int32 k, Vehicle* veh, const Vehicle* car, const Vector3& pos, bool fresh);
    void UpdateEngineSounds(Vehicle* veh, const Vector3& enginePos, float frameDt);
    void UpdateBrakeSound(Vehicle* veh, const Vector3& vehPos);
    // Пауза/продолжение FFB при отрыве передних колёс; возврат - гейт FFB руля
    // (ввод не с клавиатуры либо debug).
    int32 UpdateFfbPause(CarVBase* car);
    void UpdateSteeringFfb(Vehicle* veh, CarVBase* car, int32 ffbGate, float invFrameDt);
    void UpdateStonesAndOffRoad(CarVBase* car, int32 ffbGate, const Vector3& vehPos);
    // Вибрация FFB offRoad при гравии; возврат - залита ли она.
    int32 UpdateOffRoadFfb(CarVBase* car, int32 ffbGate, float stonesVolume);
    void StopOffRoadFfb(int32 ffbGate, int32 vibrating);
    void UpdateHorn(CarVBase* car, const Vector3& vehPos);
    // Возврат - есть ли в кольце ударов взведённый слот.
    int32 DebounceImpactRing(Vehicle* veh);
    // Возврат - сыграл ли толчок.
    int32 UpdateBounceFfb(Vehicle* veh, int32 ffbGate, int32 anyImpact);
    void DumpFfbState(int32 bounced);
    void UpdateSqueak(Vehicle* veh);
    void PlayImpactSounds(Vehicle* veh);
    void UpdateAirBrakes(Vehicle* veh, CarVBase* car, const Vector3& enginePos);

    // Части ProcessPlayerInput в порядке тела.
    // Педали, руль, кнопки действий.
    void ReadCabControls(CarVBase* car);
    // Регистр команды переключения передачи.
    void ReadShiftCommand(CarVBase* car);
    // Толчки "турбины" Ctrl+1..4.
    void ProcessTurbineKeys();
    // Клавиши режима разработчика.
    void ProcessDevKeys();
    // Клавиши полного режима разработчика.
    void ProcessDevExtraKeys();
    Vector3 GetAttachedLocalVelocity();
    void PushAttachedVehicle(const Vector3& localImpulse);
    void SpinAttachedVehicle(const Vector3& delta);
    void FireTurbine(const Vector3& smokeDir, const Vector3& localImpulse);
    int32 IsTurbineHeightAllowed(int32 speedAllowed, const Vector3& pos);
    void PlaceAttachedVehicle(Matrix& pose);

    // Части JumpToEvent в порядке тела; состояние перебора - JumpContext.
    struct JumpContext;
    // Потушить огонь, сбросить кабину, обнулить скорости.
    void PrepareVehicleForJump();
    // Поза в текущей точке машины с рысканием по её курсу.
    Matrix MakeJumpHeadingPose();
    // Сдвиг очередной пробы назад (и вдоль курса у машины без игрока).
    void ShiftJumpProbe(JumpContext& ctx, int32 attempt);
    // Поиск комнаты дороги; код источника в ctx.mCode.
    void FindJumpRoad(JumpContext& ctx, int32 mode);
    // Точка и направление на полосе найденной дороги.
    void PlaceJumpOnRoad(JumpContext& ctx);
    // Точка события либо последняя хорошая комната машины.
    void PlaceJumpFallback(JumpContext& ctx, int32 attempt);
    // Опустить позу на опору вертикальными пробами; 0 - опоры нет.
    int32 DropJumpPose(JumpContext& ctx);
    // Перебор полос: первая свободная поза на опоре ставит машину.
    int32 TryJumpLanes(JumpContext& ctx);
    // Поза машины (и прицепа) пересекает чужой предмет реестра.
    int32 IsJumpPoseBlocked(const Matrix& truckPose, const Matrix& trailerPose, Vehicle* trailer);
    // Под центром и под каждой точкой бокса есть опора.
    int32 IsJumpPoseGrounded(JumpContext& ctx, const Matrix& truckPose);
    // 0x533050 - посадить машину на опору под ней на месте; 0 - опоры нет.
    static int32 DropVehicleInPlace(Vehicle* veh, TheGame* game);
};

extern Viewer* gViewerInstance;

// 0x53F070 - дамп состояний машин и предметов в warn-лог
void DumpVehicleStatesLog();

// 0x4BC430
void SpawnSmokePlume(const Vector3* pos, const Vector3* vel, int32 sendToNet);
