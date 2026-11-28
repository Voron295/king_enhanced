#include "game/economy/LoadOrder.h"

#include "core/GameHeap.h" // gPoolFreeListsText
#include "core/StringHelpers.h"
#include "game/achievements/Achievements.h"
#include "game/ai/AiSchemeLoad.h"      // FindAiMessage
#include "game/ai/AiWorldStart.h"      // gDword68D180, AddPlayerLicences
#include "game/ai/EVehicle.h"          // gEVehicles, EVehicle_GetLoadAndVolume
#include "game/ai/Player.h"
#include "game/ai/RacePlayerEvents.h"  // RaceFinishReport::kFlag*
#include "game/core/Ran3.h"            // gAiRan3
#include "game/economy/AiTown.h"       // gTowns, TownNode, TownOrder, gLastOrderLoadTime
#include "game/economy/DeliveryOrder.h"
#include "game/economy/Merchandise.h"  // gMerchandises
#include "game/economy/PeriodicJob.h"  // GetAiGameTime
#include "game/economy/VehicleOrders.h"
#include "ui/menu/ingame/InGameMenu.h" // ShowSomeMessageToPlayer

#include <algorithm>
#include <cmath>
#include <cstdio>

// Надбавка к сроку и дистанции заказа при прицепе (SVEH).
static const double kTrailerFactor = 1.3;

std::vector<DeliveryOrder>* GetActiveOrders(AI_Player& ai) {
    VehicleOrders* const sveh = ai.mTrailerOrders;
    if (sveh && sveh->mId != VehicleId()) {
        return &sveh->mOrders;
    }
    VehicleOrders* const pveh = ai.mTractorOrders;
    if (pveh && pveh->mId != VehicleId()) {
        return &pveh->mOrders;
    }
    AimsFatal(0, 1, kAiPlayHFile, kAiMainId, 740, "Internal error 9012", gPoolFreeListsText, gPoolFreeListsText);
}

uint8 IsFreightVehiclePlayer(AI_Player* ai) {
    if (ai) {
        const VehicleOrders* const pveh = ai->mTractorOrders;
        if (pveh && pveh->mId != VehicleId()) {
            const int32 kind = gEVehicles[pveh->mId]->mKind;
            if (kind == EVehicle::kLorry || kind == EVehicle::kTractor) {
                return 1;
            }
        }
    }
    return 0;
}

TownOrder* PickTownOrderSlot(PlayerId player, const TownNode& node) {
    // Без игрока - слот негрузовой техники
    if (player == gPlayersPool.end()) {
        return node.mOrders[1];
    }
    return IsFreightVehiclePlayer(&*player) ? node.mOrders[0] : node.mOrders[1];
}

int32 GetPlayerTankFlag(PlayerId player) {
    AI_Player& ai                   = *player;
    int32 flag                      = 0;
    const VehicleOrders* const pveh = ai.mTractorOrders;
    if (pveh && pveh->mId != VehicleId()) {
        flag = gEVehicles[pveh->mId]->mIsTank;
    }
    const VehicleOrders* const sveh = ai.mTrailerOrders;
    if (sveh && sveh->mId != VehicleId()) {
        return gEVehicles[sveh->mId]->mIsTank;
    }
    return flag;
}

void CalcCargoWeightAndVolume(PlayerId player, double* outWeight, double* outVolume) {
    *outWeight = 0.0;
    *outVolume = 0.0;
    // Без блоков заказов цикл пуст.
    std::vector<DeliveryOrder>* const orders = GetActiveOrders(*player);
    if (!orders) {
        return;
    }
    for (const DeliveryOrder& order : *orders) {
        const Merchandise* const merch = FindMerchandiseByIndex(order.mMerchId);
        if (!merch) {
            continue;
        }
        *outWeight = merch->mUnitWeight * order.mQuantity + *outWeight;
        *outVolume = merch->mUnitVolume * order.mQuantity + *outVolume;
    }
}

