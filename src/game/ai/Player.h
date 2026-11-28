#pragma once
#include "core/Log.h"
#include "core/MappedFile.h"
#include "core/common.h"
#include "game/ai/AiAverager.h"
#include "game/ai/AiFilter.h"
#include "game/ai/AiRec08.h"
#include "game/ai/CompanyMember.h"
#include "game/ai/DsstData.h"
#include "game/ai/Hop.h"
#include "game/ai/Player.h"
#include "game/ai/PlayerData.h"
#include "game/ai/PlayerGuilt.h"
#include "game/ai/PlayerId.h"     // PlayerId/PlayerList - хендл записи игрока
#include "game/economy/Parking.h" // ParkingId - тип поля mParkingId ниже
#include "game/road/Road.h"

#include <algorithm>
#include <cmath> // std::sqrt - DistanceToNearestCityAnchor ниже
#include <cstddef>
#include <cstring>
#include <span>
#include <vector>

struct VehicleOrders; // блок заказов техники (game/economy/VehicleOrders.h)
struct DealerStock;
class VrIdentityEntry;
class EVehicle;

// Записи игроков и AI в пуле gPlayersPool и общая aims-инфраструктура
// (state-dump, printAimsLog).

// State-dump - отладочная запись хода игры в отображённый файл. В норме
// выключен (mMappedData == null).
inline MappedFile gStateDumpFile {}; // 0x71E828

// Маркер ровно 8 байт ("\r\nSTART:" / "\r\nCOMPL:").
inline void StateDumpMark(const char* mark8) {
    MappedFile& f = gStateDumpFile;
    if (f.mMappedData && f.mPos + 8 < f.mSize) {
        std::memcpy(&f.mMappedData[f.mPos], mark8, 8);
        f.mPos += 8;
    }
}

// Координаты ассертов для printAimsLog: путь к .cpp оригинала и его
// RCS-ревизия. Пара file+id идентифицирует место в оригинале.
inline const char* const kAiMainFile = "C:\\Nek\\Vrappl\\Gi\\Htai\\Ai_main.cpp";
inline const char* const kAiMainId   = "$Id: Ai_main.cpp 2001/10/16 14:29:56";
// Заголовочный ai_play.h: его ассерт раскрывается в телах Ai_main.cpp, поэтому
// ревизия та же, что у kAiMainId.
inline const char* const kAiPlayHFile = "C:\\Nek\\Vrappl\\Gi\\Htai\\ai_play.h";
// Ai_play.cpp. Один и тот же ассерт из ai_play.h печатается с разными
// ревизиями в зависимости от .cpp, куда он заинлайнен.
inline const char* const kAiPlayFile = "C:\\Nek\\Vrappl\\Gi\\Htai\\Ai_play.cpp";
inline const char* const kAiPlayId   = "$Id: ai_play.cpp 2001/8/14 15:09:54";

// Скретч-буферы sprintf ассертов "Invalid id (<тип>)": у каждого типа id свой
inline char gAimsIntIdScratch[128]      = {}; // 0x77E4E0 - "(%d)"
inline char gAimsPresentIdScratch[128]  = {}; // 0x77E660 - PresentId "()"
inline char gAimsPlayerIdScratch[128]   = {}; // 0x77E6E0 - PlayerId "()"
inline char gAimsPositionIdScratch[512] = {}; // 0x77E760 - PositionId, tmpBuf__

// Ассерт "Invalid id (PlayerId)" - фатальный (severity 100 завершает игру).
inline void AimsPlayerAssert(int line) {
    std::strcpy(gAimsPlayerIdScratch, "()");
    PrintAimsLog(33, 100, kAiMainFile, kAiMainId, line, "Invalid id", "PlayerId", gAimsPlayerIdScratch);
}

// Под-ридеры потока состояния; double переносятся побитово.

// 0x474860 - пять double (40 байт) в поля AiFilter.
void InetReadAiFilter(char** data, AiFilter* dest);

// 0x474950 - три double (24 байта) в AiAverager.
void InetReadAiAverager(char** data, AiAverager* dest);

// 0x474A30 - четыре dVector3 подряд: AI_Player::mVrRight / mVrTop / mVrAt /
// mCabPos (матрица VR-модуля).
void InetReadVrMatrix(char** data, dVector3* dest);

// Роль записи игрока (AI_Player::mRole); этим же кодом индексируются таблицы спавна
enum PlayerRole : int32 {
    kRoleHuman   = 1,
    kRoleTrucker = 2, // AI-дальнобойщик, соперник
    kRolePolice  = 5,
    kRoleMafia   = 6,
    kRoleTraffic = 7, // "dumb", фоновый трафик
    kRoleGhost   = 8, // фоновая машина, живущая только рядом с игроком
    kRoleDealer  = 9, // техника на витрине дилера
};

