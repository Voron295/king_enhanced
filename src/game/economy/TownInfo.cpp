#include "game/economy/TownInfo.h"

#include "game/ai/AiWorldStart.h"
#include "game/ai/Player.h" // StateDumpMark
#include "game/core/Ran3.h"
#include "game/economy/AiTown.h"

#include <cstring>

// Время TheGame через gMenuControls.
double FetchGameTimeFromTheGame();

// 0x440BE0 - снимок города: все заказы его доски плюс до четырёх встречных
// заказов других городов. Встречные выбирает свой ran3, посеянный от времени
// TheGame (seed = time * 0.0002), поэтому в пределах одного кадра набор
// стабилен; gAiRan3 не трогается. 40 попыток, пара (город, номер 0..8) не
// повторяется.
static void FillTownInfo(PlayerId player, AI_Town* town, TownInfo* ti) {
    static const char* const kName = "getTownInfo(PlayerId player, AI_Town * town, TownInfo & ti)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    ti->mFlags = town->mFlags;
    ti->mOrders.clear();
    ti->mOrderData = nullptr;
    ti->mName      = town->mDisplayName.data();
    ti->mTownId    = town->mTownId;
    // Без узла позиция - ноль.
    Vector3 pos;
    GetAiTownCoordinates(&pos, town);
    ti->mPos = pos;

    for (int32 i = 0;; ++i) {
        OrderInfo order;
        // 0: заказ есть, -1: номеров дальше нет, иное - слот пуст
        const int32 code = GetTownOrderInfo(player, town->mTownId, i, &order);
        if (code == -1) {
            break;
        }
        if (code == 0) {
            ti->mOrders.push_back(order);
        }
    }

    Ran3State gen;
    std::memset(gen.mTable, 0, sizeof(gen.mTable));
    gen.SeedCommon(static_cast<int32>(static_cast<int64>(FetchGameTimeFromTheGame() * 0.0002)));

    std::vector<int32> seen;
    seen.reserve(40);
    int32 added = 0;
    for (int32 attempt = 0; attempt < 40; ++attempt) {
        const int32 other = PickOtherTown(town, &gen);
        if (other == -1) {
            continue;
        }
        const uint32 orderId = gen.Next() % 9u;
        if (gTowns[static_cast<size_t>(other)] == town) {
            continue;
        }

        const int32 key  = static_cast<int32>(orderId) + 1000 * other;
        bool alreadySeen = false;
        for (const int32 seenKey : seen) {
            if (seenKey == key) {
                alreadySeen = true;
                break;
            }
        }
        if (alreadySeen) {
            continue;
        }
        seen.push_back(key);

        OrderInfo order;
        // Успех виден по mValid, код возврата не читается.
        GetTownOrderInfoAt(player, other, static_cast<int32>(orderId), &order);
        if (order.mValid) {
            ti->mOrders.push_back(order);
            if (++added >= 4) {
                break;
            }
        }
    }

    ti->mOrderCount = static_cast<int32>(ti->mOrders.size());
    ti->mOrderData  = ti->mOrders.data();

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Город не нашёлся - FindTownById отдаёт позицию за концом реестра, и она тут
// же индексирует gTowns.
void GetTownInfo(PlayerId player, int32 townVrIndex, TownInfo* out) {
    static const char* const kName = "getTownInfo(PlayerId player, VrIndex _id, TownInfo & ti)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    FillTownInfo(player, gTowns[static_cast<size_t>(FindTownById(townVrIndex))], out);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}
