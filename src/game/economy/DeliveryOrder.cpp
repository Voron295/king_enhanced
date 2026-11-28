#include "game/economy/DeliveryOrder.h"

#include "core/GameHeap.h"
#include "game/ai/AiWorldStart.h"       // RouteLengthBetweenPositions
#include "game/ai/EVehicle.h"           // gEVehicles, EVehicle_GetLoadAndVolume
#include "game/ai/Player.h"             // gPlayersPool, AI_Player, PrintAimsLog
#include "game/ai/Present.h"
#include "game/economy/AiTown.h"        // gTowns, AI_Town
#include "game/economy/LoadOrder.h"
#include "game/economy/Merchandise.h"   // gMerchandises, Merchandise
#include "game/economy/PeriodicJob.h"   // GetAiGameTime
#include "game/economy/VehicleOrders.h" // VehicleOrders::mId (техника игрока)
#include "net/InetDataRead.h"           // InetReadRaw / InetReadPositionId / InetReadString
#include "net/InetDataWrite.h"          // InetWriteRaw / InetWritePositionId

#include <cmath>

// Координаты ассертов этого файла оригинала: своя пара file/id, не Ai_main.cpp -
// иначе строка в aimsg.log разойдётся по файлу и номеру строки.
static const char* const kAiOrdrFile = "C:\\Nek\\Vrappl\\Gi\\Htai\\Ai_ordr.cpp";
static const char* const kAiOrdrId   = "$Id: ai_ordr.cpp 2001/9/10 18:14:44";

DeliveryOrder::DeliveryOrder()
    : mDeadline(GetAiGameTime() + 900.0), mCreateTime(GetAiGameTime()) {
    // GetAiGameTime зовётся дважды (для mDeadline и mCreateTime); между вызовами
    // игровое время не движется.
}

// "Цена времени" маршрута заказа: 0.1 * длина маршрута.
void CalcOrderRouteValue(DeliveryOrder* order, PositionId from) {
    double routeLen = 0.0;

    // Опорный узел - ровно mUnloadNodeId, без запасного поиска по точкам города.
    AI_Town* const dest = gTowns[static_cast<size_t>(order->mDestTownId)];
    RouteLengthBetweenPositions(0, from, PositionId(dest->mUnloadNodeId), &routeLen);
    order->mDeliveryTime = 0.1 * routeLen;
}

// Общий хвост расчёта вместимости: масса и объём урезаются друг о друга через
// плотность упаковки, берётся 0.85, считается число упаковок. NaN попадает в
// выход без санации.
void FitCapacityToMerchandise(double* outLoad, double* outVolume, double* outCount, const Merchandise* merch) {
    // Объём кузова, пересчитанный в массу через плотность упаковки.
    const double loadByVolume = *outVolume * merch->mUnitWeight / merch->mUnitVolume;
    if (!(loadByVolume >= *outLoad)) {
        *outLoad = loadByVolume;
    }

    // ...и обратно: масса, пересчитанная в объём.
    const double volumeByLoad = merch->mUnitVolume * *outLoad / merch->mUnitWeight;
    if (!(volumeByLoad >= *outVolume)) {
        *outVolume = volumeByLoad;
    }

    *outLoad   = *outLoad * 0.85;
    *outVolume = *outVolume * 0.85;
    // Число упаковок = масса / масса одной упаковки.
    *outCount = *outLoad / merch->mUnitWeight;
}

void CalcOrderCapacity(int32 evehIndex, double* outLoad, double* outVolume, double* outCount, const Merchandise* merch) {
    EVehicle_GetLoadAndVolume(evehIndex, outLoad, outVolume);
    FitCapacityToMerchandise(outLoad, outVolume, outCount, merch);
}

