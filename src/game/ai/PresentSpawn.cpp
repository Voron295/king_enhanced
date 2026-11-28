#include "game/ai/PresentSpawn.h"

#include "game/ai/AiPick.h"
#include "game/ai/AiWorldStart.h"

#include <vector>
// реестры и экономика
#include "game/ai/EVehicle.h"
#include "game/ai/Player.h"
#include "game/ai/Present.h"
#include "game/ai/TrashBoxRecord.h"
#include "game/config/GameCnfLoad.h" // квоты gSpawnCount*
#include "game/core/Ran3.h"          // gAiRan3
#include "game/economy/AiTown.h"
#include "game/economy/DeliveryOrder.h"
#include "game/economy/Merchandise.h"
#include "game/economy/PeriodicJob.h" // GetAiGameTime
#include "game/economy/VehicleOrders.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h" // gNodes
#include "game/world/WorldLoad.h"  // gRacePlayerCallback

#include <cmath>
#include <cstring>
#include <type_traits>

// 0x41B590 - "цена времени" маршрута контейнера: TownOrder::mBaseValue.
static void CalcContainerRouteValue(TownOrder* cargo, PositionId from) {
    double routeLen = 0.0;

    AI_Town* const dest = gTowns[static_cast<size_t>(cargo->mDestTownId)];
    RouteLengthBetweenPositions(0, from, PositionId(dest->mUnloadNodeId), &routeLen);
    cargo->mBaseValue = 0.1 * routeLen;
}

// 0x45DE10 - случайный свободный узел, имя которого начинается с prefix и
// который не ближе minDistance к точке отсчёта. Не нашлось - end().
static std::vector<dNode*>::iterator FindRandomFreePosNode(const char* prefix, const dVector3& from, double minDistance) {
    return PickRandomIf(
        gNodes.begin(), gNodes.end(), [prefix, &from, minDistance](const dNode* node) {
            if ((node->mFlags & dNode::kFlagOccupied) != 0) {
                return false;
            }
            if (node->mName.empty() || std::strncmp(prefix, node->mName.data(), std::strlen(prefix)) != 0) {
                return false;
            }
            // NaN уходит в пропуск.
            return Distance(from, node->mPos) >= minDistance;
        },
        gAiRan3);
}

// Вес записи реестра "мусора" - 0.75^(число уже живых экземпляров).
static double TrashWeight(const TrashBoxRecord* box, int32 kind) {
    if (box->mKind != kind) {
        return 0.0;
    }
    return std::pow(0.75, static_cast<double>(box->mLiveCount));
}

// 0x41EDE0 - вес записи реестра техники при выборе полуприцепа: 12.0 у
// "STrailerStorm", 1.0 у остальных, умноженное на mSpawnWeight; удваивается,
// если полуприцеп совместим с тягачом главного игрока. С индексом узла
// (фаза pos_base) включается городской фильтр: у города с АЗС берутся только
// цистерны, у остальных - только не цистерны, с множителем x32; несовпадение -
// вес 0. Нет подходящего города - вес без фильтра.
static double EVehicleSpawnWeight(int32 nodeIndex, const EVehicle* ev) {
    if (ev->mKind != EVehicle::kSemitrailer) {
        return 0.0;
    }

    const double base =
        std::strcmp(ev->mTechName.data(), "STrailerStorm") == 0 ? 12.0 : 1.0;
    double w = base * ev->mSpawnWeight;

    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer != gPlayersPool.end()) {
        const int32 tractorId = mainPlayer->mTractorOrders->mId.mId;
        if (static_cast<uint32>(tractorId) < gEVehicles.size()) {
            const EVehicle* tractor = gEVehicles[static_cast<size_t>(tractorId)];
            for (const int32 trailerId : tractor->mTrailerIds) {
                if (trailerId == ev->mIndex) {
                    w = w + w;
                    break;
                }
            }
        }
    }

    if (nodeIndex == -1) {
        return w;
    }

    const AI_Town* town = FindTownByIndex(FindNearestTownFiltered(&gNodes[nodeIndex]->mPos));
    if (!town) {
        return w;
    }
    const bool townSellsFuel = (town->mFlags & AI_Town::kFlagSellsFuel) != 0;
    const bool isTank        = (ev->mIsTank & 1) != 0;
    if (townSellsFuel != isTank) {
        return 0.0;
    }
    return w * 32.0;
}