void CalcPlayerCargoCapacity(PlayerId player, double* outLoad, double* outVolume, double* outCount, const Merchandise* merch) {
    GetPlayerCargoCapacity(player, outLoad, outVolume);
    FitCapacityToMerchandise(outLoad, outVolume, outCount, merch);
}

// 0x429AA0 - шанс лицензии на 300 секунд за сданный заказ, растущий с
// долей главного игрока в рейтинге.
static void MaybeGrantLicence(PlayerId player) {
    int32 tier                = 1;
    const PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer != gPlayersPool.end()) {
        if (mainPlayer->mRatingShare > 0.1) {
            tier = 2;
        }
        if (mainPlayer->mRatingShare > 0.2) {
            tier = 4;
        }
    }
    const uint32 draw   = gAiRan3.Next();
    const uint32 period = static_cast<uint32>(24 / tier);
    if (draw % period == 0) {
        AddPlayerLicences(player, 300.0, 1);
    }
}

// Индекс заказа того же груза в тот же город либо size(). Заказы равны при
// равных mMerchId и mDestTownId.
static size_t FindSameOrder(const std::vector<DeliveryOrder>& orders, const DeliveryOrder& order) {
    size_t i = 0;
    while (i < orders.size() && !(orders[i].mMerchId == order.mMerchId && orders[i].mDestTownId == order.mDestTownId)) {
        ++i;
    }
    return i;
}

// Индекс первого заказа в город townIndex либо size()
static size_t FindOrderToTown(const std::vector<DeliveryOrder>& orders, int32 townIndex) {
    size_t i = 0;
    while (i < orders.size() && orders[i].mDestTownId != townIndex) {
        ++i;
    }
    return i;
}

// Нулевое число упаковок; NaN тоже считается нулём.
static bool IsQuantityZero(double quantity) {
    return !(quantity < 0.0 || quantity > 0.0);
}

uint8 PlayerCanUnload(PlayerId player, int32 townConfigId) {
    static const char* const kName = "playerCanUnload(PlayerId player, VrIndex townVrIndex)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    const int32 townIndex                    = FindTownById(townConfigId);
    std::vector<DeliveryOrder>* const orders = GetActiveOrders(*player);
    const uint8 result                       = FindOrderToTown(*orders, townIndex) != orders->size() ? 1 : 0;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return result;
}