// Округление до double - только у base, дальше цепочка без промежуточных
// округлений. (1.0 - mRewardDiscount) + 0.2 - именно в этом порядке:
// 1.2 - mRewardDiscount даёт другое округление. Проверки на ноль срабатывают
// и на NaN.
void CalcOrderReward(PlayerId player, DeliveryOrder* order, uint8 statusBonus, uint8 deliveryBonus) {
    // Заказ с негодным индексом товара не оценивается
    if (!FindMerchandiseByIndex(order->mMerchId)) {
        return;
    }
    const Merchandise& merch = gMerchandises[static_cast<size_t>(order->mMerchId)];

    const double base = std::sqrt(merch.mValueScale * order->mQuantity) * ((1.0 - merch.mRewardDiscount) + 0.2);

    // Дистанция маршрута ещё не посчитана (либо испорчена NaN) - досчитать.
    if (order->mRouteDistance == 0.0 || std::isnan(order->mRouteDistance)) {
        // Заказ с негодным индексом города назначения не оценивается
        const AI_Town* const dest = FindTownByIndex(order->mDestTownId);
        if (!dest) {
            return;
        }
        const int32 destNodeId = dest->mUnloadNodeId;
        if (destNodeId == -1) {
            // severity 100 - фатальный ассерт (printAimsLog завершает игру).
            PrintAimsLog(45, 100, kAiOrdrFile, kAiOrdrId, 135, "Unload node not present for town", dest->mDisplayName.data(), gPoolFreeListsText);
        }

        const AI_Town* const pickup = FindTownByIndex(order->mPickupTownId);
        if (pickup && static_cast<size_t>(order->mDestTownId) < pickup->mRouteDistanceCache.size()) {
            // Кеш расстояний города погрузки, не живая трассировка.
            order->mRouteDistance =
                pickup->mRouteDistanceCache[static_cast<size_t>(order->mDestTownId)];
        } else {
            PositionId destPos(destNodeId);
            double routeLen = 0.0;
            RouteLengthBetweenPositions(0, order->mPickupPos, destPos, &routeLen);
            order->mRouteDistance = routeLen;
        }
    }

    // 115.0 - значение по умолчанию ("игрока нет", спавн презентов); 40.0 -
    // только на ветках-исключениях, в том числе при отсутствии PVEH.
    double rate = 115.0;
    if (player != gPlayersPool.end()) {
        const VehicleOrders* const veh = player->mTractorOrders;
        if (!veh || veh->mId == VehicleId()) {
            rate = 40.0;
        } else {
            const int32 kind = gEVehicles[static_cast<size_t>(veh->mId)]->mKind;
            if (kind != EVehicle::kLorry && kind != EVehicle::kTractor) {
                rate = 40.0;
            }
        }
    }

    double value = (order->mRouteDistance * rate) * 0.001 + base;
    value        = value * 3.0;

    // Пустой заказ ничего не стоит; NaN-количество сюда же.
    if (order->mQuantity == 0.0 || std::isnan(order->mQuantity)) {
        value = 0.0;
    }
    if (statusBonus && order->mStatus != DeliveryOrder::kStatusTownOrder) {
        value = value * 1.2;
    }
    if (deliveryBonus) {
        value = value * 1.5;
    }
    if (order->mStatus == DeliveryOrder::kStatusPresentCargo || (statusBonus && !deliveryBonus)) {
        value = value * 4.0;
    }
    order->mReward = value;
}

// Сериализация заказа в поток состояния. Порядок в потоке не равен порядку
// полей: позиция погрузки идёт своей внутренней перестановкой, mIntegrity -
// перед mDeadline, mMerch2Id и mMerchSwapped - в самом конце, после блока точек
// маршрута. mMafiaCoverRoll в поток не идёт: добавить его - сломать формат.
void DeliveryOrder::WriteInetData(std::vector<char>* out) {
    InetWriteRaw(*out, mMerchId);
    InetWriteRaw(*out, mDestTownId);
    InetWriteRaw(*out, mPickupTownId);
    InetWritePositionId(*out, mPickupPos); // 7 записей, 36 байт
    InetWriteRaw(*out, mQuantity);
    InetWriteRaw(*out, mReward);
    InetWriteRaw(*out, mIntegrity);
    InetWriteRaw(*out, mDeadline);
    InetWriteRaw(*out, mCreateTime);
    InetWriteRaw(*out, mDeliveryTime);
    InetWriteRaw(*out, mStatus);
    InetWriteRaw(*out, mRouteDistance);
    WriteWaypoints(out); // + mCompetitorsOut
    InetWriteRaw(*out, mMerch2Id);
    InetWriteRaw(*out, mMerchSwapped);
}