// Запись игрока - значение узла списка gPlayersPool.
struct AI_Player {
    // Биты mFlags
    enum Flag : uint32 {
        kFlagVrDriven          = 0x1,    // позиция берётся от заспавненной машины
        kFlagJamMarked         = 0x2,    // счётная метка прохода поиска заторов
        kFlagHeld              = 0x4,    // стоит до mHoldUntilTime
        kFlagForSale           = 0x40,   // выставлена на продажу
        kFlagCompetitor        = 0x80,   // зеркало mIsCompetitor
        kFlagRemoteOwned       = 0x100,  // запись ведёт другая станция
        kFlagForHire           = 0x400,  // ждёт найма на парковке
        kFlagEmployed          = 0x800,  // работает на нанимателя
        kFlagHasCrew           = 0x1000, // глава фирмы с наёмными
        kFlagInService         = 0x2000,
        kFlagRacing            = 0x4000,
        kFlagHasTownAAOrder    = 0x8000,
        kFlagBankrupt          = 0x10000,
        kFlagDoomed            = 0x20000, // помечена на снос
        kFlagBeingKilled       = 0x40000,
        kFlagInAmbush          = 0x80000,
        kFlagMafiaBribed       = 0x100000,
        kFlagPoliceBribed      = 0x800000,
        kFlagBribedToSlow      = 0x1000000, // соперник подкуплен ехать медленнее
        kFlagDiscountedTractor = 0x2000000,
        kFlagTimedStop         = 0x8000000, // остановка на время
    };

    // Значения mActivity
    enum Activity : int32 {
        kActivityIdle       = 0,
        kActivityToOrder    = 3, // едет за заказом
        kActivityDelivering = 4, // везёт заказ
        kActivityRacing     = 5,
        kActivityOnSale     = 0x100,
        kActivityForHire    = 0x101,
    };

    // Значение mMagic живой записи
    enum : int32 {
        kMagicAlive = 0x12345678
    };

    // Значения mRaceSubstage
    enum RaceSubstage : int32 {
        kRaceSubstageTrialCheckpoint = 1,  // trial: чекпоинт пройден, дальше прямо на финиш
        kRaceSubstageToFinish        = 9,  // три круга по чекпоинтам пройдены, цель - финиш
        kRaceSubstageFinished        = 10, // финиш пройден
        kRaceSubstageReported        = 11, // результат объявлен
    };

    // Значения mNavSign - знак навигатора HUD
    enum : int32 {
        kNavSignNone     = 0,
        kNavSignStraight = 1,
        kNavSignUTurn    = 2,
        kNavSignTurnNeg  = 3,
        kNavSignTurnPos  = 4
    };

    // Значение mLaneSlot "полоса не выбрана"
    enum : int32 {
        kLaneSlotNone = 0x1000
    };

