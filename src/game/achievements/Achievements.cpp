#include "game/achievements/Achievements.h"

#include "game/ai/Player.h"
#include "game/economy/Merchandise.h"
#include "game/road/RoadGlobals.h"
#include "game/road/dNode.h"
#include "game/scheme/SchemeSymbol.h"
#include "game/tasks/TaskMess.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/Trailer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/tech/TechData.h"
#include "input/InputManager.h"
#include "platform/steam/Steam.h"
#include "ui/menu/MenuControls.h"

#include <cmath>

namespace achievements {
namespace {

// Идентификаторы и статистики заведены в Steamworks приложения 4487840
const steam::StatThreshold kPickupThresholds[] = {
    {1, "ACH_PICKUP_FIRST"},
    {10, "ACH_PICKUP_10"},
    {50, "ACH_PICKUP_50"},
    {100, "ACH_PICKUP_100"},
};
const steam::StatThreshold kDeliveryThresholds[] = {
    {1, "ACH_DELIVER_FIRST"},
    {10, "ACH_DELIVER_10"},
    {50, "ACH_DELIVER_50"},
    {100, "ACH_DELIVER_100"},
};
const steam::StatThreshold kEarnedThresholds[] = {
    {50000, "ACH_CASH_50K"},
    {250000, "ACH_CASH_250K"},
    {500000, "ACH_CASH_500K"},
    {1000000, "ACH_CASH_1M"},
};
constexpr const char* kStatPickups     = "stat_pickups";
constexpr const char* kStatDeliveries  = "stat_deliveries";
constexpr const char* kStatTotalEarned = "stat_total_earned";
constexpr const char* kStatPeakCash    = "stat_peak_cash";

constexpr double kStartMoneyTolerance = 0.01;
constexpr int32 kMaxCash              = 100000;
constexpr int32 kPerfectIntegrity     = 100;
// Пороги разовой выручки больше чисел в именах достижений
constexpr int32 kBigProfit5kThreshold  = 10000;
constexpr int32 kBigProfit10kThreshold = 25000;
constexpr int32 kTwoOrders             = 2;
constexpr int32 kThreeOrders           = 3;
constexpr const char* kPentiumSymbol   = "PENTIUM_III";

// 88 миль в час
constexpr double kSpeedBarKmh = 142.0;
constexpr double kMsToKmh     = 3.6;
// Выше - заведомо не скорость машины
constexpr double kMaxPlausibleSpeed = 100.0;

// Узлы дорожной сети карты оригинала: горная трасса к Алмазному и сам Алмазный
constexpr int32 kHighwayNodes[]   = {1141, 1144, 1168, 1169, 1170, 1171, 696};
constexpr int32 kAlmaznyNodes[]   = {0, 1, 2, 3, 4};
constexpr int32 kAlmaznyNode      = 0;
constexpr double kMinApproachDist = 100.0;

// Ctrl+I - отладочный поджог цистерны
constexpr int32 kKeyCtrl       = 0x11;
constexpr int32 kKeyIgniteTank = 'I';

struct TripState {
    bool mTracked {};
    int32 mDamageEvents {};
    int32 mViolations {};
    int32 mCompetitorArrivals {};
};

struct DiamondRunState {
    bool mActive {};
    bool mAwarded {};
    double mStartDistance {};
    double mLastDistance {};
    int32 mLastOrderCount {};
};

TripState gTrip;
DiamondRunState gDiamondRun;
bool gSpeedAwarded = false;

bool IsEnabled() {
    return steam::IsActive() && !(gMenuControls && gMenuControls->GetRecordPlayState() == kReplayPlayback);
}

bool IsMainPlayer(PlayerId player) {
    return player != gPlayersPool.end() && IsLocalHuman(player) != 0;
}

template <size_t N>
void AddToStat(const char* name, int32 delta, const steam::StatThreshold (&thresholds)[N]) {
    steam::AddToStat(name, delta, thresholds, static_cast<uint32>(N));
}

template <size_t N>
bool Contains(const int32 (&list)[N], int32 value) {
    for (const int32 item : list) {
        if (item == value) {
            return true;
        }
    }
    return false;
}

bool StartsWithNoCase(const char* text, const char* prefix) {
    for (; *prefix; ++text, ++prefix) {
        const auto lower = [](char c) { return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c; };
        if (lower(*text) != lower(*prefix)) {
            return false;
        }
    }
    return true;
}

bool IsVehicleModel(const Vehicle* vehicle, const char* prefix) {
    return vehicle && StartsWithNoCase(gTechData[vehicle->mTechId].mCarNode, prefix);
}

int32 CountOrders(PlayerId player) {
    return static_cast<int32>(PlayerOrders(*player).size());
}

double DistanceToAlmazny(int32 node) {
    const dVector3& a = gNodes[kAlmaznyNode]->mPos;
    const dVector3& b = gNodes[static_cast<size_t>(node)]->mPos;
    const double dx   = b.x - a.x;
    const double dy   = b.y - a.y;
    const double dz   = b.z - a.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

} // namespace

void OnCargoLoaded(PlayerId player) {
    if (!IsEnabled() || !IsMainPlayer(player)) {
        return;
    }
    if (std::fabs(player->mMoney - gStartMoney) < kStartMoneyTolerance) {
        steam::UnlockAchievement("ACH_NEW_GAME");
    }
    gTrip          = TripState();
    gTrip.mTracked = true;
    AddToStat(kStatPickups, 1, kPickupThresholds);

    const int32 orders = CountOrders(player);
    if (orders >= kTwoOrders) {
        steam::UnlockAchievement("ACH_TWO_ORDERS");
    }
    if (orders >= kThreeOrders) {
        steam::UnlockAchievement("ACH_THREE_ORDERS");
    }
}

void OnCargoDamaged(PlayerId player) {
    if (IsMainPlayer(player)) {
        ++gTrip.mDamageEvents;
    }
}

void OnCompetitorArrived() {
    ++gTrip.mCompetitorArrivals;
}

void OnEventBanner(int32 bannerId) {
    switch (bannerId) {
        case TaskMess::kBannerSpeedingFine:
        case TaskMess::kBannerBriberyFine:
        case TaskMess::kBannerRedLightFine:
        case TaskMess::kBannerAccidentFine:
        case TaskMess::kBannerFineList:
        case TaskMess::kBannerRadarFine:
            ++gTrip.mViolations;
            break;
        default:
            break;
    }
}

void OnTripAborted(PlayerId player) {
    if (IsMainPlayer(player)) {
        gTrip.mTracked = false;
    }
}

void OnOrderLost(PlayerId player, int32 soleCargoMerchId) {
    if (!IsMainPlayer(player)) {
        return;
    }
    gTrip.mTracked = false;
    if (!IsEnabled() || !FindMerchandiseByIndex(soleCargoMerchId)) {
        return;
    }
    if (SchemeSymbol_NameEquals(&gMerchandises[static_cast<size_t>(soleCargoMerchId)].mKey, kPentiumSymbol)) {
        steam::UnlockAchievement("ACH_PENTIUM_DESTROYED");
    }
}

void OnDelivery(PlayerId player, double earnings, int32 integrityPercent) {
    if (!IsEnabled() || !IsMainPlayer(player)) {
        return;
    }
    AddToStat(kStatDeliveries, 1, kDeliveryThresholds);

    // Качество поездки судится только по поездке, погрузка которой видна в этом запуске
    if (gTrip.mTracked) {
        if (gTrip.mCompetitorArrivals == 0) {
            steam::UnlockAchievement("ACH_DELIVER_AS_LEADER");
        }
        if (integrityPercent >= kPerfectIntegrity) {
            steam::UnlockAchievement("ACH_PERFECT_TRIP");
        }
        if (gTrip.mViolations == 0) {
            steam::UnlockAchievement("ACH_LAW_ABIDING");
        }
    }
    gTrip.mTracked = false;

    // Выручка считается в целых долларах; убыток в сумму не идёт
    if (!(earnings >= 1.0)) {
        return;
    }
    const int32 profit = static_cast<int32>(earnings);
    AddToStat(kStatTotalEarned, profit, kEarnedThresholds);
    if (profit >= kBigProfit5kThreshold) {
        steam::UnlockAchievement("ACH_BIG_PROFIT_5K");
    }
    if (profit >= kBigProfit10kThreshold) {
        steam::UnlockAchievement("ACH_BIG_PROFIT_10K");
    }
}

void OnLoadStateChanged(PlayerId player) {
    if (!IsEnabled() || !IsMainPlayer(player) || !(player->mMoney >= 1.0)) {
        return;
    }
    const int32 cash = player->mMoney >= static_cast<double>(INT32_MAX) ? INT32_MAX : static_cast<int32>(player->mMoney);
    steam::RaiseStat(kStatPeakCash, cash);
    if (cash >= kMaxCash) {
        steam::UnlockAchievement("ACH_MAX_CASH");
    }
}

// Пробег к Алмазному по горной трассе пустым: самый дальний от Алмазного узел трассы
// за пробег - старт, последний пройденный узел трассы должен быть ближе старта хотя бы
// на kMinApproachDist, заказов нет ни на последнем узле трассы, ни по приезде
void OnNodePass(PlayerId player, int32 node) {
    if (!IsEnabled() || gDiamondRun.mAwarded || !IsMainPlayer(player)) {
        return;
    }
    if (node < 0 || static_cast<size_t>(node) >= gNodes.size() || gNodes.empty()) {
        return;
    }
    DiamondRunState& run = gDiamondRun;
    if (Contains(kHighwayNodes, node)) {
        const double distance = DistanceToAlmazny(node);
        if (!run.mActive || distance > run.mStartDistance) {
            run.mStartDistance = distance;
        }
        run.mActive         = true;
        run.mLastDistance   = distance;
        run.mLastOrderCount = CountOrders(player);
        return;
    }
    if (!Contains(kAlmaznyNodes, node) || !run.mActive) {
        return;
    }
    run.mActive = false;
    if (run.mLastDistance + kMinApproachDist > run.mStartDistance) {
        return;
    }
    if (run.mLastOrderCount > 0 || CountOrders(player) > 0) {
        return;
    }
    run.mAwarded = true;
    steam::UnlockAchievement("ACH_DIAMOND_RUN");
}

void OnSpeedometer(const Vehicle* vehicle, double speed) {
    if (gSpeedAwarded || !(speed * kMsToKmh >= kSpeedBarKmh) || speed > kMaxPlausibleSpeed) {
        return;
    }
    if (!IsEnabled() || !vehicle || !IsMainPlayer(vehicle->mPlayerId)) {
        return;
    }
    gSpeedAwarded = true;
    steam::UnlockAchievement("ACH_SPEED_88MPH");
}

void OnTankExplosion(const Vehicle* vehicle) {
    if (!IsEnabled() || !vehicle || !gViewerInstance || gTechData[vehicle->mTechId].mTrailerType != kTrailerTypeTank) {
        return;
    }
    Vehicle* const truck = gViewerInstance->mAttachedVehicle;
    if (!truck) {
        return;
    }
    const Vehicle* const hitched = truck->GetTowRole() == Vehicle::kTowTractor ? static_cast<const Tractor*>(truck)->mTrailer : nullptr;
    if (vehicle != truck && vehicle != hitched) {
        return;
    }
    if (gKeyEntries[kKeyCtrl].pressed != 0 && gKeyEntries[kKeyIgniteTank].pressed != 0) {
        return;
    }
    steam::UnlockAchievement("ACH_TANKER_BOOM");
}

void OnUsedCarServiced() {
    if (IsEnabled()) {
        steam::UnlockAchievement("ACH_USED_CAR_SERVICED");
    }
}

void OnVehiclePurchased(const Vehicle* vehicle) {
    if (!IsEnabled()) {
        return;
    }
    if (IsVehicleModel(vehicle, "Peterbilt")) {
        steam::UnlockAchievement("ACH_BUY_PETERBILT");
    }
    if (IsVehicleModel(vehicle, "Gazelle1C")) {
        steam::UnlockAchievement("ACH_BUY_GAZELLE_1C");
    }
}

void OnRaceWon() {
    if (IsEnabled()) {
        steam::UnlockAchievement("ACH_RACE_WON");
    }
}

void OnCareerWon() {
    if (IsEnabled() && gViewerInstance && IsVehicleModel(gViewerInstance->mAttachedVehicle, "Zil")) {
        steam::UnlockAchievement("ACH_MONOPOLY_ON_ZIL");
    }
}

void OnBribePaid(PlayerId giver, PlayerId taker, uint32 flags) {
    if (!IsEnabled() || !IsMainPlayer(giver) || taker->mRole != kRoleMafia) {
        return;
    }
    if ((flags & kBribeMafiaProtection) != 0) {
        steam::UnlockAchievement("ACH_MAFIA_PAID_OFF");
    }
}

} // namespace achievements