// Формат: count(4) + на каждую точку либо dword 0 (хендл игрока равен
// gPlayersPool.end()), либо длина имени(4) и само имя, а в конце -
// mCompetitorsOut(4). Имя берётся из записи игрока по хендлу, Waypoint::mName в
// поток не идёт. Длина - size() байтового вектора, то есть strlen + 1:
// терминатор уезжает в поток, читатель ждёт того же.
void DeliveryOrder::WriteWaypoints(std::vector<char>* out) {
    const int32 count = static_cast<int32>(mWaypoints.size());
    InetWriteRaw(*out, count);

    for (int32 i = 0; i < count; ++i) {
        const Waypoint& wp = mWaypoints[static_cast<size_t>(i)];
        if (wp.mPlayer == gPlayersPool.end()) {
            const int32 zero = 0;
            InetWriteRaw(*out, zero);
            continue;
        }

        const std::vector<char>& name = wp.mPlayer->mName;
        const int32 len               = static_cast<int32>(name.size());
        InetWriteRaw(*out, len);
        for (int32 b = 0; b < len; ++b) {
            InetWriteRaw(*out, name[static_cast<size_t>(b)]);
        }
    }

    InetWriteRaw(*out, mCompetitorsOut);
}

// Вектор точек маршрута: счётчик и count раз "временная точка -> имя ->
// push_back копии". Временная точка всегда собирается с mPlayer = end().
static void ReadWaypointVector(char** data, std::vector<Waypoint>* dest) {
    // Точка занимает в потоке не меньше 4 байт (длина имени)
    const uint32 count = InetReadCount(data, 4);

    dest->clear();
    dest->reserve(count);

    for (uint32 i = count; i != 0; --i) {
        Waypoint wp;
        wp.mPlayer = gPlayersPool.end();

        InetReadString(data, &wp.mName);

        dest->push_back(wp);
    }
}

// Вектор точек маршрута и mCompetitorsOut.
void DeliveryOrder::ReadWaypoints(char** data) {
    ReadWaypointVector(data, &mWaypoints);
    InetReadRaw(data, &mCompetitorsOut);
}

// Все игроки пула снимаются с соревнования. Предикат удаления без побочных
// эффектов, поэтому однопроходный обход с тем же порядком удалений эквивалентен
void DeliveryOrder::SyncCompetitors(PlayerId owner) {
    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        DropPlayerFromCompetition(it);
    }

    const DeliveryOrder* const ownerOrder = GetAiPlayerVehData(&*owner);
    if (!ownerOrder) {
        return;
    }
    // Из копии заказа читаются только груз и город назначения
    const int32 merchId    = ownerOrder->mMerchId;
    const int32 destTownId = ownerOrder->mDestTownId;

    for (auto wp = mWaypoints.begin(); wp != mWaypoints.end();) {
        if (IsPlayerIdInvalid(wp->mPlayer)) {
            wp = mWaypoints.erase(wp);
            continue;
        }
        AI_Player& ai                    = *wp->mPlayer;
        const DeliveryOrder* const other = GetAiPlayerVehData(&ai);
        if (other && other->mMerchId == merchId && other->mDestTownId == destTownId) {
            ++wp;
            continue;
        }
        ++mCompetitorsOut;
        wp = mWaypoints.erase(wp);
    }

    for (Waypoint& wp : mWaypoints) {
        MarkPlayerAsCompetitor(wp.mPlayer);
    }
    gCompetitionArrivals = mCompetitorsOut;
}

void DeliveryOrder::SnapshotCompetitors() {
    mCompetitorsOut = gCompetitionArrivals;
    mWaypoints.clear();
    for (PlayerIdNode* node : gCompetitionPlayers) {
        mWaypoints.push_back(Waypoint {PlayerId(node), std::vector<char>()});
    }
}

