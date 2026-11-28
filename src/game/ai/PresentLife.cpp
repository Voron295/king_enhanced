#include "game/ai/PresentLife.h"

#include "game/ai/Player.h"

#include <vector>
// презенты и экономика
#include "game/ai/Present.h"
#include "game/ai/TrashBoxRecord.h"
#include "game/economy/DeliveryOrder.h"
#include "game/economy/PeriodicJob.h" // GetAiGameTime
#include "game/economy/VehicleOrders.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h" // gNodes
#include "game/world/WorldLoad.h"  // gRacePlayerCallback

#include <cmath>
#include <cstring>

// Стареют только припаркованные машины, дорожная техника, брошенные игроком
// полуприцепы и полуприцепы с истёкшими заказами: у остальных mSpawnTime -
// DBL_MAX, и мировые полуприцепы держат только квоты game.cnf.
static const double kParkedMaxAge      = 900.0;
static const double kParkedMinDistance = 2000.0;
static const double kStrayMaxAge       = 1200.0;
static const double kStrayMinDistance  = 5000.0;

// 0x41EFC0
int DestroyPresentSilently(PresentId id) {
    static const char* const kName = "destroyPresentSilently(PresentId present)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPresentIdInvalid(id)) {
        AimsPresentAssert(6794);
    }

    Present* p = *id;

    // Узел дорожной сети снова свободен - его и ищет FindRandomFreePosNode.
    if (p->mNodeId != -1) {
        gNodes[p->mNodeId]->mFlags &= ~dNode::kFlagOccupied;
    }

    switch (p->mFlags & Present::kKindMask) {
        case Present::kFuel:
            --gPresentCountFuel;
            break;
        case Present::kSemitrailer:
            --gPresentCountSemitrailers;
            break;
        case Present::kCargo:
            --gPresentCountContainers;
            break;
        case Present::kSemitrailer | Present::kCargo:
            --gPresentCountMissions;
            break;
        case Present::kParked:
            --gPresentCountParked;
            break;
    }

    // Из реестра уходит только узел: Present с его VehicleOrders и TownOrder
    // не освобождается.
    gPresents.erase(id);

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
    return gStateDumpFile.mPos;
}

// 0x41F170
int RemovePresent(PresentId id) {
    if (IsPresentIdInvalid(id)) {
        AimsPresentAssert(6830);
    }
    PresentId handle = id;
    gRacePlayerCallback(handle.node(), kPresentEventRemove);
    return DestroyPresentSilently(id);
}

// 0x42A370 - истёкшие заказы "миссий"; только полуприцепы, брошенные игроком.
void ExpirePresentOrders() {
    for (PresentId it = gPresents.begin(); it != gPresents.end(); ++it) {
        Present* p = *it;
        if (!p->mDroppedByPlayer || !p->mOrders) {
            continue;
        }
        std::vector<DeliveryOrder>& orders = p->mOrders->mOrders;
        if (orders.empty()) {
            continue;
        }

        double penalty = 0.0; // накопитель неустоек; здесь он никем не читается
        ExpireOrders(&orders, &penalty);
        if (!orders.empty()) {
            continue;
        }

        // Заказов не осталось - "миссия" превращается в обычный полуприцеп и
        // заново начинает отсчёт своего возраста.
        p->mFlags &= ~Present::kCargo;
        p->mSpawnTime = GetAiGameTime();
        ++gPresentCountSemitrailers;
        --gPresentCountMissions;
    }
}

// 0x42A410 - убрать пустые брошенные игроком полуприцепы вдали от него.
void DestroyStraySemitrailers() {
    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        return;
    }
    const dVector3& playerPos = mainPlayer->mCabPos;

    PresentId it = gPresents.begin();
    while (it != gPresents.end()) {
        Present* p = *it;

        if (GetAiGameTime() - p->mSpawnTime > kStrayMaxAge && p->mDroppedByPlayer != 0 && p->mOrders != 0 && p->mOrders->mOrders.empty() && Distance(playerPos, p->mPos) > kStrayMinDistance) {
            RemovePresent(it);
            it = gPresents.begin(); // после удаления обход начинается заново
            continue;
        }
        ++it;
    }
}

// 0x42A510 - убрать давно стоящие припаркованные машины вдали от игрока.
void ExpireParkedCars() {
    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer == gPlayersPool.end()) {
        return;
    }
    const dVector3& playerPos = mainPlayer->mCabPos;

    PresentId it = gPresents.begin();
    while (it != gPresents.end()) {
        Present* p = *it;

        // Дорожная техника тоже несёт kParked, но с kRoadwork - её не трогаем.
        if ((p->mFlags & Present::kRoadwork) == 0 && (p->mFlags & Present::kKindMask) == Present::kParked && GetAiGameTime() - p->mSpawnTime > kParkedMaxAge && Distance(playerPos, p->mPos) > kParkedMinDistance) {
            if (p->mTrashBoxId == -1) {
                PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 10638, "Internal error 09768", "", "");
            }
            --gTrashBoxes[p->mTrashBoxId]->mLiveCount;

            RemovePresent(it);
            it = gPresents.begin(); // после удаления обход начинается заново
            continue;
        }
        ++it;
    }
}