    std::vector<char> mName; // +0x00 - имя узла
    // Маршрут игрока; пустой - траектория потеряна.
    std::vector<Hop> mHops; // +0x10
    PositionId mPosition;   // +0x20
    // +0x40 - цели маршрута по возрастанию mFlag; в сохранение уходит под-блоком "DSST".
    std::vector<DsstData> mDests;
    int mVrId;             // +0x4C - слот VR-модуля; -1 - нет
    int mMagic;            // +0x50 - kMagicAlive - запись жива
    int mRole;             // +0x54 - PlayerRole
    uint32 mFlags;         // +0x58 - Flag; kFlagRemoteOwned проверяется только в сетевой игре
    int mActivity;         // +0x5C - текущее занятие (Activity)
    PlayerId mThePool;     // +0x60 - хендл своей же записи в пуле; end() - ещё не вставлена
    double mHoldUntilTime; // +0x68 - ctor: DBL_MAX
    // Место записи на витрине дилера: индекс парковки в gParkings и индекс её
    // точки в mPoints; по ним дилер возвращается на своё место.
    ParkingId mParkingId;     // +0x70 - ctor: -1
    int mParkingPointId {-1}; // +0x74 - ноль - реальный индекс точки
    // +0x78 - целевой город записи: конфиг-id города (AI_Town::mTownId), а не
    // индекс в gTowns, в отличие от DeliveryOrder::mDestTownId.
    int mTargetTownId; // +0x78 - ctor: -1
    // +0x7C - индекс точки внутри города (AI_Town::mNodes). Значение приходит как
    // слот заказа 0..8: у города с меньшим числом точек маршрут остаётся пустым.
    int mTargetTownNodeIdx;                // +0x7C - ctor: -1
    double mMoney;                         // +0x80 - наличные игрока, единственный кошелёк;
                                           //          в минусе SetPlayerMoney заводит job долга
    std::vector<AiRec08> mLicenceExpiries; // +0x88
    int mSlotIndex;                        // +0x94 - индекс занятого слота реестра (-1 - не занят)
    // +0x98 - наёмные работники фирмы; непуст только у главы фирмы.
    std::vector<CompanyMember> mCrew; // +0x98
    CompanyMember* mCrewCursor;       // +0xA4
    // +0xA8 - наниматель; end() - "сам себе хозяин", то есть глава фирмы.
    PlayerId mEmployer; // +0xA8
    // +0xAC - байтовый вектор, содержимое не установлено.
    std::vector<char> mSavedEmployerName; // +0xAC
    double mAdvanceBalance;               // +0xB8
    // Под-блок "GILT" сохранения и сетевого состояния
    PlayerGuilt mGuilt;
    std::vector<char> mDisplayName; // +0x108 - имя VR-личности; ctor кладёт "Unnamed"
    double mPrevPosX;               // +0x118 - ctor: 0.0
    double mPrevPosY;               // +0x120 - ctor: 0.0
    double mPrevPosZ;               // +0x128 - ctor: 0.0
    dVector3 mPositionCoords;       // +0x130 - кэш мировых координат тягача
    double mSmoothedSpeed;          // +0x148 - ctor: 20.0
    double mSpeed;                  // +0x150 - скорость игрока
    dVector3 mVelocity;             // +0x158 - ctor: нули
    AiFilter mSmoothedSpeedFilter;  // +0x170 - ctor: SetStep(0.0001)
    AiFilter mSpeedFilter;          // +0x198 - ctor: SetStep(0.001), SetState(mSpeed = 0.0)
    AiFilter mSpeedFactorFilter;    // +0x1C0 - ctor: SetStep(0.01), SetState(1.0)
    uint8 mIsCompetitor;            // +0x1E8 - ctor: 0
    double mAdvancement;            // +0x1F0 - ctor: 0.0
    uint8 mIsMainPlayerAhead;       // +0x1F8 - ctor: 0
    uint8 mAdvancementJumpToggle;   // +0x1F9 - переключается, когда mAdvancement скачет
                                    //          больше чем на 1.0; читает только сохранение
    VehicleOrders* mTractorOrders;  // +0x1FC - техника игрока (PVEH)
    VehicleOrders* mTrailerOrders;  // +0x200 - вторая техника (SVEH)
    int mCompetitionSize;           // +0x204 - ctor: 0
    int mCompetitionPlace;          // +0x208 - ctor: 0
    int mAnnouncedPlace {-1};       // +0x20C - -1: место ещё не объявлено
    int mWinStreak;                 // +0x210 - ctor: 0
    // +0x218 - накопленная прибыль, которую наёмный водитель принёс фирме;
    // обнуляется при найме и увольнении.
    double mEmployeeProfit {}; // +0x218
    // +0x220 - матрица VR-модуля.
    dVector3 mVrRight; // +0x220
    dVector3 mVrTop;   // +0x238
    dVector3 mVrAt;    // +0x250
    dVector3 mCabPos;  // +0x268 - мировая позиция кабины
    // +0x280 - второй маршрут из тех же Hop; чем он отличается от mHops, не
    // установлено.
    std::vector<Hop> mNavRoute;
    int mNavSign; // +0x28C - ctor: kNavSignNone; знак навигатора HUD (updateNavigator)
    // +0x290 - развёрнутый угол от курса машины на точку маршрута впереди.
    double mNavAngle;         // +0x290
    AiFilter mNavAngleFilter; // +0x298 - ctor: SetStep(0.25), SetState(0.0); сглаживает mNavAngle
    // +0x2C0 - выход фильтра с ограничением шага +-pi/128 за вызов.
    double mNavAngleLimited {};   // +0x2C0
    int mOwnerStationId;          // +0x2C8 - ctor: 0
    int mRaceSubstage;            // +0x2CC - ctor: 0
    int mGridIndex;               // +0x2D0 - ctor: 0
    AiAverager mEarningsAverager; // +0x2D8 - раз в период updateRating вливает в него
                                  //          mPeriodEarnings и обнуляет её
    double mPeriodEarnings;       // +0x2F0
    // Рейтинг фирмы - суммарная грузоподъёмность её техники и техники наёмных
    // работников.
    double mRatingShare;       // +0x2F8 - доля в общем рейтинге мира (mRating / сумма)
    double mRating;            // +0x300
    uint8 mLeaderAnnounced;    // +0x308 - об этом лидере рынка уже сообщено
    uint8 mUnusedSavedByte {}; // +0x309 - читает только сохранение
    double mRaceStartTime {};  // +0x310
    uint8 mIsVrRegistered;     // +0x318 - ctor: 0
    double mRaceElapsedTime;   // +0x320
    PositionId mNavPosition;   // +0x328
    uint8 mChasesMainPlayer;   // +0x348 - ctor: 0

    // Ролик о выданных лицензиях уже показан в этом прохождении; в сохранении - первый из трёх
    // пустых double под-блока "SBLK"
    bool mLicenceMovieShown {};
    static constexpr double kLicenceMovieShownMark    = 1.0;
    static constexpr double kLicenceMovieNotShownMark = -1.0;

    // Комната и модуль, в которых игрок сейчас (ctor: -1); смена любого из
    // двух шлёт игроку сообщение 5.
    int mRoomId;              // +0x34C
    int mModuleId;            // +0x350
    double mPayRate;          // +0x358 - ctor: 1000.0
    uint8 mNeedsFullMpState;  // +0x360 - ctor: 1
    int mLastSentFlags {};    // +0x364
    int mLastSentActivity {}; // +0x368
    int mLaneSlot;            // +0x36C - ctor: kLaneSlotNone
    int mLaneCode;            // +0x370 - кэш кода полосы kVrMsgLane*
    // AABB пройденного по текущей дороге; до первой записи не читается
    // (mRoadBoxRoadId == -1).
    double mRoadBoxMinX {}; // +0x378
    double mRoadBoxMinY {}; // +0x380
    double mRoadBoxMinZ {}; // +0x388
    double mRoadBoxMaxX {}; // +0x390
    double mRoadBoxMaxY {}; // +0x398
    double mRoadBoxMaxZ {}; // +0x3A0
    int mRoadBoxRoadId;     // +0x3A8 - ctor: -1
    double mCreateTime;     // +0x3B0 - момент создания записи; свежему госту (моложе
                            //          72 с) updateGhosts даёт увеличенный радиус жизни
    double mAvgOrderWorth;  // +0x3B8 - ctor: 10000.0
    // +0x3C0 - цель преследования: отношение хранится со стороны
    // преследователя.
    PlayerId mChaseTarget;     // +0x3C0
    DealerStock* mOwnerRecord; // +0x3C4 - витрина дилера, на которой стоит запись
    uint8 mHasNoStopAhead;     // +0x3C8 - ctor: 1
    double mStopDistance;      // +0x3D0 - ctor: 1000.0
    int mVrIdentitySlot;       // +0x3D8 - индекс записи в gVrIdentityRegistry

