#include "game/economy/OrderInfo.h"

#include "core/GameHeap.h"            // gPoolFreeListsText
#include "game/ai/Player.h"
#include "game/economy/AiTown.h"      // gTowns, TownNode, TownOrder
#include "game/economy/DeliveryOrder.h"
#include "game/economy/LoadOrder.h"   // GetActiveOrders, PickTownOrderSlot, CalcPlayerCargoCapacity
#include "game/economy/Merchandise.h" // gMerchandises
#include "game/economy/PeriodicJob.h" // GetAiGameTime
#include "game/economy/VehicleOrders.h"

static char* BeginOrNull(std::vector<char>& text) {
    return text.empty() ? nullptr : text.data();
}

void OrderInfo::PublishTexts() {
    mMerchNameText  = BeginOrNull(mMerchName);
    mMerchName2Text = BeginOrNull(mMerchName2);
    mFromTownText   = BeginOrNull(mFromTownName);
    mDestTownText   = BeginOrNull(mDestTownName);
}

OrderInfo::OrderInfo(const OrderInfo& other)
    : mMerchId(other.mMerchId), mCount(other.mCount), mPickupPos(other.mPickupPos), mDestTownIndex(other.mDestTownIndex), mMerchName(other.mMerchName), mMerchName2(other.mMerchName2), mFromTownName(other.mFromTownName), mDestTownName(other.mDestTownName), mMoney(other.mMoney), mProgress(other.mProgress), mDeliveryTime(other.mDeliveryTime), mWeight(other.mWeight), mVolume(other.mVolume), mTimeLeft(other.mTimeLeft), mValid(other.mValid) {
    PublishTexts();
}

OrderInfo& OrderInfo::operator=(const OrderInfo& other) {
    if (this != &other) {
        mMerchId       = other.mMerchId;
        mCount         = other.mCount;
        mPickupPos     = other.mPickupPos;
        mDestTownIndex = other.mDestTownIndex;
        mMerchName     = other.mMerchName;
        mMerchName2    = other.mMerchName2;
        mFromTownName  = other.mFromTownName;
        mDestTownName  = other.mDestTownName;
        mMoney         = other.mMoney;
        mProgress      = other.mProgress;
        mDeliveryTime  = other.mDeliveryTime;
        mWeight        = other.mWeight;
        mVolume        = other.mVolume;
        mTimeLeft      = other.mTimeLeft;
        mValid         = other.mValid;
        PublishTexts();
    }
    return *this;
}

int32 GetOrderInfo(PlayerId p, int32 index, OrderInfo* out) {
    static const char* const kName = "getOrderInfo(PlayerId player, int orderid, OrderInfo & oi)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    out->mValid = 0;
    if (IsPlayerIdInvalid(p)) {
        AimsPlayerAssert(17333);
    }

    AI_Player& ai = *p;
    // Сравнение беззнаковое: отрицательный индекс - "нет заказа".
    if (GetActiveOrders(ai)->size() <= static_cast<uint32>(index)) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return -1;
    }

    const DeliveryOrder& order     = (*GetActiveOrders(ai))[static_cast<uint32>(index)];
    const Merchandise* const merch = FindMerchandiseByIndex(order.mMerchId);
    const AI_Town* const destTown  = FindTownByIndex(order.mDestTownId);
    // Заказ с негодным индексом товара или города назначения не показывается
    if (!merch || !destTown) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return -1;
    }
    out->mCount     = order.mQuantity;
    out->mMerchId   = order.mMerchId;
    out->mPickupPos = order.mPickupPos;
    out->mMerchName = merch->mName;
    // Легальное "прикрытие" контрабанды показывается вместо настоящего груза.
    if (const Merchandise* const cover = FindMerchandiseByIndex(order.mMerchSwapped)) {
        out->mMerchName = cover->mName;
    }
    out->mMerchName2.clear();
    if (const Merchandise* const second = FindMerchandiseByIndex(order.mMerch2Id)) {
        out->mMerchName2 = second->mName;
    }
    out->mFromTownName.clear();
    out->mDestTownName  = destTown->mDisplayName;
    out->mDestTownIndex = order.mDestTownId;
    out->PublishTexts();

    out->mMoney       = order.GetRewardWithBonus(0.0, order.mStatus == DeliveryOrder::kStatusTownOrder);
    const uint8 bonus = (IsCompetitor(p) || IsLocalHuman(p)) && order.mStatus == DeliveryOrder::kStatusTownOrder;
    out->mProgress    = GetOrderProfit(&order, static_cast<double>(ai.mCompetitionPlace), bonus, nullptr, nullptr);
    const double left = order.mDeadline - GetAiGameTime();
    out->mTimeLeft    = left;
    // Кламп при !(left >= 0), NaN тоже
    if (!(left >= 0.0)) {
        out->mTimeLeft = 0.0;
    }
    out->mValid = 1;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return 0;
}