// Порядок в потоке зеркалит WriteInetData, включая перестановки.
void DeliveryOrder::ReadInetData(char** data) {
    InetReadRaw(data, &mMerchId);
    InetReadRaw(data, &mDestTownId);
    InetReadRaw(data, &mPickupTownId);
    InetReadPositionId(data, &mPickupPos); // 7 чтений, 32 байта
    InetReadRaw(data, &mQuantity);
    InetReadRaw(data, &mReward);
    InetReadRaw(data, &mIntegrity);
    InetReadRaw(data, &mDeadline);
    InetReadRaw(data, &mCreateTime);
    InetReadRaw(data, &mDeliveryTime);
    InetReadRaw(data, &mStatus);
    InetReadRaw(data, &mRouteDistance);
    ReadWaypoints(data); // + mCompetitorsOut
    InetReadRaw(data, &mMerch2Id);
    InetReadRaw(data, &mMerchSwapped);
}

// NaN в elapsed проходит как ноль; reward > 0 - упорядоченное сравнение.
double DeliveryOrder::GetRewardWithBonus(double elapsed, uint8 flag) const {
    double reward = mReward;
    if (flag && !(elapsed < 0.0 || elapsed > 0.0) && reward > 0.0 && mStatus == kStatusTownOrder) {
        reward = reward * 1.5;
    }
    return reward;
}

double DeliveryOrder::GetForfeit() const {
    const Merchandise* const merch = FindMerchandiseByIndex(mMerchId);
    if (!merch) {
        return 0.0;
    }
    return std::sqrt(merch->mValueScale * mQuantity) * 10.0;
}

double DeliveryOrder::GetDamageCost() const {
    const Merchandise* const merch = FindMerchandiseByIndex(mMerchId);
    if (!merch) {
        return 0.0;
    }
    return std::sqrt(merch->mValueScale * mQuantity) * (1.0 - mIntegrity) * 10.0;
}

double DeliveryOrder::GetWorth(double elapsed, uint8 flag) const {
    const double forfeit = GetForfeit();
    const double intact  = forfeit - GetDamageCost();
    return GetRewardWithBonus(elapsed, flag) + intact;
}

// Вместимость под груз с учётом техники игрока.

void GetPlayerCargoCapacity(PlayerId player, double* outLoad, double* outVolume) {
    *outLoad   = 0.0;
    *outVolume = 0.0;

    AI_Player& ai = *player;

    const VehicleOrders* const pveh = ai.mTractorOrders;
    if (pveh && pveh->mId != VehicleId()) {
        EVehicle_AccumLoadAndVolume(pveh->mId, outLoad, outVolume);
    }

    const VehicleOrders* const sveh = ai.mTrailerOrders;
    if (sveh && sveh->mId != VehicleId()) {
        double scratchLoad = 0.0;
        EVehicle_AccumLoadAndVolume(sveh->mId, &scratchLoad, outVolume);
    }
}

// 0x41BF10 - вместимость обеих машин игрока (плюс техника evehIndex)
// под груз merch, без вычета уже загруженного.
static void CalcPlayerTotalCapacity(PlayerId player, double* outLoad, double* outVolume, double* outCount, const Merchandise* merch, int32 evehIndex) {
    GetPlayerCargoCapacity(player, outLoad, outVolume);
    if (evehIndex != -1) {
        EVehicle_AccumLoadAndVolume(evehIndex, outLoad, outVolume);
    }
    FitCapacityToMerchandise(outLoad, outVolume, outCount, merch);
}

void CalcPlayerOrderCapacity(PlayerId player, double* outLoad, double* outVolume, double* outCount, const Merchandise* merch, int32 evehIndex) {
    GetPlayerCargoCapacity(player, outLoad, outVolume);
    if (evehIndex != -1) {
        EVehicle_AccumLoadAndVolume(evehIndex, outLoad, outVolume);
    }

    double usedLoad;
    double usedVolume;
    CalcCargoWeightAndVolume(player, &usedLoad, &usedVolume);
    *outLoad   = *outLoad - usedLoad;
    *outVolume = *outVolume - usedVolume;

    FitCapacityToMerchandise(outLoad, outVolume, outCount, merch);
}