    // Конструктор оставляет часть полей неинициализированными: AI_Player x{}
    // или = {} писать нельзя.

    // 0x472B70 - запись по имени узла.
    explicit AI_Player(char* nodeName);

    // 0x47A5A0 - почленная копия: mCrewCursor указывает в буфер исходной, а
    // mTractorOrders/mTrailerOrders копия делит с исходной.
    AI_Player(const AI_Player& src) = default;

    // 0x4734E0
    ~AI_Player();

    // Деструктор удаляет технику, которую копия делит с исходной: лишняя копия
    // дала бы двойной delete.
    AI_Player& operator=(const AI_Player&) = delete;

    int HopCount() { return (int)mHops.size(); }

    // 0x415380 - очистить mDisplayName и вписать name с завершающим NUL
    void SetMainPlayerName(const char* name);

    // 0x474510 - запись реестра личностей по mVrIdentitySlot либо nullptr.
    VrIdentityEntry* GetVrIdentity() const;

    // 0x471B20
    void SetHops(const std::vector<Hop>* hops);

    // 0x474590 - закоммитить позицию на дорожной сети: мировые координаты в
    // mPositionCoords, mPosition = *pos. Если старый узел позиции в пределах 0.001
    // от новых координат, его mNodeId сохраняется. mHopIndex всегда -1.
    void UpdatePosition(PositionId* pos);

    // 0x474460 - перекинуть refcount личности со старого слота на slot: счётчик
    // mRefCountMain для TractorType 1/2/5/6, mRefCountService для 7/8/9.
    void RefVrSlot(int slot);

    // 0x473840 - записать mVrId; если слот уже занят другой живой записью -
    // нефатальный ассерт "Duplicate vrId", значение пишется всё равно.
    void SetVrId(int32 vrId);

    // 0x474A70 - разобрать состояние записи из потока: имя узла, затем под-блок
    // "PLYD" (цепочка "PVEH"/"SVEH"/"DSST"/"NBLK"/"SBLK"/"RBOX") либо короткий "PLYX".
    void ProcessVehData(char** data);

    // 0x475E70 - записать состояние в поток; зеркало ProcessVehData.
    void WriteVehData(std::vector<char>& out);

    // 0x475C20 - состояние записи для сетевой рассылки: короткий "PLYX", пока
    // флаги и род записи совпадают с последним полным блоком, иначе полный
    void WriteMpState(std::vector<char>& out);
    // 0x475820 - полный сетевой блок: "PLYD" из "DSST" и "NBLK"
    void WriteMpFullState(std::vector<char>& out);
};

// 0x420A40 - 1, если маршрут исчерпан: флаг 4, пустые hops, либо текущий узел
// позиции - узел последнего hop'а.
int IsRouteFinished(AI_Player* ai);

// 0x420A90
int IsRouteFinishedForPlayer(PlayerId p);

// Узел списка gPlayersPool: удалять его через delete нельзя, доступ к записи -
// только через *id / id->.

// 0x68B9B0 - пул записей игроков. end() означает "никакого игрока".
inline PlayerList gPlayersPool = PlayerList::Make();

// 0x68D184 - счётчик кластера соревнований, назначение не установлено.
inline int32 gCompetitionArrivals = 0;

// 0x68A9A0 - участники соревнования; непустой - соревнование идёт.
inline std::vector<PlayerIdNode*> gCompetitionPlayers;

// 0x68CF80 - участники гонки.
inline std::vector<PlayerIdNode*> gRacePlayers;

// 0x68D514 - последний найденный главный игрок либо end(); читателей нет.
inline PlayerId gMainPlayerCache = gPlayersPool.end();

// 0x423170 - начальные записи игроков карьеры: главный игрок (род 1) ставится
// на gLevelStartPos, затем под gMpRestoreFromSave идёт цикл спавна по родам 0..9.
void createPlayersRegular();

// 0x422650 - начальные записи игроков гонки и trial: живой игрок и соперники
// на узлах стартовой решётки "start<этап>_<слот>" с маршрутом к "check_point1"
// (гонка) либо "finish<этап>_<слот>" (trial).
void createPlayersRaces();

// 0x4737F0 - снести все записи пула игроков.
void PlayersPool_DeallocAll();

// 0x68CF68 - имена родов игрока, индекс - код роли (1 LIVE / 2 AI / 5 POLICE /
// 6 MAFIA / 7 DUMB / 8 GHOST / 9 DEALER; остальные из двенадцати слотов нулевые).
inline std::vector<const char*> gPlayerTypeNames;

// 0x68D0C8 - имя главного игрока (строка с NUL): по умолчанию "DRIVER", меню
// новой игры перезаписывает введённым.
inline std::vector<char> gNameStart;