// Координаты узла, его точка на дорожной сети и пометка узла занятым.
static void AttachPresentToNode(Present* p, int32 nodeIndex) {
    dNode* node = gNodes[nodeIndex];
    p->mPos     = node->mPos;

    p->mPosId = GetPositionIdFromV(&p->mPos);

    gNodes[nodeIndex]->mFlags |= dNode::kFlagOccupied;
}

// 0x41BFA0
static_assert(!std::is_trivially_default_constructible<PresentId>::value,
    "PresentId обязан оставаться НЕтривиальным: только тогда MSVC "
    "возвращает его через скрытый sret-указатель, как бинарное тело "
    "0x41BFA0. Тривиальный хендл поехал бы в eax.");

PresentId RegisterPresent(Present* p) {
    gPresents.insert(gPresents.end(), p);
    PresentId last = gPresents.end();
    --last;
    return last;
}

// Положить презент в реестр и сообщить об этом наружу.
static void RegisterPresentAndNotify(Present* p) {
    PresentId handle = RegisterPresent(p);
    PresentId copy   = handle;
    gRacePlayerCallback(copy.node(), kPresentEventSpawn);
}

// Занять запись реестра "мусора" под этот презент.
static void TakeTrashBox(Present* p, std::vector<TrashBoxRecord*>::iterator picked, int32 line) {
    if (picked == gTrashBoxes.end()) {
        AimsFatal(0, 100, kAiMainFile, kAiMainId, line, "Internal error 9874", "", "");
    }
    p->mTrashBoxId = static_cast<int32>(picked - gTrashBoxes.begin());
    ++(*picked)->mLiveCount;
}

