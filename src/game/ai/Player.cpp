#include "game/ai/Player.h"

#include "core/GameHeap.h"
#include "core/StringHelpers.h"
#include "game/achievements/Achievements.h"
#include "game/ai/AiMult.h"
#include "game/ai/AiPick.h"       // PickRandomIf
#include "game/ai/AiSchemeLoad.h" // gVrIdentityRegistry (реестр "личностей")
#include "game/ai/AiWorldStart.h" // gMpRestoreFromSave, SearchForNodeId
#include "game/ai/EVehicle.h"
#include "game/ai/PlayerGuilt.h"
#include "game/config/GameCnfLoad.h" // gGameMode (пишет game.cnf)
#include "game/core/Ran3.h"          // gAiRan3
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h"
#include "game/road/RouteTrace.h" // RouteCostBetweenPositions
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h" // SchemeSymbol_NameEquals
#include "game/tasks/TaskMess.h"      // gTaskMess - строка сообщений HUD
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/TrafficSettings.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/world/WorldLoad.h" // DrawLoadingBarSkip3

#include <algorithm>
#include <functional>
// экономика
#include "game/economy/AiCompany.h"     // GetPlayerCapital / GetPlayerVirtualCapital
#include "game/economy/AiTown.h"        // gTowns
#include "game/economy/DeliveryOrder.h" // ExpireOrders
#include "game/economy/Merchandise.h"   // gMerchandises
#include "game/economy/OrderInfo.h"     // GetTownOrderInfo
#include "game/economy/VehicleOrders.h"
// ui
#include "ui/menu/ingame/InGameMenu.h" // ShowSomeMessageToPlayer
// экономика и стример
#include "game/economy/Parking.h"      // gParkings
#include "game/economy/VehicleOffer.h" // VehicleOfferInfo, queryVehicleOffer
// стример
#include "core/rsort.h"
#include "game/ai/Present.h"                 // gPresents
#include "game/economy/PeriodicJob.h"        // GetAiGameTime
#include "game/vehicle/copter/CopterSpawn.h" // gHelicopterCount
#include "math/Vector3.h"
#include "math/dMatrix.h"
#include "net/InetDataRead.h"

#include <vector>
// VR-реестр

#include "game/core/GameBase.h"          // GameBase::mModuleRegistry
#include "game/core/TheGame.h"           // gTheGame
#include "game/economy/Ambush.h"         // markAmbushes
#include "game/scheme/SchemeError.h"
#include "game/vrstate/ModuleRegistry.h" // ModuleRegistry::GetById
#include "game/vrstate/VrStateMod.h"     // VrStateMod::mLoadState
#include "game/vrstate/VrStateObj.h"     // VrStateObj::mSpawned / Unload / StreamByBudget
#include "ui/menu/MenuControls.h"        // gMenuControls

#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>
#include <type_traits>

// Фатальный ассерт aims-подсистемы (severity 100).
static void AimsFatalLog(int line) {
    AimsPlayerAssert(line);
}

// Фатальные ассерты Ai_play.cpp (severity 100 завершает игру, в норме
// недостижимы).
static void AimsInvalidIdPlay(int line, const PositionId& pos) {
    char buf[64];
    std::sprintf(buf, "(%d %g %d %d %x)", pos.mRoadId, pos.mT, pos.mVectorId, pos.mSegmentId, pos.mDirFlags);
    PrintAimsLog(33, 100, kAiPlayFile, kAiPlayId, line, "Invalid id", "PositionId", buf);
}

// Для валидной дороги индексы сегмента и точки обязаны быть в границах;
// mRoadId вне границ проверку пропускает.
static void AssertPositionRangesPlay(const PositionId& pos, int line) {
    if (pos.mRoadId < 0 || (uint32)pos.mRoadId >= gRoads.size()) {
        return;
    }
    dRoad* road = gRoads[pos.mRoadId];
    if (pos.mSegmentId < road->SegmentCount()) {
        // Число точек - виртуал (сегмент может быть класса B).
        if (pos.mVectorId < road->mSegments[pos.mSegmentId]->VectorCount()) {
            return;
        }
    }
    PrintAimsLog(33, 100, kAiPlayFile, kAiPlayId, line, "Invalid Position Id", gPoolFreeListsText, gPoolFreeListsText);
}

// Аксессоры

// 0x456970 - запись не жива. У хендла "игрока нет" (end()) записи нет: голова списка не инициализирована
int IsPlayerIdInvalid(PlayerId p) {
    return p == gPlayersPool.end() || p->mMagic != AI_Player::kMagicAlive;
}

// Запись реестра техники либо nullptr, если id вне реестра
static EVehicle* FindEVehicle(int32 id) {
    if (id < 0 || static_cast<size_t>(id) >= gEVehicles.size()) {
        return nullptr;
    }
    return gEVehicles[static_cast<size_t>(id)];
}

// Точка парковки либо nullptr, если пара индексов вне реестра
static ParkingPoint* FindParkingPoint(int32 parkId, int32 pointId) {
    if (parkId < 0 || static_cast<size_t>(parkId) >= gParkings.size()) {
        return nullptr;
    }
    std::vector<ParkingPoint>& points = gParkings[static_cast<size_t>(parkId)]->mPoints;
    if (pointId < 0 || static_cast<size_t>(pointId) >= points.size()) {
        return nullptr;
    }
    return &points[static_cast<size_t>(pointId)];
}

// Пол VR-личности записи; без личности - мужской
static int32 PlayerSex(const AI_Player& ai) {
    const VrIdentityEntry* const identity = ai.GetVrIdentity();
    return identity ? identity->mSex : VrIdentityEntry::kSexMale;
}

// 0x43FB40 - индекс фото игрока из реестра VR-личностей; -1 без слота
int32 GetPlayerPhotoId(PlayerId player) {
    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(16634);
    }
    const VrIdentityEntry* const identity = player->GetVrIdentity();
    return identity ? identity->mImageIndex : -1;
}

std::vector<DeliveryOrder>* FindPlayerOrders(AI_Player& ai) {
    VehicleOrders* veh = ai.mTrailerOrders;
    if (veh && veh->mId != VehicleId()) {
        return &veh->mOrders;
    }
    veh = ai.mTractorOrders;
    if (veh && veh->mId != VehicleId()) {
        return &veh->mOrders;
    }
    AimsFatal(0, 1, kAiPlayHFile, kAiPlayId, 740, "Internal error 9012", gPoolFreeListsText, gPoolFreeListsText);
}

std::span<DeliveryOrder> PlayerOrders(AI_Player& ai) {
    std::vector<DeliveryOrder>* const orders = FindPlayerOrders(ai);
    if (!orders) {
        return {};
    }
    return std::span<DeliveryOrder>(orders->data(), orders->size());
}

// 0x477B00
DeliveryOrder* GetAiPlayerVehData(AI_Player* ai) {
    const std::span<DeliveryOrder> orders = PlayerOrders(*ai);
    return orders.empty() ? nullptr : orders.data();
}

// 0x477560 - пересчитать производные биты флагов игрока; возврат - mFlags.
uint32 RefreshPlayerFlags(PlayerId p) {
    AI_Player& ai = *p;
    if (ai.mIsCompetitor) {
        ai.mFlags |= AI_Player::kFlagCompetitor;
    } else {
        ai.mFlags &= ~AI_Player::kFlagCompetitor;
    }
    if (ai.mEmployer != gPlayersPool.end()) {
        ai.mFlags |= AI_Player::kFlagEmployed; // работает на кого-то
    } else {
        ai.mFlags &= ~AI_Player::kFlagEmployed;
    }
    if (!ai.mCrew.empty()) {
        ai.mFlags |= AI_Player::kFlagHasCrew; // сам глава фирмы
    } else {
        ai.mFlags &= ~AI_Player::kFlagHasCrew;
    }
    // Бит 0x2000: есть активный заказ либо непустой маршрут, и у PVEH взведён
    // коэффициент 8.
    bool inService = false;
    if (GetAiPlayerVehData(&ai) != 0 || !ai.mHops.empty()) {
        VehicleOrders* const veh = ai.mTractorOrders;
        if (veh && veh->mCoeffs.size() > 8 && veh->mCoeffs[kSystemNavigator].mId != 0) {
            inService = true;
        }
    }
    if (inService) {
        ai.mFlags |= AI_Player::kFlagInService;
    } else {
        ai.mFlags &= ~AI_Player::kFlagInService;
    }
    // Бит 0x2000000: уценённый тягач у главного игрока. PVEH не проверяется на
    // null.
    if (ai.mRole == kRoleHuman && (ai.mTractorOrders->mFlags & VehicleOrders::kFlagDiscounted) != 0) {
        ai.mFlags |= AI_Player::kFlagDiscountedTractor;
    } else {
        ai.mFlags &= ~AI_Player::kFlagDiscountedTractor;
    }
    return ai.mFlags;
}

// Одноразовый job "SeeIfBankrupted": через 8 с игрового времени переставляет
// бит 0x10000 ("банкрот") по текущему балансу и пингует главного игрока
// сообщением 12.

// 0x427210
class BankruptcyJob : public PeriodicJob {
public:
    PlayerIdNode* mPlayer; // сырой указатель на узел

    // GetGameTime() зовётся дважды: в базовом конструкторе и здесь.
    explicit BankruptcyJob(PlayerIdNode* player)
        : PeriodicJob(nullptr, 8.0, "SeeIfBankrupted") {
        mFlags |= kFlagOneShot;
        mNextTime = GetAiGameTime() + 8.0;
        mPlayer   = player;
    }

    // 0x427270
    void Run() override;
};

// 0x427270 - переставить бит "банкрот" по текущему балансу и, если банкрот и
// это главный игрок, послать ему сообщение 12. mPlayer - сырой указатель на
// узел: если запись за 8 с снесли, проверка магии читает освобождённую память.
// NaN в кошельке тоже означает "банкрот".
void BankruptcyJob::Run() {
    PlayerId p(mPlayer);
    if (IsPlayerIdInvalid(p)) {
        return; // запись уже мертва
    }
    AI_Player& ai = *p;
    uint32 flags  = ai.mFlags;
    if (!(ai.mMoney >= 0.0)) {
        flags |= AI_Player::kFlagBankrupt;
    } else {
        flags &= ~AI_Player::kFlagBankrupt;
    }
    ai.mFlags = flags;

    PlayerId again(mPlayer);
    if ((again->mFlags & AI_Player::kFlagBankrupt) == 0) {
        return;
    }
    if (!IsLocalHuman(again)) {
        return;
    }
    VrPlayerMessage(again, kVrMsgGameOver, nullptr);
}

// 0x427170 - завести одноразовый job проверки банкротства, если баланс ушёл в
// минус (NaN тоже).
void ScheduleBankruptcyCheck(PlayerId p) {
    if (p->mMoney >= 0.0) {
        return;
    }
    gJobScheduler.Add(new BankruptcyJob(p.node()));
}

// 0x43F890
uint32 GetPlayerFlags(PlayerId p) {
    if (IsPlayerIdInvalid(p)) {
        return 0;
    }
    RefreshPlayerFlags(p);
    return p->mFlags;
}

// 0x43F900 - записать флаги, пересчитать производные биты.
uint32 SetPlayerFlags(PlayerId p, uint32 v) {
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(16578);
    }
    p->mFlags = v;
    return (uint32)RefreshPlayerFlags(p);
}

// 0x43F9D0 - наличные игрока.
double GetPlayerMoney(PlayerId p) {
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(16607);
    }
    return p->mMoney;
}

// 0x43FA30 - проверка банкротства вызывается безусловно, гейт внутри неё.
void SetPlayerMoney(PlayerId p, double money) {
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(16613);
    }
    p->mMoney = money;
    ScheduleBankruptcyCheck(p);
}

// 0x43FAB0
int32 GetPlayerCompanyLogoSlot(PlayerId p) {
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(16620);
    }
    if (p->mEmployer == gPlayersPool.end() && p->mCrew.empty()) {
        return -1;
    }
    if (p->mEmployer == gPlayersPool.end()) {
        return p->mSlotIndex;
    }
    return p->mEmployer->mSlotIndex;
}

// 0x43FBC0 - закрепить за игроком VR-личность его роли с лицом imageIndex
// (-1 - любое). Роль по mRole: 5 - полиция (3), 6 - мафия (2), иначе 1.
// Не найдя лицо, берёт первую личность той же роли; без личностей роли слот
// игрока остаётся прежним.
int SetPlayerImage(PlayerId p, int32 imageIndex) {
    static const char* const kName = "setPlayerImage(PlayerId player, int imageIndex)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(16645);
    }

    AI_Player& ai = *p;
    int32 role;
    if (ai.mRole == kRolePolice) {
        role = VrIdentityEntry::kIdentityPolice;
    } else {
        role = (ai.mRole == kRoleMafia) + 1;
    }

    VrIdentityEntry* const first = gVrIdentityRegistry.data();
    VrIdentityEntry* const last  = first + gVrIdentityRegistry.size();
    VrIdentityEntry* it          = first;
    for (; it != last; ++it) {
        if (role == it->mRole && (imageIndex == -1 || imageIndex == it->mImageIndex)) {
            break;
        }
    }
    if (it == last) {
        PrintAimsLog(0, 256, kAiMainFile, kAiMainId, 16658, "Can not find the requested identity", gPoolFreeListsText, gPoolFreeListsText);
        for (it = first; it != last; ++it) {
            if (role == it->mRole) {
                break;
            }
        }
        if (it == last) {
            StateDumpMark("\r\nCOMPL:");
            gStateDumpFile.WriteString(kName);
            return 0;
        }
    }

    const int32 slot = static_cast<int32>(it - first);
    if (ai.mVrIdentitySlot != slot) {
        if (it->mRefCountMain > 0) {
            PrintAimsLog(0, 256, kAiMainFile, kAiMainId, 16665, "Identity is occupied", gPoolFreeListsText, gPoolFreeListsText);
        }
        ai.RefVrSlot(slot);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return 0;
}

// 0x43FDD0 - id VR-модуля игрока; тот же id получает его блок PVEH.
void SetPlayerVrId(PlayerId p, int32 vrId) {
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(16675);
    }
    p->SetVrId(vrId);
    if (VehicleOrders* const pveh = p->mTractorOrders) {
        pveh->mVrId = vrId;
    }
}

// 0x477660 - невыкупленная скидка на тягач: (1.0 - 0.65) * базовая цена * 0.64
// = 22.4% цены при VehicleOrders::kFlagDiscounted у PVEH, иначе 0.0.
double GetUnpaidDiscountFee(PlayerId p) {
    VehicleOrders* const veh = p->mTractorOrders;
    if (!veh || (veh->mFlags & VehicleOrders::kFlagDiscounted) == 0) {
        return 0.0;
    }
    const EVehicle* const rec = FindEVehicle(veh->mId);
    if (!rec) {
        return 0.0;
    }
    return (1.0 - gDiscountedTractorPriceFactor) * rec->mPrice * 0.64;
}

// 0x477650 - снять уценку с тягача и флаг 0x2000000 с игрока.
void ClearVehicleDiscountFlag(PlayerId p) {
    AI_Player& ai = *p;
    if (ai.mTractorOrders) {
        ai.mTractorOrders->mFlags &= ~VehicleOrders::kFlagDiscounted;
    }
    ai.mFlags &= ~AI_Player::kFlagDiscountedTractor;
}

// 0x4778D0 - остаток времени до дедлайна в хвосте mLicenceExpiries после
// сортировки по убыванию.
static void GetTimeToLastDeadline(PlayerId p, double* out) {
    *out          = 0.0;
    AI_Player& ai = *p;
    if (ai.mLicenceExpiries.empty()) {
        return;
    }
    SortLicenceExpiriesDescending(ai.mLicenceExpiries);
    *out = ai.mLicenceExpiries.back().mExpiryTime - GetAiGameTime();
    // NaN тоже обнуляется
    if (!(*out >= 0.0)) {
        *out = 0.0;
    }
}
// 0x477BD0
static DeliveryOrder* GetPlayerIdVehData(PlayerId p) {
    return GetAiPlayerVehData(&*p);
}
// 0x417490
uint8 IsCompetitor(PlayerId p) {
    RefreshPlayerFlags(p);
    return p->mIsCompetitor;
}
// 0x416790 - бит 2 флагов ("скорость скрыта").
static int IsPlayerSpeedHidden(PlayerId p) {
    return (p->mFlags & AI_Player::kFlagHeld) != 0;
}

void GetPlayerData(PlayerId p, PlayerData* pd) {
    static const char* const kName =
        "getPlayerData(PlayerId player, PlayerData & playerData)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(p)) {
        AimsPlayerAssert(16719);
    }

    RefreshPlayerFlags(p);
    AI_Player& ai = *p;
    pd->mFlags    = ai.mFlags;
    pd->mRole     = ai.mRole;
    // Дефолты трёх из четырёх полей техники; у mTrailerColorId дефолта нет.
    pd->mTractorTechIndex = -1;
    pd->mTractorColorId   = 0;
    pd->mTrailerTechIndex = -1;
    pd->mVrId             = ai.mVrId;

    // Тягач.
    VehicleOrders* veh = ai.mTractorOrders;
    if (veh && veh->mId != VehicleId()) {
        pd->mTractorTechIndex = gEVehicles[ai.mTractorOrders->mId]->mTechIndex;
        pd->mTractorColorId   = gEVehicles[ai.mTractorOrders->mId]->mColorId;
        pd->mTractorName      = gEVehicles[ai.mTractorOrders->mId]->mDisplayName.data();
    } else {
        pd->mTractorName = 0;
    }

    // Полуприцеп.
    veh = ai.mTrailerOrders;
    if (veh && veh->mId != VehicleId()) {
        pd->mTrailerTechIndex = gEVehicles[ai.mTrailerOrders->mId]->mTechIndex;
        pd->mTrailerColorId   = gEVehicles[ai.mTrailerOrders->mId]->mColorId;
        pd->mTrailerName      = gEVehicles[ai.mTrailerOrders->mId]->mDisplayName.data();
    } else {
        pd->mTrailerName = 0; // mTrailerColorId не пишется и остаётся мусором
    }

    pd->mMoney         = ai.mMoney;
    pd->mVrName        = ai.mDisplayName.data();
    pd->mDeadlineCount = static_cast<int32>(ai.mLicenceExpiries.size());
    GetTimeToLastDeadline(p, &pd->mTimeToLastDeadline);
    pd->mSlotIndex        = ai.mSlotIndex;
    pd->mCompetitionSize  = ai.mCompetitionSize;
    pd->mCompetitionPlace = ai.mCompetitionPlace;
    pd->mCrewCount        = static_cast<int32>(ai.mCrew.size());
    pd->mNavSign          = ai.mNavSign;

    // Шкала 0..1; NaN уводит мимо.
    pd->mGauge = 0.0;
    if (ai.mAdvanceBalance > 0.0 && ai.mPayRate > 0.0) {
        const double ratio = ai.mAdvanceBalance / (ai.mPayRate * 10.0);
        pd->mGauge         = ratio;
        if (ratio > 1.0) {
            pd->mGauge = 1.0;
        }
    }

    pd->mRatingShare = ai.mRatingShare;
    pd->mRating      = ai.mRating;
    pd->mTimeLeft    = 0.0;

    if (GetAiPlayerVehData(&ai) != 0) {
        // NaN тоже обнуляется.
        const double left = GetPlayerIdVehData(p)->mDeadline - GetAiGameTime();
        pd->mTimeLeft     = left;
        if (!(left >= 0.0)) {
            pd->mTimeLeft = 0.0;
        }
        const double now     = GetAiGameTime();
        const double elapsed = now - GetPlayerIdVehData(p)->mCreateTime;
        ai.mRaceElapsedTime  = elapsed; // побочная запись в игрока
    } else if (ai.mActivity == AI_Player::kActivityRacing || gGameMode == kGameModeRaces || gGameMode == kGameModeTrial) {
        if ((ai.mFlags & AI_Player::kFlagRacing) != 0 && (ai.mFlags & AI_Player::kFlagRemoteOwned) == 0) {
            ai.mRaceElapsedTime = GetAiGameTime() - ai.mRaceStartTime;
        }
        pd->mTimeLeft = 1800.0 - ai.mRaceElapsedTime;
    }

    pd->mStateTime = ai.mRaceElapsedTime;

    // Флаг "занят" взводится из четырёх независимых источников.
    pd->mBusy = static_cast<uint8>(!gCompetitionPlayers.empty());
    if (ai.mActivity == AI_Player::kActivityRacing) {
        pd->mBusy = 1;
    }
    if (!PlayerOrders(ai).empty()) {
        pd->mBusy = 1;
    }
    if (IsCompetitor(p)) {
        pd->mBusy = 1;
    }

    pd->mCapital        = GetPlayerCapital(p);
    pd->mVirtualCapital = GetPlayerVirtualCapital(p);
    pd->mSpeed          = ai.mSpeed;
    if (IsPlayerSpeedHidden(p)) {
        pd->mSpeed = 0.0;
    }
    pd->mEmployeeProfit = ai.mEmployeeProfit;
    GetPlayerCargoCapacity(p, &pd->mLoad, &pd->mVolume);

    VrIdentityEntry* const vr = ai.GetVrIdentity();
    pd->mSex                  = vr ? vr->mSex : VrIdentityEntry::kSexMale;

    StateDumpMark("\r\nCOMPL:");
    if (gStateDumpFile.mMappedData && kName[0]) {
        const char* s = kName;
        while (gStateDumpFile.mPos < gStateDumpFile.mSize) {
            gStateDumpFile.mMappedData[gStateDumpFile.mPos] = *s++;
            ++gStateDumpFile.mPos;
            if (!*s) {
                break;
            }
        }
    }
}

// 0x438F00 - mLaneSlot = value. Возврат всегда 0.
int SetPlayerLaneSlot(PlayerId p, int value) {
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(15275);
    }
    p->mLaneSlot = value;
    return 0;
}

// 0x4473F0 - возврат - младший байт признака.
int SetPlayerStopDistance(PlayerId p, int flag, double value) {
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(18441);
    }
    p->mHasNoStopAhead = (uint8)flag;
    p->mStopDistance   = value;
    return (uint8)flag;
}

// 0x437790
PositionId GetPlayerPositionId(PlayerId p) {
    static const char* const kName = "getPositionId(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(14886);
    }
    PositionId r = p->mPosition;
    StateDumpMark("\r\nCOMPL:");
    if (gStateDumpFile.mMappedData && kName[0]) {
        const char* s = kName;
        while (gStateDumpFile.mPos < gStateDumpFile.mSize) {
            gStateDumpFile.mMappedData[gStateDumpFile.mPos] = *s++;
            ++gStateDumpFile.mPos;
            if (!*s) {
                break;
            }
        }
    }
    return r;
}

// 0x568EF0
PlayerId GetCurrentPlayerId() {
    if (gViewerInstance && gViewerInstance->mAttachedVehicle) {
        return gViewerInstance->mAttachedVehicle->mPlayerId;
    }
    return gPlayersPool.end();
}

// 0x420A40
int IsRouteFinished(AI_Player* ai) {
    if ((ai->mFlags & AI_Player::kFlagHeld) == 0 && !ai->mHops.empty()) {
        if (ai->mPosition.mNodeId != ai->mHops.back().mNodeId) {
            return 0;
        }
    }
    return 1;
}

// 0x420A90
int IsRouteFinishedForPlayer(PlayerId p) {
    return IsRouteFinished(&*p);
}

// 0x474590
void AI_Player::UpdatePosition(PositionId* pos) {
    // Позиция обязана быть валидной.
    if (!pos->IsValid()) {
        AimsInvalidIdPlay(633, *pos);
    }
    // Для валидного mRoadId индексы сегмента и точки в границах.
    AssertPositionRangesPlay(*pos, 633);

    mPositionCoords = GetCoordinatesByPosIdD(*pos);

    // Снап к прежнему узлу: если старый mNodeId ещё в пределах 0.001 от новых
    // координат (или расстояние NaN), он сохраняется.
    int oldNode      = mPosition.mNodeId;
    bool keepOldNode = false;
    if (oldNode != -1) {
        double dist = Distance(gNodes[oldNode]->mPos, mPositionCoords);
        keepOldNode = !(dist >= 0.001);
    }

    mPosition = *pos;
    if (keepOldNode) {
        mPosition.mNodeId.mId = oldNode;
    }
    mPosition.mHopIndex = -1;
}

// 0x414CE0 - фабрика AI-игрока из Scheme-дескриптора (name, vehicleId, x, y, z).

// Выбор слота VR-личности для новой записи: из gVrIdentityRegistry берутся
// записи класса роли, и выбирается запись с минимальным счётчиком ссылок, чтобы
// модели раздавались равномерно (сервисные 7/8/9 - по mRefCountService,
// остальные - по mRefCountMain). Из стабильной сортировки нужен только первый
// минимум исходного порядка.

namespace {

// Компаратор по счётчику ссылок; варианты отличаются только полем-ключом.
struct VrIdentityLessByRefMain {
    bool operator()(const VrIdentityEntry* a, const VrIdentityEntry* b) const {
        return a->mRefCountMain < b->mRefCountMain;
    }
};

struct VrIdentityLessByRefService {
    bool operator()(const VrIdentityEntry* a, const VrIdentityEntry* b) const {
        return a->mRefCountService < b->mRefCountService;
    }
};

} // namespace

// 0x456280 - записи реестра с ролью role; imageIndex == -1 - без фильтра по лицу.
static void CollectVrIdentitiesByRole(std::vector<VrIdentityEntry*>& out,
    std::vector<VrIdentityEntry>& registry,
    int role,
    int imageIndex) {
    std::vector<VrIdentityEntry*> found;
    for (VrIdentityEntry& entry : registry) {
        if (entry.mRole != role) {
            continue;
        }
        if (imageIndex != -1 && entry.mImageIndex != imageIndex) {
            continue;
        }
        found.push_back(&entry);
    }
    out = found;
}

// 0x414A50 - слот VR-личности для записи ai, либо -1, если кандидатов нет.
static int PickVrIdentity(AI_Player* ai) {
    // Роль личности по типу: обычные и сервисные - trucker(1), копы (тип 5) -
    // police(3), мафия (тип 6) - mafia(2). Типы 3/4 не спавнятся: ассерт
    // завершает игру.
    int role = -2;
    switch (ai->mRole) {
        case kRoleHuman:
        case kRoleTrucker:
        case kRoleTraffic:
        case kRoleGhost:
        case kRoleDealer:
            role = VrIdentityEntry::kIdentityTrucker;
            break;
        case kRolePolice:
            role = VrIdentityEntry::kIdentityPolice;
            break;
        case kRoleMafia:
            role = VrIdentityEntry::kIdentityMafia;
            break;
        default:
            AimsFatal(0, 1, kAiMainFile, kAiMainId, 3742, "Internal error 0374", "", "");
    }

    std::vector<VrIdentityEntry*> candidates;
    CollectVrIdentitiesByRole(candidates, gVrIdentityRegistry, role, -1);

    if (candidates.empty()) {
        PrintAimsLog(0, 256, kAiMainFile, kAiMainId, 3749, "No identity found", "", "");
        return -1;
    }

    switch (ai->mRole) {
        case kRoleHuman:
        case kRoleTrucker:
        case kRolePolice:
        case kRoleMafia:
            std::stable_sort(candidates.begin(), candidates.end(), VrIdentityLessByRefMain());
            break;
        case kRoleTraffic:
        case kRoleGhost:
        case kRoleDealer:
            std::stable_sort(candidates.begin(), candidates.end(), VrIdentityLessByRefService());
            break;
        default:
            AimsFatal(0, 1, kAiMainFile, kAiMainId, 3770, "Internal error 0374", "", "");
    }

    return static_cast<int>(candidates[0] - gVrIdentityRegistry.data());
}

// 0x4734E0. Векторы разрушает компилятор после тела, в обратном порядке
// объявления.
AI_Player::~AI_Player() {
    mMagic = 0;

    if (mTractorOrders) {
        delete mTractorOrders;
    }
    if (mTrailerOrders) {
        delete mTrailerOrders;
    }
}

// 0x472B70 - конструктор записи игрока по имени узла.
AI_Player::AI_Player(char* nodeName) {
    AssignCString(mName, nodeName);

    mVrId              = -1;
    mMagic             = kMagicAlive;
    mRole              = -1;
    mFlags             = 0;
    mActivity          = kActivityIdle;
    mThePool           = gPlayersPool.end();
    mHoldUntilTime     = DBL_MAX;
    mParkingId         = ParkingId();
    mTargetTownId      = -1;
    mTargetTownNodeIdx = -1;
    mMoney             = 0.0;
    mSlotIndex         = -1;
    mEmployer          = gPlayersPool.end(); // сам себе хозяин

    mAdvanceBalance                     = 0.0;
    mGuilt.mHasContraband               = 0;
    mGuilt.mHasMafiaCargo               = 0;
    mGuilt.mPoliceCharge.mAmount        = 0.0;
    mGuilt.mPoliceCharge.mViolationMask = 0;
    mGuilt.mMafiaDebt.mAmount           = 0.0;
    mGuilt.mMafiaDebt.mViolationMask    = 0;
    mGuilt.mSpeedingFine                = 0.0;
    mGuilt.mRedLightFine                = 0.0;
    mGuilt.mBriberyFine                 = 0.0;
    mGuilt.mIsTractorStolen             = 0;
    mPrevPosX                           = 0.0;
    mPrevPosY                           = 0.0;
    mPrevPosZ                           = 0.0;
    mPositionCoords.x                   = 0.0;
    mPositionCoords.y                   = 0.0;
    mPositionCoords.z                   = 0.0;
    mSmoothedSpeed                      = 20.0;
    mSpeed                              = 0.0;
    mVelocity.x                         = 0.0;
    mVelocity.y                         = 0.0;
    mVelocity.z                         = 0.0;

    mIsCompetitor          = 0;
    mAdvancement           = 0.0;
    mIsMainPlayerAhead     = 0;
    mAdvancementJumpToggle = 0;
    mTractorOrders         = nullptr;
    mTrailerOrders         = nullptr;
    mCompetitionSize       = 0;
    mCompetitionPlace      = 0;
    mWinStreak             = 0;

    mVrRight.x = 0.0;
    mVrRight.y = 0.0;
    mVrRight.z = 0.0;
    mVrTop.x   = 0.0;
    mVrTop.y   = 0.0;
    mVrTop.z   = 0.0;
    mVrAt.x    = 0.0;
    mVrAt.y    = 0.0;
    mVrAt.z    = 0.0;
    mCabPos.x  = 0.0;
    mCabPos.y  = 0.0;
    mCabPos.z  = 0.0;

    mNavSign = kNavSignNone;

    mOwnerStationId = 0;
    mRaceSubstage   = 0;
    mGridIndex      = 0;

    mPeriodEarnings  = 0.0;
    mRatingShare     = 0.0;
    mRating          = 0.0;
    mLeaderAnnounced = 0;
    mIsVrRegistered  = 0;
    mRaceElapsedTime = 0.0;

    mChasesMainPlayer = 0;
    mRoomId           = -1;
    mModuleId         = -1;
    mPayRate          = 1000.0;
    mNeedsFullMpState = 1;
    mLaneSlot         = kLaneSlotNone;
    mLaneCode         = -1;
    mRoadBoxRoadId    = -1;
    mCreateTime       = GetAiGameTime();
    mAvgOrderWorth    = 10000.0;
    mChaseTarget      = gPlayersPool.end();
    mStopDistance     = 1000.0;
    mOwnerRecord      = nullptr;
    mHasNoStopAhead   = 1;
    mVrIdentitySlot   = -1;

    // Сглаживатели настраиваются после всех сторов: mSpeedFilter засевается уже
    // обнулённым mSpeed.
    mSmoothedSpeedFilter.SetStep(0.0001);
    mSpeedFilter.SetStep(0.001);
    mSpeedFilter.SetState(mSpeed);
    mSpeedFactorFilter.SetStep(0.01);
    mSpeedFactorFilter.SetState(1.0);

    mCrewCursor = mCrew.data();

    mEarningsAverager.Reset();
    mEarningsAverager.SetWindow(256);
    mEarningsAverager.SetValue(2.0);

    // Имя VR-личности по умолчанию.
    char src[16];
    std::strcpy(src, "Unnamed");
    AssignCString(mDisplayName, src);

    mNavAngleFilter.SetStep(0.25);
    mNavAngleFilter.SetState(0.0);

    mNavAngle = 0.0;
}