// 0x477EB0 - хендл главного игрока (первая запись с mRole == 1 без
// kFlagRemoteOwned) либо end(); результат оседает в gMainPlayerCache.
inline PlayerId GetMainPlayer() {
    PlayerId it = gPlayersPool.begin();
    for (; it != gPlayersPool.end(); ++it) {
        if (it->mRole == kRoleHuman && (it->mFlags & AI_Player::kFlagRemoteOwned) == 0) {
            break;
        }
    }
    gMainPlayerCache = it;
    return it;
}

// 0x40B200 - мировые координаты игрока: кабина при бите 0 mFlags, иначе кэш
// координат тягача. Хендл не проверяется: end() разыменовывается.
inline dVector3 GetPlayerPos(PlayerId p) {
    const AI_Player& rec = *p;
    return (rec.mFlags & AI_Player::kFlagVrDriven) ? rec.mCabPos : rec.mPositionCoords;
}

// 0x4D8AC0 - заспавнен ли модуль VR-слота id.
bool AiVrSlotSpawned(int32 vrId);

// 0x4D8AE0 - допущен ли модуль id до стриминга (бит 0 VrStateMod::mLoadState).
// Реестр берётся через gMenuControls->GetTheGame(), а не через gTheGame.
bool IsVrModuleStreamable(int32 vrId);

// 0x4D8B60 - выгрузить VR-модуль id.
// 0x4D8BA0 - загрузить VR-модуль id в рамках бюджета памяти.
void UnloadVrModule(int32 vrId);
void LoadVrModuleByBudget(int32 vrId);

// 0x68D158 - "на дорогах затор" (взводит job detectJams).
inline uint8 gTrafficJam = 0;

// 0x68D150 - "госты разрешены", гейт всего тела updateGhosts.
inline uint8 gGhostsEnabled = 0;

// 0x68D148 - порог дальнего кольца стримера xLoadEntities: обслуживаются только
// кандидаты дальше него. Ноль (ближайший проход полный) ставят сброс мира и смена
// главного игрока; в конце каждого прохода стример возвращает 150.0.
inline double gStreamDistanceGate = 0.0;

// 0x68D15C - троттл стримера xLoadEntities: работа делается раз в 9 вызовов.
// 200 - ближайший проход полный.
inline int32 gLoadEntitiesThrottle = 0;

// 0x401C50 - подготовка мира после смены главного игрока (job соревнований
// вперёд, полный проход стримера, разведение игроков вокруг нового главного).
void PrimeLoadEntities();

// 0x68CCC8 - живые счётчики записей по роду игрока; сверяются с лимитами
// gAiTypeCounts.
inline std::vector<int32> gSpawnCounts(12);

// 0x68A850 - round-robin курсоры спавна по роду.
inline std::vector<int32> gSpawnCursors(12);

// 0x68D008 - стартовый капитал новой записи игрока (40000.0 ставит сброс мира).
inline double gStartMoney = 0.0;

// Расстояния гостов (род 8) для updateGhosts.
inline const double gGhostSpawnRadius = 1.6e+02; // 0x66C738
inline const double gGhostKeepDist    = 3.3e+02; // 0x66C740
inline const double gGhostKeepDistNew = 7e+02;   // 0x66C748

// Код сообщения VrPlayerMessage (обработчик - RacePlayerEventHandler)
enum : int32 {
    kVrMsgSpawn               = 1,  // завести запись VR-модуля
    kVrMsgResetPose           = 4,  // незаспавненной машине - поза по умолчанию на полосе
    kVrMsgRelocate            = 5,  // переложить запись в модуль текущей дороги
    kVrMsgRemove              = 7,  // выгрузить и удалить запись
    kVrMsgNodePassed          = 8,  // обработчиком не разбирается
    kVrMsgJumpToCheckpoint    = 9,  // поставить на следующий чекпоинт кольца
    kVrMsgRetraceToCheckpoint = 10, // проложить маршрут к чекпоинту; 0 - кольцо есть
    kVrMsgRaceFinish          = 11, // arg - RaceFinishReport
    kVrMsgGameOver            = 12,
    kVrMsgTimeout             = 13,
    kVrMsgLaneRight           = 14, // полосы - решение AiLaneDecision на развилке
    kVrMsgLaneLeft            = 15,
    kVrMsgLaneStraight        = 16, // обработчиком не разбирается
    kVrMsgLaneFree            = 17, // развилки нет: случайная полоса
    kVrMsgRegionCrossed       = 18  // обработчиком не разбирается
};

// 0x4015A0 - сообщение code игроку через колбэк сессии gRacePlayerEventHandler.
// Возврат - результат колбэка, 0 на отсечённых путях.
int VrPlayerMessage(PlayerId player, int32 code, void* arg);

// 0x420250 - два сообщения о появлении записи (коды 1 и 9)
void BroadcastSpawn(PlayerId player);
// 0x4225E0 - учесть запись в счётчиках спавна; возвращает её хендл
PlayerId RegisterPlayer(AI_Player* player);

// 0x68D1C0 - "на рынке появился лидер". Пока флага нет, техника роли 7 (фоновый
// трафик) не спавнится.
inline uint8 gMarketLeaderAppeared = 0;

// 0x68D174 - счётчик записей рода 0x101 (участники гонки).
inline int32 gRacerCount = 0;

// 0x66C710 - порог доли рейтинга для объявления лидера рынка. После первого
// срабатывания поднимается до 1.05 и больше не достижим.
inline double gMarketLeaderBar = 0.51;