// 0x41D5A0
void SpawnVehiclesAtPosNodes(double minDistance) {
    if (gNodes.empty()) {
        return;
    }

    // Точка отсчёта - главный игрок; без него остаётся начало координат.
    dVector3 playerPos = {0.0, 0.0, 0.0};
    {
        PlayerId probe = GetMainPlayer();
        if (probe != gPlayersPool.end()) {
            PlayerId mainPlayer = GetMainPlayer();
            playerPos           = GetPlayerPos(mainPlayer);
        }
    }

    // --- Фаза 1: цистерны (pos_hidden) --------------------------------------
    for (int32 i = 0; i < 1000; ++i) {
        if (gPresentCountFuel >= gSpawnCountFuel) {
            break;
        }
        const auto node = FindRandomFreePosNode("pos_hidden", playerPos, minDistance);
        if (node == gNodes.end()) {
            break;
        }
        const int32 nodeIndex = static_cast<int32>(node - gNodes.begin());
        if (nodeIndex == -1) {
            break;
        }

        Present* p = new Present();
        p->mNodeId = nodeIndex;
        p->mFlags |= Present::kFuel;
        AttachPresentToNode(p, nodeIndex);
        ++gPresentCountFuel;

        TakeTrashBox(p,
            PickWeighted(gTrashBoxes.begin(), gTrashBoxes.end(), [](const TrashBoxRecord* b) { return TrashWeight(b, TrashBoxRecord::kFuel); }, gAiRan3),
            6573);

        RegisterPresentAndNotify(p);
        if (minDistance == 0.0) {
            DrawLoadingBarSkip3();
        }
    }

    // --- Фаза 2: полуприцепы (pos_base) -------------------------------------
    for (int32 i = 0; i < 1000; ++i) {
        if (gPresentCountSemitrailers >= gSpawnCountSemitrailers) {
            break;
        }
        const auto node = FindRandomFreePosNode("pos_base", playerPos, minDistance);
        if (node == gNodes.end()) {
            break;
        }
        const int32 nodeIndex = static_cast<int32>(node - gNodes.begin());
        if (nodeIndex == -1) {
            break;
        }

        const auto picked =
            PickWeighted(gEVehicles.begin(), gEVehicles.end(), [nodeIndex](const EVehicle* ev) { return EVehicleSpawnWeight(nodeIndex, ev); }, gAiRan3);
        if (picked == gEVehicles.end()) {
            AimsFatal(0, 1, kAiMainFile, kAiMainId, 6596, "Internal error 1945", "", "");
        }
        // Выбранный тип теряет четверть веса - чтобы мир не заполнялся
        // одинаковыми прицепами.
        (*picked)->mSpawnWeight = (*picked)->mSpawnWeight * 0.75;
        const int32 evehIndex   = static_cast<int32>(picked - gEVehicles.begin());

        Present* p = new Present();
        p->mNodeId = nodeIndex;
        p->mOrders = new VehicleOrders(VehicleId(evehIndex));
        p->mFlags |= Present::kSemitrailer;
        AttachPresentToNode(p, nodeIndex);
        ++gPresentCountSemitrailers;

        RegisterPresentAndNotify(p);
        if (minDistance == 0.0) {
            DrawLoadingBarSkip3();
        }
    }

    // --- Фаза 3: гружёные полуприцепы - "миссии" (pos_road) -----------------
    for (int32 i = 0; i < 1000; ++i) {
        if (gPresentCountMissions >= gSpawnCountMissions) {
            break;
        }
        const auto node = FindRandomFreePosNode("pos_road", playerPos, minDistance);
        if (node == gNodes.end()) {
            break;
        }
        const int32 nodeIndex = static_cast<int32>(node - gNodes.begin());
        if (nodeIndex == -1) {
            break;
        }

        // Городской фильтр веса отключён.
        const auto picked =
            PickWeighted(gEVehicles.begin(), gEVehicles.end(), [](const EVehicle* ev) { return EVehicleSpawnWeight(-1, ev); }, gAiRan3);
        if (picked == gEVehicles.end()) {
            AimsFatal(0, 1, kAiMainFile, kAiMainId, 6627, "Internal error 1945", "", "");
        }
        EVehicle* ev          = *picked;
        ev->mSpawnWeight      = ev->mSpawnWeight * 0.75;
        const int32 evehIndex = static_cast<int32>(picked - gEVehicles.begin());

        Present* p = new Present();
        p->mNodeId = nodeIndex;
        p->mOrders = new VehicleOrders(VehicleId(evehIndex));
        p->mFlags |= Present::kSemitrailer | Present::kCargo;
        AttachPresentToNode(p, nodeIndex);
        ++gPresentCountMissions;

        // Заказ строится в локали и копируется в блок заказов презента.
        DeliveryOrder order;

        const TownId townIndex = FindNearestTown(&p->mPos);
        AI_Town* fromTown      = FindTownByIndex(townIndex);

        int32 merchId;
        if ((ev->mIsTank & 1) != 0) {
            // Цистерне - только топливо.
            merchId = PickMerchandiseByFlags(Merchandise::kFuel, Merchandise::kFuel);
        } else {
            merchId = fromTown ? PickTownMerchandise(fromTown, 0, Merchandise::kFuel) : -1;
            if (merchId == -1) {
                if (AI_Town* const otherTown = FindTownByIndex(FindNearestOtherTown(townIndex))) {
                    fromTown = otherTown;
                    merchId  = PickTownMerchandise(fromTown, 0, Merchandise::kFuel);
                }
                if (merchId == -1) {
                    merchId = PickMerchandiseByFlags(0, Merchandise::kFuel);
                }
            }
        }
        if (!fromTown || static_cast<uint32>(merchId) >= gMerchandises.size()) {
            break;
        }
        order.mMerchId = merchId;

        order.mDestTownId = PickDestinationTown(fromTown, merchId, &gAiRan3);
        if (order.mDestTownId == -1) {
            break;
        }

        order.mPickupPos = p->mPosId;
        CalcOrderRouteValue(&order, p->mPosId);
        order.mDeliveryTime = order.mDeliveryTime * 1.3;
        order.mStatus       = DeliveryOrder::kStatusMission;

        double capLoad   = 0.0;
        double capVolume = 0.0;
        double count     = 0.0;
        CalcOrderCapacity(p->mOrders->mId, &capLoad, &capVolume, &count, &gMerchandises[merchId]);
        order.mQuantity = count;
        if (!(count >= 0.0)) {
            PrintAimsLog(0, 512, kAiMainFile, kAiMainId, 6688, "Q<0", "", "");
        }

        // Награда считается не для конкретного игрока.
        const PlayerId noPlayer = gPlayersPool.end();
        CalcOrderReward(noPlayer, &order, 1, 1);

        p->mOrders->mOrders.push_back(order);

        RegisterPresentAndNotify(p);
        if (minDistance == 0.0) {
            DrawLoadingBarSkip3();
        }
    }

    // --- Фаза 4: контейнеры (pos_hidden) ------------------------------------
    for (int32 i = 0; i < 1000; ++i) {
        if (gPresentCountContainers >= gSpawnCountContainers) {
            break;
        }
        const auto node = FindRandomFreePosNode("pos_hidden", playerPos, minDistance);
        if (node == gNodes.end()) {
            break;
        }
        const int32 nodeIndex = static_cast<int32>(node - gNodes.begin());
        if (nodeIndex == -1) {
            break;
        }

        // Любой груз, кроме топлива. Контейнер без груза или без города
        // назначения не создаётся.
        const int32 merchId = PickMerchandiseByFlags(0, Merchandise::kFuel);
        if (merchId == -1) {
            break;
        }
        const int32 destTown = PickTownSellingMerchandise(merchId);
        if (destTown == -1) {
            break;
        }

        Present* p = new Present();
        p->mNodeId = nodeIndex;
        p->mFlags |= Present::kCargo;
        gNodes[nodeIndex]->mFlags |= dNode::kFlagOccupied;
        {
            dNode* n  = gNodes[nodeIndex];
            p->mPos   = n->mPos;
            p->mPosId = GetPositionIdFromV(&p->mPos);
        }
        ++gPresentCountContainers;

        TownOrder* cargo     = new TownOrder;
        cargo->mMerchId      = merchId;
        cargo->mMerch2Id     = -1;
        cargo->mMerchSwapped = -1;
        cargo->mDestTownId   = destTown;
        cargo->mExpireTime   = 0.0;
        cargo->mBaseValue    = 0.0;
        p->mCargo            = cargo;

        // Позиция контейнера - ближайшая к узлу точка дорожной сети.
        PositionId byNode(nodeIndex);

        dVector3 world    = GetCoordinatesByPosIdD(byNode);
        PositionId onRoad = GetPositionIdFromV(&world);
        CalcContainerRouteValue(p->mCargo, onRoad);

        TakeTrashBox(p,
            PickWeighted(gTrashBoxes.begin(), gTrashBoxes.end(), [](const TrashBoxRecord* b) { return TrashWeight(b, TrashBoxRecord::kContainer); }, gAiRan3),
            6734);

        RegisterPresentAndNotify(p);
        if (minDistance == 0.0) {
            DrawLoadingBarSkip3();
        }
    }

    // --- Фаза 5: припаркованные машины (pos_parking) ------------------------
    for (int32 i = 0; i < 1000; ++i) {
        if (gPresentCountParked >= gSpawnCountParkings) {
            break;
        }
        const auto node = FindRandomFreePosNode("pos_parking", playerPos, minDistance);
        if (node == gNodes.end()) {
            break;
        }
        const int32 nodeIndex = static_cast<int32>(node - gNodes.begin());
        if (nodeIndex == -1) {
            break;
        }

        Present* p = new Present();
        p->mNodeId = nodeIndex;
        p->mFlags |= Present::kParked;
        AttachPresentToNode(p, nodeIndex);
        ++gPresentCountParked;

        TakeTrashBox(p,
            PickWeighted(gTrashBoxes.begin(), gTrashBoxes.end(), [](const TrashBoxRecord* b) { return TrashWeight(b, TrashBoxRecord::kParked); }, gAiRan3),
            6766);

        // По времени появления expireParkedCars их и убирает.
        p->mSpawnTime = GetAiGameTime();

        RegisterPresentAndNotify(p);
        if (minDistance == 0.0) {
            DrawLoadingBarSkip3();
        }
    }
}