// 0x473720 - завести игрока с именем узла: временная запись на стеке
// копируется в хвост пула.
AI_Player* InitNewPlayerByName(char* nodeName) {
    // Явный блок: временная запись разрушается до чтения хвоста пула.
    {
        AI_Player data(nodeName);
        gPlayersPool.push_back(data);
    }

    // Свежая запись - хвост кольца; она помнит свой же хендл.
    gPlayersPool.back().mThePool = --gPlayersPool.end();
    return &gPlayersPool.back();
}

void AI_Player::SetMainPlayerName(const char* name) {
    mDisplayName.clear();
    mDisplayName.insert(mDisplayName.end(), name, name + std::strlen(name) + 1);
}

// 0x414990 - индекс записи реестра по имени узла техники и варианту окраски.
// Не найдено -> VehicleId(count) и фатальный ассерт.
static VehicleId FindVehicleByName(const char* name, int id) {
    std::vector<EVehicle*>& reg = gEVehicles;
    size_t n                    = reg.size();
    size_t i                    = 0;
    for (; i < n; ++i) {
        const EVehicle* elem = reg[i];
        if (std::strcmp(name, elem->mTechName.data()) == 0 && id == elem->mColorId) {
            break;
        }
    }
    if (i == n) {
        PrintAimsLog(5, 1, kAiMainFile, kAiMainId, 3686, "Vehicle not found", name, gPoolFreeListsText);
    }
    return VehicleId(static_cast<int>(i));
}

// 0x414910 - то же по scheme-символу записи.
static VehicleId FindVehicleBySchemeName(const char* schemeName) {
    std::vector<EVehicle*>& reg = gEVehicles;
    size_t n                    = reg.size();
    size_t i                    = 0;
    for (; i < n; ++i) {
        if (SchemeSymbol_NameEquals(&reg[i]->mSchemeName, schemeName)) {
            break;
        }
    }
    if (i == n) {
        PrintAimsLog(5, 1, kAiMainFile, kAiMainId, 3675, "Vehicle not found", schemeName, gPoolFreeListsText);
    }
    return VehicleId(static_cast<int>(i));
}

// 0x474460
void AI_Player::RefVrSlot(int slot) {
    std::vector<VrIdentityEntry>& reg = gVrIdentityRegistry;
    if (slot < 0 || static_cast<size_t>(slot) >= reg.size()) {
        slot = -1;
    }
    if (mVrIdentitySlot == slot) {
        return;
    }
    // Тип 1/2/5/6 -> mRefCountMain, иначе (7/8/9) -> mRefCountService.
    const bool useMainCounter = (mRole == kRoleHuman || mRole == kRoleTrucker ||
                                 mRole == kRolePolice || mRole == kRoleMafia);
    if (mVrIdentitySlot >= 0 && static_cast<size_t>(mVrIdentitySlot) < reg.size()) {
        VrIdentityEntry& e = reg[mVrIdentitySlot];
        --(useMainCounter ? e.mRefCountMain : e.mRefCountService);
    }
    mVrIdentitySlot = slot;
    if (slot != -1) {
        VrIdentityEntry& e = reg[slot];
        ++(useMainCounter ? e.mRefCountMain : e.mRefCountService);
    }
}

// Имя типа игрока по индексу.
static const char* PlayerTypeName(int type) {
    return gPlayerTypeNames[type];
}

// Занулить out и скопировать в него src с ++refcount, если тег совпадает; иначе
// фатальный ассерт типа. nil (src->mObj == 0) оставляет out пустым без ассерта.
static void ExpectTypedCopy(SchemeValue* out, SchemeValue* src, int wantTag, const char* typeName) {
    out->mObj = 0;
    out->mAux = 0;
    out->mTag = 0;
    if (src->mObj) {
        if (src->mObj->TypeTag() == wantTag) {
            out->mObj = src->mObj;
            out->mTag = src->mTag;
            src->mObj->AddRef();
        } else {
            Scheme_AssertType(2, 1, src->mObj->ToString(), typeName);
        }
    }
}

// Элемент index дескриптора как значение нужного тега.
static void ExtractField(SchemeValue* out, SchemeValue* descr, int index, int wantTag, const char* typeName) {
    SchemeValue nth = Scheme_Nth(index, *descr);
    ExpectTypedCopy(out, &nth, wantTag, typeName);
}

AI_Player* createNewPlayer(int type, SchemePairPtr descr) {
    static const char* const kMsg = "createNewPlayer(int type, SchemePairPtr descr)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kMsg);

    AI_Player* ai = InitNewPlayerByName(GetNewNodeName(PlayerTypeName(type)));
    // Стартовый капитал - побитовая копия шаблона.
    std::memcpy(&ai->mMoney, &gStartMoney, sizeof(double));

    // Дескриптор = (name, vehicleId, x, y, z).
    SchemeValue name, vehId, vx, vy, vz;
    ExtractField(&name, &descr, 0, kSchemeTagString, "String");  // имя техники
    ExtractField(&vehId, &descr, 1, kSchemeTagNumber, "Number"); // id техники
    ExtractField(&vx, &descr, 2, kSchemeTagNumber, "Number");    // X
    ExtractField(&vy, &descr, 3, kSchemeTagNumber, "Number");    // Y
    ExtractField(&vz, &descr, 4, kSchemeTagNumber, "Number");    // Z

    // Техника игрока: VehicleOrders из шаблона, найденного по имени и id.
    SchemeItem* vehObj   = vehId.Deref();
    const char* nameText = static_cast<SchemeString*>(name.Deref())->GetText();
    int vehTemplate      = (int)static_cast<SchemeNumber*>(vehObj)->ToInt64();
    ai->mTractorOrders   = new VehicleOrders(FindVehicleByName(nameText, vehTemplate));

    // Координаты -> позиция на дорожной сети -> UpdatePosition.
    double z = static_cast<SchemeNumber*>(vz.Deref())->ToDouble();
    double y = static_cast<SchemeNumber*>(vy.Deref())->ToDouble();
    double x = static_cast<SchemeNumber*>(vx.Deref())->ToDouble();
    dVector3 pos;
    pos.x          = x;
    pos.y          = y;
    pos.z          = z;
    PositionId pid = GetPositionIdFromV(&pos);
    ai->UpdatePosition(&pid);

    ai->mRole = type;
    if (type == kRoleHuman) {
        // Главный игрок: имя из gNameStart.
        ai->SetMainPlayerName(gNameStart.data());
    } else {
        int slot = PickVrIdentity(ai);
        ai->RefVrSlot(slot);
        if (const VrIdentityEntry* const identity = ai->GetVrIdentity()) {
            ai->mDisplayName = identity->mName;
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kMsg);
    return ai;
}

// 0x415AF0 - фабрика спавна по (type, order, veh): случайный трафик и главный
// игрок. veh == VehicleId() - техника жребием по реестру, иначе указанная запись.

namespace {

inline VehicleId FindVehicleByNameId(const char* name, int id) {
    return FindVehicleByName(name, id);
}
// 0x4030D0 - "$$$_<name>_<count>_<order>" в общий скретч (перезаписывается
// каждым вызовом). Счётчик общий с GetNewNodeName.
inline char* GetNewLiveName(const char* name, int order) {
    static char dest[0x80];
    std::sprintf(dest, "$$$_%s_%d_%d", name, gNodeNameCounter, order);
    ++gNodeNameCounter;
    return dest;
}

// Запись реестра техники idx.
inline EVehicle* SpawnNodeAt(int idx) {
    return gEVehicles[idx];
}
inline uint32 SpawnNodeCount() {
    return static_cast<uint32>(gEVehicles.size());
}
// Round-robin курсор спавна рода type.
inline uint32* SpawnCursor(int type) {
    return reinterpret_cast<uint32*>(gSpawnCursors.data() + type);
}
} // namespace

// Содержит ли список ролей записи (EVehicle::mRoles) код selector.
bool NodeListContains(const EVehicle* rec, int selector) {
    const std::vector<int32> roles(rec->mRoles);
    return std::find(roles.begin(), roles.end(), selector) != roles.end();
}

AI_Player* _createNewPlayer(int type, int order, VehicleId veh) {
    static const char* const kMsg = "createNewPlayer(int type, int order, VehicleId veh)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kMsg);

    AI_Player* ai;

    switch (type) {
        case kRoleHuman: { // главный игрок ("live")
            ai = InitNewPlayerByName(GetNewLiveName(PlayerTypeName(type), order));
            std::memcpy(&ai->mMoney, &gStartMoney, sizeof(double));
            VehicleOrders* v;
            if (gLiveVehicleName) {
                v = new VehicleOrders(FindVehicleBySchemeName(gLiveVehicleName));
            } else if (gLiveJeepStart) {
                v = new VehicleOrders(FindVehicleBySchemeName("JEEP_TOYOTA_GREEN"));
            } else { // техника из `(live ...)` game.cnf
                v = new VehicleOrders(FindVehicleByNameId(gLivePlayerVehicleName,
                    gLivePlayerVehicleId));
            }
            ai->mTractorOrders = v;
            break;
        }
        case kRoleTrucker: { // AI-дальнобойщик "aitruck" (тягач + случайный полуприцеп)
            ai = InitNewPlayerByName(GetNewNodeName(PlayerTypeName(type)));
            std::memcpy(&ai->mMoney, &gStartMoney, sizeof(double));
            int idx;
            for (;;) {
                idx            = PickSpawnCandidate(type, *SpawnCursor(type));
                EVehicle* node = SpawnNodeAt(idx);
                // В гонке и trial годится только тягач.
                if (gGameMode == kGameModeCareer ||
                    node->mKind == EVehicle::kTractor) {
                    if (NodeListContains(node, EVehicle::kRoleTrucker)) {
                        break;
                    }
                }
                ++*SpawnCursor(type);
            }
            ai->mTractorOrders = new VehicleOrders(VehicleId(idx));
            // Вторая техника - случайный элемент списка совместимых полуприцепов.
            const std::vector<int32>& trailers = SpawnNodeAt(idx)->mTrailerIds;
            if (!trailers.empty()) {
                const uint32 pick  = gAiRan3.Next() % static_cast<uint32>(trailers.size());
                ai->mTrailerOrders = new VehicleOrders(VehicleId(static_cast<int>(trailers[pick])));
            }
            ++*SpawnCursor(type);
            break;
        }
        case kRolePolice:
        case kRoleMafia: { // "police" / "mafia"
            ai               = InitNewPlayerByName(GetNewNodeName(PlayerTypeName(type)));
            uint32 nodeCount = SpawnNodeCount();
            uint32 idx       = *SpawnCursor(type);
            for (;;) {
                EVehicle* node = SpawnNodeAt(static_cast<int>(idx));
                if (NodeListContains(node, type)) {
                    break;
                }
                idx = (idx + 1) % nodeCount;
            }
            ai->mTractorOrders = new VehicleOrders(VehicleId(static_cast<int>(idx)));
            *SpawnCursor(type) = (idx + 1) % nodeCount;
            break;
        }
        case kRoleTraffic: { // "dumb", фоновый трафик
            ai           = InitNewPlayerByName(GetNewNodeName(PlayerTypeName(type)));
            VehicleId id = veh;
            if (veh == VehicleId()) {
                int idx;
                for (;;) {
                    idx            = PickSpawnCandidate(type, *SpawnCursor(type));
                    EVehicle* node = SpawnNodeAt(idx);
                    if (NodeListContains(node, EVehicle::kRoleDumb)) {
                        break;
                    }
                    if (NodeListContains(node, EVehicle::kRoleTrucker)) {
                        break;
                    }
                    ++*SpawnCursor(type);
                }
                id = VehicleId(idx);
                ++*SpawnCursor(type);
            }
            ai->mTractorOrders = new VehicleOrders(id);
            break;
        }
        case kRoleGhost: { // "ghost"
            ai = InitNewPlayerByName(GetNewNodeName(PlayerTypeName(type)));
            int idx;
            for (;;) {
                idx            = PickSpawnCandidate(type, *SpawnCursor(type));
                EVehicle* node = SpawnNodeAt(idx);
                if (NodeListContains(node, EVehicle::kRoleDumb)) {
                    break;
                }
                if (NodeListContains(node, EVehicle::kRoleGhost)) {
                    break;
                }
                if (NodeListContains(node, EVehicle::kRoleTrucker)) {
                    break;
                }
                ++*SpawnCursor(type);
            }
            ai->mTractorOrders = new VehicleOrders(VehicleId(idx));
            ++*SpawnCursor(type);
            break;
        }
        case kRoleDealer: { // "dealer"; роль dumb годится только при gMarketLeaderAppeared
            ai           = InitNewPlayerByName(GetNewNodeName(PlayerTypeName(type)));
            VehicleId id = veh;
            if (veh == VehicleId()) {
                int idx;
                for (;;) {
                    idx            = PickSpawnCandidate(type, *SpawnCursor(type));
                    EVehicle* node = SpawnNodeAt(idx);
                    if (NodeListContains(node, EVehicle::kRoleDealer)) {
                        break;
                    }
                    if (NodeListContains(node, EVehicle::kRoleTrucker)) {
                        break;
                    }
                    // Роль 7 (dumb, фоновый трафик) спавнится, только когда на
                    // рынке уже объявлен лидер (флаг взводит updateRating).
                    if (NodeListContains(node, EVehicle::kRoleDumb) && gMarketLeaderAppeared) {
                        break;
                    }
                    ++*SpawnCursor(type);
                }
                id = VehicleId(idx);
                ++*SpawnCursor(type);
            }
            ai->mTractorOrders = new VehicleOrders(id);
            break;
        }
        default: // типы 3/4 игра не создаёт
            LogError("_createNewPlayer: unsupported player type", nullptr);
            return nullptr;
    }

    // Общий хвост: mRole и имя (главный) либо VR-личность (прочие).
    ai->mRole = type;
    if (type == kRoleHuman) {
        // Имя главного игрока из gNameStart.
        ai->SetMainPlayerName(gNameStart.data());
    } else {
        int slot = PickVrIdentity(ai);
        ai->RefVrSlot(slot);
        if (const VrIdentityEntry* const identity = ai->GetVrIdentity()) {
            ai->mDisplayName = identity->mName;
        }
    }

    StateDumpMark("\r\nCOMPL:");
    if (gStateDumpFile.mMappedData && kMsg[0]) {
        const char* s = kMsg;
        while (gStateDumpFile.mPos < gStateDumpFile.mSize) {
            gStateDumpFile.mMappedData[gStateDumpFile.mPos] = *s++;
            ++gStateDumpFile.mPos;
            if (!*s) {
                break;
            }
        }
    }
    return ai;
}

// Фатальные ассерты Ai_main.cpp (severity 100), в норме недостижимы.
static void AimsInvalidIdMain(int line, const PositionId& pos) {
    char buf[64];
    std::sprintf(buf, "(%d %g %d %d %x)", pos.mRoadId, pos.mT, pos.mVectorId, pos.mSegmentId, pos.mDirFlags);
    PrintAimsLog(33, 100, kAiMainFile, kAiMainId, line, "Invalid id", "PositionId", buf);
}
static void AssertPositionRangesMain(int line, const PositionId& pos) {
    if (pos.mRoadId < 0 || (uint32)pos.mRoadId >= gRoads.size()) {
        return;
    }
    dRoad* road = gRoads[pos.mRoadId];
    if (pos.mSegmentId < road->SegmentCount()) {
        if (pos.mVectorId < road->mSegments[pos.mSegmentId]->VectorCount()) {
            return;
        }
    }
    PrintAimsLog(33, 100, kAiMainFile, kAiMainId, line, "Invalid Position Id", gPoolFreeListsText, gPoolFreeListsText);
}

// 0x4563D0 - позиция случайного подходящего узла в gNodes либо NodeId(-1).
// Узел с kFlagIsolated отвергается; у дальнобойщика годен узел с kFlagTownUnload
// при kFlagTownLoad у исходного и с kFlagTownLoad иначе; у прочих родов - узел с
// kFlagRoamTarget.
static NodeId PickRandomTraceNode(int32 srcNodeFlags,
    PlayerIdNode* player,
    Ran3State* gen) {
    const auto found = PickRandomIf(
        gNodes.begin(), gNodes.end(), [srcNodeFlags, player](const dNode* node) {
            const int32 flags = node->mFlags;
            if ((flags & dNode::kFlagIsolated) != 0) {
                return false;
            }
            if (PlayerId(player)->mRole != kRoleTrucker) {
                return (flags & dNode::kFlagRoamTarget) != 0;
            }
            if ((srcNodeFlags & dNode::kFlagTownLoad) != 0) {
                return (flags & dNode::kFlagTownUnload) != 0;
            }
            return (flags & dNode::kFlagTownLoad) != 0;
        },
        *gen);

    if (found == gNodes.end()) {
        return NodeId(-1);
    }
    return NodeId(static_cast<int32>(found - gNodes.begin()));
}
// 0x4218E0 - id дороги узла nodeId: первая из начинающихся в нём, иначе первая
// из заканчивающихся, у изолированного узла -1.
static int32 FirstRoadIdAtNode(int32 nodeId) {
    const dNode* const node = gNodes[static_cast<size_t>(nodeId)];
    if (!node->mList14.empty()) {
        return node->mList14.front()->mId;
    }
    if (!node->mList20.empty()) {
        return node->mList20.front()->mId;
    }
    return -1;
}

// 0x421AD0 - достроить позицию дилера, заданную одним узлом: дорога узла и
// kPositionReversed по kFlagOneWayBackward участка дороги.
static void TrimDealerPosition(PositionId* pos) {
    static const char* const kName = "trimDealerPosition(PositionId & src)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (pos->mRoadId == -1 && pos->mNodeId != -1) {
        pos->mRoadId = FirstRoadIdAtNode(pos->mNodeId);
    }
    LocalRoadParameters rp;
    GetRoadParameters(*pos, &rp);
    if ((rp.mFlags & dRoadSegmentBase::kFlagOneWayBackward) != 0) {
        pos->mDirFlags |= kPositionReversed;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}
// 0x477F80 - запись не протухает.
void SetPlayerNoExpiry(AI_Player* ai) {
    ai->mFlags |= AI_Player::kFlagHeld;
    ai->mHoldUntilTime = DBL_MAX;
}
// 0x417810 - главный игрок без kFlagRemoteOwned.
int IsLocalHuman(PlayerId p) {
    return p->mRole == kRoleHuman && (p->mFlags & AI_Player::kFlagRemoteOwned) == 0;
}

// 0x417920 - зачислить запись в участники гонки; всё, кроме главного игрока,
// дописывается в gRacePlayers.
void MarkPlayerAsRacer(PlayerId p) {
    if (!IsLocalHuman(p)) {
        PlayerIdNode* const node = p.node();
        if (std::find(gRacePlayers.begin(), gRacePlayers.end(), node) == gRacePlayers.end()) {
            gRacePlayers.push_back(node);
        }
    }
    AI_Player& ai = *p;
    ai.mActivity  = AI_Player::kActivityRacing;
    ai.mFlags |= AI_Player::kFlagRacing;
    RefreshPlayerFlags(p);
    ai.mNeedsFullMpState = 1;
}

// 0x417770 - зачислить запись в участники соревнования (gCompetitionPlayers).
// mIsCompetitor = 1 ставится только не главному игроку, RefreshPlayerFlags и
// mNeedsFullMpState = 1 - всегда.
void MarkPlayerAsCompetitor(PlayerId p) {
    if (!IsLocalHuman(p)) {
        PlayerIdNode* const node = p.node();
        if (std::find(gCompetitionPlayers.begin(), gCompetitionPlayers.end(), node) == gCompetitionPlayers.end()) {
            gCompetitionPlayers.push_back(node);
        }
        p->mIsCompetitor = 1;
    }
    RefreshPlayerFlags(p);
    p->mNeedsFullMpState = 1;
}
// 0x4158F0 - тягач, годный в aitruck (роль 2) и ещё не занятый в этом жребии.
static bool IsFreeRaceTractor(const EVehicle* rec) {
    return rec->mKind == EVehicle::kTractor && NodeListContains(rec, EVehicle::kRoleTrucker) &&
           gVehicleAvailableForRace[rec->mIndex] != 0;
}

// 0x415450 - случайный гоночный соперник: свободный тягач по
// gVehicleAvailableForRace занимается и получает запись. order не читается.
static AI_Player* CreateNewRandomTractorForRaces(int32 type, int32 order, Ran3State* gen) {
    static const char* const kName =
        "createNewRandomTractorForRaces(int type, int order, __random_generator_b & random)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (gGameMode == kGameModeCareer) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 3877, "Internal error 0845", gPoolFreeListsText, gPoolFreeListsText);
    }

    AI_Player* const ai = InitNewPlayerByName(GetNewNodeName(PlayerTypeName(type)));
    std::memcpy(&ai->mMoney, &gStartMoney, sizeof(double));

    // Кандидаты - индексы реестра; нет ни одного - остаётся size()
    size_t chosen = gEVehicles.size();
    {
        std::vector<size_t> candidates;
        for (size_t i = 0; i < gEVehicles.size(); ++i) {
            if (IsFreeRaceTractor(gEVehicles[i])) {
                candidates.push_back(i);
            }
        }
        if (!candidates.empty()) {
            chosen = candidates[gen->Next() % static_cast<uint32>(candidates.size())];
        }
    }
    if (chosen == gEVehicles.size()) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 3885, "Internal error 54234", gPoolFreeListsText, gPoolFreeListsText);
    }
    const int32 idx = static_cast<int32>(chosen);

    gVehicleAvailableForRace[gEVehicles[chosen]->mIndex] = 0;
    ai->mTractorOrders                                   = new VehicleOrders(VehicleId(idx));

    const std::vector<int32>& trailers = gEVehicles[chosen]->mTrailerIds;
    if (!trailers.empty()) {
        // Генератор здесь gAiRan3, а не gen
        const uint32 pick  = gAiRan3.Next() % static_cast<uint32>(trailers.size());
        ai->mTrailerOrders = new VehicleOrders(VehicleId(static_cast<int>(trailers[pick])));
    }

    ai->mRole      = type;
    const int slot = PickVrIdentity(ai);
    ai->RefVrSlot(slot);
    if (const VrIdentityEntry* const identity = ai->GetVrIdentity()) {
        ai->mDisplayName = identity->mName;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return ai;
}

// 0x484690 - самый крутой поворот маршрута: минимум по соседним парам hop'ов
// косинуса между выходным направлением дороги hop'а и входным следующей. 1.0 -
// маршрут прямой, -1.0 - разворот на месте. Бит реверса у текущего hop'а берёт
// касательную в начале дороги с обратным знаком, у следующего - в конце.
// NaN-косинус минимум не сдвигает; пустой маршрут, терминальный и одиночный hop
// дают 1.0.
static double RouteSharpestTurnCos(std::vector<Hop>* hops) {
    double best = 1.0;

    for (size_t i = 0; i + 1 < hops->size(); ++i) {
        const Hop& cur  = (*hops)[i];
        const Hop& next = (*hops)[i + 1];
        if (!cur.mRoad || !next.mRoad) {
            break;
        }

        // Выходное направление текущей дороги.
        double ax, ay, az;
        if ((cur.mFlags & Hop::kHopReversed) != 0) {
            const dVector3 t =
                GetRoadTangentD(GetRoadStartPositionFromRoad(cur.mRoad));
            ax = -t.x;
            ay = -t.y;
            az = -t.z;
        } else {
            const dVector3 t =
                GetRoadTangentD(GetRoadEndPositionFromRoad(cur.mRoad));
            ax = t.x;
            ay = t.y;
            az = t.z;
        }

        // Входное направление следующей дороги.
        double bx, by, bz;
        if ((next.mFlags & Hop::kHopReversed) != 0) {
            const dVector3 t =
                GetRoadTangentD(GetRoadEndPositionFromRoad(next.mRoad));
            bx = -t.x;
            by = -t.y;
            bz = -t.z;
        } else {
            const dVector3 t =
                GetRoadTangentD(GetRoadStartPositionFromRoad(next.mRoad));
            bx = t.x;
            by = t.y;
            bz = t.z;
        }

        const double invA = 1.0 / std::sqrt((ay * ay + az * az) + ax * ax);
        ax                = ax * invA;
        ay                = ay * invA;
        az                = az * invA;
        const double invB = 1.0 / std::sqrt((by * by + bz * bz) + bx * bx);

        const double dot = ((bz * invB) * az + (by * invB) * ay) + (bx * invB) * ax;
        if (best > dot) { // ordered: NaN оставляет best прежним
            best = dot;
        }
    }
    return best;
}
// 0x446EF0 - пометить запись игрока на снос; помеченных собирает
// killDelayedPlayers.
void MarkPlayerForRemoval(PlayerId p) {
    if (IsPlayerIdInvalid(p)) {
        AimsFatalLog(18335);
    }
    p->mFlags |= AI_Player::kFlagDoomed;
}
// 0x420250 - сообщения kVrMsgSpawn и kVrMsgJumpToCheckpoint.
void BroadcastSpawn(PlayerId a2) {
    VrPlayerMessage(a2, kVrMsgSpawn, nullptr);
    VrPlayerMessage(a2, kVrMsgJumpToCheckpoint, nullptr);
}

// 0x4805E0 - случайная позиция на дорожной сети, взвешенная по длине дороги:
// одно число gAiRan3 раскладывается на суммарную длину сети, дорога - первая с
// накопленной длиной больше жребия, позиция продвигается вдоль неё на остаток.
// Отрицательный и NaN жребий дают 0.0. Пустая сеть и "дорога не найдена" дают
// пустую позицию.
static PositionId PickRandomRoadPosition() {
    if (gRoads.empty()) {
        return PositionId();
    }

    // Модуль жребия - длина сети в сантиметрах. При сети короче сантиметра он
    // равен нулю, и взятие остатка падает.
    const int32 scale = static_cast<int32>(gRoads.back()->mCumLength * 100.0);
    const uint32 raw  = gAiRan3.Next() % static_cast<uint32>(scale);

    double pick = static_cast<double>(static_cast<int64>(raw)) * 0.01 - 1.0;
    if (!(pick >= 0.0)) {
        pick = 0.0;
    }

    dRoad* road = nullptr;
    for (dRoad* candidate : gRoads) {
        if (!(pick >= candidate->mCumLength)) {
            road = candidate;
            break;
        }
    }
    if (!road) {
        return PositionId();
    }

    const double offsetFromStart = (pick - road->mCumLength) + road->mLength;

    PositionId pos = GetRoadStartPositionFromRoad(road);
    if (offsetFromStart >= 0.0) {
        double offset = offsetFromStart;
        pos           = AdvancePositionOnRoad(pos, &offset, 0);

        // Флаг 8 у параметров точки -> kPositionReversed позиции.
        LocalRoadParameters rp;
        GetRoadParameters(pos, &rp);
        if ((rp.mFlags & dRoadSegmentBase::kFlagOneWayBackward) != 0) {
            pos.mDirFlags |= kPositionReversed;
        }
    }

    return pos;
}

// PlayerId обязан оставаться нетривиальным.
static_assert(!std::is_trivially_default_constructible<PlayerId>::value,
    "PlayerId обязан оставаться НЕтривиальным: только тогда MSVC "
    "возвращает его через скрытый sret-указатель, как бинарные тела "
    "0x421C70/0x477EB0. Тривиальный хендл поехал бы "
    "в eax и сломал бинарных вызывателей JMP-хуков.");

// 0x4225E0 - учесть запись в счётчиках спавна и вернуть её хендл.
PlayerId RegisterPlayer(AI_Player* player) {
    VehicleOrders* veh = player->mTractorOrders;
    if (veh) {
        if (EVehicle* const rec = FindEVehicle(veh->mId)) {
            ++rec->mSpawnCount;
        }
    }
    if (static_cast<uint32>(player->mRole) < gSpawnCounts.size()) {
        ++gSpawnCounts[player->mRole];
    }
    return player->mThePool;
}

// 0x423050 - случайная позиция дорожной сети для отпущенного засадой игрока.
// Дальше 400 м от gAiActivityCenter (или NaN) позиция на дороге с kFlagHidden
// или kFlagClosed отвергается; ближе - принимается без проверки. rp создаётся
// один раз до цикла: у близкой точки флаги остаются от прошлой итерации.
PositionId PickRandomReleasePosition() {
    LocalRoadParameters rp;
    PositionId pos;
    do {
        pos               = PickRandomRoadPosition();
        const double dist = Distance(GetCoordinatesByPosIdD(pos), gAiActivityCenter);
        if (!(400.0 > dist)) {
            GetRoadParameters(pos, &rp);
        }
    } while ((rp.mFlags & (dRoadSegmentBase::kFlagHidden | dRoadSegmentBase::kFlagClosed)) != 0);
    return pos;
}

// 0x422FB0 - случайная позиция не на дороге с kFlagHidden или kFlagClosed.
static PositionId PickRandomValidPosition() {
    LocalRoadParameters rp;
    PositionId pos;
    do {
        pos = PickRandomRoadPosition();
        GetRoadParameters(pos, &rp);
    } while ((rp.mFlags & (dRoadSegmentBase::kFlagHidden | dRoadSegmentBase::kFlagClosed)) != 0);
    return pos;
}

// Маршрут к случайной цели: очистить маршрут записи, разыграть подходящий узел
// и проложить к нему маршрут, повторяя, пока маршрут пуст; затем проверить
// позицию записи.

// Фатальный ассерт Ai_main.cpp с одним сообщением и без дампа позиции.
static void AimsFatalMsgMain(int32 line, const char* msg) {
    PrintAimsLog(0, 100, kAiMainFile, kAiMainId, line, msg, gPoolFreeListsText, gPoolFreeListsText);
}

// Проверка итоговой позиции записи после трассировки (оба ассерта фатальны и в
// норме недостижимы).
static void ValidateAiPositionOrAssert(AI_Player& ai, int32 line) {
    PositionId pos = ai.mPosition;
    if (!pos.IsValid()) {
        PositionId dump = ai.mPosition;
        AimsInvalidId(line, dump);
    }
    AssertPositionRanges(ai.mPosition, line);
}