// 0x456970 - истина, когда запись не жива (magic != kMagicAlive).
int IsPlayerIdInvalid(PlayerId p);

// 0x43F890 - флаги игрока: 0 для мёртвой записи, иначе пересчёт производных
// битов (RefreshPlayerFlags) и чтение mFlags.
uint32 GetPlayerFlags(PlayerId p);
// 0x477560 - пересчёт производных битов mFlags живой записи и их чтение.
uint32 RefreshPlayerFlags(PlayerId p);
// 0x435D00 - продвинуть запись вдоль маршрута на *d метров.
void AdvancePlayer(PlayerId player, double* d);
// 0x446F90 - удар по игроку силой impact: порча груза, потерянные заказы - в
// неустойку.
void HitPlayer(PlayerId player, double impact, int32 unused);

// 0x4179D0 - маршрут к случайной цели, развороты разрешены.
void TraceToArbitraryDest(PlayerId handle, PositionId pos);
// 0x4785B0 - поставить записи цель {dest, flag} (цель того же флага заменяется)
// и перестроить маршрут к верхней цели.
void TraceToPosition(PlayerId player, PositionId dest, int32 flag);
// 0x423050 - случайная позиция дорожной сети для отпущенного засадой игрока:
// дальше 400 м от gAiActivityCenter - не на дороге с флагами 0x60, ближе - без
// проверки.
PositionId PickRandomReleasePosition();
// 0x477F80 - флаг 4 и mHoldUntilTime = DBL_MAX: запись не протухает.
void SetPlayerNoExpiry(AI_Player* ai);
// 0x4780B0 - снять с учёта гоночную запись по хендлу.
void ReleaseRaceRecordByNode(PlayerId player);

// 0x43F900 - записать флаги и пересчитать производные биты.
uint32 SetPlayerFlags(PlayerId p, uint32 v);

// 0x43F9D0
double GetPlayerMoney(PlayerId p);

// 0x43FA30 - записать наличные; при отрицательном балансе заводится проверка
// банкротства.
void SetPlayerMoney(PlayerId p, double money);

// 0x445530 - конфисковать у записи все заказы (неустойки с кошелька).
void DropOrders(PlayerId p);

// 0x43FAB0 - слот логотипа фирмы игрока: у главы фирмы свой, у наёмного
// работника - нанимателя; -1 у одиночки без бригады.
int32 GetPlayerCompanyLogoSlot(PlayerId p);

// 0x484200 - накопить сумму баннера событий.
void AddEventBannerAmount(double amount);
void EventBanner(int32 eventId, const char* message);
// 0x4259E0 - сбросить текущее задание игрока
void ResetPlayerCurrentTask(PlayerId p);
// 0x41F1F0 - пересчитать флаг 0x8000 по заказам в города "AA"
void RefreshTownAAOrderFlag(PlayerId p);
// 0x427170 - завести проверку банкротства при отрицательном балансе
void ScheduleBankruptcyCheck(PlayerId p);
// 0x418080 - маршрут к городу своего заказа
void TraceToOwnOrderTown(PlayerId handle);
void TraceToOrderNumber(PlayerId handle, int32 townConfigId, uint32 orderNo);
void SendForClosestOrder(PlayerId handle);
// 0x477F60 - остановить запись на sec секунд
void StopPlayerFor(PlayerId p, double sec);
// 0x417830 - снять игрока с гонки
void DropPlayerFromRace(PlayerId p);
void EndRaceIfNoRacers();

// 0x43FB40 - индекс фото игрока из записи VR-личности; -1 без записи
int32 GetPlayerPhotoId(PlayerId player);

// 0x417810 - главный игрок без kFlagRemoteOwned.
int IsLocalHuman(PlayerId p);

// 0x442ED0 - пересчитать всё, что зависит от груза записи.
void AccountForChangeInLoadState(PlayerId p);

// 0x43FBC0 - закрепить VR-личность роли игрока с лицом imageIndex (-1 - любое).
int SetPlayerImage(PlayerId p, int32 imageIndex);

// 0x43FDD0 - записать id VR-модуля игрока (и его блока PVEH).
void SetPlayerVrId(PlayerId p, int32 vrId);

// 0x477660 - невыкупленная скидка на тягач: при kFlagDiscounted у PVEH
// (1.0 - gDiscountedTractorPriceFactor) * базовая цена * 0.64, то есть 22.4% цены;
// иначе 0.0.
double GetUnpaidDiscountFee(PlayerId p);

// 0x477650 - снять уценку: PVEH->mFlags &= ~kFlagDiscounted и флаг игрока 0x2000000.
void ClearVehicleDiscountFlag(PlayerId p);

// 0x66C720 - доля цены уценённого тягача.
inline const double gDiscountedTractorPriceFactor = 0.65;
// 0x66C728 - доля цены краденого тягача.
inline const double gStolenTractorPriceFactor = 0.45;

// 0x43FEB0 - снимок игрока для HUD, меню и карты. Не геттер: перезаписывает
// mRaceElapsedTime и сортирует mLicenceExpiries на месте.
void GetPlayerData(PlayerId p, PlayerData* out);

// 0x438F00
int SetPlayerLaneSlot(PlayerId p, int value);

// 0x4473F0
int SetPlayerStopDistance(PlayerId p, int flag, double value);

// 0x437790 - копия PositionId игрока (с отметками state-dump).
PositionId GetPlayerPositionId(PlayerId p);