int32 LoadPresentOrder(PlayerId player, PresentId present, int32* playerOrderId) {
    static const char* const kName = "loadOrder(PlayerId player, PresentId present, int & playerorderid)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    auto complete = [] {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
    };

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(17519);
    }
    if (IsPresentIdInvalid(present)) {
        AimsPresentAssert(17520);
    }
    static_cast<void>(IsLocalHuman(player));

    const Present* const pr = *present;
    const int32 kind        = pr->mFlags & Present::kKindMask;
    if (kind == Present::kParked || kind == Present::kSemitrailer || kind == Present::kFuel) {
        complete();
        return 0;
    }

    const TownOrder* const cargo = pr->mCargo;
    // Груз с негодным индексом товара или города назначения не грузится
    if (cargo && FindMerchandiseByIndex(cargo->mMerchId) && FindTownByIndex(cargo->mDestTownId)) {
        const Merchandise& merch = gMerchandises[cargo->mMerchId];
        if (IsLocalHuman(player)) {
            if ((merch.mFlags & Merchandise::kFuel) != 0 && (GetPlayerTankFlag(player) & 1) == 0) {
                DisplayScreenMessage(FindAiMessage("NEED_A_PETROL_SEMITRAILER"));
                complete();
                return -10;
            }
            if ((merch.mFlags & Merchandise::kFuel) == 0 && (GetPlayerTankFlag(player) & 1) != 0) {
                DisplayScreenMessage(FindAiMessage("LOAD_AT_AN_OIL_TANK"));
                complete();
                return -11;
            }
        }

        double addLoad;
        double addVolume;
        double count;
        CalcPlayerCargoCapacity(player, &addLoad, &addVolume, &count, &merch);

        // mMerchSwapped в заказ не переносится.
        DeliveryOrder order;
        order.mMerchId     = cargo->mMerchId;
        order.mDestTownId  = cargo->mDestTownId;
        order.mMerch2Id    = cargo->mMerch2Id;
        order.mPickupPos   = pr->mPosId;
        order.mStatus      = DeliveryOrder::kStatusPresentCargo;
        const double scale = (*player).mTrailerOrders ? kTrailerFactor : 1.0;
        order.mDeadline    = GetAiGameTime() + scale * cargo->mBaseValue;

        // Превышение груза над ёмкостью техники: отрицательное - свободное место.
        double excessWeight;
        double excessVolume;
        CalcCargoWeightAndVolume(player, &excessWeight, &excessVolume);
        double capLoad;
        double capVolume;
        GetPlayerCargoCapacity(player, &capLoad, &capVolume);
        excessWeight = excessWeight - capLoad;
        excessVolume = excessVolume - capVolume;
        // Кузов полон при excessWeight >= 0
        if (excessWeight >= 0.0) {
            complete();
            return -3;
        }
        if (excessVolume >= 0.0) {
            complete();
            return -4;
        }

        std::vector<DeliveryOrder>* const orders = GetActiveOrders(*player);
        size_t orderIndex                        = FindSameOrder(*orders, order);
        if (orderIndex == orders->size()) {
            orders->push_back(order);
            orderIndex = orders->size() - 1;
        }
        *playerOrderId        = static_cast<int32>(orderIndex);
        DeliveryOrder& placed = (*orders)[orderIndex];

        const double before = placed.mQuantity;
        placed.mQuantity    = count + before;
        if (!(placed.mQuantity >= 0.0)) {
            placed.mQuantity = 0.0;
        }
        // Урезать добавку до свободного места (только при превышении > 0).
        const Merchandise& loaded = gMerchandises[placed.mMerchId];
        const double overWeight   = (placed.mQuantity - before) * loaded.mUnitWeight + excessWeight;
        if (overWeight > 0.0) {
            placed.mQuantity = placed.mQuantity - overWeight / loaded.mUnitWeight;
        }
        const double overVolume = (placed.mQuantity - before) * loaded.mUnitVolume + excessVolume;
        if (overVolume > 0.0) {
            placed.mQuantity = placed.mQuantity - overVolume / loaded.mUnitVolume;
        }

        if (IsQuantityZero(placed.mQuantity)) {
            *playerOrderId = -1;
            orders->erase(orders->begin() + orderIndex);
        } else {
            CalcOrderReward(player, &placed, 1, (*player).mTrailerOrders != nullptr);
            achievements::OnCargoLoaded(player);
        }
    }

    AccountForChangeInLoadState(player);
    complete();
    return 0;
}