// Проверка позиции и COMPL-маркер state-dump.
static void TraceValidateAndComplete(AI_Player& ai, const char* name, int32 line) {
    ValidateAiPositionOrAssert(ai, line);

    StateDumpMark("\r\nCOMPL:");
    if (gStateDumpFile.mMappedData && name[0]) {
        const char* s = name;
        while (gStateDumpFile.mPos < gStateDumpFile.mSize) {
            gStateDumpFile.mMappedData[gStateDumpFile.mPos] = *s++;
            ++gStateDumpFile.mPos;
            if (!*s) {
                break;
            }
        }
    }
}

// 0x4179D0 - маршрут к случайной цели (развороты разрешены).
void TraceToArbitraryDest(PlayerId handle, PositionId pos) {
    static const char* const kName =
        "traceToArbitraryDestination(PlayerId player, PositionId src)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai = *handle;
    ai.mHops.clear();
    ai.mNeedsFullMpState = 1;

    // Флаги стартового узла берутся один раз до цикла, а pos внутри цикла
    // затирается: со второго прохода они не соответствуют pos.
    int32 srcNodeFlags = 0;
    if (pos.mNodeId != -1) {
        srcNodeFlags = gNodes[pos.mNodeId]->mFlags;
    }

    // Цикл не ограничен: без подходящих узлов его прерывает только фатальный
    // ассерт.
    while (ai.mHops.empty()) {
        // Индекс узла кладётся в pos.mRoadId, а читается дальше как nodeId;
        // остальная часть pos до проверки - мусор.
        pos.mRoadId = PickRandomTraceNode(srcNodeFlags, handle.node(), &gAiRan3);
        if (pos.mRoadId == -1) {
            AimsFatalMsgMain(4442, "Can not find node to trace to");
        }
        PositionId dest(pos.mRoadId);
        TraceToPosition(handle, dest, DsstData::kDestTravel);
    }

    TraceValidateAndComplete(ai, kName, 4445);
}

// 0x417D20 - то же, но маршрут, начинающийся с разворота, отвергается.
static void TraceToArbitraryDestNoTurns(PlayerId handle, PositionId pos) {
    static const char* const kName =
        "traceToArbitraryDestinationNoTurns(PlayerId player, PositionId src)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai  = *handle;
    int32 attempts = 0;
    ai.mHops.clear();
    ai.mNeedsFullMpState = 1;

    int32 srcNodeFlags = 0;
    if (pos.mNodeId != -1) {
        srcNodeFlags = gNodes[pos.mNodeId]->mFlags;
    }

    while (ai.mHops.empty()) {
        pos.mRoadId = PickRandomTraceNode(srcNodeFlags, handle.node(), &gAiRan3);
        if (pos.mRoadId == -1) {
            AimsFatalMsgMain(4461, "Can not find node to trace to");
        }
        PositionId dest(pos.mRoadId);
        TraceToPosition(handle, dest, DsstData::kDestTravel);

        // Маршрут, начинающийся с разворота, выбрасывается и трассируется
        // заново, не более трёх раз; NaN уводит в сброс.
        ++attempts;
        if (!(RouteSharpestTurnCos(&ai.mHops) >= -0.8) && attempts < 3) {
            ai.mHops.clear();
            ai.mNeedsFullMpState = 1;
        }
    }

    TraceValidateAndComplete(ai, kName, 4468);
}

// Выдача дальнобойщику работы.

// 0x4185B0 - разыграть в городе townConfigId слот заказа 0..8 (gWorldRan3 % 9),
// снимок которого живой; до 100 попыток, иначе -1.
int32 PickOrderInTown(PlayerId handle, int32 townConfigId) {
    for (int32 attempt = 0; attempt < 100; ++attempt) {
        const int32 slot = static_cast<int32>(gWorldRan3.Next() % 9u);
        OrderInfo info;
        GetTownOrderInfo(handle, townConfigId, slot, &info);
        if (info.mValid) {
            return slot;
        }
    }
    return -1;
}

// 0x404DC0 - позиция в gTowns города с конфиг-id townConfigId. Промах - ассерт
// severity 1, он завершает игру.
TownId FindTownById(int32 townConfigId) {
    size_t index = 0;
    for (; index < gTowns.size(); ++index) {
        if (gTowns[index]->mTownId == townConfigId) {
            break;
        }
    }
    if (index == gTowns.size()) {
        char buf[0x20];
        std::sprintf(buf, "%d", townConfigId);
        PrintAimsLog(78, 1, kAiMainFile, kAiMainId, 759, "Can not find town with id", buf, gPoolFreeListsText);
    }
    return TownId(static_cast<int32>(index));
}

// 0x418080 - маршрут в город своего активного заказа, без повторов. Нет заказа
// - ассерт "Internal error 356" (severity 1). gTowns[mDestTownId] не проверяется
// на границы, а mUnloadNodeId может быть -1: тогда маршрут строится к позиции с
// mRoadId и mNodeId == -1.
void TraceToOwnOrderTown(PlayerId handle) {
    AI_Player& ai = *handle;
    ai.mHops.clear();
    ai.mNeedsFullMpState = 1;

    if (!GetAiPlayerVehData(&ai)) {
        PrintAimsLog(356, 1, kAiMainFile, kAiMainId, 4480, "Internal error 356", gPoolFreeListsText, gPoolFreeListsText);
    }
    // mDestTownId - индекс в gTowns, а не конфиг-id.
    DeliveryOrder* order = GetPlayerIdVehData(handle);
    AI_Town* town        = gTowns[static_cast<size_t>(order->mDestTownId)];
    PositionId dest(town->mUnloadNodeId);
    TraceToPosition(handle, dest, DsstData::kDestTravel);

    ValidateAiPositionOrAssert(ai, 4485);
}

// 0x4182A0 - маршрут к точке orderNo города с конфиг-id townConfigId. orderNo -
// слот заказа 0..8: у города, где точек меньше девяти, маршрут молча остаётся
// пустым, хотя вызыватель ставит mActivity = 3.
void TraceToOrderNumber(PlayerId handle, int32 townConfigId, uint32 orderNo) {
    static const char* const kName =
        "traceToOrderNumber(PlayerId player, VrIndex _townVrIndex, int _orderid)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai = *handle;
    ai.mHops.clear();
    ai.mNeedsFullMpState = 1;

    const TownId townIdx = FindTownById(townConfigId);
    AI_Town* town        = gTowns[townIdx];
    if (town->mNodes.size() <= orderNo) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    PositionId dest(town->mNodes[orderNo].mNodeId);
    TraceToPosition(handle, dest, DsstData::kDestTravel);

    TraceValidateAndComplete(ai, kName, 4503);
}

// 0x418840 - выдать записи работу. Дальнобойщик: активный заказ есть ->
// маршрут в город заказа (mActivity = 4); нет -> разыграть заказ в ближайшем
// городе и ехать за ним (mActivity = 3), не разыгрался - в случайную точку сети.
// Прочие роды сразу едут в случайную точку.
void SendForClosestOrder(PlayerId handle) {
    static const char* const kName = "sendForClosestOrder(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai = *handle;
    if (ai.mRole != kRoleTrucker) {
        TraceToArbitraryDest(handle, ai.mPosition);
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    if (!GetAiPlayerVehData(&ai)) {
        dVector3 pos         = GetPlayerPos(handle);
        const TownId townIdx = FindNearestTownForOrder(&pos);
        if (townIdx < 0) {
            TraceToArbitraryDest(handle, ai.mPosition);
            StateDumpMark("\r\nCOMPL:");
            gStateDumpFile.WriteString(kName);
            return;
        }
        ai.mTargetTownId      = gTowns[townIdx]->mTownId;
        ai.mTargetTownNodeIdx = PickOrderInTown(handle, ai.mTargetTownId);
        if (ai.mTargetTownNodeIdx == -1) {
            TraceToArbitraryDest(handle, ai.mPosition);
            StateDumpMark("\r\nCOMPL:");
            gStateDumpFile.WriteString(kName);
            return;
        }
        TraceToOrderNumber(handle, ai.mTargetTownId, static_cast<uint32>(ai.mTargetTownNodeIdx));
        ai.mActivity = AI_Player::kActivityToOrder;
    } else {
        TraceToOwnOrderTown(handle);
        ai.mActivity = AI_Player::kActivityDelivering;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x420F00 - спавн госта (тип 8) на позиции start с маршрутом к случайной цели.
void SpawnGhostPlayer(PositionId start) {
    AI_Player* newPlayer = _createNewPlayer(kRoleGhost, 0, VehicleId());
    PlayerId p           = RegisterPlayer(newPlayer);
    newPlayer->UpdatePosition(&start);
    TraceToArbitraryDestNoTurns(p, start);
    // Проверка итоговой позиции (недостижимые фатальные ассерты).
    PositionId pos = p->mPosition;
    if (!pos.IsValid()) {
        AimsInvalidIdMain(7494, pos);
    }
    AssertPositionRangesMain(7494, p->mPosition);
    if (gIsMultiplayerRunning) {
        SendSomePosDataToMp(newPlayer);
    }
    BroadcastSpawn(p);
    // Маршрут начинается с разворота (косинус самого крутого поворота < -0.8)
    // или NaN -> гост помечается на снос.
    if (!(RouteSharpestTurnCos(&p->mHops) >= -0.8)) {
        MarkPlayerForRemoval(p);
    }
}

// 0x421C70 - спавн дилера (тип 9) на позиции dealerPos с техникой veh.
PlayerId SpawnDealer(PositionId dealerPos, int /*unused*/, VehicleId veh) {
    AI_Player* newPlayer = _createNewPlayer(kRoleDealer, 0, veh);
    PlayerId p           = RegisterPlayer(newPlayer);
    TrimDealerPosition(&dealerPos);
    newPlayer->UpdatePosition(&dealerPos);
    SetPlayerNoExpiry(newPlayer);
    PositionId pos = p->mPosition;
    if (!pos.IsValid()) {
        AimsInvalidIdMain(7769, pos);
    }
    AssertPositionRangesMain(7769, p->mPosition);
    if (gIsMultiplayerRunning) {
        SendSomePosDataToMp(newPlayer);
    }
    BroadcastSpawn(p);
    return p;
}

// 0x423170
void createPlayersRegular() {
    static const char* const kName = "createPlayersRegular()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    // Результат не проверяется: без имени в PositionId уходит -1.
    const NodeId storeNodeId = SearchForNodeId("node_store_0000");

    // Главный игрок (род 1) на стартовой точке уровня
    if (gSpawnCounts[kRoleHuman] < gAiTypeCounts[kRoleHuman]) {
        AI_Player* player = _createNewPlayer(kRoleHuman, 0, VehicleId());
        PlayerId p        = RegisterPlayer(player);

        PositionId start = GetPositionIdFromV(&gLevelStartPos);

        LocalRoadParameters rp;
        GetRoadParameters(start, &rp);
        if ((rp.mFlags & dRoadSegmentBase::kFlagOneWayBackward) != 0) {
            start.mDirFlags |= kPositionReversed;
        }

        player->mCabPos = gLevelStartPos;
        player->UpdatePosition(&start);
        player->mFlags |= AI_Player::kFlagVrDriven;
        if (gIsMultiplayerRunning) {
            SendSomePosDataToMp(player);
        }
        BroadcastSpawn(p);
    }

    // Массовый спавн работает только под gMpRestoreFromSave
    if (gMpRestoreFromSave) {
        // Роды 0..9
        for (int32 type = 0; type < 10; ++type) {
            const size_t typeIdx = static_cast<size_t>(type);
            SchemePairPtr self(gAiTypeDescriptors[typeIdx]);

            while (gSpawnCounts[typeIdx] < gAiTypeCounts[typeIdx]) {
                // Роды 8 (ghost) и 9 (dealer) отсюда не спавнятся, хотя их квота
                // проверяется: она остаётся невыбранной.
                if (type == kRoleGhost || type == kRoleDealer) {
                    break;
                }
                DrawLoadingBarSkip3();

                // Есть ли у рода живой scheme-дескриптор
                bool byDescriptor = false;
                if (static_cast<uint8>(self.mTag) == kSchemeTagPair) {
                    SchemeValue head = SchemePair_CarChecked(self);
                    byDescriptor     = (static_cast<uint8>(head.mTag) == kSchemeTagPair);
                }

                AI_Player* player;
                PlayerId p;
                if (byDescriptor) {
                    // Ветка A: спавн по scheme-дескриптору
                    SchemeValue car = SchemePair_CarChecked(self);
                    SchemePairPtr descr(car);
                    player = createNewPlayer(type, descr);

                    p = RegisterPlayer(player);
                    if (p->mRole == kRoleTrucker) {
                        SendForClosestOrder(p);
                    } else {
                        TraceToArbitraryDest(p, p->mPosition);
                    }

                    PositionId pos = p->mPosition;
                    if (!pos.IsValid()) {
                        AimsInvalidIdMain(8176, p->mPosition);
                    }
                    AssertPositionRangesMain(8176, p->mPosition);
                    // Маршрут не проложен - фатальный ассерт (severity 100, код 0).
                    if (player->mHops.empty()) {
                        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 8178, "Cannot trace player", gPoolFreeListsText, gPoolFreeListsText);
                    }
                } else {
                    // Ветка B: спавн без дескриптора
                    player = _createNewPlayer(type, 0, VehicleId());
                    p      = RegisterPlayer(player);

                    if (type == kRoleHuman || gNodes.empty()) {
                        // Главный игрок и мир без дорожной сети - на старт уровня.
                        PositionId start = GetPositionIdFromV(&gLevelStartPos);
                        player->UpdatePosition(&start);
                        player->mFlags |= AI_Player::kFlagVrDriven;
                    } else {
                        PositionId spot = PickRandomValidPosition();
                        if (gGameMode == kGameModeCareer) {
                            // Счётчика попыток нет: если маршрут к
                            // node_store_0000 не строится, загрузка зависает.
                            while (player->mHops.empty()) {
                                spot = PickRandomValidPosition();
                                p->UpdatePosition(&spot);
                                PositionId atStore(storeNodeId);
                                TraceToPosition(p, atStore, DsstData::kDestTravel);
                            }
                        } else {
                            p->UpdatePosition(&spot);
                        }

                        if (p->mRole == kRoleTrucker) {
                            SendForClosestOrder(p);
                        } else {
                            // Целью идёт случайная позиция, а не позиция игрока.
                            TraceToArbitraryDest(p, spot);
                        }

                        PositionId pos = p->mPosition;
                        if (!pos.IsValid()) {
                            AimsInvalidIdMain(8207, p->mPosition);
                        }
                        AssertPositionRangesMain(8207, p->mPosition);
                    }
                }

                // Общий хвост итерации
                if (gIsMultiplayerRunning) {
                    SendSomePosDataToMp(player);
                }
                if (player->mRole != kRoleHuman && player->mRole != kRoleTrucker) {
                    player->mEarningsAverager.SetValue(0.0);
                }
                BroadcastSpawn(p);

                // self = cdr(self)
                if (static_cast<uint8>(self.mTag) == kSchemeTagPair) {
                    self = SchemePair_CdrChecked(self);
                }
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x422650. NaN в обоих сравнениях с лимитом уходит на выход. counter - общий
// номер участника (mGridIndex), slot - индекс места на стартовой решётке, на
// единицу больше, идёт в имена узлов.
void createPlayersRaces() {
    // Весь реестр техники снова "свободен для гоночного жребия"
    {
        std::vector<uint8> ones;
        ones.assign(gEVehicles.size(), static_cast<uint8>(1));
        gVehicleAvailableForRace = ones;
    }

    // Живой игрок (род 1) на своём месте стартовой решётки
    if (gSpawnCounts[kRoleHuman] < gAiTypeCounts[kRoleHuman]) {
        const int32 order  = MpGetMyOrder();
        AI_Player* player  = _createNewPlayer(kRoleHuman, order, VehicleId());
        PlayerId p         = RegisterPlayer(player);
        player->mGridIndex = order;

        // Буфер 32 байта без проверки границы: многозначный номер этапа или слота
        // переполняет его.
        char nodeName[32];
        std::sprintf(nodeName, "start%d_%d", gRaceStage, order + 1);
        const NodeId gridNode = SearchForNodeId(nodeName);
        PositionId gridPos(gridNode);
        player->UpdatePosition(&gridPos);

        // Гонка - маршрут к первому чекпоинту; trial - сразу к финишу.
        if (gGameMode == kGameModeRaces) {
            const NodeId checkNode = SearchForNodeId("check_point1");
            PositionId target(checkNode);
            TraceToPosition(p, target, DsstData::kDestTravel);
        }
        if (gGameMode == kGameModeTrial) {
            std::sprintf(nodeName, "finish%d_%d", gRaceStage, order + 1);
            const NodeId finishNode = SearchForNodeId(nodeName);
            PositionId target(finishNode);
            TraceToPosition(p, target, DsstData::kDestTravel);
        }

        player->mFlags |= AI_Player::kFlagVrDriven;
        if (gIsMultiplayerRunning) {
            SendSomePosDataToMp(player);
        }
        BroadcastSpawn(p);
    }

    // Соперники (род 2) - целиком под gMpRestoreFromSave
    if (!gMpRestoreFromSave) {
        return;
    }

    int32 counter = MpGetParticipantCount();
    // Лимит: сколько соперников доспавнить сверх уже имеющихся участников.
    const int32 limit = static_cast<int32>(
        static_cast<double>(gAiTypeCounts[kRoleTrucker]) * gDifficulty - static_cast<double>(counter));

    SchemePairPtr self(gAiTypeDescriptors[kRoleTrucker]);

    if (static_cast<double>(gAiTypeCounts[kRoleTrucker]) * gDifficulty > static_cast<double>(counter)) {
        int32 slot = counter + 1;
        do {
            if (gSpawnCounts[kRoleTrucker] >= limit) {
                break;
            }

            // Есть ли живой scheme-дескриптор
            bool byDescriptor = false;
            if (static_cast<uint8>(self.mTag) == kSchemeTagPair) {
                SchemeValue head = SchemePair_CarChecked(self);
                byDescriptor     = (static_cast<uint8>(head.mTag) == kSchemeTagPair);
            }

            AI_Player* player;
            if (byDescriptor) {
                SchemeValue car = SchemePair_CarChecked(self);
                SchemePairPtr descr(car);
                player = createNewPlayer(kRoleTrucker, descr);
            } else {
                // Обычный путь stock-конфигов: случайный тягач из реестра.
                player = CreateNewRandomTractorForRaces(kRoleTrucker, 0, &gWorldRan3);
            }

            player->mGridIndex = counter;
            SetPlayerNoExpiry(player);
            PlayerId p = RegisterPlayer(player);

            char nodeName[32];
            std::sprintf(nodeName, "start%d_%d", gRaceStage, slot);
            const NodeId gridNode = SearchForNodeId(nodeName);
            PositionId gridPos(gridNode);
            player->UpdatePosition(&gridPos);

            if (gGameMode == kGameModeRaces) {
                const NodeId checkNode = SearchForNodeId("check_point1");
                PositionId target(checkNode);
                TraceToPosition(p, target, DsstData::kDestTravel);
            }
            if (gGameMode == kGameModeTrial) {
                std::sprintf(nodeName, "finish%d_%d", gRaceStage, slot);
                const NodeId finishNode = SearchForNodeId(nodeName);
                PositionId target(finishNode);
                TraceToPosition(p, target, DsstData::kDestTravel);
            }

            // Оба счётчика двигаются до ассертов.
            ++counter;
            ++slot;

            PositionId pos = p->mPosition;
            if (!pos.IsValid()) {
                AimsInvalidIdMain(8072, p->mPosition);
            }
            AssertPositionRangesMain(8072, p->mPosition);
            if (player->mHops.empty()) {
                PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 8074, "Cannot trace player", gPoolFreeListsText, gPoolFreeListsText);
            }

            if (gGameMode == kGameModeRaces || gGameMode == kGameModeTrial) {
                MarkPlayerAsRacer(p);
            }
            if (gIsMultiplayerRunning) {
                SendSomePosDataToMp(player);
            }
            BroadcastSpawn(p);

            // self = cdr(self)
            if (static_cast<uint8>(self.mTag) == kSchemeTagPair) {
                self = SchemePair_CdrChecked(self);
            }
        } while (static_cast<double>(gAiTypeCounts[kRoleTrucker]) * gDifficulty > static_cast<double>(counter));
    }
}

// 0x4737F0 - снести все записи пула игроков.
void PlayersPool_DeallocAll() {
    gMainPlayerCache = gPlayersPool.end();
    gPlayersPool.clear();
}

// Под-ридеры потока состояния: один сплошной курсор из сохранения или сетевого
// пакета. Ошибка ширины любого чтения сдвигает весь хвост под-блока; double
// копируются побитово.

// 0x474860 - пять double подряд (40 байт) в AiFilter.
void InetReadAiFilter(char** data, AiFilter* dest) {
    InetReadRaw(data, &dest->mGain);
    InetReadRaw(data, &dest->mFeedback1);
    InetReadRaw(data, &dest->mFeedback2);
    InetReadRaw(data, &dest->mStateA);
    InetReadRaw(data, &dest->mStateB);
}

// 0x474950 - три double подряд (24 байта) в AiAverager.
void InetReadAiAverager(char** data, AiAverager* dest) {
    InetReadRaw(data, &dest->mWeightNew);
    InetReadRaw(data, &dest->mWeightOld);
    InetReadRaw(data, &dest->mValue);
}

// 0x474A30 - четыре dVector3 подряд (96 байт).
void InetReadVrMatrix(char** data, dVector3* dest) {
    double* out = reinterpret_cast<double*>(dest);
    for (int32 outer = 0; outer < 4; ++outer) {
        for (int32 inner = 0; inner < 3; ++inner) {
            InetReadRaw(data, out);
            ++out;
        }
    }
}

// Формат состояния записи: [имя записи, C-строка с NUL][под-блок "PLYD" либо
// "PLYX"]. Внутри "PLYD" - цепочка под-блоков "PVEH"/"SVEH"/"DSST"/"NBLK"/
// "SBLK"/"RBOX", у каждого свой заголовок {тег, размер}. "NBLK" и "PLYX" пишет
// только сетевая рассылка.

// Теги под-блоков.
static const int32 kTagPLYD = InetMakeTag('P', 'L', 'Y', 'D');
static const int32 kTagPLYX = InetMakeTag('P', 'L', 'Y', 'X');
static const int32 kTagPVEH = InetMakeTag('P', 'V', 'E', 'H');
static const int32 kTagSVEH = InetMakeTag('S', 'V', 'E', 'H');
static const int32 kTagDSST = InetMakeTag('D', 'S', 'S', 'T');
static const int32 kTagNBLK = InetMakeTag('N', 'B', 'L', 'K');
static const int32 kTagSBLK = InetMakeTag('S', 'B', 'L', 'K');
static const int32 kTagRBOX = InetMakeTag('R', 'B', 'O', 'X');

// Вложенный под-блок "GILT"; чужой тег - "Game load error 0679".
static void ReadGuiltBlock(AI_Player* ai, char** data) {
    ai->mGuilt.ReadInetData(data);
}

// "PLYX" кладёт семь полей позиции 16-битными со знаковым расширением, а
// "NBLK"/"SBLK" - полными dword.
static int32 ReadInt16Signed(char** data) {
    int16 v;
    InetReadRaw(data, &v);
    return v;
}

// Он же кладёт три поля одним байтом с расширением нулями.
static int32 ReadUint8Zero(char** data) {
    uint8 v;
    InetReadRaw(data, &v);
    return v;
}

// Невыровненный dword: появляется там, где предыдущим полем был одиночный байт.
static int32 ReadUnalignedInt32(char** data) {
    char* cursor  = *data;
    const int32 v = InetPeekUnaligned32(&cursor);
    *data += 4;
    return v;
}

// Позиция в "NBLK" и "SBLK": семь полей в порядке потока, результат коммитится
// через UpdatePosition.
static void ReadPositionIdInto(char** data, PositionId* pos) {
    InetReadRaw(data, &pos->mDirFlags);
    InetReadRaw(data, &pos->mNodeId);
    InetReadRaw(data, &pos->mRoadId);
    InetReadRaw(data, &pos->mT);
    InetReadRaw(data, &pos->mVectorId);
    InetReadRaw(data, &pos->mSegmentId);
    InetReadRaw(data, &pos->mHopIndex);
}

// Вектор маршрута: счётчик, очистка без освобождения буфера, reserve ровно под
// счётчик, затем count записей по 10 байт.
static void ReadHopVector(char** data, std::vector<Hop>* dest) {
    const uint32 count = InetReadCount(data, 10);

    dest->clear();
    dest->reserve(count);

    for (uint32 i = count; i != 0; --i) {
        Hop hop;
        hop.ReadInetData(data);
        dest->push_back(hop);
    }
}

// 0x473840 - при vrId != -1 для каждой чужой живой записи с тем же mVrId
// печатается ассерт severity 1 (завершает игру), цикл не прерывается. Значение
// пишется в конце.
void AI_Player::SetVrId(int32 vrId) {
    if (vrId != -1) {
        for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
            AI_Player* const other = &*it;
            if (other == this || other->mVrId != vrId) {
                continue;
            }
            const char* const thisName  = mName.empty() ? nullptr : mName.data();
            const char* const otherName = other->mName.empty() ? nullptr : other->mName.data();
            PrintAimsLog(0, 1, kAiPlayFile, kAiPlayId, 398, "Duplicate vrId", thisName, otherName);
        }
    }
    mVrId = vrId;
}

// Под-блок "PVEH" / "SVEH" - блок заказов техники: старый удаляется, на его
// место встаёт свежий VehicleOrders(VehicleId()).
static void ReplaceVehicleOrders(VehicleOrders** slot, char** data) {
    delete *slot;
    *slot = new VehicleOrders(VehicleId());
    (*slot)->ReadInetData(data);
    // id техники вне реестра = техники нет
    if (!FindEVehicle((*slot)->mId)) {
        (*slot)->mId = VehicleId();
    }
}

void AI_Player::ProcessVehData(char** data) {
    // Имя узла едет в поток вместе с завершающим NUL.
    AssignCString(mName, *data);
    *data += std::strlen(*data) + 1;

    int32 tag  = 0;
    char* body = nullptr;
    int32 size = 0;
    InetExtractTypeAndOffset(data, &tag, &body, &size);

    if (tag == kTagPLYD) {
        // Условие цикла - "!= 0", а не ">=": если курсор перепрыгнет конец
        // "PLYD" (порченое сохранение), цикл не завершится и загрузка зависнет.
        while (body + size - *data != 0) {
            int32 subTag  = 0;
            char* subBody = nullptr;
            int32 subSize = 0;
            InetExtractTypeAndOffset(data, &subTag, &subBody, &subSize);

            if (subTag == kTagPVEH) {
                ReplaceVehicleOrders(&mTractorOrders, data);

            } else if (subTag == kTagSVEH) {
                ReplaceVehicleOrders(&mTrailerOrders, data);

            } else if (subTag == kTagDSST) {
                // Вектор целей маршрута: count элементов по 36 байт.
                const uint32 count = InetReadCount(data, 36);
                mDests.clear();
                mDests.reserve(count);
                for (uint32 i = count; i != 0; --i) {
                    DsstData rec;
                    rec.mFlag = 0;
                    rec.ReadInetData(data);
                    mDests.push_back(rec);
                }

            } else if (subTag == kTagNBLK) {
                InetReadRaw(data, &mRole);
                InetReadRaw(data, &mFlags);
                InetReadRaw(data, &mActivity);

                PositionId pos;
                ReadPositionIdInto(data, &pos);
                UpdatePosition(&pos);

                // mSmoothedSpeed, mAdvancement, mRaceStartTime и mRaceElapsedTime
                // здесь идут float по 4 байта, а в "SBLK" - double по 8.
                InetReadFloatAsDouble(data, &mSmoothedSpeed);
                InetReadFloatAsDouble(data, &mAdvancement);
                InetReadRaw(data, &mIsMainPlayerAhead); // сырой байт, в "PLYX" нормализуется
                // Дальше хвост под-блока невыровнен.
                mOwnerStationId = ReadUnalignedInt32(data);
                InetReadRaw(data, &mGridIndex);

                ReadHopVector(data, &mHops);

                InetReadRaw(data, &mRaceSubstage);
                InetReadFloatAsDouble(data, &mRaceStartTime);
                InetReadFloatAsDouble(data, &mRaceElapsedTime);

            } else if (subTag == kTagSBLK) {
                InetReadRaw(data, &mRole);
                InetReadRaw(data, &mFlags);
                InetReadRaw(data, &mActivity);
                InetReadRaw(data, &mHoldUntilTime);

                PositionId pos;
                ReadPositionIdInto(data, &pos);
                UpdatePosition(&pos);

                int32 vrId;
                InetReadRaw(data, &vrId);
                SetVrId(vrId);

                InetReadRaw(data, &mParkingId);
                InetReadRaw(data, &mParkingPointId);
                InetReadRaw(data, &mTargetTownId);
                InetReadRaw(data, &mTargetTownNodeIdx);
                InetReadRaw(data, &mMoney);
                ReadGuiltBlock(this, data);

                // Имя VR-личности: счётчик и count байт.
                const uint32 nameLen = InetReadCount(data, 1);
                mDisplayName.clear();
                mDisplayName.reserve(nameLen);
                for (uint32 i = nameLen; i != 0; --i) {
                    const char b = *(*data)++;
                    mDisplayName.push_back(b);
                }

                // Три double без поля у оригинала: в первом - отметка ролика о лицензиях, два
                // других пропускаются.
                double licenceMovieMark = 0.0;
                InetReadRaw(data, &licenceMovieMark);
                *data += 16;

                InetReadRaw(data, &mPrevPosX);
                InetReadRaw(data, &mPrevPosY);
                InetReadRaw(data, &mPrevPosZ);
                InetReadRaw(data, &mPositionCoords.x);
                InetReadRaw(data, &mPositionCoords.y);
                InetReadRaw(data, &mPositionCoords.z);
                InetReadRaw(data, &mSmoothedSpeed); // 8 байт
                InetReadRaw(data, &mIsCompetitor);
                InetReadRaw(data, &mAdvancement);   // невыровнено
                InetReadRaw(data, &mIsMainPlayerAhead);
                mOwnerStationId = ReadUnalignedInt32(data);
                InetReadRaw(data, &mGridIndex);

                ReadHopVector(data, &mHops);

                InetReadRaw(data, &mRaceSubstage);
                InetReadRaw(data, &mRaceStartTime);   // 8 байт
                InetReadRaw(data, &mRaceElapsedTime); // 8 байт

                const uint32 rec08Count = InetReadCount(data, 8);
                mLicenceExpiries.clear();
                mLicenceExpiries.reserve(rec08Count);
                for (uint32 i = rec08Count; i != 0; --i) {
                    AiRec08 rec;
                    rec.ReadInetData(data);
                    mLicenceExpiries.push_back(rec);
                }
                // 0.0 - сохранение оригинала: ролик показывался при каждой выдаче, у игрока с
                // лицензиями он уже был
                mLicenceMovieShown = licenceMovieMark > 0.0 || (licenceMovieMark == 0.0 && !mLicenceExpiries.empty());

                InetReadRaw(data, &mSlotIndex);

                // Наёмные работники: временный элемент строится и разрушается на
                // каждой итерации, push_back копирует вложенный вектор глубоко.
                const uint32 crewCount = InetReadCount(data, 4);
                mCrew.clear();
                mCrew.reserve(crewCount);
                for (uint32 i = crewCount; i != 0; --i) {
                    CompanyMember member;
                    InetReadString(data, &member.mSavedName);
                    mCrew.push_back(member);
                }

                InetReadString(data, &mSavedEmployerName);
                InetReadRaw(data, &mAdvanceBalance);
                InetReadAiFilter(data, &mSmoothedSpeedFilter);

                // Четыре поля читаются второй раз: писатель пишет их дважды, и без
                // повторного чтения хвост под-блока съедет.
                InetReadRaw(data, &mIsCompetitor);
                InetReadRaw(data, &mIsMainPlayerAhead);
                InetReadRaw(data, &mAdvancementJumpToggle);
                InetReadRaw(data, &mCompetitionSize); // невыровнено
                InetReadRaw(data, &mCompetitionPlace);
                InetReadRaw(data, &mWinStreak);
                InetReadRaw(data, &mEmployeeProfit);
                InetReadVrMatrix(data, &mVrRight);

                ReadHopVector(data, &mNavRoute);

                InetReadRaw(data, &mNavSign);
                InetReadAiAverager(data, &mEarningsAverager);
                InetReadRaw(data, &mPeriodEarnings);
                InetReadRaw(data, &mRatingShare);
                InetReadRaw(data, &mLeaderAnnounced);
                InetReadRaw(data, &mUnusedSavedByte);
                InetReadRaw(data, &mRaceStartTime);   // повторно, невыровнено
                InetReadRaw(data, &mRaceElapsedTime); // повторно

                // Вторая позиция - тот же порядок потока, но прямо в поле, без
                // UpdatePosition.
                InetReadRaw(data, &mNavPosition.mDirFlags);
                InetReadRaw(data, &mNavPosition.mNodeId);
                InetReadRaw(data, &mNavPosition.mRoadId);
                InetReadRaw(data, &mNavPosition.mT);
                InetReadRaw(data, &mNavPosition.mVectorId);
                InetReadRaw(data, &mNavPosition.mSegmentId);
                InetReadRaw(data, &mNavPosition.mHopIndex);

                InetReadRaw(data, &mPayRate);

                // Слот VR-личности: RefVrSlot перекидывает refcount со старого слота.
                int32 vrSlot;
                InetReadRaw(data, &vrSlot);
                RefVrSlot(vrSlot);

            } else if (subTag == kTagRBOX) {
                // 52 байта: два блока по три double и dword.
                InetReadRaw(data, &mRoadBoxMinX);
                InetReadRaw(data, &mRoadBoxMinY);
                InetReadRaw(data, &mRoadBoxMinZ);
                InetReadRaw(data, &mRoadBoxMaxX);
                InetReadRaw(data, &mRoadBoxMaxY);
                InetReadRaw(data, &mRoadBoxMaxZ);
                InetReadRaw(data, &mRoadBoxRoadId);
            }

            // Перепрыгнуть под-блок целиком (с выравниванием вверх по 4).
            InetSeekReceived(data, subBody, subSize);
        }
    }

    if (tag == kTagPLYX) {
        // "PLYX" - короткая альтернатива "PLYD" (31 байт), пока флаги и род
        // записи не менялись с прошлого полного блока. Позиция пишется прямо в
        // поле, без UpdatePosition.
        InetReadRaw(data, &mFlags);
        mPosition.mDirFlags   = ReadInt16Signed(data);
        mPosition.mNodeId.mId = ReadInt16Signed(data);
        mPosition.mRoadId     = ReadInt16Signed(data);
        InetReadFloatAsDouble(data, &mPosition.mT);
        mPosition.mVectorId  = ReadInt16Signed(data);
        mPosition.mSegmentId = ReadInt16Signed(data);
        mPosition.mHopIndex  = ReadInt16Signed(data);

        InetReadFloatAsDouble(data, &mSmoothedSpeed);
        InetReadFloatAsDouble(data, &mAdvancement);

        // Здесь байт нормализуется в 0/1, а в "NBLK"/"SBLK" кладётся сырым.
        uint8 raw;
        InetReadRaw(data, &raw);
        mIsMainPlayerAhead = static_cast<uint8>(raw != 0);

        mGridIndex    = ReadUint8Zero(data);
        mRaceSubstage = ReadUint8Zero(data);
    }

    // Перепрыгнуть внешний блок целиком.
    InetSeekReceived(data, body, size);
}

// 0x474510

VrIdentityEntry* AI_Player::GetVrIdentity() const {
    const int32 slot = mVrIdentitySlot;
    if (slot < 0) {
        return nullptr;
    }
    if (gVrIdentityRegistry.size() <= static_cast<uint32>(slot)) {
        return nullptr;
    }
    return &gVrIdentityRegistry[static_cast<size_t>(slot)];
}

void damageCargo() {
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player* ai = &*p;
        if (!ai) {
            continue;
        }
        if (ai->mRole != kRoleTrucker) {
            continue;
        }

        // Порог читается до броска ГСЧ. Без личности порог 1.0 - мафия не
        // нападает.
        const VrIdentityEntry* const vr = ai->GetVrIdentity();
        const double peace              = vr ? vr->mMafiaPeaceChance : 1.0;
        const double roll               = static_cast<double>(gAiRan3.Next() % 1000000u);

        // Удар с вероятностью 1 - mMafiaPeaceChance; NaN тоже приводит к удару.
        if (peace * 1000000.0 > roll) {
            continue;
        }
        HitPlayer(p, 4.0, 0);
    }
}

// 0x420290

// 0x456FD0 - кандидаты на затор: модуль VR-слота заспавнен, флаг 4 снят,
// скорость < 5.0 (NaN тоже).
static void CollectSlowSpawnedPlayers(std::vector<PlayerId>& out,
    PlayerId first,
    PlayerId last) {
    std::vector<PlayerId> found;
    for (PlayerId p = first; p != last; ++p) {
        AI_Player* const ai = &*p;
        if (ai->mVrId == -1) {
            continue;
        }
        if (!AiVrSlotSpawned(ai->mVrId)) {
            continue;
        }
        if ((p->mFlags & AI_Player::kFlagHeld) != 0) {
            continue;
        }
        if (ai->mSpeed >= 5.0) {
            continue;
        }
        found.push_back(p);
    }
    out = found;
}

void detectJams() {
    gTrafficJam = 0;

    const PlayerId poolEnd   = gPlayersPool.end();
    const PlayerId poolFirst = gPlayersPool.begin();

    std::vector<PlayerId> slow;
    CollectSlowSpawnedPlayers(slow, poolFirst, poolEnd);

    // Меньше трёх кандидатов - затора быть не может.
    if (slow.size() <= 2) {
        return;
    }

    // Двойной цикл по парам. Бит 2 mFlags - счётный маркер этого прохода: не
    // даёт посчитать запись дважды и ниже снимается у всех.
    int32 marked = 0;
    for (size_t outerIdx = 0; outerIdx < slow.size(); ++outerIdx) {
        for (size_t innerIdx = 0; innerIdx < outerIdx; ++innerIdx) {
            const PlayerId outer = slow[outerIdx];
            const PlayerId inner = slow[innerIdx];
            dVector3 innerPos    = GetPlayerPos(inner);
            dVector3 outerPos    = GetPlayerPos(outer);

            // Пара - затор при !(dist >= 20.0) (NaN тоже).
            if (Distance(outerPos, innerPos) >= 20.0) {
                continue;
            }
            if ((outer->mFlags & AI_Player::kFlagJamMarked) == 0) {
                outer->mFlags |= AI_Player::kFlagJamMarked;
                ++marked;
            }
            if ((inner->mFlags & AI_Player::kFlagJamMarked) == 0) {
                inner->mFlags |= AI_Player::kFlagJamMarked;
                ++marked;
            }
        }
    }

    for (const PlayerId player : slow) {
        player->mFlags &= ~AI_Player::kFlagJamMarked;
    }

    if (marked > 2) {
        gTrafficJam = 1;
    }
}

// 0x41FF40. Рейтинг - суммарная грузоподъёмность техники фирмы, своей и всех
// наёмных работников; доля - он же, делённый на сумму по миру.

// 0x41BAA0 - вклад одной записи реестра техники: тягач даёт только
// грузоподъёмность, полуприцеп - только объём кузова, прочая техника - оба.
static void AccumEVehicleLoadAndVolume(int32 index, double* outLoad, double* outVolume) {
    if (index == -1) {
        return;
    }
    const EVehicle* ev    = gEVehicles[static_cast<size_t>(index)];
    const int32 kind      = ev->mKind;
    const int32 techIndex = ev->mTechIndex;
    if (kind != EVehicle::kSemitrailer) {
        *outLoad = gTechData[techIndex].mCargoPickLoad + *outLoad;
    }
    if (gEVehicles[static_cast<size_t>(index)]->mKind == EVehicle::kTractor) {
        return;
    }
    *outVolume = (gTechData[techIndex].mBodySquare * gTechData[techIndex].mBodyHeight) + *outVolume;
}

// 0x41FEF0 - рейтинг одной записи: 0.0 у всех родов, кроме 1 (живой игрок) и 2
// (AI-дальнобойщик).
static double GetPlayerFleetLoad(PlayerId p) {
    const int32 kind = p->mRole;
    if (kind != kRoleHuman && kind != kRoleTrucker) {
        return 0.0;
    }
    double load   = 0.0;
    double volume = 0.0;
    GetPlayerCargoCapacity(p, &load, &volume);
    return load;
}

void updateRating() {
    // Фаза 1: влить накопленное за период в усреднитель и обнулить вход.
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player* const ai = &*p;
        ai->mEarningsAverager.AddSample(ai->mPeriodEarnings);
        ai->mPeriodEarnings = 0.0;
    }

    // Фаза 2: рейтинг всего мира.
    double total = 0.0;
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        total = GetPlayerFleetLoad(p) + total;
    }
    // Дальше только при ordered ненулевом total (NaN - выход).
    if (!(total < 0.0 || total > 0.0)) {
        return;
    }

    // Фаза 3: рейтинг каждой фирмы (глава и его наёмные работники) и её доля.
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player* const ai = &*p;

        double rating = 0.0;
        // Сам себе хозяин - фирма. У наёмника рейтинг нулевой: он учтён у главы.
        if (ai->mEmployer == gPlayersPool.end()) {
            rating = GetPlayerFleetLoad(p);
            for (const CompanyMember& member : ai->mCrew) {
                rating = GetPlayerFleetLoad(member.mPlayer) + rating;
            }
        }

        ai->mRating      = rating;
        ai->mRatingShare = rating / total;

        // Доля читается из поля, уже округлённая до double; NaN уходит в пропуск.
        if (ai->mRatingShare >= gMarketLeaderBar && ai->mLeaderAnnounced == 0) {
            ai->mLeaderAnnounced  = 1;
            gMarketLeaderBar      = 1.05; // порог больше не достижим
            gMarketLeaderAppeared = 1;
            VrPlayerMessage(p, kVrMsgGameOver, nullptr);
        }
    }

    // Фаза 4: то же для главного игрока - у него наниматель может быть не end().
    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        return;
    }
    AI_Player* const mainAi = &*mainPlayer;
    if (!(mainAi->mRatingShare >= gMarketLeaderBar)) {
        return;
    }
    if (mainAi->mLeaderAnnounced != 0) {
        return;
    }
    mainAi->mLeaderAnnounced = 1;
    gMarketLeaderBar         = 1.05;
    gMarketLeaderAppeared    = 1;
    mainPlayer               = GetMainPlayer();
    VrPlayerMessage(mainPlayer, kVrMsgGameOver, nullptr);
}