int32 GetTownOrderInfoAt(PlayerId player, int32 townIndex, int32 orderId, OrderInfo* out) {
    static const char* const kName = "getOrderInfo(PlayerId player, TownId town, int _orderid, OrderInfo & oi)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    auto complete = [] {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
    };

    out->mValid         = 0;
    AI_Town* const town = FindTownByIndex(townIndex);
    if (!town || town->mNodes.size() <= static_cast<uint32>(orderId)) {
        complete();
        return -1;
    }
    const TownNode& node   = town->mNodes[static_cast<uint32>(orderId)];
    const TownOrder* order = PickTownOrderSlot(player, node);
    if (!order) {
        complete();
        return -2;
    }
    if (order->mMerchId == -1) {
        PrintAimsLog(0, 200, kAiMainFile, kAiMainId, 17078, "Internal error 05712", gPoolFreeListsText, gPoolFreeListsText);
        complete();
        return -27;
    }
    // Негодный индекс товара или города назначения - тот же код без записи в
    // лог: снимок доски запрашивается каждый кадр
    if (!FindMerchandiseByIndex(order->mMerchId) || !FindTownByIndex(order->mDestTownId)) {
        complete();
        return -27;
    }

    out->mMerchId            = order->mMerchId;
    const int32 destTown     = order->mDestTownId;
    const Merchandise& merch = gMerchandises[order->mMerchId];
    out->mMerchName          = merch.mName;
    if (const Merchandise* const cover = FindMerchandiseByIndex(order->mMerchSwapped)) {
        out->mMerchName = cover->mName;
    }
    out->mMerchName2.clear();
    out->mFromTownName = town->mDisplayName;
    out->mDestTownName = gTowns[destTown]->mDisplayName;
    // Указатели берутся началом буфера без проверки на пустоту.
    out->mMerchNameText  = out->mMerchName.data();
    out->mDestTownIndex  = destTown;
    out->mDestTownText   = out->mDestTownName.data();
    out->mMoney          = 0.0;
    out->mProgress       = 0.0;
    out->mMerchName2Text = nullptr;
    out->mFromTownText   = out->mFromTownName.data();
    out->mDeliveryTime   = order->mBaseValue;
    out->mWeight         = 0.0;
    out->mVolume         = 0.0;
    const double left    = order->mExpireTime - GetAiGameTime();
    out->mTimeLeft       = left;
    // Кламп при !(left >= 0), NaN тоже
    if (!(left >= 0.0)) {
        out->mTimeLeft = 0.0;
    }

    if (player != gPlayersPool.end()) {
        double load;
        double volume;
        double count;
        CalcPlayerCargoCapacity(player, &load, &volume, &count, &merch);
        out->mWeight = load;
        out->mVolume = volume;

        DeliveryOrder trial;
        InitOrderFromCargo(&trial, order, townIndex, PositionId(node.mNodeId), count);
        AI_Player& ai = *player;
        CalcOrderReward(player, &trial, 0, ai.mTrailerOrders != nullptr);
        if (ai.mTrailerOrders) {
            out->mDeliveryTime = 1.3 * out->mDeliveryTime;
        }
        const double reward = trial.GetRewardWithBonus(0.0, 1);
        out->mMoney         = reward;
        out->mProgress      = reward;
        // Второй груз показывается, только если у техники стоит узел 10.
        const VehicleOrders* const pveh = ai.mTractorOrders;
        const Merchandise* const second = FindMerchandiseByIndex(order->mMerch2Id);
        if (pveh && pveh->mCoeffs[kSystemCargoScanner].mId != 0 && second) {
            out->mMerchName2     = second->mName;
            out->mMerchName2Text = out->mMerchName2.data();
        }
    }

    out->mValid = 1;
    complete();
    return 0;
}

int32 GetTownOrderInfo(PlayerId player, int32 townConfigId, int32 orderId, OrderInfo* out) {
    static const char* const kName =
        "getOrderInfo(PlayerId player, VrIndex _townVrIndex, int _orderid, OrderInfo & oi)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    out->mValid        = 0;
    const int32 result = GetTownOrderInfoAt(player, FindTownById(townConfigId), orderId, out);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return result;
}