int32 LoadTownOrder(PlayerId player, int32 townConfigId, int32 orderId, double* quantity, int32* playerOrderId) {
    static const char* const kName =
        "loadOrder(PlayerId player, VrIndex townVrIndex, int orderid, double & quantity, int & playerorderid)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    auto complete = [] {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
    };

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(17678);
    }
    if (IsLocalHuman(player)) {
        gLastOrderLoadTime = GetAiGameTime();
    }
    *playerOrderId = -1;

    const int32 townIndex = FindTownById(townConfigId);
    AI_Town* const town   = FindTownByIndex(townIndex);
    if (!town || town->mNodes.size() <= static_cast<uint32>(orderId)) {
        complete();
        return -1;
    }
    const TownNode& node  = town->mNodes[static_cast<uint32>(orderId)];
    TownOrder* const slot = PickTownOrderSlot(player, node);
    AI_Player& ai         = *player;

    if ((node.mFlags & TownNode::kUnload) != 0) {
        // Сдача только при !(quantity >= 0), NaN тоже
        if (*quantity >= 0.0) {
            complete();
            return -1;
        }

        uint8 anyDelivered     = 0;
        uint8 anyTownOrder     = 0;
        int32 integrityPercent = 100;
        double earnings        = 0.0;
        double reward          = 0.0;
        double damage          = 0.0;
        RaceResultMessage msg {};
        msg.mIntegrity = 1.0;

        std::vector<DeliveryOrder>* const orders = GetActiveOrders(ai);
        for (;;) {
            const size_t orderIndex = FindOrderToTown(*orders, townIndex);
            if (orderIndex == orders->size()) {
                break;
            }
            DeliveryOrder& delivered = (*orders)[orderIndex];
            if (IsLocalHuman(player)) {
                const int32 percent = static_cast<int32>(delivered.mIntegrity * 100.0);
                integrityPercent    = std::min(integrityPercent, percent);
                char text[256];
                FormatDataText(text, FindAiMessage("X_INTEGRITY"), static_cast<double>(percent));
                ShowSomeMessageToPlayer(text);
            }
            anyTownOrder        = anyTownOrder || delivered.mStatus == DeliveryOrder::kStatusTownOrder;
            msg.mIntegrity      = delivered.mIntegrity;
            const uint8 bonus   = (IsCompetitor(player) || IsLocalHuman(player)) && delivered.mStatus == DeliveryOrder::kStatusTownOrder;
            const double profit = GetOrderProfit(&delivered, static_cast<double>(gCompetitionArrivals), bonus, &reward, &damage);
            anyDelivered        = 1;
            earnings            = profit + earnings;
            orders->erase(orders->begin() + orderIndex);
        }

        if (ai.mEmployer == gPlayersPool.end()) {
            ai.mMoney = earnings + ai.mMoney;
        } else {
            ai.mEmployeeProfit  = earnings + ai.mEmployeeProfit;
            AI_Player& employer = *ai.mEmployer;
            employer.mMoney     = earnings + employer.mMoney;
        }
        ai.mPeriodEarnings = earnings + ai.mPeriodEarnings;

        msg.mPrize    = static_cast<double>(gAiRan3.Next() % 360u + 360u);
        msg.mEarnings = earnings;
        msg.mReward   = reward;
        msg.mDamage   = damage;

        if (IsCompetitor(player)) {
            if (gCompetitionArrivals == 0 && anyDelivered && !gCompetitionPlayers.empty()) {
                AddPlayerLicences(player, msg.mPrize, 1);
            }
            ++gCompetitionArrivals;
            DisplayScreenMessage(FindAiMessage("COMPETITOR_ARRIVED"));
            achievements::OnCompetitorArrived();
        } else if (ai.mRole == kRoleHuman) {
            if (gCompetitionArrivals == 0 && anyDelivered && anyTownOrder && !gCompetitionPlayers.empty()) {
                ++ai.mWinStreak;
                const int32 n     = ai.mWinStreak;
                msg.mArrivalCount = n;
                msg.mFlags |= n <= 1 ? RaceFinishReport::kFlagWin : RaceFinishReport::kFlagWin | RaceFinishReport::kFlagWinStreak;
                int32 licences = static_cast<int32>(std::sqrt(static_cast<double>(n + 1)));
                if (licences > 3) {
                    licences = 3;
                }
                msg.mBonus = licences;
                AddPlayerLicences(player, msg.mPrize, licences);
            } else {
                ai.mWinStreak = 0;
            }
        } else {
            MaybeGrantLicence(player);
        }

        // Сообщение только при ненулевой выручке, NaN молчит
        if (IsLocalHuman(player) && (earnings < 0.0 || earnings > 0.0)) {
            char text[256];
            FormatDataText(text, FindAiMessage("YOU_MADE"), static_cast<double>(static_cast<int32>(earnings * 100.0)) * 0.01);
            ShowSomeMessageToPlayer(text);
        }
        if (anyDelivered) {
            VrPlayerMessage(player, kVrMsgRaceFinish, &msg);
            achievements::OnDelivery(player, earnings, integrityPercent);
        }
        *playerOrderId = -1;
    } else {
        // Погрузка только при quantity > 0, NaN - нет
        if (!(*quantity > 0.0)) {
            complete();
            return -1;
        }
        // Слот с негодным индексом товара или города назначения считается пустым
        if (!slot || !FindMerchandiseByIndex(slot->mMerchId) || !FindTownByIndex(slot->mDestTownId)) {
            *playerOrderId = -1;
            complete();
            return -1;
        }
        const Merchandise& merch = gMerchandises[slot->mMerchId];
        if (IsLocalHuman(player)) {
            if ((merch.mFlags & Merchandise::kFuel) != 0 && (GetPlayerTankFlag(player) & 1) == 0) {
                DisplayScreenMessage(FindAiMessage("NEED_A_PETROL_SEMITRAILER"));
                complete();
                return -10;
            }
            if ((merch.mFlags & Merchandise::kFuel) == 0 && (GetPlayerTankFlag(player) & 1) != 0) {
                DisplayScreenMessage(FindAiMessage("LOAD_AT_AN_OIL_TANK"));
                complete();
                return -11;
            }
        }

        double weight;
        double volume;
        CalcCargoWeightAndVolume(player, &weight, &volume);
        double capLoad;
        double capVolume;
        GetPlayerCargoCapacity(player, &capLoad, &capVolume);
        double addLoad;
        double addVolume;
        double count;
        CalcPlayerCargoCapacity(player, &addLoad, &addVolume, &count, &merch);

        // Не влезает при сумме больше ёмкости
        if (addLoad + weight > capLoad || addVolume + volume > capVolume) {
            if (IsLocalHuman(player)) {
                ShowSomeMessageToPlayer(FindAiMessage("NOT_ENOUGH_SPACE"));
            }
            complete();
            return -8;
        }
        const double excessWeight = weight - capLoad;
        const double excessVolume = volume - capVolume;
        // Кузов полон при excessWeight >= 0
        if (excessWeight >= 0.0) {
            complete();
            return -3;
        }
        if (excessVolume >= 0.0) {
            complete();
            return -4;
        }

        *quantity = count;
        DeliveryOrder order;
        InitOrderFromCargo(&order, slot, townIndex, PositionId(node.mNodeId), *quantity);

        std::vector<DeliveryOrder>* const orders = GetActiveOrders(ai);
        size_t orderIndex                        = FindSameOrder(*orders, order);
        if (orderIndex == orders->size()) {
            orders->push_back(order);
            orderIndex = orders->size() - 1;
        } else {
            (*orders)[orderIndex].mQuantity = (*orders)[orderIndex].mQuantity + *quantity;
        }
        *playerOrderId        = static_cast<int32>(orderIndex);
        DeliveryOrder& placed = (*orders)[orderIndex];

        if (IsQuantityZero(placed.mQuantity)) {
            *playerOrderId = -1;
            orders->erase(orders->begin() + orderIndex);
        } else {
            CalcOrderReward(player, &placed, 0, ai.mTrailerOrders != nullptr);
            if (ai.mTrailerOrders) {
                placed.mDeliveryTime = kTrailerFactor * placed.mDeliveryTime;
                placed.mDeadline     = (kTrailerFactor - 1.0) * slot->mBaseValue + placed.mDeadline;
            }
            achievements::OnCargoLoaded(player);
        }
    }

    if (IsLocalHuman(player)) {
        uint32 count = static_cast<uint32>(gCompetitionPlayers.size());
        if (count + gCompetitionArrivals < static_cast<uint32>(gDword68D180)) {
            uint32 prev;
            do {
                prev = count;
                provideCompetitionRegular();
                count = static_cast<uint32>(gCompetitionPlayers.size());
            } while (prev != count && count + gCompetitionArrivals < static_cast<uint32>(gDword68D180));
        }
    }

    AccountForChangeInLoadState(player);
    complete();
    return 0;
}