// 0x568EF0 - игрок текущей машины Viewer либо gPlayersPool.end().
PlayerId GetCurrentPlayerId();

// 0x420DE0 - job "damageCargo" (5.1 с): мафия портит груз AI-грузовиков
// (TractorType 2) с вероятностью 1 - mMafiaPeaceChance.
void damageCargo();

// 0x420290 - job "detectJams" (9.2 с): взвести gTrafficJam, если в мире больше
// двух медленных машин ближе 20.0 друг к другу.
void detectJams();

// 0x41FF40 - job "updateRating": рейтинг фирм, его доля в мире и объявление
// лидера рынка.
void updateRating();

// 0x421120 - job "updateGhosts": снести гостов (род 8), отъехавших от главного
// игрока, и при нехватке заспавнить нового на кольце вокруг него.
void updateGhosts();

// Витрины дилеров (род 9).

// 0x473720 - завести запись игрока с именем узла и вставить её в пул.
AI_Player* InitNewPlayerByName(char* nodeName);

// 0x422460 - вернуть дилера на его точку парковки.
void putDealerOnParkingPoint(AI_Player* ai);

// 0x4224D0 - вернуть на парковку всех дилеров, которые отъехали дальше 700 от
// gAiActivityCenter либо остались без заспавненного VR-модуля.
void returnDealersToParking();

// 0x68CC18 - очереди спавна техники по коду рода игрока; элемент - позиция
// записи в gEVehicles.
inline std::vector<std::vector<int32>> gSpawnQueues(12);

// 0x415AC0 - кандидат рода type по курсору, круговой обход очереди. Пустая
// очередь не проверяется: деление на ноль.
inline int PickSpawnCandidate(int type, uint32 cursor) {
    std::vector<int32>& queue = gSpawnQueues[static_cast<size_t>(type)];
    return queue[cursor % static_cast<uint32>(queue.size())];
}

// Содержит ли список ролей записи (EVehicle::mRoles) код role.
bool NodeListContains(const EVehicle* rec, int role);

// 0x418E80 - парковка витрины stock с наименьшей занятостью и её свободная
// точка не ближе distance.
struct DealerStock;
ParkingId FindAppropriateParkingPlace(int32* pointIndex, const DealerStock* stock, double distance);

// 0x40A3F0 - вести запись к случайному узлу, отличному от nodeId.
void RetraceToRandomNode(PlayerId p, int32 nodeId);

// 0x405BB0 - индекс узла gNodes, ближайшего к v.
NodeId GetNearestNodeId(const dVector3* v);

// 0x4199D0 - отменить продажу или наём записи не-дилера (род 0x100 - витрина,
// 0x101 - наёмный водитель на парковке) и выдать ей новую работу.
void CancelSellingOrHiring(PlayerId p);

// 0x4185B0 - слот заказа 0..8 в городе townConfigId с живым снимком заказа; -1
// после 100 неудачных попыток.
int32 PickOrderInTown(PlayerId handle, int32 townConfigId);

// 0x404DC0 - индекс города в gTowns по конфиг-id
struct TownId;
TownId FindTownById(int32 townConfigId);

// 0x417490 - у записи есть невыполненная работа
uint8 IsCompetitor(PlayerId p);

// 0x484050 - сообщение на экран
void DisplayScreenMessage(const char* message);

// 0x4CD870 - суммарный износ машины VR-модуля
double GetVrModuleTotalWear(int32 vrId);

// 0x472400 - маршрутные точки активного заказа записи
void SyncOrderWaypoints(PlayerId p);

// 0x425940 - закрыть соревнование
void CloseCompetition();
// 0x4176E0 - снять запись с соревнования
void DropPlayerFromCompetition(PlayerId p);

// 0x422420 - долить каждую из трёх витрин до mLimit (не более 100 машин за заход).
void refillDealerStocks(double distance);

// 0x446D60 - снести все записи, помеченные битом 0x20000 ("на снос").
void killDelayedPlayers();

// 0x421E50 - снять с витрин дилеров, которые старше ran3-порога (900..1019 с)
// И отъехали дальше 2000 от gAiActivityCenter; в конце - killDelayedPlayers.
void retireStaleDealers();

// 0x4225C0 - периодический job "updateDealers" (27.5 с): три фазы витрин
// (снять протухших / вернуть разбредшихся / долить до лимита).
void updateDealers();

// 0x433030 - периодический job "updateChasedCars" (3 с): копы и мафия догоняют
// свои жертвы (AI_Player::mChaseTarget) либо, сблизившись, "ловят" их.
void updateChasedCars();

// 0x42A200 - job "expirePlayerOrders" (1 с): списать с главного игрока
// неустойки за просроченные заказы и показать сообщение и баннер.
void expirePlayerOrders();

// 0x427C20 - job "provideRacesRegular" (30 с): планировщик гонки карьеры.
// Крутит gRaceState, набирает соперников до квоты и объявляет игроку время до
// старта.
void provideRacesRegular();

// 0x4264F0 - job "provideCompetitionRegular" (30 с): планировщик соревнования
// карьеры. Добирает соперников до gCompetitionQuota и расставляет очередного
// вдоль дороги шагами по 4 м прочь от gAiActivityCenter плюс случайный сдвиг.
void provideCompetitionRegular();

// Зачёт места в соревновании.