// 0x421120. Гост (род 8) живёт только рядом с игроком: отъехал - снесли,
// поголовье просело - заспавнили нового на кольце вокруг него.

// 0x4D8B10 - хватает ли бюджета памяти под VR-модуль id: остаток бюджета
// реестра сравнивается с вкладом записи модуля, без записи - с общим порогом.
// Реестр берётся через gMenuControls, бюджет - через gTheGame. Оба сравнения
// беззнаковые.
static bool HasVrMemoryForModule(int32 moduleId) {
    const VrStateObj* const obj =
        gMenuControls->GetTheGame()->mModuleRegistry.GetById(moduleId);
    const uint32 budget = static_cast<uint32>(gTheGame->mModuleRegistry.mMemBudget);
    if (obj && budget >= static_cast<uint32>(obj->mMemSize)) {
        return true;
    }
    return budget >= static_cast<uint32>(gVrMemBudgetThreshold);
}

// 0x446910 - полный снос записи игрока.
static void KillPlayer(PlayerId p);

// 0x4338C0 - queryVehicleOffer. model == nullptr даёт 0 при нетронутом out.

// 0x45FD50 - первая точка парковки с kFlagShop, иначе end.
static ParkingPoint* FindDealerParkingPoint(ParkingPoint* first, ParkingPoint* last) {
    for (; first != last; ++first) {
        if ((first->mFlags & ParkingPoint::kFlagShop) != 0) {
            break;
        }
    }
    return first;
}

// 0x457880 - парковки-кандидаты вокруг точки; элемент - указатель в массив
// gParkings. Кандидаты копятся во временный вектор и возвращаются копией точного
// размера: последовательность выделений пула наблюдаема, в один буфер не
// сливать.
static std::vector<ParkingIt> CollectParkingsNearPoint(ParkingIt begin, ParkingIt end, const dVector3& pos) {
    std::vector<ParkingIt> tmp;

    for (ParkingIt it = begin; it != end; ++it) {
        // Годится только парковка с точкой с битом 0x4.
        std::vector<ParkingPoint>& points = (*it)->mPoints;
        ParkingPoint* const pointsEnd     = points.data() + points.size();
        ParkingPoint* const point         = FindDealerParkingPoint(points.data(), pointsEnd);
        if (point == pointsEnd) {
            continue;
        }

        // Кандидат - только строго дальше 500 (NaN пропускается): дилер не
        // выставляет машину у себя под носом.
        const dNode* const node = gNodes[point->mNodeId];
        if (!(Distance(node->mPos, pos) > 500.0)) {
            continue;
        }

        tmp.push_back(it);
    }

    return tmp;
}

// 0x4335B0 - "getAssortment(PlayerId dealer, vector<VehicleId> * & asst,
// double & orderprice)". Наружу отдаётся адрес ParkingPoint::mCars.
//  1. Дилер стоит на узле парковки - берётся точка этой парковки с тем же узлом.
//  2. Иначе - ближайшая к дилеру точка всех парковок с непустым mCars.
// Ассерты завершают игру: "точки с таким узлом нет" (severity 1), "у точки
// пустой mCars" (severity 100).
static void getAssortment(PlayerId dealer, std::vector<VehicleId>** asst, double* orderprice) {
    static const char* const kName =
        "getAssortment(PlayerId dealer, vector<VehicleId> * & asst, double & orderprice)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    *asst                = nullptr;
    const PositionId pos = dealer->mPosition;

    // Узел дилера и парковка этого узла; -1 уводит в ветку 2.
    const int32 parkingId =
        (pos.mNodeId != -1) ? gNodes[pos.mNodeId]->mParkingId : -1;

    if (parkingId != -1) {
        *orderprice = gParkings[parkingId]->mCarCount * 300.0;

        ParkingData* const parking = gParkings[parkingId];
        ParkingPoint* point        = nullptr;
        for (ParkingPoint& candidate : parking->mPoints) {
            if (candidate.mNodeId == pos.mNodeId) {
                point = &candidate;
                break;
            }
        }

        if (point == nullptr) {
            AimsFatal(0, 1, kAiMainFile, kAiMainId, 13363, "Internal error 0873", gPoolFreeListsText, gPoolFreeListsText);
        }

        if (point->mCars.empty()) {
            PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 13368, "Internal error 0875", gPoolFreeListsText, gPoolFreeListsText);
        }

        *asst = &point->mCars;
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    // Ветка 2: ближайшая точка с непустым ассортиментом по всему миру.
    const dVector3 dealerPos = GetPlayerPos(dealer);
    double best              = DBL_MAX;

    for (ParkingData* parking : gParkings) {
        for (ParkingPoint& point : parking->mPoints) {
            if (point.mCars.empty()) {
                continue;
            }
            const double dist = Distance(dealerPos, gNodes[point.mNodeId]->mPos);
            // Только строгое ordered best > dist (NaN уходит в пропуск).
            if (best > dist) {
                best        = dist;
                *asst       = &point.mCars;
                *orderprice = parking->mCarCount * 300.0;
            }
        }
    }

    // Подходящей точки нет - *asst остаётся null, на это у queryVehicleOffer
    // фатальный ассерт.
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// "Ближе к дилеру раньше"; равные и NaN дают false.
struct ParkingCloserTo {
    dVector3 mPos;

    bool operator()(ParkingIt a, ParkingIt b) const {
        const double da = Distance((*a)->mPos, mPos);
        const double db = Distance((*b)->mPos, mPos);
        return da < db;
    }
};

int queryVehicleOffer(PlayerId player, PlayerId dealer, const char* model, VehicleOfferInfo* out) {
    // Тип 6 - мафия: цена считается формулой, машина помечается краденой.
    // Типы 7 и 9 - обычные дилеры, остальным - "не торгую".
    const int32 kind = dealer->mRole;
    if (kind == kRoleMafia) {
        // NaN уходит в проверку байта
        if (player->mGuilt.mMafiaDebt.mAmount > 0.0 || player->mGuilt.mHasMafiaCargo != 0) {
            return 3;
        }
    } else if (kind != kRoleTraffic && kind != kRoleDealer) {
        return 3;
    }

    // Пустая модель - тихий успех с нетронутым out.
    if (model == nullptr) {
        return 0;
    }

    const VehicleId veh = FindVehicleBySchemeName(model);

    // Три поля витрины из записи реестра техники.
    out->mBasePrice   = gEVehicles[veh]->mPrice;
    out->mDisplayName = gEVehicles[veh]->mDisplayName.data();

    // Объём кузова считается и не используется.
    double outVolume = 0.0;
    EVehicle_GetLoadAndVolume(veh.mId, &out->mLoadCapacity, &outVolume);

    out->mEnginePower = gEVehicles[veh]->mEnginePower;

    const dVector3 dealerPos = GetPlayerPos(dealer);

    // Кандидаты-парковки, отсортированные по близости к дилеру.
    std::vector<ParkingIt> nearby =
        CollectParkingsNearPoint(gParkings.data(), gParkings.data() + gParkings.size(), dealerPos);

    ParkingCloserTo closer;
    closer.mPos = dealerPos;
    rsort(nearby.data(), nearby.data() + nearby.size(), closer);

    // Фильтр не оставил ни одной парковки: предложение показывается, но
    // заказать его нельзя.
    if (nearby.empty()) {
        out->mPrice          = 0.0;
        out->mLocationName   = "";
        out->mSlotNodeId     = -1;
        out->mParkingId      = ParkingId();
        out->mParkingPoint   = nullptr;
        out->mParkingPointId = -1;
        out->mIsUsed         = 0;
        return 3;
    }
    const ParkingIt chosen = nearby.front();

    // Первая точка выбранной парковки с kFlagShop. Если такой нет, цикл доходит
    // до end, и end-итератор разыменовывается.
    std::vector<ParkingPoint>& points = (*chosen)->mPoints;
    ParkingPoint* const point         = FindDealerParkingPoint(points.data(), points.data() + points.size());

    out->mParkingId      = ParkingId(static_cast<int32>(chosen - gParkings.data()));
    out->mParkingPoint   = point;
    out->mParkingPointId = static_cast<int32>(point - points.data());
    out->mSlotNodeId     = point->mNodeId;
    out->mLocationName   = point->mLocationName.data();
    out->mIsUsed         = static_cast<uint8>((point->mFlags >> 5) & 1);

    if (dealer->mRole == kRoleMafia) {
        // Цена мафиозного грузовика - функция удалённости от городов.
        out->mPrice = DistanceToNearestCityAnchor(dealerPos.x, dealerPos.y, dealerPos.z) * 0.66 + 6600.0;
        return 0;
    }

    // Обычный дилер: цену и список моделей отдаёт getAssortment.
    std::vector<VehicleId>* assortment = nullptr;
    getAssortment(dealer, &assortment, &out->mPrice);

    // Два фатальных ассерта (severity 100), в норме недостижимы.
    if (assortment == nullptr) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 13484, "Internal error 0880", gPoolFreeListsText, gPoolFreeListsText);
    }
    if (assortment->empty()) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 13487, "Internal error 0875", gPoolFreeListsText, gPoolFreeListsText);
    }

    // Торгует ли он именно этой моделью.
    for (const VehicleId& offered : *assortment) {
        if (offered.mId == veh.mId) {
            return 0;
        }
    }
    return 1;
}

// 0x433DC0. Деньги списываются первыми, жребий бросается после, отката нет: у
// дилера типа 6 игрок в 30% случаев платит и молча не получает ничего. Деструктор
// локали info идёт до записи "COMPL:", поэтому она закрыта в блок.

// Перемножаются в рантайме: 0.7 * 1e6 в double не равно 700000.0.
static const double kDealerDeliveryChance = 0.7;
static const double kOneMillion           = 1e+06;

int orderVehicle(PlayerId player, PlayerId dealer, const char* model) {
    static const char* const kName =
        "orderVehicle(PlayerId player, PlayerId dealer, char const * _vehicleModel)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    int result;
    {
        const VehicleId veh = FindVehicleBySchemeName(model);

        VehicleOfferInfo info;

        result = queryVehicleOffer(player, dealer, model, &info);
        if (result == 0) {
            // Платит покупатель; дилеру ничего не начисляется. Списание мимо
            // SetPlayerMoney, проверка банкротства - прямым вызовом.
            player->mMoney = player->mMoney - info.mPrice;
            ScheduleBankruptcyCheck(player);

            // Жребий - только у дилера типа 6 и только после списания: спавн при
            // ordered 0.7*1e6 > draw, отказ при <= или NaN.
            if (dealer->mRole == kRoleMafia &&
                !(kDealerDeliveryChance * kOneMillion >
                    static_cast<double>(gAiRan3.Next() % 1000000u))) {
                result = 2;
            } else {
                // Точку освобождаем: стоящую на ней машину сносим целиком.
                ParkingPoint& slot = *info.mParkingPoint;
                if (slot.mPlayer != gPlayersPool.end()) {
                    KillPlayer(slot.mPlayer);
                }

                PlayerId p = SpawnDealer(PositionId(info.mSlotNodeId), 0, veh);

                p->mActivity = AI_Player::kActivityOnSale;
                ++gDealerStocks[kDealerStockNew].mOnSale;
                p->mParkingId      = info.mParkingId;
                p->mParkingPointId = info.mParkingPointId;

                const size_t pi                    = static_cast<size_t>(info.mParkingId);
                const size_t si                    = static_cast<size_t>(info.mParkingPointId);
                gParkings[pi]->mPoints[si].mPlayer = p;
                ++gParkings[pi]->mOccupiedCount;

                p->mOwnerRecord = &gDealerStocks[kDealerStockNew];
                p->mFlags |= AI_Player::kFlagForSale;
                gParkings[pi]->mPoints[si].mFlags |= ParkingPoint::kFlagForSale;
                ++gDealerStocks[kDealerStockNew].mTotal;

                // Уценка в записи техники игрока: kFlagStolen - дилер-мафия,
                // kFlagDiscounted - машина б/у.
                if (dealer->mRole == kRoleMafia) {
                    p->mTractorOrders->mFlags |= VehicleOrders::kFlagStolen;
                }
                if (info.mIsUsed != 0) {
                    p->mTractorOrders->mFlags |= VehicleOrders::kFlagDiscounted;
                }
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return result;
}

// 0x436840 - ближайшая к точке v позиция на дорожной сети: roomId == -1 -
// поиск по всему миру, иначе по дорогам, достижимым из комнаты roomId.
static PositionId GetPositionIdEx(int32 roomId, const dVector3* v) {
    static const char* const kName = "getPositionIdEx(RoomId room, dvector3 const & v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (roomId == -1) {
        const PositionId result = GetPositionIdFromV(v);
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return result;
    }

    double minDist = 1.7976931348623157e308;
    double bestT   = 0.0;
    int bestVec    = 0;
    int bestSeg    = 0;
    if (gRoads.empty()) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 14730, "No roads defined", gPoolFreeListsText, gPoolFreeListsText);
    }
    bool notFound              = true;
    dRoad* bestRoad            = nullptr;
    std::vector<dRoad*>& roads = GetRoom(roomId)->mAdjacentRoads;
    for (dRoad* const road : roads) {
        int hit = 0;
        for (int i = 0; i < road->SegmentCount(); ++i) {
            if (road->mSegments[i]->FindNearest(v, &minDist, &bestT, &bestVec)) {
                hit     = 1;
                bestSeg = i;
            }
        }
        if (hit) {
            bestRoad = road;
            notFound = false;
        }
    }
    if (notFound) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 14744, "Internal error 59812", gPoolFreeListsText, gPoolFreeListsText);
    }

    PositionId result;
    result.mRoadId     = bestRoad->mId;
    result.mNodeId.mId = -1;
    result.mT          = bestT;
    result.mVectorId   = bestVec;
    result.mSegmentId  = bestSeg;
    result.mDirFlags   = 0;
    result.mHopIndex   = -1;
    if (result.mRoadId < 0 || (uint32)result.mRoadId >= gRoads.size() || !(result.mT >= -0.0002) || result.mT > 1.0002 || result.mVectorId < 0 || result.mSegmentId < 0) {
        AimsInvalidId(14747, result);
    }
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return result;
}

void updateGhosts() {
    if (!gGhostsEnabled) {
        return;
    }

    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        return;
    }
    AI_Player* const mainAi = &*mainPlayer;

    dVector3 mainPos = GetPlayerPos(mainPlayer);

    // Фаза A: пометить гостов, которых пора снести
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player* const ai = &*p;
        if (!ai) {
            continue;
        }
        if (ai->mRole != kRoleGhost) {
            continue;
        }

        if (!(ai->mVrId != -1 && AiVrSlotSpawned(ai->mVrId))) {
            // NaN расстояния уводит в снос.
            if (!(Distance(GetPlayerPos(p), mainPos) >= 100.0)) {
                ai->mFlags |= AI_Player::kFlagDoomed; // не заспавнен и рядом
                continue;
            }
        }

        if (ai->mVrId != -1 && AiVrSlotSpawned(ai->mVrId)) {
            if (!(Distance(GetPlayerPos(p), mainPos) > gGhostKeepDist)) {
                continue; // заспавнен и близко
            }
        }

        // Свежесозданному госту дают увеличенный радиус жизни.
        if (!(GetAiGameTime() - ai->mCreateTime > 72.0)) {
            if (!(Distance(GetPlayerPos(p), mainPos) > gGhostKeepDistNew)) {
                continue; // молодой и не слишком далеко
            }
        }

        ai->mFlags |= AI_Player::kFlagDoomed;
    }

    // Фаза B: в пробке сносим всех незаспавненных гостов
    if (gTrafficJam) {
        for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
            AI_Player* const ai = &*p;
            if (!ai) {
                continue;
            }
            if (ai->mRole != kRoleGhost) {
                continue;
            }
            if (ai->mVrId == -1 || !AiVrSlotSpawned(ai->mVrId)) {
                ai->mFlags |= AI_Player::kFlagDoomed;
            }
        }
    }

    // Фаза C: снос помеченных. Обход каждый раз с begin(): KillPlayer правит
    // список под итератором.
    for (bool killedAny = true; killedAny;) {
        killedAny = false;
        for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
            AI_Player* const ai = &*p;
            if (ai && (ai->mFlags & AI_Player::kFlagDoomed) != 0) {
                KillPlayer(p);
                killedAny = true;
                break;
            }
        }
    }

    // Фаза D: спавн нового госта
    if (gTrafficJam) {
        return;
    }
    const int32 ghostCap = static_cast<int32>(gAiTypeCounts[kRoleGhost] * gTrafficSettings.DensityScale(gIsMultiplayerRunning != 0) + 0.5);
    if (gSpawnCounts[kRoleGhost] >= ghostCap) {
        return;
    }
    if (mainAi->mActivity == AI_Player::kActivityRacing) {
        return;
    }
    // Бюджет памяти есть - спавним всегда, иначе бросаем монетку.
    if (!HasVrMemoryForModule(-1) && (gAiRan3.Next() & 1) == 0) {
        return;
    }

    // Нужен только id комнаты под главным игроком.
    LocalRoadParameters rp;
    GetRoadParameters(mainAi->mPosition, &rp);
    // Именно mRoomId, а не mModuleId: иначе точка ищется не в той комнате и
    // госты почти не спавнятся.
    const int32 roomId = rp.mRoomId;

    // До восьми попыток найти на кольце вокруг игрока годную точку дороги.
    PositionId spot;
    int32 attempt = 0;
    for (;;) {
        // Угол = (ran3 % 628830) * 1e-5, то есть примерно [0, 2*pi).
        const double angle = static_cast<double>(gAiRan3.Next() % 0x9965Eu) * 0.00001;
        // Смещение - два радиуса, хотя точка принимается уже с одного R; по Z
        // смещения нет.
        const double ox = std::cos(angle) * gGhostSpawnRadius;
        const double oy = std::sin(angle) * gGhostSpawnRadius;
        dVector3 probe;
        probe.x = (ox + ox) + mainPos.x;
        probe.y = (oy + oy) + mainPos.y;
        probe.z = 0.0 + mainPos.z;

        spot = GetPositionIdEx(roomId, &probe);
        GetRoadParameters(spot, &rp);
        if ((rp.mFlags & (dRoadSegmentBase::kFlagHighway | dRoadSegmentBase::kFlagClosed)) == 0) {
            // Годится при dist >= R (NaN - ещё одна попытка).
            if (Distance(GetCoordinatesByPosIdD(spot), mainPos) >= gGhostSpawnRadius) {
                break;
            }
        }
        ++attempt;
        if (attempt >= 8) {
            return;
        }
    }

    // Шанс растёт с шириной дороги; 0.07142857142857142 = 1/14
    double chance = std::sqrt(rp.mRoadWidth * 0.07142857142857142);
    if (rp.mTrafficClass == kTrafficClassHalf) {
        chance = chance * 0.5;
    } else if (rp.mTrafficClass == kTrafficClassQuarter) {
        chance = chance * 0.25;
    }
    const double roll = static_cast<double>(gAiRan3.Next() % 1000u);
    // спавним при chance*1000 > roll (NaN уводит на выход).
    if (!(chance * 1000.0 > roll)) {
        return;
    }
    SpawnGhostPlayer(spot);
}

// 0x4247A0. Работа - раз в 9 вызовов; перед первым проходом сессии троттл 200
// и нулевой порог gStreamDistanceGate, то есть "грузим всё".

// 0x68D1D4 - счётчик полных проходов, читателей нет.
static int32 gLoadEntitiesRunCount = 0;