void RefreshOrderForPlayer(PlayerId player, DeliveryOrder* order, int32 evehIndex) {
    if (!FindMerchandiseByIndex(order->mMerchId)) {
        return;
    }
    double load   = 0.0;
    double volume = 0.0;
    double count  = 0.0;
    CalcPlayerTotalCapacity(player, &load, &volume, &count, &gMerchandises[static_cast<size_t>(order->mMerchId)], evehIndex);

    order->mQuantity = count;
    // NaN тоже уходит в ассерт
    if (!(count >= 0.0)) {
        PrintAimsLog(0, 512, kAiMainFile, kAiMainId, 6208, "Q<0", gPoolFreeListsText, gPoolFreeListsText);
    }
    CalcOrderReward(player, order, 1, 1);
}

// Заполнение заказа по грузу и прибыль заказа.

void InitOrderFromCargo(DeliveryOrder* order, const TownOrder* cargo, int32 pickupTownId, PositionId pos, double count) {
    order->mMerchId      = cargo->mMerchId;
    order->mMerch2Id     = cargo->mMerch2Id;
    order->mMerchSwapped = cargo->mMerchSwapped;
    order->mDestTownId   = cargo->mDestTownId;
    order->mStatus       = DeliveryOrder::kStatusTownOrder;
    order->mDeadline     = GetAiGameTime() + cargo->mBaseValue;
    order->mPickupTownId = pickupTownId;
    order->mPickupPos    = pos;
    order->mCreateTime   = GetAiGameTime();
    order->mQuantity     = count;
    order->mIntegrity    = 1.0;

    // NaN тоже уходит в ассерт; severity 512 - не фатально
    if (!(count >= 0.0)) {
        PrintAimsLog(0, 512, kAiOrdrFile, kAiOrdrId, 244, "Q<0", gPoolFreeListsText, gPoolFreeListsText);
    }

    // Негодный индекс города назначения уходит в тот же фатальный ассерт.
    const AI_Town* const dest = FindTownByIndex(order->mDestTownId);
    const int32 destNodeId    = dest ? dest->mUnloadNodeId : -1;
    if (destNodeId == -1) {
        PrintAimsLog(45, 100, kAiOrdrFile, kAiOrdrId, 248, "Unload node not present for town", dest ? dest->mDisplayName.data() : gPoolFreeListsText, gPoolFreeListsText);
    }

    double routeLen = 0.0;
    RouteLengthBetweenPositions(0, order->mPickupPos, PositionId(destNodeId), &routeLen);
    order->mRouteDistance = routeLen;
    order->mDeliveryTime  = cargo->mBaseValue;
}

double GetOrderProfit(const DeliveryOrder* order, double elapsed, uint8 flag, double* outReward, double* outDamage) {
    const double damage = order->GetDamageCost();
    // Ассерт при damage > 1e8, при отрицательном и при NaN
    if (damage > 100000000.0 || !(damage >= 0.0)) {
        PrintAimsLog(0, 200, kAiOrdrFile, kAiOrdrId, 187, "Internal error 09458", gPoolFreeListsText, gPoolFreeListsText);
    }
    if (outDamage) {
        *outDamage = damage;
    }

    const double reward = order->GetRewardWithBonus(elapsed, flag);
    if (outReward) {
        *outReward = reward;
    }

    const double profit = reward - damage;
    // Ассерт при profit < -1e-8 и при NaN
    if (!(profit >= -1e-08)) {
        PrintAimsLog(0, 200, kAiOrdrFile, kAiOrdrId, 201, "Internal error 09459", gPoolFreeListsText, gPoolFreeListsText);
    }
    return profit;
}

// Заказ протух при now > mDeadline, NaN-дедлайн живёт.
// После каждого удаления обход начинается с начала вектора; время берётся заново
// на каждой проверке.
char ExpireOrders(std::vector<DeliveryOrder>* orders, double* ioPenalty) {
    char removed = 0;
    size_t i     = 0;
    while (i < orders->size()) {
        const DeliveryOrder& order = (*orders)[i];
        if (GetAiGameTime() > order.mDeadline) {
            *ioPenalty = order.GetForfeit() + *ioPenalty;
            orders->erase(orders->begin() + i);
            removed = 1;
            i       = 0;
            continue;
        }
        ++i;
    }
    return removed;
}