// 0x41EFB0 - тело job'а "updatePresents" (период 7 с). Нулевой радиус бывает
// только на загрузке уровня - тогда же тикает полоса прогресса.
void UpdatePresents() {
    SpawnVehiclesAtPosNodes(700.0);
}

// 0x41D260 - дорожная техника на заданном узле; рулетка по роду kRoadwork.
void SpawnRoadworkAtNode(int32 nodeIndex) {
    if (nodeIndex == -1) {
        return;
    }
    if ((gNodes[nodeIndex]->mFlags & dNode::kFlagOccupied) != 0) {
        AimsFatal(0, 1, kAiMainFile, kAiMainId, 6512, "Internal error 08321", "", "");
    }

    Present* p = new Present();
    p->mNodeId = nodeIndex;
    p->mFlags |= Present::kRoadwork | Present::kParked;
    AttachPresentToNode(p, nodeIndex);
    ++gPresentCountParked;

    const auto picked = PickWeighted(gTrashBoxes.begin(), gTrashBoxes.end(), [](const TrashBoxRecord* b) { return TrashWeight(b, TrashBoxRecord::kRoadwork); }, gAiRan3);
    if (picked == gTrashBoxes.end()) {
        AimsFatal(0, 1, kAiMainFile, kAiMainId, 6529, "Internal error 08322", "", "");
    }
    p->mTrashBoxId = static_cast<int32>(picked - gTrashBoxes.begin());
    ++(*picked)->mLiveCount;

    p->mSpawnTime = GetAiGameTime();

    RegisterPresentAndNotify(p);
}