// 0x437910 - позиция записи, разведённая с соседями ближе 160 м: попарный
// толчок ближе 20 м с джиттером gAiRan3, затем сдвиг на 2 м вдоль маршрута по
// знаку проекции толчка на касательную; до 256 проходов, пока толчки есть.
// Стековые массивы на 512 записей: переполнение не проверяется.
static PositionId GetNoncontradictoryPositionLong(PlayerId player) {
    static const char* const kName = "getNoncontradictoryPositionLong(PlayerId player)";
    auto complete                  = [] {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
    };
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(15056);
    }
    const PositionId selfPos = GetPlayerPositionId(player);
    if (player->mRole == kRoleHuman || (player->mFlags & AI_Player::kFlagVrDriven) != 0) {
        complete();
        return selfPos;
    }
    const dVector3 selfCoords = GetCoordinatesByPosIdD(selfPos);

    AI_Player* players[512];
    dVector3 coords[512];
    PositionId positions[512];
    int32 count   = 0;
    int32 selfIdx = -1;
    auto add      = [&](AI_Player* ai, const dVector3& c, const PositionId& pos) -> int32 {
        if (count == 512) {
            return -1;
        }
        players[count]   = ai;
        coords[count]    = c;
        positions[count] = pos;
        return count++;
    };
    for (AI_Player& ai : gPlayersPool) {
        if (&ai == &*player) {
            selfIdx = add(&ai, selfCoords, selfPos);
        } else {
            const PositionId pos = ai.mPosition;
            const dVector3 c     = GetCoordinatesByPosIdD(pos);
            // ближе 160 м (и NaN)
            if (!(Distance(c, selfCoords) >= 160.0)) {
                add(&ai, c, pos);
            }
        }
    }
    if (count < 2) {
        complete();
        return selfPos;
    }
    if (selfIdx == -1) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 15109, "Noncontradictory position error", gPoolFreeListsText, gPoolFreeListsText);
    }

    const PlayerId noPlayer = gPlayersPool.end();
    dVector3 push[512];
    for (int32 pass = 0; pass < 256; ++pass) {
        for (int32 i = 0; i < count; ++i) {
            push[i] = {0.0, 0.0, 0.0};
        }
        int32 moved = 0;
        for (int32 i = 0; i < count; ++i) {
            for (int32 j = 0; j < i; ++j) {
                dVector3 d       = coords[i] - coords[j];
                const double len = d.Length();
                // ближе 20 м (и NaN)
                if (!(len >= 20.0)) {
                    if (len > 0.000001) {
                        d = d * (1.0 / len);
                    }
                    gAiRan3.Next();
                    gAiRan3.Next();
                    const double jitter = static_cast<double>(gAiRan3.Next() % 100u) * 0.0001;
                    d.x                 = jitter + d.x;
                    d.y                 = jitter + d.y;
                    d.z                 = jitter + d.z;
                    push[i].x           = d.x + push[i].x;
                    push[i].y           = d.y + push[i].y;
                    push[i].z           = d.z + push[i].z;
                    push[j].x           = push[j].x - d.x;
                    push[j].y           = push[j].y - d.y;
                    push[j].z           = push[j].z - d.z;
                    moved               = 1;
                }
            }
        }
        if (!moved) {
            break;
        }
        for (int32 k = 0; k < count; ++k) {
            AI_Player* const ai = players[k];
            if ((ai->mFlags & AI_Player::kFlagVrDriven) != 0 || (ai->mFlags & AI_Player::kFlagHeld) != 0) {
                continue;
            }
            const dVector3 t = GetRoadTangentD(positions[k]);
            double shift     = (t.z * push[k].z + t.y * push[k].y) + t.x * push[k].x;
            // ровно ноль - без сдвига
            if (!(shift >= 0.0)) {
                shift = -2.0;
            } else if (shift > 0.0) {
                shift = 2.0;
            } else if (!(shift < 0.0 || shift > 0.0)) {
                continue;
            }
            positions[k] = AdvancePositionInRoute(noPlayer, ai, positions[k], &shift, 0);
            coords[k]    = GetCoordinatesByPosIdD(positions[k]);
        }
    }

    if (selfIdx == -1) {
        complete();
        return selfPos;
    }
    PositionId result = positions[selfIdx];
    if (!result.IsValid()) {
        AimsInvalidId(15154, result);
    }
    AssertPositionRanges(result, 15154);
    complete();
    return result;
}

// 0x4384A0 - развести между собой всех игроков ближе 160 м к главному (сам он
// тоже в выборке) теми же толчками, затем закоммитить позиции записей без
// флагов 1/4. Стековые массивы на 512 записей: переполнение не проверяется.
static void ReUncontradict() {
    static const char* const kName = "reUncontradict()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    const dVector3 mainCoords = GetCoordinatesByPosIdD(GetPlayerPositionId(GetMainPlayer()));

    AI_Player* players[512];
    dVector3 coords[512];
    PositionId positions[512];
    int32 count = 0;
    for (AI_Player& ai : gPlayersPool) {
        const PositionId pos = ai.mPosition;
        const dVector3 c     = GetCoordinatesByPosIdD(pos);
        // ближе 160 м (и NaN)
        if (!(Distance(c, mainCoords) >= 160.0)) {
            if (count == 512) {
                continue;
            }
            players[count]   = &ai;
            coords[count]    = c;
            positions[count] = pos;
            ++count;
        }
    }
    if (count < 2) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    const PlayerId noPlayer = gPlayersPool.end();
    dVector3 push[512];
    for (int32 pass = 0; pass < 256; ++pass) {
        for (int32 i = 0; i < count; ++i) {
            push[i] = {0.0, 0.0, 0.0};
        }
        int32 moved = 0;
        for (int32 i = 0; i < count; ++i) {
            for (int32 j = 0; j < i; ++j) {
                dVector3 d       = coords[i] - coords[j];
                const double len = d.Length();
                // ближе 20 м (и NaN)
                if (!(len >= 20.0)) {
                    if (len > 0.000001) {
                        d = d * (1.0 / len);
                    }
                    gAiRan3.Next();
                    gAiRan3.Next();
                    const double jitter = static_cast<double>(gAiRan3.Next() % 100u) * 0.0001;
                    d.x                 = jitter + d.x;
                    d.y                 = jitter + d.y;
                    d.z                 = jitter + d.z;
                    push[i].x           = d.x + push[i].x;
                    push[i].y           = d.y + push[i].y;
                    push[i].z           = d.z + push[i].z;
                    push[j].x           = push[j].x - d.x;
                    push[j].y           = push[j].y - d.y;
                    push[j].z           = push[j].z - d.z;
                    moved               = 1;
                }
            }
        }
        if (!moved) {
            break;
        }
        for (int32 k = 0; k < count; ++k) {
            AI_Player* const ai = players[k];
            if ((ai->mFlags & AI_Player::kFlagVrDriven) != 0 || (ai->mFlags & AI_Player::kFlagHeld) != 0) {
                continue;
            }
            const dVector3 t = GetRoadTangentD(positions[k]);
            double shift     = (t.z * push[k].z + t.y * push[k].y) + t.x * push[k].x;
            // ровно ноль - без сдвига
            if (!(shift >= 0.0)) {
                shift = -2.0;
            } else if (shift > 0.0) {
                shift = 2.0;
            } else if (!(shift < 0.0 || shift > 0.0)) {
                continue;
            }
            positions[k] = AdvancePositionInRoute(noPlayer, ai, positions[k], &shift, 0);
            coords[k]    = GetCoordinatesByPosIdD(positions[k]);
        }
    }

    for (int32 k = 0; k < count; ++k) {
        PositionId pos = positions[k];
        if (!pos.IsValid()) {
            AimsInvalidId(15237, positions[k]);
        }
        AssertPositionRanges(positions[k], 15237);
        AI_Player* const ai = players[k];
        if ((ai->mFlags & AI_Player::kFlagVrDriven) == 0 && (ai->mFlags & AI_Player::kFlagHeld) == 0) {
            ai->UpdatePosition(&positions[k]);
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x401C50 - подготовка мира после смены главного игрока: job
// соревнований - в голову списка с запуском не позже чем через 1% периода,
// полный проход стримера с нулевым порогом, госты и пробка выключены, затем
// разведение игроков вокруг нового главного.
void PrimeLoadEntities() {
    PeriodicJob* const job = gCompetitionJob;
    JobList& jobs          = gJobScheduler.mJobs;
    JobList::iterator it   = jobs.begin();
    while (it != jobs.end() && *it != job) {
        ++it;
    }
    if (it != jobs.end()) {
        jobs.erase(it);
        jobs.insert(jobs.begin(), job);
        // время не позже mNextTime (и NaN)
        if (!(GetAiGameTime() > job->mNextTime)) {
            job->mNextTime = GetAiGameTime() - job->mPeriod * 0.01;
        }
    }
    gLoadEntitiesThrottle = 200;
    gStreamDistanceGate   = 0.0;
    gGhostsEnabled        = 0;
    gByte66C60A           = 1;
    gTrafficJam           = 0;
    ReUncontradict();
}

// 0x568C60 - позиция вертолётного модуля idx: *outModuleId = idx + 300000 и
// мировые координаты записи реестра (у заспавненной - из матрицы задачи, у
// выгруженной - из снимка payload). Возврат: 0 - успех, -1 - индекс вне
// [0, gHelicopterCount), -2 - записи нет. Реестр берётся через gViewProvider.
static int32 GetHelicopterModulePos(int32 idx, Vector3* outPos, int32* outModuleId) {
    if (idx >= gHelicopterCount || idx < 0) {
        return -1;
    }

    const int32 moduleId = idx + VrStateObj::kClassCopter * VrStateObj::kIdClassStride;
    *outModuleId         = moduleId;

    VrStateObj* const obj = gViewProvider->mModuleRegistry.GetById(moduleId);
    if (!obj) {
        return -2;
    }

    // Заспавненный вертолёт - поза живой машины.
    if (obj->mState == VrStateObj::kStateLoaded && obj->mSpawned) {
        Vehicle* const veh = static_cast<Vehicle*>(obj->mSpawned);
        *outPos            = static_cast<MovingBox*>(veh)->GetPosMatrix().pos;
        return 0;
    }

    // Выгруженный - снимок из payload.
    CopterStateRecord rec;
    std::memcpy(&rec, obj->mPayload, sizeof(CopterStateRecord));
    *outPos = rec.mPose.pos;
    return 0;
}

// 0x424710 - вес близости по паре векторов "куда смотрит кандидат сейчас" /
// "куда он сместится за 0.25 с": лучшая из двух обратных длин. NaN-длина
// заменяется 1.0, NaN-аккумулятор - первой конечной величиной.
static double AiProximityWeight(const dVector3* relPos) {
    double acc = 0.0;
    for (int32 k = 0; k < 2; ++k) {
        const dVector3& v = relPos[k];
        double len        = v.Length();
        if (!(len >= 1.0)) {
            len = 1.0;
        } else if (len > 400.0) {
            len = len * 3.0;
        }
        // Округление до double до сравнения
        const double inv = 1.0 / len;
        if (!(acc >= inv)) {
            acc = inv;
        }
    }
    return acc;
}

// Фасады VR-реестра. База у них разная: 0x4D8AE0 берёт реестр через
// gMenuControls, соседи - через gTheGame.

// 0x4D8AE0 - бит 0 mLoadState (1 - активен, 2 - неактивен).
bool IsVrModuleStreamable(int32 vrId) {
    VrStateObj* const obj = gMenuControls->GetTheGame()->mModuleRegistry.GetById(vrId);
    if (!obj) {
        return false;
    }
    return (obj->mModule->mLoadState & 1) != 0;
}

// 0x4D8AC0; результат GetById не проверяется на null.
bool AiVrSlotSpawned(int32 vrId) {
    return gMenuControls->GetTheGame()->mModuleRegistry.GetById(vrId)->mSpawned != nullptr;
}

// 0x4D8B60.
void UnloadVrModule(int32 vrId) {
    ModuleRegistry& reg   = gTheGame->mModuleRegistry;
    VrStateObj* const obj = reg.GetById(vrId);
    if (obj && obj->mSpawned) {
        obj->Unload(&reg);
    }
}

// 0x4D8BA0 - гейт на mSpawned инвертирован.
void LoadVrModuleByBudget(int32 vrId) {
    ModuleRegistry& reg   = gTheGame->mModuleRegistry;
    VrStateObj* const obj = reg.GetById(vrId);
    if (obj && !obj->mSpawned) {
        obj->StreamByBudget(&reg);
    }
}

// Кандидат стримера. mVrIdPtr - указатель на живое поле VR-слота: после
// сортировки его перечитывают уже с назначенным слотом.
struct EntityCandidate {
    int32 mVrId {};      // +0x00 - слот VR-модуля либо -1 ("смотри mVrIdPtr")
    int32 mPad {};
    double mWeight {};   // +0x08 - ключ сортировки
    double mDistance {}; // +0x10 - расстояние до главного игрока
    int32* mVrIdPtr {};  // +0x18 - &живой mVrId
    PlayerId mNode;      // +0x1C - запись пула либо gPlayersPool.end()
};

// Сортировка по убыванию веса.
struct GreaterByWeight {
    bool operator()(const EntityCandidate& a, const EntityCandidate& b) const {
        return a.mWeight > b.mWeight;
    }
};

// Слот VR-модуля кандидата: -1 в +0x00 означает "перечитай живое поле".
static int32 ResolveCandidateVrId(const EntityCandidate& e) {
    return (e.mVrId != -1) ? e.mVrId : *e.mVrIdPtr;
}

static const char* const kLoadEntitiesName = "xLoadEntities()";

static void XLoadEntitiesComplete() {
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kLoadEntitiesName);
}

void xLoadEntities() {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kLoadEntitiesName);

    const int32 tick      = gLoadEntitiesThrottle + 1;
    gLoadEntitiesThrottle = tick;
    if (tick > 8) {
        gLoadEntitiesThrottle = 0;
    } else if (tick != 0) {
        XLoadEntitiesComplete();
        return;
    }

    ++gLoadEntitiesRunCount;

    std::vector<EntityCandidate> cand;

    // Опорная запись: главный игрок, а без него - игрок текущей станции; живость
    // проверяется только во втором случае.
    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        PlayerId current = GetCurrentPlayerId();
        mainPlayer       = current;
        if (mainPlayer == gPlayersPool.end() || mainPlayer->mMagic != AI_Player::kMagicAlive) {
            XLoadEntitiesComplete();
            return;
        }
    }

    const AI_Player& mainAi = *mainPlayer;
    const dVector3 ref      = mainAi.mCabPos;
    const dVector3 mainVel  = mainAi.mVelocity;

    // Цикл A: записи пула игроков
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        {
            const int32 vrId = p->mVrId;
            if (vrId != -1 && !IsVrModuleStreamable(vrId)) {
                continue;
            }
        }
        if (IsLocalHuman(p)) {
            continue;
        }

        // relPos[0] - относительная позиция СЕЙЧАС, relPos[1] - через 0.25 с.
        dVector3 relPos[2];

        if ((p->mFlags & AI_Player::kFlagVrDriven) != 0 || (p->mFlags & AI_Player::kFlagHeld) != 0) {
            // По мировым координатам записи (флаг 1 или 4).
            dVector3 pos = GetPlayerPos(p);
            relPos[0].x  = pos.x - ref.x;
            relPos[0].y  = pos.y - ref.y;
            relPos[0].z  = pos.z - ref.z;

            dVector3 mainStep;
            mainStep.x = mainVel.x * 0.25;
            mainStep.y = mainVel.y * 0.25;
            mainStep.z = mainVel.z * 0.25;

            const dVector3& aiVel = p->mVelocity;
            dVector3 aiStep;
            aiStep.x = aiVel.x * 0.25;
            aiStep.y = aiVel.y * 0.25;
            aiStep.z = aiVel.z * 0.25;

            dVector3 sum;
            sum.x = relPos[0].x + aiStep.x;
            sum.y = relPos[0].y + aiStep.y;
            sum.z = relPos[0].z + aiStep.z;

            relPos[1].x = sum.x - mainStep.x;
            relPos[1].y = sum.y - mainStep.y;
            relPos[1].z = sum.z - mainStep.z;
        } else {
            // По позиции на дорожной сети: вторую точку даёт продвижение по
            // маршруту на путь за 0.25 с.
            dVector3 here = GetCoordinatesByPosIdD(p->mPosition);
            relPos[0].x   = here.x - ref.x;
            relPos[0].y   = here.y - ref.y;
            relPos[0].z   = here.z - ref.z;

            double offset = p->mSpeed * 0.25;
            PositionId advanced =
                AdvancePositionForPlayer(p, p->mPosition, &offset, 0);

            dVector3 mainStep;
            mainStep.x = mainVel.x * 0.25;
            mainStep.y = mainVel.y * 0.25;
            mainStep.z = mainVel.z * 0.25;

            dVector3 there = GetCoordinatesByPosIdD(advanced);
            // Здесь, в отличие от ветки выше и циклов B/C, опорная точка mCabPos
            // не вычитается: relPos[1] остаётся мировой координатой, и вклад
            // второй точки в вес обнуляется.
            relPos[1].x = there.x - mainStep.x;
            relPos[1].y = there.y - mainStep.y;
            relPos[1].z = there.z - mainStep.z;
        }

        double weight = AiProximityWeight(relPos);

        const double distance = Distance(GetPlayerPos(p), ref);

        {
            const int32 vrId = p->mVrId;
            if (vrId != -1 && AiVrSlotSpawned(vrId)) {
                weight = weight * 1.2; // уже на экране - держим дольше
            }
        }
        if (IsCompetitor(p)) { // внутри RefreshPlayerFlags
            weight = weight * 1.25;
        }
        if (p->mRole == kRoleGhost) {
            weight = weight * 0.7;
        }
        if ((p->mFlags & AI_Player::kFlagInAmbush) != 0) {
            weight = weight * 1.05;
        }

        if (gTrafficJam != 0) {
            // В пробке чужие записи обнуляются - иначе они выедают бюджет.
            bool keepWeight     = false;
            const int32 jamVrId = p->mVrId;
            // NaN тоже оставляет вес.
            if (jamVrId != -1 && AiVrSlotSpawned(jamVrId) && !(distance > 450.0)) {
                keepWeight = true;
            }
            // IsCompetitor не зовётся, если вес уже решено оставить, а звонок не
            // холостой.
            if (!keepWeight && !IsCompetitor(p)) {
                PlayerId employer = GetMainPlayer();
                if (p->mEmployer != employer) {
                    weight = 0.0;
                }
            }
        }

        EntityCandidate rec;
        rec.mVrId     = -1;
        rec.mWeight   = weight;
        rec.mDistance = distance;
        rec.mVrIdPtr  = &p->mVrId;
        rec.mNode     = p;
        cand.push_back(rec);
    }

    // Цикл B: презенты-полуприцепы
    for (PresentId it = gPresents.begin(); it != gPresents.end(); ++it) {
        Present* const pr = *it;
        if ((pr->mFlags & Present::kSemitrailer) == 0) {
            continue;
        }
        {
            const int32 vrId = pr->mVrId;
            if (vrId != -1 && !IsVrModuleStreamable(vrId)) {
                continue;
            }
        }

        dVector3 relPos[2];
        relPos[0].x = pr->mPos.x - ref.x;
        relPos[0].y = pr->mPos.y - ref.y;
        relPos[0].z = pr->mPos.z - ref.z;

        dVector3 mainStep;
        mainStep.x = mainVel.x * 0.25;
        mainStep.y = mainVel.y * 0.25;
        mainStep.z = mainVel.z * 0.25;

        // Презент неподвижен.
        relPos[1].x = relPos[0].x - mainStep.x;
        relPos[1].y = relPos[0].y - mainStep.y;
        relPos[1].z = relPos[0].z - mainStep.z;

        double weight         = AiProximityWeight(relPos);
        const double distance = relPos[0].Length();

        {
            const int32 vrId = pr->mVrId;
            if (vrId != -1 && AiVrSlotSpawned(vrId)) {
                weight = weight * 1.2;
            }
        }

        EntityCandidate rec;
        rec.mVrId     = -1;
        rec.mWeight   = weight;
        rec.mDistance = distance;
        rec.mVrIdPtr  = &pr->mVrId;
        rec.mNode     = gPlayersPool.end();
        cand.push_back(rec);
    }

    // Цикл C: вертолётные модули 300000 + i
    for (int32 i = 0; i < gHelicopterCount; ++i) {
        int32 moduleId = -1;
        Vector3 heliPos;
        heliPos.x = 0.0f;
        heliPos.y = 0.0f;
        heliPos.z = 0.0f;
        if (GetHelicopterModulePos(i, &heliPos, &moduleId) != 0) {
            continue;
        }
        if (moduleId != -1 && !IsVrModuleStreamable(moduleId)) {
            continue;
        }

        dVector3 relPos[2];
        relPos[0].x = static_cast<double>(heliPos.x) - ref.x;
        relPos[0].y = static_cast<double>(heliPos.y) - ref.y;
        relPos[0].z = static_cast<double>(heliPos.z) - ref.z;

        dVector3 mainStep;
        mainStep.x = mainVel.x * 0.25;
        mainStep.y = mainVel.y * 0.25;
        mainStep.z = mainVel.z * 0.25;

        relPos[1].x = relPos[0].x - mainStep.x;
        relPos[1].y = relPos[0].y - mainStep.y;
        relPos[1].z = relPos[0].z - mainStep.z;

        // Множитель 1.05 безусловен.
        const double distance = relPos[0].Length();
        double weight         = AiProximityWeight(relPos) * 1.05;
        if (moduleId != -1 && AiVrSlotSpawned(moduleId)) {
            weight = weight * 1.2;
        }

        EntityCandidate rec;
        rec.mVrId     = moduleId;
        rec.mWeight   = weight;
        rec.mDistance = distance;
        // mVrIdPtr не пишется: читается только при mVrId == -1, а сюда всегда
        // ложится moduleId.
        rec.mNode = gPlayersPool.end();
        cand.push_back(rec);
    }

    // Сортировка по убыванию веса. Нужен rsort: позиция решает, кому достанется
    // VR-модуль при нехватке бюджета, а равные веса реальны (в пробке у десятков
    // записей +0.0).
    rsort(cand.data(), cand.data() + cand.size(), GreaterByWeight());

    // Прополка хвоста: нулевой вес - выгрузить и забыть
    while (!cand.empty()) {
        EntityCandidate& tailRec = cand.back();
        // NaN-вес трактуется как "мал" и запись выбрасывается.
        if (tailRec.mWeight > 1e-8) {
            break;
        }
        const int32 id = ResolveCandidateVrId(tailRec);
        if (id != -1 && AiVrSlotSpawned(id)) {
            UnloadVrModule(id);
        }
        cand.pop_back();
    }

    // Стриминг: догрузка с головы, вытеснение с хвоста
    if (!cand.empty()) {
        size_t tail        = cand.size() - 1;
        bool streamingDone = false;
        for (size_t head = 0; head < cand.size(); ++head) {
            EntityCandidate& e = cand[head];
            {
                const int32 id = ResolveCandidateVrId(e);
                if (id != -1 && AiVrSlotSpawned(id)) {
                    continue; // модуль уже на месте
                }
            }
            // NaN проходит мимо.
            if (!(e.mDistance > gStreamDistanceGate)) {
                continue;
            }

            // Вытеснять дальний хвост, перепроверяя бюджет после каждой
            // выгрузки.
            for (;;) {
                if (HasVrMemoryForModule(ResolveCandidateVrId(e))) {
                    break;
                }
                bool freedOne = false;
                while (!freedOne) {
                    // Хвост дошёл до головы - стримить больше нечего.
                    if (tail <= head) {
                        streamingDone = true;
                        break;
                    }
                    const int32 tailId = ResolveCandidateVrId(cand[tail]);
                    if (tailId != -1 && AiVrSlotSpawned(tailId) && cand[tail].mDistance > gStreamDistanceGate) {
                        UnloadVrModule(tailId);
                        freedOne = true;
                    }
                    --tail;
                }
                if (streamingDone) {
                    break;
                }
            }
            if (streamingDone) {
                break;
            }

            int32 loadId = e.mVrId;
            if (loadId == -1) {
                loadId = *e.mVrIdPtr;
                if (loadId == -1) {
                    continue;
                }
            }
            // У записи пула перед загрузкой правится позиция на дорожной сети.
            if (e.mNode != gPlayersPool.end()) {
                PositionId fixed = GetNoncontradictoryPositionLong(e.mNode);
                e.mNode->UpdatePosition(&fixed);
            }
            // Слот перечитывается заново.
            LoadVrModuleByBudget(ResolveCandidateVrId(e));
        }
    }

    // Дальше стример обслуживает только кольцо за 150 м, гостам разрешено
    // спавниться.
    gStreamDistanceGate = 150.0;
    gGhostsEnabled      = 1;

    // Буфер вектора освобождается до COMPL-трейса
    cand.clear();
    cand.shrink_to_fit();

    XLoadEntitiesComplete();
}

// Витрины дилеров (род 9): парковки gParkings с точками, на которых стоят
// записи рода 9.

// 0x421FE0 - выставить на витрину одну машину: парковка и свободная точка не
// ближе distance, запись рода 9, точка помечается занятой, род витрины
// раскладывается в kFlagDiscounted/kFlagStolen.
static void CreateDealerForSale(DealerStock* stock, double distance) {
    static const char* const kName = "createDealerForSale(ParkingData & parkingData, double distance)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    int32 pointIndex       = -1;
    const ParkingId parkId = FindAppropriateParkingPlace(&pointIndex, stock, distance);
    const PositionId spot(gParkings[parkId]->mPoints[pointIndex].mNodeId);

    const PlayerId dealer = SpawnDealer(spot, 0, VehicleId());
    AI_Player& ai         = *dealer;
    ai.mActivity          = AI_Player::kActivityOnSale;
    ++stock->mOnSale;

    PositionId check = ai.mPosition;
    if (!check.IsValid()) {
        AimsInvalidIdMain(7816, ai.mPosition);
    }
    AssertPositionRangesMain(7816, ai.mPosition);

    ai.mParkingId       = parkId;
    ai.mParkingPointId  = pointIndex;
    ParkingPoint& point = gParkings[parkId]->mPoints[pointIndex];
    if (point.mPlayer != gPlayersPool.end()) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 7822, "Internal error 97725", gPoolFreeListsText, gPoolFreeListsText);
    }
    point.mPlayer = dealer;
    point.mFlags |= ParkingPoint::kFlagForSale;
    ++gParkings[parkId]->mOccupiedCount;

    ai.mOwnerRecord           = stock;
    VehicleOrders* const pveh = ai.mTractorOrders;
    pveh->mFlags &= ~(VehicleOrders::kFlagDiscounted | VehicleOrders::kFlagStolen);
    if (stock->mKind != kDealerStockNew) {
        if (stock->mKind == kDealerStockUsed) {
            pveh->mFlags |= VehicleOrders::kFlagDiscounted;
        } else if (stock->mKind == kDealerStockStolen) {
            pveh->mFlags |= VehicleOrders::kFlagStolen;
        } else {
            PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 7844, "Internal error 3020", gPoolFreeListsText, gPoolFreeListsText);
        }
    }
    ai.mFlags |= AI_Player::kFlagForSale;
    gParkings[ai.mParkingId]->mPoints[ai.mParkingPointId].mFlags |= ParkingPoint::kFlagForSale;
    ++ai.mOwnerRecord->mTotal;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x422460 - вернуть дилера на его точку парковки.
void putDealerOnParkingPoint(AI_Player* ai) {
    const ParkingPoint* const point = FindParkingPoint(ai->mParkingId, ai->mParkingPointId);
    if (!point) {
        return;
    }
    PositionId pos;
    pos.mNodeId.mId = point->mNodeId;
    TrimDealerPosition(&pos);
    ai->UpdatePosition(&pos);
}

// 0x4224D0 - вернуть на парковку всех разбредшихся дилеров.
void returnDealersToParking() {
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player* const ai = &*p;
        if (!ai) {
            continue;
        }
        if (ai->mRole != kRoleDealer) {
            continue;
        }

        // Позиция от кабины при бите 0 mFlags.
        const dVector3& pos = (ai->mFlags & AI_Player::kFlagVrDriven) ? ai->mCabPos : ai->mPositionCoords;
        // NaN уходит в проверки VR-слота ниже.
        if (Distance(gAiActivityCenter, pos) > 700.0) {
            putDealerOnParkingPoint(ai);
            continue;
        }
        // Нет VR-слота или его модуль не заспавнен - дилера тоже переставляем.
        if (ai->mVrId == -1 || !AiVrSlotSpawned(ai->mVrId)) {
            putDealerOnParkingPoint(ai);
        }
    }
}

// 0x422420 - долить витрины до лимита.
void refillDealerStocks(double distance) {
    for (int32 i = 0; i < 3; ++i) {
        DealerStock& stock = gDealerStocks[i];
        // За один заход витрина получает не более 100 машин.
        for (int32 n = 0; n < 100; ++n) {
            if (stock.mOnSale >= stock.mLimit) {
                break;
            }
            CreateDealerForSale(&stock, distance);
        }
    }
}

// 0x446D60 - снести все записи с kFlagDoomed. Обход каждый раз с begin(): KillPlayer
// правит список под итератором.
void killDelayedPlayers() {
    static const char* const kName = "killDelayedPlayers()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    for (bool killedAny = true; killedAny;) {
        killedAny = false;
        for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
            AI_Player* const ai = &*p;
            if (ai && (ai->mFlags & AI_Player::kFlagDoomed) != 0) {
                KillPlayer(p);
                killedAny = true;
                break;
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    if (gStateDumpFile.mMappedData && kName[0]) {
        const char* s = kName;
        while (gStateDumpFile.mPos < gStateDumpFile.mSize) {
            gStateDumpFile.mMappedData[gStateDumpFile.mPos] = *s++;
            ++gStateDumpFile.mPos;
            if (!*s) {
                break;
            }
        }
    }
}

// 0x421E50 - снять с витрин протухших дилеров.
void retireStaleDealers() {
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player* const ai = &*p;
        if (!ai) {
            continue;
        }
        if (ai->mRole != kRoleDealer) {
            continue;
        }

        // Жребий тянется до чтения игрового времени.
        const uint32 maxAge = gAiRan3.Next() % 0x78u + 900u; // 900..1019 с
        const double age    = GetAiGameTime() - ai->mCreateTime;
        // NaN возраста проходит дальше.
        if (static_cast<double>(maxAge) >= age) {
            continue;
        }

        // Позиция от кабины при бите 0 mFlags.
        const dVector3& pos = (ai->mFlags & AI_Player::kFlagVrDriven) ? ai->mCabPos : ai->mPositionCoords;
        // NaN уходит мимо пометки.
        if (Distance(gAiActivityCenter, pos) > 2000.0) {
            MarkPlayerForRemoval(p);
        }
    }
    killDelayedPlayers();
}

// 0x4225C0 - job витрин дилеров (период 27.5 с).
void updateDealers() {
    retireStaleDealers();
    returnDealersToParking();
    refillDealerStocks(700.0);
}

// 0x433030 - job "updateChasedCars" (3 с): у каждого копа (род 5) и мафиози
// (род 6) с назначенной жертвой дальше 30.0 маршрут перестраивается к её
// позиции; ближе или NaN - "поймали": обоих обездвижить на 5 с, у жертвы
// конфисковать заказы и снять её как цель у всех преследователей той же роли.