// 0x428810 - пересчитать место главного игрока и при смене показать "вы N-й"
// (ключи YOU_ARE_0..YOU_ARE_9).
void reportCompetitionState();

// 0x428A00 - пересчитать продвижение главного игрока и всех записей пула с
// незакрытой работой.
void updateAdvancementsRegular();

// Дисквалификация и лимит гонки.

// 0x427680 - дисквалифицировать главного игрока: снять с гонки,
// "DISQUALIFIED" в пейджер, закрыть соревнование и гонку, записать длительность
// попытки, завести проверку банкротства. Возврат всегда 0.
int disqualifyPlayer();

// 0x427B70 - лимит гонки: попытка дольше 1800 с (30 игровых минут) ->
// сообщение 13 и дисквалификация.
void checkRaceTimeLimit();

// 0x427B00 - старт гонки карьеры по истечении отсчёта. Возврат (0 / -1) не
// читается.
void BeginRace();

// 0x427770 - старт подготовленной гонки по зелёному светофору: главный игрок
// и участники gRacePlayers в соревнование, маршрут главного к "check_point1".
void startRaces();

// 0x4247A0 - стример дальнего кольца VR-модулей. Кандидаты (записи игроков,
// презенты-полуприцепы, вертолётные модули 300000+i) получают вес близости к
// главному игроку и сортируются по убыванию; нулевые выгружаются, затем с головы
// догружаются модули с вытеснением дальнего хвоста при нехватке бюджета памяти.
void xLoadEntities();

// 0x4334A0 - расстояние до ближайшего из двух якорей-городов. Порядок слагаемых
// dy^2 + dz^2 + dx^2 влияет на результат. При равных берётся второй якорь, NaN
// возвращает первый.
inline double DistanceToNearestCityAnchor(double x, double y, double z) {
    double dy       = y - 3950.0;
    double dz       = z - 3.0;
    double dx       = x - -1720.0;
    const double d1 = std::sqrt(dy * dy + dz * dz + dx * dx);

    dy              = y - -4715.0;
    dz              = z - 20.0;
    dx              = x - -3000.0;
    const double d2 = std::sqrt(dy * dy + dz * dz + dx * dx);

    return !(d1 >= d2) ? d1 : d2;
}

// 0x433DC0 - купить у дилера машину модели model: спросить предложение,
// списать деньги, снести машину на точке и заспавнить новую записью рода 9.
// Возврат: 0 - куплено; 1 и 3 - код queryVehicleOffer ("такой модели нет" /
// "дилер не торгует"); 2 - отказ по жребию у дилера типа 6. Вызыватель возврат
// не читает.
int orderVehicle(PlayerId player, PlayerId dealer, const char* model);

// Маска сделки экрана радио (flags queryBribeSum/offerBribe)
enum : uint32 {
    kBribePoliceCharges      = 0x1,  // полиция: снять свои обвинения
    kBribePoliceMafiaCharges = 0x2,  // полиция: закрыть глаза на мафиозный долг
    kBribeAttackLeader       = 0x4,  // полиция или мафия: натравить на лидера соревнования
    kBribeMafiaProtection    = 0x8,  // мафия: оставить в покое
    kBribeRivalDropOrders    = 0x10, // соперник: бросить заказы
    kBribeRivalSlowDown      = 0x20, // соперник: ехать медленнее
    kBribePaidAssistance     = 0x40  // сосед: платная техпомощь
};

// Результат queryBribeSum/offerBribe
enum : int32 {
    kBribeResultOk         = 0,
    kBribeResultImpossible = 1,
    kBribeResultRefused    = 2,
    kBribeResultCheated    = 4 // мафия взяла деньги и сорвала сделку
};

// 0x431850 - сумма сделки giver -> taker по маске kBribe*,
// *sum пишется всегда. Возврат: kBribeResultOk - сделку можно предложить;
// kBribeResultImpossible - сделка невозможна (кнопка гаснет); kBribeResultRefused -
// у собеседника готов ответ без торга.
int queryBribeSum(PlayerId giver, PlayerId taker, uint32 flags, double* sum);

// 0x4327C0 - провести сделку экрана радио. Возврат: kBribeResultImpossible -
// проброс queryBribeSum; kBribeResultRefused - у полиции штраф и суд через 2 с.
int offerBribe(PlayerId giver, PlayerId taker, uint32 flags);

// 0x4459B0 - нападение мафии на запись. Возврат всегда 0.
int mafiaAttack(PlayerId p);

// 0x430CE0 - арест: штраф, конфискация контрабанды, сброс розыска.
void cleanBeforeLaw(PlayerId player);

// 0x417920 / 0x417770 - зачислить запись в участники гонки / соревнования.
void MarkPlayerAsRacer(PlayerId p);
void MarkPlayerForRemoval(PlayerId p); // 0x446EF0
void MarkPlayerAsCompetitor(PlayerId p);

struct DeliveryOrder;
// Заказы записи лежат в её технике: в SVEH, если она годна, иначе в PVEH.
// Запись без годной техники - фатальный ассерт "Internal error 9012"
std::vector<DeliveryOrder>* FindPlayerOrders(AI_Player& ai);
// Те же заказы для обхода; у записи без годной техники - пустой диапазон
std::span<DeliveryOrder> PlayerOrders(AI_Player& ai);
// 0x477B00 - первый заказ записи либо nullptr
DeliveryOrder* GetAiPlayerVehData(AI_Player* ai);