// 0x4272E0 / 0x427470 - снять target как цель преследования у всех записей роли
// role.
static void ClearChaseTargetOfRole(PlayerId target, int32 role) {
    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        AI_Player* const ai = &*it;
        if (!ai) {
            continue;
        }
        if (ai->mRole != role) {
            continue;
        }
        if (it->mChaseTarget != target) {
            continue;
        }
        it->mChaseTarget = gPlayersPool.end();
    }
}
static void ClearPlayerFromMafia(PlayerId target) {
    static const char* const kName = "clearPlayerFromMafia(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    ClearChaseTargetOfRole(target, kRoleMafia);

    StateDumpMark("\r\nCOMPL:");
    if (gStateDumpFile.mMappedData && kName[0]) {
        const char* s = kName;
        while (gStateDumpFile.mPos < gStateDumpFile.mSize) {
            gStateDumpFile.mMappedData[gStateDumpFile.mPos] = *s++;
            ++gStateDumpFile.mPos;
            if (!*s) {
                break;
            }
        }
    }
}
// Без отметок state-dump.
static void ClearPlayerFromCops(PlayerId target) {
    ClearChaseTargetOfRole(target, kRolePolice);
}
// 0x427520 - снять игрока с хвоста мафии и копов.
static void ClearPlayerFromTail(PlayerId target) {
    static const char* const kName = "clearPlayerFromTail(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    ClearPlayerFromMafia(target);
    ClearPlayerFromCops(target);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}
// 0x477F60 - обездвижить запись на sec секунд: mFlags |= 4, mHoldUntilTime -
// момент окончания; DBL_MAX (и NaN) кладётся как есть.
void StopPlayerFor(PlayerId p, double sec) {
    AI_Player& ai = *p;
    if (sec < DBL_MAX || sec > DBL_MAX) {
        const double until = GetAiGameTime() + sec;
        ai.mFlags |= AI_Player::kFlagHeld;
        ai.mHoldUntilTime = until;
    } else {
        ai.mHoldUntilTime = sec;
        ai.mFlags |= AI_Player::kFlagHeld;
    }
}

void updateChasedCars() {
    static const char* const kName = "updateChasedCars()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    for (PlayerId i = gPlayersPool.begin(); i != gPlayersPool.end(); ++i) {
        AI_Player* const ai = &*i;
        if (!ai) {
            continue;
        }

        PlayerId target;
        if (ai->mRole == kRoleMafia) {
            // ветка мафии
            target = ai->mChaseTarget;
            if (target == gPlayersPool.end() || target->mRole == kRoleHuman) {
                continue; // цели нет либо цель - главный игрок
            }
            dVector3 targetPos = GetPlayerPos(target);
            dVector3 selfPos   = GetPlayerPos(i);
            if (!(Distance(selfPos, targetPos) >= 30.0)) {
                StopPlayerFor(i, 5.0);
                StopPlayerFor(target, 5.0);
                DropOrders(target);
                ClearPlayerFromMafia(target);
                target = gPlayersPool.end();
                continue;
            }
        } else if (ai->mRole == kRolePolice) {
            // ветка копов
            target = ai->mChaseTarget;
            if (target == gPlayersPool.end() || target->mRole == kRoleHuman) {
                continue;
            }
            dVector3 targetPos = GetPlayerPos(target);
            dVector3 selfPos   = GetPlayerPos(i);
            if (!(Distance(selfPos, targetPos) >= 30.0)) {
                StopPlayerFor(i, 5.0);
                StopPlayerFor(target, 5.0);
                DropOrders(target);
                ClearPlayerFromCops(target);
                target = gPlayersPool.end();
                continue;
            }
        } else {
            continue;
        }

        // Общий хвост обоих плеч: гнаться дальше
        TraceToPosition(i, target->mPosition, DsstData::kDestChase);
    }

    StateDumpMark("\r\nCOMPL:");
    if (gStateDumpFile.mMappedData && kName[0]) {
        const char* s = kName;
        while (gStateDumpFile.mPos < gStateDumpFile.mSize) {
            gStateDumpFile.mMappedData[gStateDumpFile.mPos] = *s++;
            ++gStateDumpFile.mPos;
            if (!*s) {
                break;
            }
        }
    }
}

// 0x425860 - разыграть параметры следующего соревнования: квоту участников и
// число слотов решётки, ровно два шага gAiRan3. При сложности <= 2/3.1 делитель
// (n - 2) становится нулём или отрицательным (беззнаково - огромным).
static void RollNextCompetition() {
    const int32 slots = static_cast<int32>(gDifficulty * 3.1 + 4.0);
    gCompetitionQuota = static_cast<int32>(
                            gAiRan3.Next() % static_cast<uint32>(slots - 2)) +
                        3;
    gDword68D180 = static_cast<int32>(gAiRan3.Next() & 3u);
}

// 0x4176E0 - снять запись с соревнования: стереть из gCompetitionPlayers,
// обнулить три поля задания и пересчитать флаги.
void DropPlayerFromCompetition(PlayerId p) {
    for (size_t i = 0; i < gCompetitionPlayers.size(); ++i) {
        if (gCompetitionPlayers[i] == p.node()) {
            gCompetitionPlayers.erase(gCompetitionPlayers.begin() + i);
            break;
        }
    }
    AI_Player& ai        = *p;
    ai.mIsCompetitor     = 0;
    ai.mCompetitionSize  = 0;
    ai.mCompetitionPlace = 0;
    ai.mAnnouncedPlace   = -1;
    RefreshPlayerFlags(p);
    ai.mNeedsFullMpState = 1;
}

// 0x425940 - закрыть соревнование: очистить реестр участников, снять у каждой
// записи mIsCompetitor и разыграть параметры следующего.
void CloseCompetition() {
    gCompetitionArrivals = 0;
    gCompetitionPlayers.clear();
    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        (*it).mIsCompetitor = 0;
        RefreshPlayerFlags(it);
    }
    RollNextCompetition();
}

// 0x4259E0 - сбросить текущее задание игрока (только карьера, кроме рода 5).
void ResetPlayerCurrentTask(PlayerId p) {
    if (gGameMode != kGameModeCareer) {
        return;
    }
    AI_Player& ai = *p;
    if (ai.mActivity == AI_Player::kActivityRacing) {
        return;
    }
    if (ai.mRole == kRoleHuman) {
        // Главный игрок: закрываем соревнование, если активного заказа нет либо
        // первый заказ не с доски города.
        const DeliveryOrder* const order = GetAiPlayerVehData(&ai);
        if (order && order->mStatus == DeliveryOrder::kStatusTownOrder) {
            return;
        }
        CloseCompetition();
        ai.mCompetitionSize  = 0;
        ai.mCompetitionPlace = 0;
        ai.mAnnouncedPlace   = -1;
        return;
    }
    // Прочие: снимаем с соревнования, только если работа помечена и заказа нет.
    if (!IsCompetitor(p)) {
        return;
    }
    if (GetAiPlayerVehData(&ai) != 0) {
        return;
    }
    DropPlayerFromCompetition(p);
}
// 0x41F1F0 - бит 0x8000 флагов: у записи есть заказ в город с ключом "TOWN_AA"
void RefreshTownAAOrderFlag(PlayerId p) {
    AI_Player& ai = *p;
    ai.mFlags &= ~AI_Player::kFlagHasTownAAOrder;
    for (const DeliveryOrder& order : PlayerOrders(ai)) {
        const AI_Town* const town = gTowns[static_cast<size_t>(order.mDestTownId)];
        if (!town->mName.empty() && std::strcmp(town->mName.data(), "TOWN_AA") == 0) {
            ai.mFlags |= AI_Player::kFlagHasTownAAOrder;
        }
    }
}
// 0x68D7F0 - сумма для баннера событий.
static double gEventBannerAmount = 0.0;
// 0x484200
void AddEventBannerAmount(double amount) {
    gEventBannerAmount = gEventBannerAmount + amount;
}

// 0x484220 - баннер события с накопленной суммой; сумма обнуляется.
void EventBanner(int32 eventId, const char* message) {
    static const char* const kName = "eventBanner(int xEventId, char * message)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    // Усечение через int64, берётся младший dword.
    ShowTaskMessage(TaskMess::kMessBanner, message, eventId, static_cast<int32>(static_cast<int64>(gEventBannerAmount)));
    gEventBannerAmount = 0.0;
    achievements::OnEventBanner(eventId);
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

void expirePlayerOrders() {
    PlayerId player = GetMainPlayer();
    if (player == gPlayersPool.end()) {
        return; // нет главного игрока - не делается ничего
    }
    AI_Player* const ai = &*player;

    double penalty = 0.0;

    std::vector<DeliveryOrder>* const orders = FindPlayerOrders(*ai);
    const char expired                       = orders ? ExpireOrders(orders, &penalty) : 0;
    // Безусловно и мимо SetPlayerMoney: при "ничего не протухло" money -= 0.0.
    ai->mMoney = ai->mMoney - penalty;

    if (expired) {
        ResetPlayerCurrentTask(player);
        RefreshTownAAOrderFlag(player);
        RefreshPlayerFlags(player);
        VrPlayerMessage(player, kVrMsgTimeout, nullptr);

        char text[128];
        FormatDataText(text, FindAiMessage("ORDER_EXPIRED"), penalty);
        ShowSomeMessageToPlayer(text);
        achievements::OnTripAborted(player);

        ApplyOrderCargoToVehicle();
        AddEventBannerAmount(penalty);
        EventBanner(TaskMess::kBannerOrderExpired, nullptr);
    }

    // Хвост общий для обеих веток.
    ScheduleBankruptcyCheck(player);
}

// 0x417830 - снять запись с гонки: вычеркнуть из gRacePlayers, погасить бит
// 0x4000; у рода 5 - сбросить род, маршрут и цели маршрута.
void DropPlayerFromRace(PlayerId p) {
    for (size_t i = 0; i < gRacePlayers.size(); ++i) {
        if (gRacePlayers[i] == p.node()) {
            gRacePlayers.erase(gRacePlayers.begin() + i);
            break;
        }
    }
    AI_Player& ai = *p;
    ai.mFlags &= ~AI_Player::kFlagRacing;
    if (ai.mActivity == AI_Player::kActivityRacing) {
        ai.mActivity = AI_Player::kActivityIdle;
        ai.mHops.clear();
        ai.mNeedsFullMpState = 1;
        ai.mDests.clear();
    }
    RefreshPlayerFlags(p);
    ai.mNeedsFullMpState = 1;
}

// 0x419710 - закрыть гонку, если в ней никого не осталось. Наличие главного
// игрока не проверяется: без него читается mActivity сентинела пула.
void EndRaceIfNoRacers() {
    PlayerId p = GetMainPlayer();
    if (p->mActivity == AI_Player::kActivityRacing) {
        return; // главный игрок ещё гоняет
    }
    if (!gRacePlayers.empty()) {
        return;
    }
    gRaceState   = kRaceStateFinished;
    gRaceEndTime = GetAiGameTime();
}

// 0x427680
int disqualifyPlayer() {
    PlayerId p = GetMainPlayer();
    if (p == gPlayersPool.end()) {
        return 0;
    }
    AI_Player& ai = *p;
    if (ai.mActivity == AI_Player::kActivityRacing) {
        DropPlayerFromRace(p);
        ShowSomeMessageToPlayer(FindAiMessage("DISQUALIFIED"));
        if (IsLocalHuman(p)) {
            CloseCompetition();
            ai.mCompetitionSize  = 0;
            ai.mCompetitionPlace = 0;
            ai.mAnnouncedPlace   = -1;
        }
        RefreshPlayerFlags(p); // в обеих ветках рода 5
    }
    EndRaceIfNoRacers();
    ai.mRaceElapsedTime = GetAiGameTime() - ai.mRaceStartTime;
    if (gGameMode == kGameModeCareer) {
        ai.mWinStreak = 0;
    }
    ScheduleBankruptcyCheck(p);
    return 0;
}

// 0x427B70. Гейт пересчёта - только бит 0x4000, а у GetPlayerData -
// 0x4000 без 0x100: для записи с kFlagRemoteOwned тела расходятся.
void checkRaceTimeLimit() {
    PlayerId p = GetMainPlayer();
    if (p == gPlayersPool.end()) {
        return;
    }
    AI_Player& ai = *p;
    if (ai.mActivity != AI_Player::kActivityRacing) {
        return;
    }
    const uint32 flags = ai.mFlags;
    if ((flags & AI_Player::kFlagRacing) != 0) {
        ai.mRaceElapsedTime = GetAiGameTime() - ai.mRaceStartTime;
    }
    if (ai.mRaceElapsedTime > 1800.0) {
        VrPlayerMessage(p, kVrMsgTimeout, nullptr);
        disqualifyPlayer();
    }
}

// 0x427C20 - планировщик гонки карьеры. NaN не стартует отсчёт, не сбрасывает
// его, уводит в выход по дистанции и не клипается в ETA.

// 0x66C6D0 - квота гоночных соперников; сравнения с ней беззнаковые.
static const int32 gRaceOpponentQuota = 4;

// 0x478020 - снять запись с учёта своего рода: счётчик нанимателя (род 0x100)
// и счётчик гонщиков (род 0x101), биты 0x4 и 0x08000000, mHoldUntilTime. У дилера
// печатается ассерт, и запись не трогается вовсе.
static void ReleaseRaceRecord(AI_Player* rec) {
    if (rec->mRole == kRoleDealer) {
        PrintAimsLog(0, 200, kAiPlayFile, kAiPlayId, 1797, "Dealer released", gPoolFreeListsText, gPoolFreeListsText);
        return;
    }
    if ((rec->mFlags & AI_Player::kFlagHeld) != 0 && rec->mActivity == AI_Player::kActivityOnSale) {
        --rec->mOwnerRecord->mTotal;
    }
    if ((rec->mFlags & AI_Player::kFlagHeld) != 0 && rec->mActivity == AI_Player::kActivityForHire) {
        --gRacerCount;
    }
    rec->mFlags &= ~(AI_Player::kFlagTimedStop | AI_Player::kFlagHeld);
    rec->mHoldUntilTime = 0.0;
}

// 0x427B00 - старт гонки по истечении отсчёта: gRaceState = kRaceStateRunning,
// gByte68D188 = 0, каждому участнику ReleaseRaceRecord и mRaceStartTime.
void BeginRace() {
    if (gGameMode != kGameModeCareer) {
        return;
    }
    if (gByte68D188 == 0) {
        return;
    }
    gByte68D188 = 0;
    gRaceState  = kRaceStateRunning;
    for (PlayerIdNode* node : gRacePlayers) {
        AI_Player& ai = *PlayerId(node);
        ReleaseRaceRecord(&ai);
        ai.mRaceStartTime = GetAiGameTime();
    }
}

// 0x427770
void startRaces() {
    static const char* const kName = "startRaces()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (gByte68D188) {
        PlayerId mainPlayer = GetMainPlayer();
        gByte68D188         = 0;
        gRaceState          = kRaceStateRunning;
        DropOrders(mainPlayer);
        ResetPlayerCurrentTask(mainPlayer);

        for (PlayerIdNode* node : gRacePlayers) {
            MarkPlayerAsCompetitor(PlayerId(node));
            PlayerId(node)->mRaceStartTime = GetAiGameTime();
            RefreshPlayerFlags(PlayerId(node));
        }

        AI_Player& ai = *mainPlayer;
        ai.mActivity  = AI_Player::kActivityRacing;
        ai.mFlags |= AI_Player::kFlagRacing;
        ai.mRaceSubstage  = 0;
        ai.mRaceStartTime = GetAiGameTime();
        ClearPlayerFromTail(mainPlayer);

        if (gGameMode == kGameModeCareer || gGameMode == kGameModeRaces) {
            calculateWeigthsPerSubstate();
            const NodeId checkNode = SearchForNodeId("check_point1");
            TraceToPosition(mainPlayer, PositionId(checkNode), DsstData::kDestTravel);
            // Однопроходная трассировка, без режима 1
            double len = 0.0;
            RouteCostBetweenPositions(kRouteModeRestricted, ai.mPosition, PositionId(checkNode), &len);
            ai.mAdvancement = -len - gRaceSubstateWeights[ai.mRaceSubstage];
        }

        RefreshPlayerFlags(mainPlayer);
        gCompetitionArrivals = 0;
        for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
            AI_Player* const rec = &*it;
            if (!rec) {
                continue;
            }
            rec->mNeedsFullMpState = 1;
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x477BF0 - очистить оба вектора заказов записи (буфер сохраняется).
static void ClearPlayerOrders(AI_Player* ai) {
    if (ai->mTractorOrders) {
        ai->mTractorOrders->mOrders.clear();
    }
    if (ai->mTrailerOrders) {
        ai->mTrailerOrders->mOrders.clear();
    }
}

// Жребий соперника - PickRandomIf над пулом игроков. Предикаты различаются
// реестром в фолбэке класса техники (гонка - gRacePlayers, соревнование -
// gCompetitionPlayers), отсевом по нанимателю и у соревнования-C - гейтом
// заказа и дистанции.

// Запись водит грузовик (род техники из gEVehicles по заказу техники).
static bool PlayerDrivesTruck(const AI_Player* ai) {
    if (!ai) {
        return false;
    }
    const VehicleOrders* const orders = ai->mTractorOrders;
    if (!orders) {
        return false;
    }
    const EVehicle* const rec = FindEVehicle(orders->mId);
    if (!rec) {
        return false;
    }
    const int32 kind = rec->mKind;
    return kind == EVehicle::kLorry || kind == EVehicle::kTractor;
}

// 0x425F40 / 0x425E60 - есть ли в реестре запись не на грузовике; пустой
// реестр -> false.
static bool AnyNonTruckIn(std::vector<PlayerIdNode*>& registry) {
    for (PlayerIdNode* node : registry) {
        if (!PlayerDrivesTruck(&*PlayerId(node))) {
            return true;
        }
    }
    return false;
}

static bool AnyNonTruckInRace() {
    return AnyNonTruckIn(gRacePlayers);
}
static bool AnyNonTruckInCompetition() {
    return AnyNonTruckIn(gCompetitionPlayers);
}

// 0x425F90 / 0x425EB0 - кандидат того же класса техники, что образец: образец
// на грузовике -> кандидат обязан быть на грузовике; иначе кандидат-негрузовик
// подходит сразу, а грузовик (и пустой кандидат) - только если в реестре уже
// есть запись не на грузовике. Реестр опрашивается лениво.
static bool TruckClassMatches(const AI_Player* refAi, const AI_Player* candAi, bool (*registryHasNonTruck)()) {
    if (PlayerDrivesTruck(refAi)) {
        return PlayerDrivesTruck(candAi);
    }
    if (candAi != nullptr && !PlayerDrivesTruck(candAi)) {
        return true;
    }
    return registryHasNonTruck();
}

// 0x425D90 / 0x425E00 - запись годится в кандидаты: есть техника, снят
// mIsCompetitor, род 2, код записи не 0x100 / 0x101 / 5. Гонка отвергает kLorry
// и требует снятого бита 0x4; соревнование отвергает kTractor.
static bool IsRaceCandidateRecord(const AI_Player& ai) {
    const VehicleOrders* const orders = ai.mTractorOrders;
    if (!orders) {
        return false;
    }
    if (ai.mIsCompetitor != 0) {
        return false;
    }
    if (ai.mRole != kRoleTrucker) {
        return false;
    }
    const int32 kind = ai.mActivity;
    if (kind == AI_Player::kActivityOnSale || kind == AI_Player::kActivityForHire || kind == AI_Player::kActivityRacing) {
        return false;
    }
    const EVehicle* const rec = FindEVehicle(orders->mId);
    if (!rec || rec->mKind == EVehicle::kLorry) {
        return false;
    }
    return (ai.mFlags & AI_Player::kFlagHeld) == 0;
}

static bool IsCompetitionCandidateRecord(const AI_Player& ai) {
    const VehicleOrders* const orders = ai.mTractorOrders;
    if (!orders) {
        return false;
    }
    if (ai.mIsCompetitor != 0) {
        return false;
    }
    if (ai.mRole != kRoleTrucker) {
        return false;
    }
    const int32 kind = ai.mActivity;
    if (kind == AI_Player::kActivityOnSale || kind == AI_Player::kActivityForHire || kind == AI_Player::kActivityRacing) {
        return false;
    }
    const EVehicle* const rec = FindEVehicle(orders->mId);
    return rec && rec->mKind != EVehicle::kTractor;
}

// VR-слот записи не заспавнен, и бит 0 mFlags снят.
static bool CandidateNotSpawned(const AI_Player& ai) {
    if (ai.mVrId != -1 && AiVrSlotSpawned(ai.mVrId)) {
        return false;
    }
    return (ai.mFlags & AI_Player::kFlagVrDriven) == 0;
}

// 0x4575A0 / 0x457610 - случайный кандидат в соперники гонки либо end(). У A
// кандидат отвергается ещё и по нанимателю (mEmployer == образец).
static PlayerIdNode** PickRaceOpponentA(PlayerIdNode** out, PlayerId ref, Ran3State* gen) {
    const AI_Player* const refAi = &*ref;
    const PlayerId found         = PickRandomIf(
        gPlayersPool.begin(), gPlayersPool.end(), [ref, refAi](const AI_Player& ai) {
            return ai.mThePool != ref && TruckClassMatches(refAi, &ai, &AnyNonTruckInRace) && IsRaceCandidateRecord(ai) && ai.mEmployer != ref && CandidateNotSpawned(ai);
        },
        *gen);
    *out = found.node();
    return out;
}
static PlayerIdNode** PickRaceOpponentB(PlayerIdNode** out, PlayerId ref, Ran3State* gen) {
    const AI_Player* const refAi = &*ref;
    const PlayerId found         = PickRandomIf(
        gPlayersPool.begin(), gPlayersPool.end(), [ref, refAi](const AI_Player& ai) {
            return ai.mThePool != ref && TruckClassMatches(refAi, &ai, &AnyNonTruckInRace) && IsRaceCandidateRecord(ai) && CandidateNotSpawned(ai);
        },
        *gen);
    *out = found.node();
    return out;
}

void provideRacesRegular() {
    // Обратный отсчёт идёт; истёк - стартуем и выходим
    if (gRaceState == kRaceStateCountdown) {
        if (GetAiGameTime() - gRaceCountdownStart > gRaceCountdownSeconds) {
            BeginRace();
            return;
        }
    }

    // Гонка кончилась; через 300 с открываем набор
    if (gRaceState == kRaceStateFinished) {
        if (GetAiGameTime() - gRaceEndTime > 300.0) {
            gRaceState = kRaceStateRecruiting;
            SetStartKeySwitch(1);
        }
    }

    // Дальше работает только состояние "идёт набор соперников".
    if (gRaceState != kRaceStateRecruiting) {
        return;
    }

    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        return;
    }

    // Игрок должен быть далеко от стартовой решётки. Смотрится фиксированный
    // слот 3 ("start<этап>_3"), а не слот следующего кандидата.
    char gateNodeName[32];
    std::sprintf(gateNodeName, "start%d_%d", gRaceStage, 3);
    const NodeId gateNodeId = SearchForNodeId(gateNodeName);
    if (gateNodeId < 0 || static_cast<size_t>(gateNodeId) >= gNodes.size()) {
        return;
    }
    const dNode* const gateNode = gNodes[gateNodeId];

    // dist < 700 и NaN уводят в return.
    if (!(Distance(gAiActivityCenter, gateNode->mPos) >= 700.0)) {
        return;
    }

    const uint32 quota = static_cast<uint32>(gRaceOpponentQuota);
    while (gRacePlayers.size() < quota) {
        // Кандидат: сперва предикат A, при неудаче B
        PlayerIdNode* candNode = nullptr;
        PlayerIdNode* pick     = *PickRaceOpponentA(&candNode, mainPlayer, &gAiRan3);
        if (pick == gPlayersPool.end().node()) {
            pick = *PickRaceOpponentB(&candNode, mainPlayer, &gAiRan3);
            if (pick == gPlayersPool.end().node()) {
                break;
            }
        }
        const PlayerId cand(pick);
        AI_Player& ai = *cand;

        ClearPlayerOrders(&ai);
        MarkPlayerAsRacer(cand);

        // Слоты решётки с единицы: в mGridIndex идёт size-1, в имя узла - size.
        const int32 racerCount = static_cast<int32>(gRacePlayers.size());
        ai.mGridIndex          = racerCount - 1;
        char startNodeName[32];
        std::sprintf(startNodeName, "start%d_%d", gRaceStage, racerCount);

        const NodeId checkNodeId = SearchForNodeId("check_point1");
        const NodeId startNodeId = SearchForNodeId(startNodeName);

        PositionId startPos(startNodeId);
        ResetPlayerRouteAndVr(cand, startPos);

        PositionId checkPos(checkNodeId);
        TraceToPosition(cand, checkPos, DsstData::kDestTravel);

        // MarkPlayerAsRacer уже ставил mActivity = 5 и бит 0x4000 - здесь второй
        // раз.
        ai.mActivity = AI_Player::kActivityRacing;
        ai.mFlags |= AI_Player::kFlagRacing;
        SetPlayerNoExpiry(&ai);
        RefreshPlayerFlags(cand);

        // Кворум набран: обратный отсчёт и ETA
        if (gRacePlayers.size() < quota) {
            continue;
        }
        gRaceState          = kRaceStateCountdown;
        gByte68D188         = 1;
        gRaceCountdownStart = GetAiGameTime();

        PlayerId quorumMain = GetMainPlayer();
        if (quorumMain == gPlayersPool.end()) {
            // Состояние 2 и gRaceCountdownStart обновлены, а gRaceCountdownSeconds
            // остаётся от предыдущей гонки.
            continue;
        }

        const PositionId playerPos = quorumMain->mPosition;
        // SearchForNodeId по тому же имени зовётся второй раз: без узла ассерт
        // "Node not found" печатается дважды.
        const NodeId startNodeId2 = SearchForNodeId(startNodeName);
        PositionId gridPos(startNodeId2);

        double routeLen = 0.0;
        RouteLengthBetweenPositions(0, playerPos, gridPos, &routeLen);

        double eta = routeLen * 0.1;
        // NaN проезжает мимо клипа, и усечение в int даёт 0x80000000.
        if (eta > 3660.0) {
            eta = 3660.0;
        }
        // Ровно 1.0/60.0, а не укороченный десятичный литерал; усечение к нулю.
        const int32 minutes    = static_cast<int32>(eta * (1.0 / 60.0));
        const double countdown = static_cast<double>(minutes) * 60.0;
        gRaceCountdownSeconds  = countdown;

        // Аргумент сообщения пересчитывается из длительности отсчёта. Формат
        // берётся из ms.sch как есть и получает один double.
        char text[64];
        FormatDataText(text, FindAiMessage("RACES_TO_TAKE_PLACE_IN"), countdown * (1.0 / 60.0));
        ShowSomeMessageToPlayer(text);
    }
}

// 0x4264F0 - планировщик соревнования карьеры: раз в 30 с добирает соперников
// до квоты и расставляет очередного вдоль дороги шагами по 4 м прочь от центра
// активности плюс случайный сдвиг. NaN: не уходит в provideCompetitionSpecial,
// входит в блок расстановки, ловится нижним клипом 400.0 и не ломает цикл.

// 0x68D134 - "идёт расстановка кандидата"; читателей нет.
static uint8 gCompetitionPlacing = 0;

// 0x66C6B0 - и порог расстояния до gAiActivityCenter, и лимит числа шагов
// "отодвинуть кандидата" (400 шагов по 4 м).
static const double gCompetitionRadius = 4e+02;

// Число участников: размер реестра плюс gCompetitionArrivals. Сравнения с
// квотами беззнаковые.
static uint32 CompetitionMemberCount() {
    return static_cast<uint32>(static_cast<int32>(gCompetitionPlayers.size()) + gCompetitionArrivals);
}

// 0x457450 / 0x4574C0 / 0x457530 - случайный кандидат в соревнование либо
// end():
//   A - как B, но кандидат отсеивается ещё и по нанимателю (mEmployer == образец);
//   B - базовый набор;
//   C - вместо VR/mFlags-хвоста: род записи 4, у кандидата есть заказ с теми же
//       точкой погрузки и городом назначения, что у главного игрока, и он ближе
//       400 м к кабине образца.

// 0x66C6A8 - радиус отбора кандидата у жребия C.
static const double gCompetitorPickRadius = 4e+02;

static PlayerIdNode** PickCompetitorA(PlayerIdNode** out, PlayerId ref, Ran3State* gen) {
    const AI_Player* const refAi = &*ref;
    const PlayerId found         = PickRandomIf(
        gPlayersPool.begin(), gPlayersPool.end(), [ref, refAi](const AI_Player& ai) {
            return ai.mThePool != ref && TruckClassMatches(refAi, &ai, &AnyNonTruckInCompetition) && IsCompetitionCandidateRecord(ai) && ai.mEmployer != ref && CandidateNotSpawned(ai);
        },
        *gen);
    *out = found.node();
    return out;
}
static PlayerIdNode** PickCompetitorB(PlayerIdNode** out, PlayerId ref, Ran3State* gen) {
    const AI_Player* const refAi = &*ref;
    const PlayerId found         = PickRandomIf(
        gPlayersPool.begin(), gPlayersPool.end(), [ref, refAi](const AI_Player& ai) {
            return ai.mThePool != ref && TruckClassMatches(refAi, &ai, &AnyNonTruckInCompetition) && IsCompetitionCandidateRecord(ai) && CandidateNotSpawned(ai);
        },
        *gen);
    *out = found.node();
    return out;
}
static PlayerIdNode** PickCompetitorC(PlayerIdNode** out, PlayerId ref, DeliveryOrder* order, Ran3State* gen) {
    AI_Player* const refAi = &*ref;
    const PlayerId found   = PickRandomIf(
        gPlayersPool.begin(), gPlayersPool.end(), [ref, refAi, order](AI_Player& ai) {
            if (ai.mThePool == ref) {
                return false;
            }
            if (!TruckClassMatches(refAi, &ai, &AnyNonTruckInCompetition)) {
                return false;
            }
            if (!IsCompetitionCandidateRecord(ai)) {
                return false;
            }
            if (ai.mActivity != AI_Player::kActivityDelivering) {
                return false;
            }
            const DeliveryOrder* const candOrder = GetAiPlayerVehData(&ai);
            if (!candOrder) {
                return false;
            }
            if (!candOrder->mPickupPos.Equals(order->mPickupPos)) {
                return false;
            }
            if (candOrder->mDestTownId != order->mDestTownId) {
                return false;
            }
            // Позиция кандидата: кабина при бите 0 mFlags, иначе кэш координат.
            const dVector3& candPos = (ai.mFlags & AI_Player::kFlagVrDriven) ? ai.mCabPos : ai.mPositionCoords;
            // NaN кандидата пропускает. Разности от кабины образца.
            return !(Distance(refAi->mCabPos, candPos) >= gCompetitorPickRadius);
        },
        *gen);
    *out = found.node();
    return out;
}

// 0x429A40 - доля главного игрока в рейтинге рынка больше 0.15. Без главного
// игрока читается сентинел пула.
static int MainPlayerShareAbove015() {
    return GetMainPlayer()->mRatingShare > 0.15;
}

// 0x442AC0 - кубики "вины" за груз: контрабанда, груз мафии, угнанный тягач.
// Мафиозный груз учитывается, только пока доля главного игрока выше 0.15.
// Число и порядок шагов gAiRan3 влияют на всю последующую случайность.
static void AccountForGuilt(PlayerId p) {
    static const char* const kName = "accountForGuilt(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai        = *p;
    uint8 mafiaCargo     = 0;
    uint8 hasSecondCargo = 0;
    int32 lastMark       = DeliveryOrder::kCoverNotRolled;

    for (DeliveryOrder& order : PlayerOrders(ai)) {
        const Merchandise& cargo = gMerchandises[static_cast<size_t>(order.mMerchId)];
        if (order.mMerch2Id != -1) {
            hasSecondCargo            = 1;
            const Merchandise& cargo2 = gMerchandises[static_cast<size_t>(order.mMerch2Id)];
            if ((cargo2.mFlags & Merchandise::kForMafia) != 0 && MainPlayerShareAbove015()) {
                mafiaCargo = 1;
            }
        }
        if ((cargo.mFlags & Merchandise::kForMafia) != 0 && MainPlayerShareAbove015()) {
            mafiaCargo = 1;
        }

        if (!hasSecondCargo) {
            if (mafiaCargo) {
                if (!(order.mReward >= 10000.0)) {
                    const uint32 roll = gAiRan3.Next() % 1000000u;
                    if (!(static_cast<double>(roll) >= 500000.0)) {
                        mafiaCargo = 0;
                    }
                } else {
                    const uint32 roll = gAiRan3.Next() % 1000000u;
                    if (!(static_cast<double>(roll) >= 200000.0)) {
                        mafiaCargo = 0;
                    }
                }
            }
        } else {
            const uint32 roll = gAiRan3.Next() % 1000000u;
            if (!(static_cast<double>(roll) >= 200000.0)) {
                mafiaCargo     = 0;
                hasSecondCargo = 0;
            } else if (mafiaCargo) {
                if (order.mMafiaCoverRoll == DeliveryOrder::kCoverNotRolled) {
                    // Выпавшее значение выбрасывается и всегда пишется kCoverBlown:
                    // ветка lastMark == kCoverHolds ниже не исполняется никогда.
                    gAiRan3.Next();
                    order.mMafiaCoverRoll = DeliveryOrder::kCoverBlown;
                }
                lastMark = order.mMafiaCoverRoll;
            }
        }
    }

    if (!hasSecondCargo) {
        ai.mGuilt.mHasContraband = 0;
    } else if (!mafiaCargo) {
        ai.mGuilt.mHasContraband = 1;
    } else if (lastMark == DeliveryOrder::kCoverHolds) {
        ai.mGuilt.mHasContraband = 0;
    } else {
        mafiaCargo               = 0;
        ai.mGuilt.mHasContraband = 1;
    }
    ai.mGuilt.mHasMafiaCargo = mafiaCargo ? 1 : 0;

    // PVEH не проверяется на null.
    if ((ai.mTractorOrders->mFlags & VehicleOrders::kFlagStolen) != 0) {
        const uint32 roll          = gAiRan3.Next() % 1000000u;
        ai.mGuilt.mIsTractorStolen = !(static_cast<double>(roll) >= 500000.0) ? 1 : 0;
    } else {
        ai.mGuilt.mIsTractorStolen = 0;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x442ED0 - пересчитать всё, что зависит от груза записи: кубики вины, текущее
// задание, флаг TOWN_AA, производные флаги, груз машины главного игрока,
// сглаженную ценность заказа mAvgOrderWorth и кубики засад.
void AccountForChangeInLoadState(PlayerId p) {
    static const char* const kName = "accountForChangeInLoadState(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AccountForGuilt(p);
    ResetPlayerCurrentTask(p);
    RefreshTownAAOrderFlag(p);
    RefreshPlayerFlags(p);
    if (IsLocalHuman(p)) {
        ApplyOrderCargoToVehicle();
    }
    achievements::OnLoadStateChanged(p);
    AI_Player& ai                    = *p;
    const DeliveryOrder* const order = GetPlayerIdVehData(p);
    if (order) {
        ai.mAvgOrderWorth = order->GetWorth(0.0, 1) * 0.2 + ai.mAvgOrderWorth * 0.8;
    } else {
        ai.mFlags &= ~(AI_Player::kFlagBribedToSlow | AI_Player::kFlagMafiaBribed);
    }
    markAmbushes();

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x445530 - конфисковать у записи все заказы: сумма неустоек списывается с
// кошелька (у главного игрока - с сообщением FORFEIT и баннером 6), заказы
// разрушаются, пересчитывается состояние загрузки.
void DropOrders(PlayerId p) {
    static const char* const kName = "dropOrders(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(p)) {
        AimsPlayerAssert(17977);
    }
    AI_Player& ai  = *p;
    double forfeit = 0.0;

    for (DeliveryOrder& order : PlayerOrders(ai)) {
        forfeit = order.GetForfeit() + forfeit;
    }

    // NaN и ноль сообщения не дают
    if (IsLocalHuman(p) && (forfeit < 0.0 || forfeit > 0.0)) {
        char text[128];
        FormatDataText(text, FindAiMessage("FORFEIT"), forfeit);
        ShowSomeMessageToPlayer(text);
        achievements::OnTripAborted(p);
        AddEventBannerAmount(forfeit);
        EventBanner(TaskMess::kBannerForfeit, nullptr);
    }
    ai.mMoney = ai.mMoney - forfeit;
    ClearPlayerOrders(&ai);
    ai.mGuilt.mHasContraband = 0;
    ai.mGuilt.mHasMafiaCargo = 0;
    AccountForChangeInLoadState(p);
    ScheduleBankruptcyCheck(p);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x425A70 - выдать кандидату копию заказа главного игрока: число упаковок
// урезано до того, что влезает в его технику по массе и объёму, награда -
// пропорционально.
static void CloneMainOrderToCompetitor(PlayerId cand, DeliveryOrder* order) {
    if (IsLocalHuman(cand)) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 8929, "Internal error 9012", gPoolFreeListsText, gPoolFreeListsText);
    }
    const Merchandise& cargo = gMerchandises[static_cast<size_t>(order->mMerchId)];
    const double unitWeight  = cargo.mUnitWeight;
    const double unitVolume  = cargo.mUnitVolume;
    double load              = 0.0;
    double volume            = 0.0;
    GetPlayerCargoCapacity(cand, &load, &volume);
    const double byWeight = load / unitWeight;
    const double byVolume = volume / unitVolume;

    std::vector<DeliveryOrder>* const orders = FindPlayerOrders(*cand);
    if (!orders) {
        return;
    }
    // при NaN берётся byWeight
    const double fit = !(byWeight >= byVolume) ? byWeight : byVolume;
    orders->push_back(*order);
    DeliveryOrder& clone = orders->back();
    clone.mQuantity      = fit;
    clone.mReward        = (order->mReward * fit) / order->mQuantity;
    AccountForChangeInLoadState(cand);
}

// 0x435D00 - продвинуть запись вдоль дороги на *d метров; продвижение может
// переписать *d.
void AdvancePlayer(PlayerId player, double* d) {
    static const char* const kName = "_advancePlayer(PlayerId player, double & d)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    PositionId pos = AdvancePositionForPlayer(player, player->mPosition, d, 1);
    (*player).UpdatePosition(&pos);
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x4780B0
void ReleaseRaceRecordByNode(PlayerId player) {
    ReleaseRaceRecord(&*player);
}

// 0x426020 - путь соревнования при пустом реестре и далёкой погрузке:
// кандидатов добирают до квоты, ставят на точку главного игрока и сдвигают вдоль
// дороги на slot*150 + (-10..+9) м, но не ближе 150 м.
static void ProvideCompetitionSpecial() {
    static const char* const kName = "provideCompetitionSpecial()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    const PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }
    AI_Player& mainAi = *mainPlayer;

    while (CompetitionMemberCount() < static_cast<uint32>(gCompetitionQuota)) {
        PlayerIdNode* candNode = nullptr;
        PlayerIdNode* pick     = *PickCompetitorA(&candNode, mainPlayer, &gAiRan3);
        if (pick == gPlayersPool.end().node()) {
            pick = *PickCompetitorB(&candNode, mainPlayer, &gAiRan3);
            if (pick == gPlayersPool.end().node()) {
                break;
            }
        }
        const PlayerId cand(pick);
        AI_Player& candAi = *cand;

        ClearPlayerOrders(&candAi);
        CloneMainOrderToCompetitor(cand, GetAiPlayerVehData(&mainAi));
        gCompetitionPlacing = 1;
        ResetPlayerRouteAndVr(cand, GetAiPlayerVehData(&mainAi)->mPickupPos);

        const AI_Town* const destTown =
            gTowns[static_cast<size_t>(GetAiPlayerVehData(&mainAi)->mDestTownId)];
        TraceToPosition(cand, PositionId(destTown->mUnloadNodeId), DsstData::kDestTravel);

        dVector3 mainXYZ = GetCoordinatesByPosIdD(mainAi.mPosition);
        SetPlayerPositionFree(cand, &mainXYZ);
        // Результат не нужен, остаётся только проверка позиции.
        GetCoordinatesByPosIdD(candAi.mPosition);

        // Номер слота относительно главного игрока; нулевой уводится в -1.
        int32 slot = gDword68D180 - static_cast<int32>(gCompetitionPlayers.size()) - gCompetitionArrivals;
        if (slot <= 0) {
            --slot;
        }
        const uint32 jitter = gAiRan3.Next() % 20u;
        double offset       = (static_cast<double>(jitter) + static_cast<double>(slot) * 150.0) - 10.0;
        // В первую ветку попадает только ordered -150 < offset < 0.
        if (offset > -150.0 && !(offset >= 0.0)) {
            offset = -150.0;
        } else if (!(offset >= 150.0) && offset > 0.0) {
            offset = 150.0;
        }
        AdvancePlayer(cand, &offset);

        MarkPlayerAsCompetitor(cand);
        candAi.mActivity = AI_Player::kActivityDelivering;
        ReleaseRaceRecordByNode(cand);
        RefreshPlayerFlags(cand);
        updateAdvancementRegular(&candAi, candAi.mPosition);
        gCompetitionPlacing = 0;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x425CE0 - "соревнованию нужен ещё участник либо точка погрузки достаточно
// далеко". Первый аргумент не читается.
static int CompetitionNeedsMoreOrFarEnough(AI_Player* /*ignored*/, const dVector3* p) {
    const uint32 count = CompetitionMemberCount();
    if (count < static_cast<uint32>(gDword68D180)) {
        return 1;
    }
    if (count >= static_cast<uint32>(gCompetitionQuota)) {
        return 0;
    }
    // NaN -> false.
    return Distance(gAiActivityCenter, *p) > gCompetitionRadius;
}

static const char* const kCompetitionJobName = "provideCompetitionRegular()";

// COMPL-маркер state-dump.
static void CompetitionJobComplete() {
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kCompetitionJobName);
}

// Хвост: раздать флажок каждому третьему участнику и закрыть state-dump.
static void CompetitionAssignFlagsAndComplete() {
    int32 i = 0;
    for (PlayerIdNode* node : gCompetitionPlayers) {
        PlayerId(node)->mChasesMainPlayer = static_cast<uint8>(i % 3 == 0);
        ++i;
    }
    CompetitionJobComplete();
}

void provideCompetitionRegular() {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kCompetitionJobName);

    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        CompetitionJobComplete();
        return;
    }
    // Род 5 - тот же код, что ставит MarkPlayerAsRacer: гейт отсекает и полицию,
    // и уже гоняющегося игрока.
    if (mainPlayer->mActivity == AI_Player::kActivityRacing) {
        CompetitionJobComplete();
        return;
    }
    AI_Player& mainAi = *mainPlayer;

    // Три гейта "заказ не годится" с общим хвостом.
    DeliveryOrder* const order = GetAiPlayerVehData(&mainAi);
    if (!order || order->mStatus != DeliveryOrder::kStatusTownOrder || (gMerchandises[static_cast<size_t>(order->mMerchId)].mFlags & Merchandise::kFuel) != 0) {
        ResetPlayerCurrentTask(mainPlayer);
        RefreshTownAAOrderFlag(mainPlayer);
        CompetitionJobComplete();
        return;
    }

    // Параметры соревнования разыгрываются, когда квота ещё нулевая
    if (gCompetitionQuota == 0) {
        RollNextCompetition();
    }

    if (CompetitionMemberCount() == 0) {
        // Реестр участников пуст - меряем маршрут до точки погрузки.
        double routeLen                  = 0.0;
        const PositionId playerPos       = mainAi.mPosition;
        DeliveryOrder* const pickupOrder = GetAiPlayerVehData(&mainAi);
        RouteLengthBetweenPositions(0, pickupOrder->mPickupPos, playerPos, &routeLen);
        // NaN и <= 1000 идут дальше, в цикл добора.
        if (routeLen > 1000.0) {
            ProvideCompetitionSpecial();
            CompetitionJobComplete();
            return;
        }
    }

    // Добор участников до квоты
    while (CompetitionMemberCount() < static_cast<uint32>(gCompetitionQuota)) {
        PlayerIdNode* recruitNode = nullptr;
        PlayerIdNode* const found =
            *PickCompetitorC(&recruitNode, mainPlayer, order, &gAiRan3);
        if (found == gPlayersPool.end().node()) {
            break;
        }
        const PlayerId recruit(found);
        MarkPlayerAsCompetitor(recruit);
        updateAdvancementRegular(&*recruit, recruit->mPosition);
    }

    // Гейт "есть место либо погрузка далеко"
    DeliveryOrder* const gateOrder = GetAiPlayerVehData(&mainAi);
    dVector3 pickupXYZ             = GetCoordinatesByPosIdD(gateOrder->mPickupPos);
    if (!CompetitionNeedsMoreOrFarEnough(&mainAi, &pickupXYZ)) {
        CompetitionAssignFlagsAndComplete();
        return;
    }
    if (!CompetitionNeedsMoreOrFarEnough(&mainAi, &pickupXYZ)) {
        CompetitionAssignFlagsAndComplete();
        return;
    }

    // Два селектора кандидата: сперва A, при неудаче B
    PlayerIdNode* candNode = nullptr;
    PlayerIdNode* pick     = *PickCompetitorA(&candNode, mainPlayer, &gAiRan3);
    if (pick == gPlayersPool.end().node()) {
        pick = *PickCompetitorB(&candNode, mainPlayer, &gAiRan3);
        if (pick == gPlayersPool.end().node()) {
            CompetitionAssignFlagsAndComplete();
            return;
        }
    }
    const PlayerId cand(pick);
    AI_Player& candAi = *cand;

    // Разгон выбранного кандидата
    ClearPlayerOrders(&candAi);
    DeliveryOrder* const cloneSrc = GetAiPlayerVehData(&mainAi);
    CloneMainOrderToCompetitor(cand, cloneSrc);

    gCompetitionPlacing = 1;

    DeliveryOrder* const routeOrder = GetAiPlayerVehData(&mainAi);
    ResetPlayerRouteAndVr(cand, routeOrder->mPickupPos);

    DeliveryOrder* const destOrder = GetAiPlayerVehData(&mainAi);
    const AI_Town* const destTown  = gTowns[static_cast<size_t>(destOrder->mDestTownId)];
    const int32 destNodeId         = destTown->mUnloadNodeId;
    PositionId destPos(destNodeId);
    TraceToPosition(cand, destPos, DsstData::kDestTravel);

    // Кандидат уже рядом с центром активности (dist < 400 или NaN)?
    if (!(Distance(gAiActivityCenter, GetCoordinatesByPosIdD(candAi.mPosition)) >= gCompetitionRadius)) {
        // Ширина решётки: по 400 м на слот, минус один слот.
        const double span = static_cast<double>(gDword68D180 * 400 - 400);
        double v          = span;
        // mRouteDistance перечитывается в ветке "span больше".
        if (span > GetAiPlayerVehData(&mainAi)->mRouteDistance * 0.33) {
            v = GetAiPlayerVehData(&mainAi)->mRouteDistance * 0.33;
        }
        // NaN-mRouteDistance превращается в 400.0.
        if (!(v >= 400.0)) {
            v = 400.0;
        } else if (v > 3000.0) {
            v = 3000.0;
        }

        double step;
        if (gDword68D180 > 1) {
            step = v / static_cast<double>(gDword68D180 - 1);
        } else {
            step = 20.0;
        }

        // Отодвинуть кандидата от центра активности: gCompetitionRadius здесь -
        // лимит числа шагов.
        for (int32 i = 0; static_cast<double>(i) < gCompetitionRadius; ++i) {
            // NaN цикл не ломает - открутятся все 400 витков.
            if (Distance(gAiActivityCenter, GetCoordinatesByPosIdD(candAi.mPosition)) > gCompetitionRadius) {
                break;
            }
            double advance = 4.0;
            AdvancePlayer(cand, &advance);
        }

        // Шаг gAiRan3 и случайный сдвиг вдоль решётки.
        const uint32 raw = gAiRan3.Next();
        // При step < 3.0 делитель равен нулю, и взятие остатка падает.
        const uint32 divisor = static_cast<uint32>(static_cast<int32>(step * (1.0 / 3.0)));
        const uint32 rem     = raw % divisor;
        // Размер реестра берётся до зачисления кандидата: новый участник
        // получает сдвиг по старому размеру.
        const uint32 placed = static_cast<uint32>(gCompetitionPlayers.size());
        double offset       = static_cast<double>(rem) + static_cast<double>(placed) * step;
        AdvancePlayer(cand, &offset);
    }

    // Финализация кандидата
    MarkPlayerAsCompetitor(cand);
    candAi.mActivity = AI_Player::kActivityDelivering;
    ReleaseRaceRecordByNode(cand);
    RefreshPlayerFlags(cand);
    updateAdvancementRegular(&candAi, candAi.mPosition);
    gCompetitionPlacing = 0;

    CompetitionAssignFlagsAndComplete();
}

// 0x484050 - показать строку на экране: переписать её в gScreenMessage и
// отдать в TaskMess состоянием 9. message не проверяется на null.
void DisplayScreenMessage(const char* message) {
    static const char* const kName = "displayScreenMessage(char const * message)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    gScreenMessage.clear();
    gScreenMessage.insert(gScreenMessage.end(), message, message + std::strlen(message) + 1);
    ShowTaskMessage(TaskMess::kMessText, gScreenMessage.data(), 0, 0);
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x68D1D8 - время последнего показа сообщения о месте; читателей нет.
static double gLastPlaceMessageTime = 0.0;

// 0x428130 - "вы N-й": в буфер сперва собирается ключ YOU_ARE_<N>, затем поверх
// него ложится найденный текст.
static void ShowYouArePlaceMessage(int32 place) {
    char src[128];
    gLastPlaceMessageTime = GetAiGameTime();
    std::sprintf(src, "YOU_ARE_%d", place);
    CopyString(src, FindAiMessage(src));
    DisplayScreenMessage(src);
}

// 0x42A090 - выбросить заказы с погибшим грузом (mIntegrity < 0.01 либо NaN),
// прибавив стоимость испорченной доли к *ioPenalty. После каждого удаления
// обход начинается заново.
static bool RemoveLostOrders(std::vector<DeliveryOrder>* orders, double* ioPenalty) {
    bool removed = false;
    for (size_t i = 0; i < orders->size();) {
        DeliveryOrder& order = (*orders)[i];
        // NaN тоже считается погибшим грузом
        if (!(order.mIntegrity >= 0.01)) {
            *ioPenalty = order.GetDamageCost() + *ioPenalty;
            orders->erase(orders->begin() + i);
            removed = true;
            i       = 0;
            continue;
        }
        ++i;
    }
    return removed;
}

// 0x446F90 - удар по игроку силой impact (больше 2.0): каждый заказ теряет долю
// груза (1 - field_40 груза) * impact * 0.02, зажатую в [0.01, 1]; погибшие
// заказы уходят в неустойку.
void HitPlayer(PlayerId player, double impact, int32) {
    static const char* const kName = "hitPlayer(PlayerId player, double impact, int )";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(18386);
    }
    if (impact > 2.0) {
        AI_Player& ai = *player;
        std::vector<DeliveryOrder> noOrders;
        std::vector<DeliveryOrder>* const found = FindPlayerOrders(ai);
        std::vector<DeliveryOrder>& orders      = found ? *found : noOrders;
        for (DeliveryOrder& order : orders) {
            const Merchandise& cargo = gMerchandises[static_cast<size_t>(order.mMerchId)];
            double loss              = (1.0 - cargo.mDurability) * impact * 0.02;
            if (loss > 1.0) {
                loss = 1.0;
            } else if (!(loss >= 0.01)) {
                loss = 0.0;
            }
            order.mIntegrity = (1.0 - loss) * order.mIntegrity;
            if (IsLocalHuman(player) && order.mIntegrity != 1.0) {
                const int32 percent =
                    static_cast<int32>(static_cast<int64>((1.0 - order.mIntegrity) * 100.0));
                char text[128];
                FormatDataText(text, FindAiMessage("X_DAMAGED"), static_cast<double>(percent));
                DisplayScreenMessage(text);
                achievements::OnCargoDamaged(player);
            }
        }

        const int32 soleCargo = orders.size() == 1 ? orders.front().mMerchId : -1;
        double penalty        = 0.0;
        if (RemoveLostOrders(&orders, &penalty)) {
            ai.mMoney = ai.mMoney - penalty;
            RefreshPlayerFlags(player);
            if (IsLocalHuman(player)) {
                ShowSomeMessageToPlayer(FindAiMessage("ORDER_LOST"));
                achievements::OnOrderLost(player, soleCargo);
                AccountForChangeInLoadState(player);
                char text[128];
                FormatDataText(text, FindAiMessage("FORFEIT"), penalty);
                ShowSomeMessageToPlayer(text);
                ApplyOrderCargoToVehicle();
                AddEventBannerAmount(penalty);
                EventBanner(TaskMess::kBannerOrderLost, nullptr);
            }
            ScheduleBankruptcyCheck(player);
            if (IsCompetitor(player) && !GetPlayerIdVehData(player)) {
                --gCompetitionQuota;
                DropPlayerFromCompetition(player);
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x68D135 - гейт всех сообщений vrPlayerMessage (назначение не установлено).
static uint8 gByte68D135 = 0;

// 0x4015A0. Для кода 1 - всегда 1.
int VrPlayerMessage(PlayerId player, int32 code, void* arg) {
    static const char* const kName = "vrPlayerMessage(PlayerId player, int __flags, void * x)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai = *player;
    int32 result  = 0;
    if (gByte68D135 || (code != kVrMsgRemove && (ai.mFlags & AI_Player::kFlagBeingKilled) != 0)) {
        // запись в процессе сноса - молчим
    } else if (code == kVrMsgSpawn) {
        if (ai.mIsVrRegistered) {
            PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 186, "Internal error 04721", gPoolFreeListsText, gPoolFreeListsText);
        } else {
            ai.mIsVrRegistered = 1;
            result             = gRacePlayerEventHandler(player.node(), kVrMsgSpawn, arg);
        }
    } else if (ai.mIsVrRegistered && !gCompetitionPlacing) {
        result = gRacePlayerEventHandler(player.node(), code, arg);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return result;
}

// 0x40A0C0 - главный игрок впереди записи other; *outDelta - разница
// продвижений. NaN даёт 0. Наличие главного игрока не проверяется: при пустом
// пуле читается поле сентинела.
static int32 IsMainPlayerAheadOf(PlayerId other, double* outDelta) {
    PlayerId mainPlayer = GetMainPlayer();
    const double d      = mainPlayer->mAdvancement - other->mAdvancement;
    *outDelta           = d;
    return d > 0.0 ? 1 : 0;
}

static const char* const kCalculateNewPlaceName =
    "calculateNewPlace(int & newPlace, double & mindelta)";
static const char* const kRecalculatePlaceName       = "recalculateCompetitionPlace()";
static const char* const kReportCompetitionStateName = "reportCompetitionState()";
static const char* const kUpdateAdvancementsName     = "updateAdvancementsRegular()";

// 0x428190 - сколько записей пула впереди главного игрока (это и есть место) и
// минимальный по модулю разрыв до записи.
static void CalculateNewPlace(int32* newPlace, double* mindelta) {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kCalculateNewPlaceName);

    *newPlace = 0;
    *mindelta = DBL_MAX;

    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        if (!IsCompetitor(p)) {
            continue;
        }
        double delta;
        if (!IsMainPlayerAheadOf(p, &delta)) {
            ++*newPlace;
        }
        // NaN не отравляет минимум, а сбрасывает его: на следующей итерации в
        // *mindelta безусловно ложится |delta| текущей записи.
        const double ad = std::fabs(delta);
        if (!(ad >= *mindelta)) {
            *mindelta = ad;
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kCalculateNewPlaceName);
}

// Четыре горизонтальных зонда вокруг игрока: +-12 вдоль его локальных x и y.
static const dVector3 kPlaceProbes[4] = {
    {-12.0, 0.0, 0.0},
    {12.0, 0.0, 0.0},
    {0.0, -12.0, 0.0},
    {0.0, 12.0, 0.0},
};

static void RecalculatePlaceComplete() {
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kRecalculatePlaceName);
}

// 0x428480 - место главного игрока (mCompetitionPlace) и размер соревнования
// (mCompetitionSize). При большом разрыве до ближайшей записи место
// пересчитывается и от четырёх зондов вокруг игрока.
static void RecalculateCompetitionPlace() {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kRecalculatePlaceName);

    int32 newPlace  = 0;
    double mindelta = DBL_MAX;
    CalculateNewPlace(&newPlace, &mindelta);

    // Выход при <= 12.0 либо NaN.
    if (!(mindelta > 12.0)) {
        RecalculatePlaceComplete();
        return;
    }

    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        RecalculatePlaceComplete();
        return;
    }
    AI_Player& mainAi = *mainPlayer;

    mainAi.mCompetitionSize = static_cast<int32>(gCompetitionPlayers.size()) + gCompetitionArrivals;
    const int32 place       = gCompetitionArrivals + newPlace;

    // Зонды - только в карьере и не для рода 5.
    if (gGameMode == kGameModeCareer && mainAi.mActivity != AI_Player::kActivityRacing) {
        dMatrix playerMat;
        playerMat.rows[0] = mainAi.mVrRight;
        playerMat.rows[1] = mainAi.mVrTop;
        playerMat.rows[2] = mainAi.mVrAt;
        playerMat.rows[3] = mainAi.mCabPos;

        for (int32 i = 0; i < 4; ++i) {
            dMatrix probe;
            probe.SetScaledIdentity(1.0);
            probe.rows[3] = kPlaceProbes[i];

            const dMatrix probeCopy = probe;
            dMatrix world;
            dMatrix::Mul(&world, &probeCopy, &playerMat);

            // Третий аргумент - мировая позиция зонда.
            PositionId pos = GetPositionIdEx(mainAi.mRoomId, &world.rows[3]);

            // Гейт "позиция пустая" - шесть полей без mHopIndex; NaN в mT
            // считается нулём.
            const bool positionEmpty = pos.mRoadId == -1 && pos.mNodeId == -1 && !(pos.mT < 0.0 || pos.mT > 0.0) && pos.mVectorId == 0 && pos.mSegmentId == 0 && pos.mDirFlags == 0;
            if (positionEmpty) {
                continue;
            }

            updateAdvancementRegular(&mainAi, pos);
            CalculateNewPlace(&newPlace, &mindelta);
            if (place > gCompetitionArrivals + newPlace) {
                // Исходная позиция игрока здесь не восстанавливается: продвижение
                // остаётся посчитанным от зонда.
                mainAi.mCompetitionPlace = gCompetitionArrivals + newPlace;
                RecalculatePlaceComplete();
                return;
            }
        }

        // Ни один зонд не улучшил место - вернуть продвижение к своей позиции.
        updateAdvancementRegular(&mainAi, mainAi.mPosition);
    }

    mainAi.mCompetitionPlace = place;
    RecalculatePlaceComplete();
}

static void ReportCompetitionStateComplete() {
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kReportCompetitionStateName);
}

// 0x428810 - пересчитать место главного игрока и при смене с прошлого показа
// вывести "вы N-й". Только при непустом реестре участников.
void reportCompetitionState() {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kReportCompetitionStateName);

    if (gCompetitionPlayers.empty()) {
        ReportCompetitionStateComplete();
        return;
    }

    RecalculateCompetitionPlace();

    // Результат не используется, но у CalculateNewPlace есть побочные эффекты
    // (RefreshPlayerFlags внутри).
    int32 newPlace  = 0;
    double mindelta = DBL_MAX;
    CalculateNewPlace(&newPlace, &mindelta);

    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer != gPlayersPool.end()) {
        AI_Player& mainAi = *mainPlayer;
        if (mainAi.mCompetitionPlace != mainAi.mAnnouncedPlace) {
            // Отметка "об этом месте уже сообщено" ставится до клампа.
            mainAi.mAnnouncedPlace = mainAi.mCompetitionPlace;
            int32 place            = mainAi.mCompetitionPlace;
            if (place >= 10) {
                place = 9;
            }
            if (place >= 0) {
                ShowYouArePlaceMessage(place);
            }
        }
    }

    ReportCompetitionStateComplete();
}

static void UpdateAdvancementsComplete() {
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kUpdateAdvancementsName);
}

// 0x428A00 - пересчитать продвижение главного игрока и всех записей пула с
// незакрытой работой; при скачке больше чем на 1.0 щёлкнуть
// mAdvancementJumpToggle.
void updateAdvancementsRegular() {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kUpdateAdvancementsName);

    if (gCompetitionPlayers.empty()) {
        UpdateAdvancementsComplete();
        return;
    }

    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        UpdateAdvancementsComplete();
        return;
    }
    if (mainPlayer->mActivity == AI_Player::kActivityRacing) {
        UpdateAdvancementsComplete();
        return;
    }

    updateAdvancementRegular(&*mainPlayer, mainPlayer->mPosition);

    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        if (!IsCompetitor(p)) {
            continue;
        }
        AI_Player& ai               = *p;
        const double oldAdvancement = ai.mAdvancement;
        updateAdvancementRegular(&ai, ai.mPosition);
        // NaN проходит мимо.
        if (std::fabs(ai.mAdvancement - oldAdvancement) > 1.0) {
            ai.mAdvancementJumpToggle = static_cast<uint8>(ai.mAdvancementJumpToggle == 0);
        }
    }

    UpdateAdvancementsComplete();
}

// Ставки торга с полицией и соперником; перемножаются в рантайме.
static const double kBribeShare         = 0.5;   // 0x66C768
static const double kPoliceCargoMarkup  = 2e+02; // 0x66C770
static const double kPoliceOrderMarkup  = 5e+02; // 0x66C778
static const double kOpponentBribeShare = 0.5;   // 0x66C790

// 0x4309C0 - штраф за контрабанду: mIllegalFineScale * 15000 по
// заказам со вторым грузом.
static double CalcIllegalCargoFine(PlayerId p) {
    double fine = 0.0;
    for (const DeliveryOrder& order : PlayerOrders(*p)) {
        if (order.mMerch2Id != -1) {
            fine = gMerchandises[static_cast<size_t>(order.mMerch2Id)].mIllegalFineScale * 15000.0 + fine;
        }
    }
    return fine;
}

// 0x4315A0 - везёт ли запись контрабанду.
static uint8 PlayerCarriesContraband(PlayerId p) {
    for (const DeliveryOrder& order : PlayerOrders(*p)) {
        if (order.mMerch2Id != -1) {
            return 1;
        }
    }
    return 0;
}

// 0x430AE0 - база взятки полиции: штраф за контрабанду плюс
// четыре полицейских накопителя, при угнанном тягаче - ещё и его стоимость.
static double CalcPoliceBribeBase(PlayerId p) {
    const double fine   = CalcIllegalCargoFine(p);
    const AI_Player& ai = *p;
    const double base   = fine + (ai.mGuilt.mBriberyFine + ai.mGuilt.mRedLightFine + ai.mGuilt.mSpeedingFine + ai.mGuilt.mPoliceCharge.mAmount);
    if (ai.mGuilt.mIsTractorStolen) {
        return GetPlayerTractorValue(p) + base;
    }
    return base;
}

// 0x474560 - бит 0 флагов VR-личности записи.
static int32 IsVrIdentityFlag0Set(AI_Player* ai) {
    if (ai->GetVrIdentity() && (ai->GetVrIdentity()->mFlags & 1) != 0) {
        return 1;
    }
    return 0;
}

// 0x4CD870 - суммарный износ машины VR-модуля: у заспавненной -
// виртуал 21, у выгруженной - снимок в дескрипторе.
double GetVrModuleTotalWear(int32 vrId) {
    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(vrId);
    if (!obj) {
        return 0.0;
    }
    if (obj->mSpawned) {
        return static_cast<Vehicle*>(obj->mSpawned)->GetTotalWear();
    }
    return static_cast<const VehicleStateRecord*>(obj->mPayload)->mTotalWear;
}

// Округление суммы вверх до шага 1/10/100 по её порядку.
static double RoundUpBribeSum(double sum) {
    int32 order = static_cast<int32>(std::log10(sum) - 0.302);
    if (order > 2) {
        order = 2;
    }
    int32 step = 1;
    for (; order > 0; --order) {
        step *= 10;
    }
    return static_cast<double>(static_cast<int32>((step + sum - 1.0) / step) * step);
}

// Прибавить слагаемое и округлить; дальше только при ordered > 0.
static bool AddBribeTerm(double* sum, double term) {
    *sum = RoundUpBribeSum(term + *sum);
    return *sum > 0.0;
}

static double PoliceBribeTerm(double base, double markup) {
    return (base - (markup + base) * (1.0 - kBribeShare)) / kBribeShare;
}

// Ценность текущего заказа (elapsed = mCompetitionPlace), без заказа - mAvgOrderWorth.
static double CurrentCargoWorth(PlayerId p) {
    const DeliveryOrder* const order = GetPlayerIdVehData(p);
    if (order) {
        return order->GetWorth(static_cast<double>(p->mCompetitionPlace), 1);
    }
    return p->mAvgOrderWorth;
}

// Прибавка награды текущего заказа за бонус; без заказа - noOrder.
static double OrderBonusDelta(PlayerId p, double noOrder) {
    const DeliveryOrder* const order = GetPlayerIdVehData(p);
    if (!order) {
        return noOrder;
    }
    const double withBonus = order->GetRewardWithBonus(0.0, 1);
    return withBonus - order->GetRewardWithBonus(1.0, 0);
}

static bool PlayerOrdersEmpty(AI_Player& ai) {
    return PlayerOrders(ai).empty();
}

static const char* const kQueryBribeSumName =
    "queryBribeSum(PlayerId giver, PlayerId taker, unsigned long int flags, double & sum)";

static int32 QueryBribeSumComplete(int32 code) {
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kQueryBribeSumName);
    return code;
}

// 0x431850 - сумма сделки giver -> taker по маске flags.
int queryBribeSum(PlayerId giver, PlayerId taker, uint32 flags, double* sum) {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kQueryBribeSumName);

    if (IsPlayerIdInvalid(giver)) {
        AimsPlayerAssert(12906);
    }
    if (IsPlayerIdInvalid(taker)) {
        AimsPlayerAssert(12907);
    }

    AI_Player& g = *giver;
    AI_Player& t = *taker;
    *sum         = 0.0;

    switch (t.mRole) {
        case kRolePolice:
            if (flags & kBribePoliceCharges) {
                const DeliveryOrder* const order = GetPlayerIdVehData(giver);
                double base                      = CalcPoliceBribeBase(giver);
                if (PlayerCarriesContraband(giver)) {
                    base = order->GetWorth(static_cast<double>(g.mCompetitionPlace), 1) + base;
                }
                if (!AddBribeTerm(sum, PoliceBribeTerm(base, kPoliceCargoMarkup))) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
            }
            if (flags & kBribePoliceMafiaCharges) {
                const double worth = CurrentCargoWorth(giver) + g.mGuilt.mMafiaDebt.mAmount;
                if (!AddBribeTerm(sum, PoliceBribeTerm(worth, kPoliceOrderMarkup))) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
            }
            if (flags & kBribeAttackLeader) {
                if (PlayerOrdersEmpty(g) || gCompetitionPlayers.empty()) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
                if (!AddBribeTerm(sum, PoliceBribeTerm(OrderBonusDelta(giver, 200.0), kPoliceOrderMarkup))) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
            }
            return QueryBribeSumComplete(IsVrIdentityFlag0Set(&t) ? kBribeResultOk : kBribeResultRefused);

        case kRoleMafia: {
            if (flags & kBribeMafiaProtection) {
                const double worth = CurrentCargoWorth(giver) + g.mGuilt.mMafiaDebt.mAmount;
                if (!AddBribeTerm(sum, worth * kDealerDeliveryChance)) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
            }
            if (flags & kBribeAttackLeader) {
                if (PlayerOrdersEmpty(g) || gCompetitionPlayers.empty()) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
                if (!AddBribeTerm(sum, OrderBonusDelta(giver, 200.0) * kDealerDeliveryChance)) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
            }
            return QueryBribeSumComplete(kBribeResultOk);
        }

        case kRoleTrucker: { // соперник
            if (flags & kBribeRivalDropOrders) {
                if (!IsCompetitor(taker) || PlayerOrdersEmpty(t) || PlayerOrdersEmpty(g)) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
                if (!AddBribeTerm(sum, OrderBonusDelta(giver, 200.0) * kOpponentBribeShare)) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
            }
            if (flags & kBribeRivalSlowDown) {
                if (!IsCompetitor(taker) || PlayerOrdersEmpty(g)) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
                double delta = OrderBonusDelta(giver, 1200.0);
                // ноль и NaN заменяются
                if (!(delta < 0.0 || delta > 0.0)) {
                    delta = 1200.0;
                }
                // Здесь округляется прежняя сумма, а прибавка - уже нет.
                *sum = delta * kOpponentBribeShare + RoundUpBribeSum(*sum);
                if (!(*sum > 0.0)) {
                    return QueryBribeSumComplete(kBribeResultImpossible);
                }
            }
            const double roll = static_cast<double>(gAiRan3.Next() % 1000000u);
            if (!(kOpponentBribeShare * kOneMillion > roll)) {
                return QueryBribeSumComplete(kBribeResultRefused);
            }
        }
            [[fallthrough]];
        case kRoleTraffic:
        case kRoleGhost:
        case kRoleDealer: { // сосед
            if (!(flags & kBribePaidAssistance)) {
                return QueryBribeSumComplete(kBribeResultOk);
            }
            const double wear = g.mVrId == -1 ? 0.0 : GetVrModuleTotalWear(g.mVrId);
            *sum              = RoundUpBribeSum(wear * 5000.0 + *sum + 500.0);
            if (!(*sum > 0.0)) {
                return QueryBribeSumComplete(kBribeResultImpossible);
            }
            if (PlayerSex(t) == VrIdentityEntry::kSexFemale || IsCompetitor(taker)) {
                return QueryBribeSumComplete(kBribeResultRefused);
            }
            const double refuse = PlayerSex(g) == VrIdentityEntry::kSexFemale ? 200000.0 : 500000.0;
            const double roll   = static_cast<double>(gAiRan3.Next() % 1000000u);
            if (!(roll >= refuse)) {
                return QueryBribeSumComplete(kBribeResultRefused);
            }
            return QueryBribeSumComplete(kBribeResultOk);
        }

        default:
            return QueryBribeSumComplete(kBribeResultImpossible);
    }
}

// Третья ставка штрафа полиции (флаг 4).
static const double kPoliceRivalMarkup = 3e+02; // 0x66C780

// 0x432FB0 - одноразовый job: через 2 с отказавшего во взятке игрока ведут
// под суд (cleanBeforeLaw).
class FineForBribingJob : public PeriodicJob {
public:
    PlayerIdNode* mPlayer; // сырой указатель на узел

    explicit FineForBribingJob(PlayerIdNode* player)
        : PeriodicJob(nullptr, 2.0, "FineForBribing") {
        mFlags |= kFlagOneShot;
        mNextTime = GetAiGameTime() + 2.0;
        mPlayer   = player;
    }

    void Run() override;
};

// 0x445D00 - одноразовый job: через 8 с показать баннер 6 с неустойкой,
// списанной мафией.
class MafiaForfeitJob : public PeriodicJob {
public:
    PlayerIdNode* mPlayer; // пишется, но Run его не читает
    double mForfeit;

    MafiaForfeitJob(PlayerIdNode* player, double forfeit)
        : PeriodicJob(nullptr, 8.0, "Forfeit") {
        mFlags |= kFlagOneShot;
        mNextTime = GetAiGameTime() + 8.0;
        mPlayer   = player;
        mForfeit  = forfeit;
    }

    void Run() override;
};

void FineForBribingJob::Run() {
    const PlayerId p(mPlayer);
    if (IsPlayerIdInvalid(p)) {
        return;
    }
    cleanBeforeLaw(p);
}

void MafiaForfeitJob::Run() {
    AddEventBannerAmount(mForfeit);
    EventBanner(TaskMess::kBannerForfeit, nullptr);
}

// 0x472740 - снять "полицейскую" часть GILT.
static void ClearPoliceGuilt(AI_Player& ai) {
    ai.mGuilt.mHasContraband               = 0;
    ai.mGuilt.mPoliceCharge.mAmount        = 0.0;
    ai.mGuilt.mPoliceCharge.mViolationMask = 0;
    ai.mGuilt.mSpeedingFine                = 0.0;
    ai.mGuilt.mRedLightFine                = 0.0;
    ai.mGuilt.mBriberyFine                 = 0.0;
    ai.mGuilt.mIsTractorStolen             = 0;
}

// 0x472770 - снять "мафиозную" часть GILT.
static void ClearMafiaGuilt(AI_Player& ai) {
    ai.mGuilt.mHasMafiaCargo            = 0;
    ai.mGuilt.mMafiaDebt.mAmount        = 0.0;
    ai.mGuilt.mMafiaDebt.mViolationMask = 0;
}

// 0x431680 - последний после сортировки копии реестра соревнования; пустой
// реестр - end() пула. Компаратор - "не равны" (ноль и NaN дают false), а не
// "меньше": порядок сортировки не определён, и последний - не обязательно лидер.
static PlayerId GetCompetitionLeader() {
    if (gCompetitionPlayers.empty()) {
        return gPlayersPool.end();
    }
    std::vector<PlayerIdNode*> copy(gCompetitionPlayers);
    rsort(copy.data(), copy.data() + copy.size(), [](PlayerIdNode* a, PlayerIdNode* b) {
        const double d = PlayerId(a)->mAdvancement - PlayerId(b)->mAdvancement;
        return d < 0.0 || d > 0.0;
    });
    return PlayerId(copy.back());
}

static const char* const kOfferBribeName = "offerBribe(PlayerId giver, PlayerId taker, unsigned long int flags)";

static int32 OfferBribeComplete(int32 code) {
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kOfferBribeName);
    return code;
}

// 0x4327C0 - провести сделку giver -> taker по маске flags.
int offerBribe(PlayerId giver, PlayerId taker, uint32 flags) {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kOfferBribeName);

    if (IsPlayerIdInvalid(giver)) {
        AimsPlayerAssert(13092);
    }
    if (IsPlayerIdInvalid(taker)) {
        AimsPlayerAssert(13093);
    }

    double sum = 0.0;
    if (queryBribeSum(giver, taker, flags, &sum) == kBribeResultImpossible) {
        return OfferBribeComplete(kBribeResultImpossible);
    }
    const uint8 takerBusy = IsCompetitor(taker);

    AI_Player& g = *giver;
    AI_Player& t = *taker;
    switch (t.mRole) {
        case kRolePolice:
            if (!IsVrIdentityFlag0Set(&t)) {
                // Отказ: штраф копится в GILT, суд - через 2 с.
                double fine = 0.0;
                if (flags & kBribePoliceCharges) {
                    fine = kPoliceCargoMarkup;
                }
                if (flags & kBribePoliceMafiaCharges) {
                    fine = fine + kPoliceOrderMarkup;
                }
                if (flags & kBribeAttackLeader) {
                    fine = fine + kPoliceRivalMarkup;
                }
                g.mGuilt.mBriberyFine = fine + g.mGuilt.mBriberyFine;
                gJobScheduler.Add(new FineForBribingJob(giver.node()));
                return OfferBribeComplete(kBribeResultRefused);
            }
            g.mMoney = g.mMoney - sum;
            ScheduleBankruptcyCheck(giver);
            if (flags & kBribePoliceCharges) {
                ClearPoliceGuilt(g);
                hidePoliceAmbushes();
                RefreshPlayerFlags(giver);
                g.mFlags |= AI_Player::kFlagPoliceBribed;
            }
            if (flags & kBribePoliceMafiaCharges) {
                ClearMafiaGuilt(g);
                RefreshPlayerFlags(giver);
                g.mFlags |= AI_Player::kFlagMafiaBribed;
            }
            if (flags & kBribeAttackLeader) {
                CopsOnHim(GetCompetitionLeader());
            }
            return OfferBribeComplete(kBribeResultOk);

        case kRoleMafia: {
            g.mMoney = g.mMoney - sum;
            ScheduleBankruptcyCheck(giver);
            const double roll = static_cast<double>(gAiRan3.Next() % 1000000u);
            // деньги взяты, но сделка сорвалась
            if (!(kDealerDeliveryChance * kOneMillion > roll)) {
                return OfferBribeComplete(kBribeResultCheated);
            }
            if (flags & kBribeMafiaProtection) {
                g.mFlags |= AI_Player::kFlagMafiaBribed;
            }
            if (flags & kBribeAttackLeader) {
                MafiaOnHim(GetCompetitionLeader());
            }
            achievements::OnBribePaid(giver, taker, flags);
            return OfferBribeComplete(kBribeResultOk);
        }

        case kRoleTrucker: // соперник
            g.mMoney = g.mMoney - sum;
            ScheduleBankruptcyCheck(giver);
            if (flags & kBribeRivalSlowDown) {
                t.mFlags |= AI_Player::kFlagBribedToSlow;
            }
            if (flags & kBribeRivalDropOrders) {
                DropOrders(taker);
                if (takerBusy) {
                    --gCompetitionQuota;
                    DropPlayerFromCompetition(taker);
                }
            }
            return OfferBribeComplete(kBribeResultOk);

        case kRoleTraffic:
        case kRoleGhost:
        case kRoleDealer: // сосед
            if (!(flags & kBribePaidAssistance)) {
                return OfferBribeComplete(kBribeResultOk);
            }
            if (PlayerSex(t) == VrIdentityEntry::kSexFemale || IsCompetitor(taker)) {
                return OfferBribeComplete(kBribeResultRefused);
            }
            return OfferBribeComplete(kBribeResultOk);

        default:
            return OfferBribeComplete(kBribeResultRefused);
    }
}

// 0x445820 - снести заказы записи без неустойки и сообщений.
static void DropOrdersSilently(PlayerId p) {
    static const char* const kName = "__dropOrders(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (IsPlayerIdInvalid(p)) {
        AimsPlayerAssert(18042);
    }
    ClearPlayerOrders(&*p);
    p->mGuilt.mHasContraband = 0;
    p->mGuilt.mHasMafiaCargo = 0;
    AccountForChangeInLoadState(p);
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x4459B0 - нападение мафии: если неустойки груза больше долга
// mMafiaDebt - груз отбирают (баннер 21, через 8 с баннер 6 с суммой), иначе
// долг списывается с кошелька (баннер 20). Затем долг гасится.
int mafiaAttack(PlayerId p) {
    static const char* const kName = "mafiaAttack(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (IsPlayerIdInvalid(p)) {
        AimsPlayerAssert(18054);
    }
    hideMafiaAmbushes();

    AI_Player& ai     = *p;
    double forfeit    = 0.0;
    const double debt = ai.mGuilt.mMafiaDebt.mAmount;
    for (DeliveryOrder& order : PlayerOrders(ai)) {
        forfeit = order.GetForfeit() + forfeit;
    }

    if (forfeit > debt) {
        DropOrdersSilently(p);
        EventBanner(TaskMess::kBannerMafiaForfeit, nullptr);
        gJobScheduler.Add(new MafiaForfeitJob(p.node(), forfeit));
    } else {
        AddEventBannerAmount(ai.mGuilt.mMafiaDebt.mAmount);
        EventBanner(TaskMess::kBannerMafiaDebtPaid, nullptr);
        ai.mMoney = ai.mMoney - ai.mGuilt.mMafiaDebt.mAmount;
    }
    ai.mGuilt.mMafiaDebt.mAmount        = 0.0;
    ai.mGuilt.mMafiaDebt.mViolationMask = 0;
    RefreshPlayerFlags(p);
    ScheduleBankruptcyCheck(p);
    ClearPlayerFromMafia(p);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return 0;
}

// 0x4451F0 - снять заказы с контрабандой (mMerch2Id != -1), главному игроку -
// LOAD_SEIZED на каждый.
static void CancelIllegalOrders(PlayerId p) {
    static const char* const kName = "cancelIllegalOrders(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (IsPlayerIdInvalid(p)) {
        AimsPlayerAssert(17948);
    }

    AI_Player& ai = *p;
    if (std::vector<DeliveryOrder>* const orders = FindPlayerOrders(ai)) {
        for (size_t i = 0; i < orders->size();) {
            if ((*orders)[i].mMerch2Id == -1) {
                ++i;
                continue;
            }
            orders->erase(orders->begin() + i);
            if (IsLocalHuman(p)) {
                ShowSomeMessageToPlayer(FindAiMessage("LOAD_SEIZED"));
                achievements::OnTripAborted(p);
            }
        }
    }

    ai.mGuilt.mHasContraband = 0;
    ResetPlayerCurrentTask(p);
    RefreshTownAAOrderFlag(p);
    RefreshPlayerFlags(p);
    ApplyOrderCargoToVehicle();

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Снять запись рода 0x100/0x101 с учёта: витрина mOwnerRecord либо счётчики
// наёмных.
static void ReleaseSaleOrHireCounters(PlayerId p) {
    AI_Player& ai = *p;
    if (ai.mActivity == AI_Player::kActivityOnSale) {
        --ai.mOwnerRecord->mOnSale;
        if (IsPlayerSpeedHidden(p)) {
            --ai.mOwnerRecord->mTotal;
        }
    }
    if (ai.mActivity == AI_Player::kActivityForHire) {
        --gRentedVehicleCount;
        if (IsPlayerSpeedHidden(p)) {
            --gRacerCount;
        }
    }
}

// Освободить точку парковки записи, если она её занимает.
static void ReleaseParkingPoint(AI_Player& ai) {
    const ParkingId parkId = ai.mParkingId;
    if (parkId == -1) {
        return;
    }
    ParkingPoint* const point = FindParkingPoint(parkId, ai.mParkingPointId);
    ai.mParkingId             = ParkingId(-1);
    if (!point) {
        return;
    }
    point->mPlayer = gPlayersPool.end();
    point->mFlags &= ~(ParkingPoint::kFlagForSale | ParkingPoint::kFlagForHire);
    --gParkings[parkId]->mOccupiedCount;
}

// 0x419D70 - снять дилера (род 9) с витрины. Возврат (0) не читается.
static void CancelSellingDealer(PlayerId p) {
    static const char* const kName = "cancelSellingDealer(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    AI_Player& ai = *p;
    if (ai.mRole != kRoleDealer) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    ReleaseSaleOrHireCounters(p);
    ai.mActivity = AI_Player::kActivityIdle;
    ai.mFlags &= ~(AI_Player::kFlagForSale | AI_Player::kFlagForHire);
    ReleaseParkingPoint(ai);
    ai.mOwnerRecord = nullptr;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x4199D0 - отменить продажу или наём записи не-дилера: снять с учёта,
// сбросить маршрут, освободить точку парковки и дать новую работу (у главного
// игрока - только сброс целей). Возврат (0) не читается.
void CancelSellingOrHiring(PlayerId p) {
    static const char* const kName = "cancelSellingOrHiring(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    AI_Player& ai = *p;
    if (ai.mRole == kRoleDealer) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    ReleaseSaleOrHireCounters(p);
    ai.mHops.clear();
    ai.mNeedsFullMpState = 1;
    ai.mActivity         = AI_Player::kActivityIdle;
    ai.mFlags &= ~(AI_Player::kFlagForSale | AI_Player::kFlagForHire);
    ReleaseRaceRecordByNode(p);
    ReleaseParkingPoint(ai);
    ai.mOwnerRecord = nullptr;

    if (ai.mRole == kRoleHuman) {
        ai.mHops.clear();
        ai.mNeedsFullMpState = 1;
        ai.mDests.clear();
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    // Координаты нужны только последней ветке.
    const dVector3 coords = GetCoordinatesByPosIdD(ai.mPosition);
    if (GetAiPlayerVehData(&ai)) {
        TraceToOwnOrderTown(p);
        ai.mActivity = AI_Player::kActivityDelivering;
    } else if (ai.mRole == kRoleTrucker) {
        SendForClosestOrder(p);
    } else {
        RetraceToRandomNode(p, GetNearestNodeId(&coords));
    }
    StopPlayerFor(p, 20.0);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x68A9B0 - общий текст штрафов для баннеров 14/15, 0x77E560 - строка одного
// штрафа, 0x68CDCC - буфер строки сообщения с переводом строки.
static char gFineMessage[4096]  = {};
static char gFineLine[256]      = {};
static char gAiMessageLine[260] = {};

// 0x40E5F0 - сообщение по ключу с переводом строки в общем буфере.
static char* AiMessageLine(const char* key) {
    std::strncpy(gAiMessageLine, FindAiMessage(key), 0x100);
    std::strncat(gAiMessageLine, "\n", 0x100);
    return gAiMessageLine;
}

// 0x430B40 - число ненулевых статей штрафа.
// Статьи-double считаются при ordered > 0.
static int32 CountFineItems(const AI_Player& ai) {
    int32 count = ai.mGuilt.mHasContraband ? 1 : 0;
    if (ai.mGuilt.mPoliceCharge.mAmount > 0.0) {
        ++count;
    }
    if (ai.mGuilt.mSpeedingFine > 0.0) {
        ++count;
    }
    if (ai.mGuilt.mRedLightFine > 0.0) {
        ++count;
    }
    if (ai.mGuilt.mBriberyFine > 0.0) {
        ++count;
    }
    if (ai.mGuilt.mIsTractorStolen) {
        ++count;
    }
    return count;
}

// 0x430BA0 - текст нарушения по битам mPoliceCharge.mViolationMask. Каждое
// нарушение затирает предыдущее, остаётся последнее из взведённых; у
// NEGLIGENCE нет перевода строки.
static void FillViolationText(const AI_Player& ai, char* out) {
    if (ai.mGuilt.mPoliceCharge.mViolationMask & GuiltCharge::kViolationWrongSide) {
        std::strcpy(out, AiMessageLine("VIOLATION_WRONG_SIDE"));
    }
    if (ai.mGuilt.mPoliceCharge.mViolationMask & GuiltCharge::kViolationReverseGear) {
        std::strcpy(out, AiMessageLine("VIOLATION_REVERSE_GEAR"));
    }
    if (ai.mGuilt.mPoliceCharge.mViolationMask & GuiltCharge::kViolationIllegalParking) {
        std::strcpy(out, AiMessageLine("VIOLATION_ILLEGAL_PARKING"));
    }
    if (ai.mGuilt.mPoliceCharge.mViolationMask & GuiltCharge::kViolationCrossingFullLine) {
        std::strcpy(out, AiMessageLine("VIOLATION_CROSSING_FULL_LINE"));
    }
    if (ai.mGuilt.mPoliceCharge.mViolationMask & GuiltCharge::kViolationChangingLane) {
        std::strcpy(out, AiMessageLine("VIOLATION_CHANGING_LANE"));
    }
    if (ai.mGuilt.mPoliceCharge.mViolationMask & GuiltCharge::kViolationNegligence) {
        std::strcpy(out, FindAiMessage("VIOLATION_NEGLIGENCE"));
    }
}

// Строка одного штрафа в общий текст.
static void AppendFineLine(const char* key, double amount) {
    FormatDataText(gFineLine, FindAiMessage(key), amount);
    std::strncat(gFineLine, "\n", 0x100);
    std::strcat(gFineMessage, gFineLine);
}

// 0x430CE0 - арест: при одной статье штрафа - свой баннер на статью,
// при нескольких - общий баннер 15 со списком; сумма списывается с кошелька,
// нелегальные заказы снимаются, GILT и розыск сбрасываются.
void cleanBeforeLaw(PlayerId player) {
    static const char* const kName = "cleanBeforeLaw(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(12684);
    }

    AI_Player& ai     = *player;
    const int32 items = CountFineItems(ai);
    if (items == 0) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    gFineMessage[0] = 0;
    double total    = 0.0;
    if (ai.mGuilt.mHasContraband) {
        const double fine = CalcIllegalCargoFine(player);
        total             = fine;
        if (items == 1) {
            AddEventBannerAmount(total);
            EventBanner(TaskMess::kBannerIllegalCargoFine, nullptr);
        } else {
            AppendFineLine("FINE_IM", fine);
        }
    }
    if (ai.mGuilt.mPoliceCharge.mAmount > 0.0) {
        const double fine = ai.mGuilt.mPoliceCharge.mAmount;
        total             = fine + total;
        if (items == 1) {
            AddEventBannerAmount(total);
            FillViolationText(ai, gFineMessage);
            EventBanner(TaskMess::kBannerAccidentFine, gFineMessage);
        } else {
            AppendFineLine("FINE_ACCIDENT", fine);
        }
    }
    if (ai.mGuilt.mSpeedingFine > 0.0) {
        const double fine = ai.mGuilt.mSpeedingFine;
        total             = fine + total;
        if (items == 1) {
            AddEventBannerAmount(total);
            EventBanner(TaskMess::kBannerSpeedingFine, nullptr);
        } else {
            AppendFineLine("FINE_SPEEDING", fine);
        }
    }
    if (ai.mGuilt.mRedLightFine > 0.0) {
        const double fine = ai.mGuilt.mRedLightFine;
        total             = fine + total;
        if (items == 1) {
            AddEventBannerAmount(total);
            EventBanner(TaskMess::kBannerRedLightFine, nullptr);
        } else {
            AppendFineLine("FINE_RED_LIGHT", fine);
        }
    }
    if (ai.mGuilt.mBriberyFine > 0.0) {
        const double fine = ai.mGuilt.mBriberyFine;
        total             = fine + total;
        if (items == 1) {
            AddEventBannerAmount(total);
            EventBanner(TaskMess::kBannerBriberyFine, nullptr);
        } else {
            AppendFineLine("FINE_BRIBERY", fine);
        }
    }

    if (ai.mGuilt.mIsTractorStolen) {
        // Угнанный тягач: штраф 0.8 его цены, бит угона в блоке техники снят.
        double stolen            = 0.0;
        VehicleOrders* const veh = ai.mTractorOrders;
        if (veh && veh->mId != VehicleId()) {
            stolen = gEVehicles[veh->mId]->mPrice * 0.8;
            veh->mFlags &= ~VehicleOrders::kFlagStolen;
            total = stolen + total;
        }
        if (items == 1) {
            AddEventBannerAmount(total);
            EventBanner(TaskMess::kBannerStolenTractorFine, nullptr);
        } else {
            AppendFineLine("FINE_STOLEN", stolen);
        }
    }
    if (items > 1) {
        AddEventBannerAmount(total);
        EventBanner(TaskMess::kBannerFineList, gFineMessage);
    }

    // ноль и NaN не списываются
    if (total < 0.0 || total > 0.0) {
        ai.mMoney = ai.mMoney - total;
    }
    CancelIllegalOrders(player);
    ClearPoliceGuilt(ai);
    hidePoliceAmbushes();
    ResetPlayerCurrentTask(player);
    ClearPlayerFromCops(player);
    RefreshTownAAOrderFlag(player);
    RefreshPlayerFlags(player);
    ScheduleBankruptcyCheck(player);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x446730 - вычеркнуть player из точек маршрута всех заказов техники.
static void ClearPlayerId(VehicleOrders* veh, PlayerId player) {
    static const char* const kName = "clearPlayerId(VehicleInstance * vehicle, PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (veh) {
        for (DeliveryOrder& order : veh->mOrders) {
            std::vector<Waypoint>& points = order.mWaypoints;
            auto it                       = points.begin();
            while (it != points.end() && it->mPlayer != player) {
                ++it;
            }
            if (it != points.end()) {
                points.erase(it);
            }
        }
    }
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x422620 - снять запись со счётчиков спавна. Счётчик техники здесь растёт,
// как при регистрации, а не убывает.
static void UnregisterPlayerCounters(PlayerId p) {
    VehicleOrders* const veh = p->mTractorOrders;
    if (veh) {
        if (EVehicle* const rec = FindEVehicle(veh->mId)) {
            ++rec->mSpawnCount;
        }
    }
    if (static_cast<uint32>(p->mRole) < gSpawnCounts.size()) {
        --gSpawnCounts[p->mRole];
    }
}

// 0x446910 - полный снос записи игрока: флаг 0x40000 (защита от
// повторного входа), сообщение 7, отмена продаж/найма, снятие с соревнования и
// гонки, вычёркивание из маршрутов чужих заказов и презентов, отпуск засад,
// увольнение (своё или всех работников), освобождение VR-слота и узла пула.
static void KillPlayer(PlayerId p) {
    static const char* const kName = "killPlayer(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (IsPlayerIdInvalid(p)) {
        AimsPlayerAssert(18237);
    }
    AI_Player& ai = *p;
    if (ai.mFlags & AI_Player::kFlagBeingKilled) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }
    ai.mFlags |= AI_Player::kFlagBeingKilled;
    VrPlayerMessage(p, kVrMsgRemove, nullptr);
    CancelSellingOrHiring(p);
    CancelSellingDealer(p);
    if (IsCompetitor(p)) {
        --gCompetitionQuota;
    }
    DropPlayerFromCompetition(p);
    DropPlayerFromRace(p);

    for (PlayerId q = gPlayersPool.begin(); q != gPlayersPool.end(); ++q) {
        AI_Player* const other = &*q;
        if (!other) {
            continue;
        }
        ClearPlayerId(q->mTractorOrders, p);
        ClearPlayerId(q->mTrailerOrders, p);
    }
    for (Present* const present : gPresents) {
        ClearPlayerId(present->mOrders, p);
    }
    for (AI_Ambush* const amb : gAmbushes) {
        if (amb->mPlayer == p) {
            amb->mPlayer     = gPlayersPool.end();
            amb->mPlayerName = std::vector<char>();
        }
    }

    if (ai.mEmployer != gPlayersPool.end()) {
        FirePlayer(ai.mEmployer, p, kFireKeepTractorValue);
    } else {
        while (!ai.mCrew.empty()) {
            FirePlayer(p, ai.mCrew.back().mPlayer, 0);
        }
    }
    if (IsLocalHuman(p)) {
        gMainPlayerCache = gPlayersPool.end();
    }
    ai.RefVrSlot(-1);
    UnregisterPlayerCounters(p);
    gPlayersPool.erase(p);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}
