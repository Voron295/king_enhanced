#include "game/economy/AiTown.h"

#include "core/GameHeap.h"            // gPoolFreeListsText
#include "core/Log.h"                 // WriteDebugWarning
#include "game/ai/AiPick.h"           // PickRandomIf (жребий города)
#include "game/ai/AiWorldStart.h"     // SearchForNodeId
#include "game/ai/Player.h"           // PrintAimsLog, kAiMainFile/kAiMainId
#include "game/config/GameCnfLoad.h"  // gGameMode (доски заказов - только карьера)
#include "game/core/Ran3.h"           // gAiRan3 (жребий города)
#include "game/economy/Merchandise.h" // gMerchandises (флаг kFuel груза)
#include "game/economy/PeriodicJob.h" // GetAiGameTime
#include "game/road/Road.h"           // dNode
#include "game/road/RoadGlobals.h"    // gNodes
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"   // SchemePair_Car/Cdr, Scheme_Nth
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h" // SchemeSymbol_NameEquals

#include <cmath>
#include <string.h>

AI_Town::AI_Town(const char* keyName) {
    // Имя хранится вместе с завершающим '\0'
    mName.insert(mName.end(), keyName, keyName + strlen(keyName) + 1);
}

// ----------------------------------------------------------------------------
//  Список точек города: ( ( node "<имя узла>" <флаги...> ) ... )
// ----------------------------------------------------------------------------
static void ParseTownNodes(AI_Town* town, SchemeValue& list) {
    while (static_cast<uint8>(list.mTag) == kSchemeTagPair) {
        SchemeValue item = SchemePair_Car(list);

        bool isNode;
        {
            SchemeValue head = SchemePair_Car(item);
            isNode           = SchemeSymbol_NameEquals(&head, "node");
        }

        if (isNode) {
            Scheme_AdvanceCdr(item);

            SchemeStringPtr nodeName;
            {
                SchemeValue head = SchemePair_Car(item);
                nodeName         = SchemeStringPtr(head);
            }

            // Точка добавляется всегда - даже если имени узла нет или узел не
            // нашёлся; тогда в ней mNodeId = -1 (PublishTownNodes такие
            // пропускает).
            town->mNodes.push_back(TownNode());

            if (nodeName.mTag || nodeName.mObj) {
                const char* text = static_cast<SchemeString*>(nodeName.Deref())->GetText();
                if (strlen(text)) {
                    const int32 nodeId =
                        SearchForNodeId(
                            static_cast<SchemeString*>(nodeName.Deref())->GetText());
                    town->mNodes.back().mNodeId = nodeId;
                    // kFlagIsolated - узел не связан дорогами.
                    // severity 200 - предупреждение, игра продолжается.
                    if (nodeId != -1 && (gNodes[static_cast<size_t>(nodeId)]->mFlags & dNode::kFlagIsolated) != 0) {
                        PrintAimsLog(0, 200, kAiMainFile, kAiMainId, 2949, "Isolated node used as a town node ", static_cast<SchemeString*>(nodeName.Deref())->GetText(), "");
                    }
                }
            }

            Scheme_AdvanceCdr(item);

            // Хвост записи - символы-флаги. nil пропускается молча, неизвестный
            // символ - тоже (диагностики нет).
            while (static_cast<uint8>(item.mTag) == kSchemeTagPair) {
                SchemeValue flag = SchemePair_Car(item);
                if (flag.mTag || flag.mObj) {
                    TownNode& back = town->mNodes.back();
                    if (SchemeSymbol_NameEquals(&flag, "unload")) {
                        back.mFlags |= TownNode::kUnload;
                    } else if (SchemeSymbol_NameEquals(&flag, "hidden")) {
                        back.mFlags |= TownNode::kHidden;
                    } else if (SchemeSymbol_NameEquals(&flag, "fuel")) {
                        back.mFlags |= TownNode::kFuel;
                    } else if (SchemeSymbol_NameEquals(&flag, "dummy")) {
                        back.mFlags |= TownNode::kDummy;
                    }
                }
                Scheme_AdvanceCdr(item);
            }
        }

        Scheme_AdvanceCdr(list);
    }
}

// ----------------------------------------------------------------------------
//  Картографический блок записи: одиночная строка задаёт узел-метку города,
//  вложенный список строк наполняет очередной mNodeLists[i]. Всё прочее
//  (в стоке у большинства городов там одно число) молча пропускается.
// ----------------------------------------------------------------------------
static void ParseTownMapBlock(AI_Town* town, SchemeValue& list) {
    if (static_cast<uint8>(list.mTag) != kSchemeTagPair) {
        return;
    }
    // Вложенные списки сверх ёмкости mNodeLists пропускаются
    size_t groupIndex = 0;

    do {
        SchemeValue item = SchemePair_Car(list);

        if (static_cast<uint8>(item.mTag) == kSchemeTagString) {
            SchemeStringPtr text(item);
            town->mCenterNodeId =
                SearchForNodeId(static_cast<SchemeString*>(text.Deref())->GetText());
        } else if (static_cast<uint8>(item.mTag) == kSchemeTagPair) {
            if (groupIndex < ARRAY_SIZE(town->mNodeLists)) {
                std::vector<int32>& group = town->mNodeLists[groupIndex];
                SchemeValue sub           = item;
                while (static_cast<uint8>(sub.mTag) == kSchemeTagPair) {
                    SchemeValue elem = SchemePair_Car(sub);
                    if (static_cast<uint8>(elem.mTag) == kSchemeTagString) {
                        SchemeStringPtr text(elem);
                        group.push_back(
                            SearchForNodeId(
                                static_cast<SchemeString*>(text.Deref())->GetText()));
                    }
                    Scheme_AdvanceCdr(sub);
                }
            }
            ++groupIndex;
        }

        Scheme_AdvanceCdr(list);
    } while (static_cast<uint8>(list.mTag) == kSchemeTagPair);
}

AI_Town* LoadTownFromScheme(SchemeValue entry) {
    // [0] - ключевое слово `town`, просто пропускается.
    Scheme_AdvanceCdr(entry);

    // [1] - ключ записи, символ (тег 9 требуется).
    SchemeSymbolPtr key;
    {
        SchemeValue head = SchemePair_Car(entry);
        key              = SchemeSymbolPtr(head);
    }

    AI_Town* town = new AI_Town(static_cast<SchemeSymbol*>(key.Deref())->GetName());

    Scheme_AdvanceCdr(entry);

    // [2] - отображаемое имя. Тег не проверяется.
    {
        SchemeValue head   = SchemePair_Car(entry);
        town->mDisplayName = static_cast<SchemeString*>(head.mObj)->mText;
    }

    Scheme_AdvanceCdr(entry);

    // [3] - id города. Тег тоже не проверяется.
    {
        SchemeValue head = SchemePair_Car(entry);
        town->mTownId    = static_cast<int32>(
            static_cast<SchemeNumber*>(head.mObj)->ToInt64());
    }

    Scheme_AdvanceCdr(entry);

    // [4] - необязательное число -> mFlags. Слот потребляется в любом случае.
    {
        bool isNumber;
        {
            SchemeValue head = SchemePair_Car(entry);
            isNumber         = (static_cast<uint8>(head.mTag) == kSchemeTagNumber);
        }
        if (isNumber) {
            SchemeValue head = SchemePair_Car(entry);
            town->mFlags     = static_cast<int32>(
                static_cast<SchemeNumber*>(head.mObj)->ToInt64());
        }
    }

    Scheme_AdvanceCdr(entry);

    // [5] - список точек города.
    {
        SchemeValue list = SchemePair_Car(entry);
        ParseTownNodes(town, list);
    }

    Scheme_AdvanceCdr(entry); // [6] - слот целиком пропускается (в стоке пустой список)
    Scheme_AdvanceCdr(entry);

    // [7] - список товаров: ( ( <символ груза> <число> ) ... ).
    // Второй элемент пары не читается - берётся только Nth 0.
    {
        SchemeValue list = SchemePair_Car(entry);
        while (static_cast<uint8>(list.mTag) == kSchemeTagPair) {
            SchemeValue item = SchemePair_Car(list);

            int32 merchId;
            {
                SchemeValue nth = Scheme_Nth(0, item);          // копию item потребляет Nth
                SchemeSymbolPtr symbol(nth);
                merchId = FindMerchandiseIndexBySymbol(symbol); // копию потребляет поиск
            }
            town->mMerchIds.push_back(merchId);

            Scheme_AdvanceCdr(list);
        }
    }

    Scheme_AdvanceCdr(entry);

    // [8] - картографический блок.
    {
        SchemeValue list = SchemePair_Car(entry);
        ParseTownMapBlock(town, list);
    }

    return town;
}

// formOrders работает только со слотами доски: из заказа читает лишь
// TownOrder::mExpireTime, заполняет слоты fillTownOrder.

// 0x41B570 - mBaseValue = кеш расстояния города погрузки до города
// назначения * 0.1.
static void SetTownOrderBaseValue(TownOrder* order, const AI_Town* from) {
    order->mBaseValue = from->mRouteDistanceCache[static_cast<size_t>(order->mDestTownId)] * 0.1;
}

// 0x429A10 - доля главного игрока в рейтинге рынка строго больше 0.25 (NaN - нет).
static bool IsMainPlayerShareAboveQuarter() {
    return GetMainPlayer()->mRatingShare > 0.25;
}

// 0x41B610 - завести в пустом слоте новый заказ. orderType - номер слота точки:
// у слота 1 груз ассортимента с флагом kCars, у слота 0 - kTrucks; точка-заправка
// берёт топливо. Порядок шагов gAiRan3: жребий груза, жребий города назначения,
// срок жизни, шанс контрабанды (только при доле главного игрока > 0.25), жребий
// контрабандного груза.
static void fillTownOrder(TownOrder** slot, TownNode* node, AI_Town* town, int32 orderType) {
    static const char* const kName = "fillTownOrder(TownOrder * & _to, TownNode & node, AI_Town * st, int orderType)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    const int32 kindFlag = orderType != 1 ? Merchandise::kTrucks : Merchandise::kCars;

    TownOrder* order = nullptr;
    *slot            = nullptr;
    // Повтор, пока new не вернёт блок.
    for (int32 tries = 0; !order;) {
        const int32 merchId = (node->mFlags & TownNode::kFuel) != 0
                                  ? PickMerchandiseByFlags(Merchandise::kFuel, Merchandise::kFuel)
                                  : PickTownMerchandise(town, kindFlag, Merchandise::kFuel | Merchandise::kCars | Merchandise::kTrucks);
        if (merchId == -1) {
            break;
        }
        // Груз некому везти - заказ не заводится
        const int32 destTownId = PickOrderDestinationTown(town, merchId);
        if (destTownId == -1) {
            break;
        }
        order = new TownOrder {merchId, -1, -1, destTownId, 0.0, 0.0};
        if (++tries >= 100) {
            break;
        }
    }
    if (!order) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    // Срок жизни на доске - 200..499 с; ran3 тянется раньше чтения времени.
    const uint32 life  = gAiRan3.Next() % 300u + 200u;
    order->mExpireTime = GetAiGameTime() + static_cast<double>(life);
    SetTownOrderBaseValue(order, town);

    if ((gMerchandises[static_cast<size_t>(order->mMerchId)].mFlags & Merchandise::kFuel) == 0 && IsMainPlayerShareAboveQuarter() && gAiRan3.Next() % 5u == 2) {
        order->mMerch2Id = PickAnyMerchandiseByFlags(kindFlag | Merchandise::kIllegal, Merchandise::kIllegal | Merchandise::kCars | Merchandise::kTrucks);
        if (order->mMerch2Id == -1) {
            PrintAimsLog(0, 200, kAiMainFile, kAiMainId, 5936, "Internal error 066321", gPoolFreeListsText, gPoolFreeListsText);
            WriteDebugWarning("additional: ", orderType);
        } else {
            // Контрабанда едет под видом легального груза
            order->mMerchSwapped = order->mMerchId;
            order->mMerchId      = order->mMerch2Id;
        }
    }

    *slot = order;
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

void formOrders() {
    // Работа только при упорядоченном |dt| >= 20: NaN выходит.
    if (!(std::fabs(GetAiGameTime() - gLastOrderLoadTime) >= 20.0)) {
        return;
    }
    if (gGameMode != kGameModeCareer) { // доски заказов живут только в карьере
        return;
    }

    for (AI_Town* town : gTowns) {
        if (town->mNodes.empty()) {
            continue;
        }

        // Истечение: снести заказы, у которых вышел срок, и обнулить слот.
        for (TownNode& node : town->mNodes) {
            if ((node.mFlags & (TownNode::kUnload | TownNode::kDummy)) != 0) { // заказы держат только точки погрузки
                continue;
            }
            for (int32 s = 0; s < 2; ++s) {
                TownOrder* const order = node.mOrders[s];
                // Сносим при now >= mExpireTime; NaN оставляет заказ жить.
                if (order && GetAiGameTime() >= order->mExpireTime) {
                    delete order;
                    node.mOrders[s] = nullptr;
                }
            }
        }

        // Заполнение: только если городу есть чем торговать.
        if (town->mMerchIds.empty()) {
            continue;
        }
        for (TownNode& node : town->mNodes) {
            // Точка без узла дорожной сети заказов не получает
            if ((node.mFlags & (TownNode::kUnload | TownNode::kDummy)) != 0 || node.mNodeId == -1) {
                continue;
            }
            for (int32 s = 0; s < 2; ++s) {
                if (!node.mOrders[s]) {
                    fillTownOrder(&node.mOrders[s], &node, town, s);
                }
            }
        }
    }
}

// Жребий города: PickRandomIf тянет ran3 всегда, когда набор непуст, а
// взвешенная рулетка PickWeighted при единственном кандидате генератор не трогает.

// 0x404E40 - годится ли город под груз merchId; общий предикат обоих жребиев.
// Смотрится первая точка города с флагом kUnload (нет таких - не годится):
// топливная точка принимает только топливо, обычная - только не топливо.
// mMerchIds города здесь не читается.
static bool TownAcceptsMerchandise(const AI_Town* town, int32 merchId) {
    const Merchandise* const merch = FindMerchandiseByIndex(merchId);
    if (!merch) {
        return false;
    }
    for (const TownNode& node : town->mNodes) {
        if ((node.mFlags & TownNode::kUnload) == 0) {
            continue;
        }
        const int32 merchIsFuel = (merch->mFlags >> 2) & 1;
        if ((node.mFlags & TownNode::kFuel) != 0) {
            return merchIsFuel != 0;
        }
        return merchIsFuel == 0;
    }
    return false;
}

// Позиция результата жребия в реестре городов; end() -> -1
static int32 TownIndexOrNone(std::vector<AI_Town*>::iterator found) {
    if (found == gTowns.end()) {
        return -1;
    }
    return static_cast<int32>(found - gTowns.begin());
}

// 0x453E90 - равновероятный город реестра,
// годный под груз merchId; набор пуст -> end.
static std::vector<AI_Town*>::iterator RandomTownSellingIf(int32 merchId) {
    return PickRandomIf(gTowns.begin(), gTowns.end(), [merchId](const AI_Town* t) { return TownAcceptsMerchandise(t, merchId); }, gAiRan3);
}

// 0x454030 - равновероятный город-покупатель груза merchId, отличный от города
// `from`. Сначала проверяется `*it == from` (тогда пропуск), потом годность.
static std::vector<AI_Town*>::iterator RandomTownBuyingIf(int32 merchId, AI_Town* from, Ran3State& gen) {
    return PickRandomIf(gTowns.begin(), gTowns.end(), [merchId, from](const AI_Town* t) {
                            if (t == from) {
                                return false;
                            }
                            return TownAcceptsMerchandise(t, merchId); }, gen);
}

int32 PickTownSellingMerchandise(int32 merchId) {
    return TownIndexOrNone(RandomTownSellingIf(merchId));
}

int32 PickDestinationTown(AI_Town* from, int32 merchId, Ran3State* gen) {
    return TownIndexOrNone(RandomTownBuyingIf(merchId, from, *gen));
}

// Взвешенная рулетка PickWeighted над gTowns. Вес: 0.0 у самого города и у
// не годного под груз, иначе 1.0, домноженная на 0.001 за каждый заказ доски
// города `from`, уже идущий в этот город.
int32 PickOrderDestinationTown(AI_Town* from, int32 merchId) {
    const auto found = PickWeighted(
        gTowns.begin(), gTowns.end(), [from, merchId](AI_Town* t) {
            if (t == from) {
                return 0.0;
            }
            if (!TownAcceptsMerchandise(t, merchId)) {
                return 0.0;
            }
            double w = 1.0;
            for (const TownNode& node : from->mNodes) {
                for (int32 s = 0; s < 2; ++s) {
                    const TownOrder* const order = node.mOrders[s];
                    if (order && FindTownByIndex(order->mDestTownId) == t) {
                        w = w * 0.001;
                    }
                }
            }
            return w;
        },
        gAiRan3);
    return TownIndexOrNone(found);
}

int32 PickOtherTown(AI_Town* town, Ran3State* gen) {
    return TownIndexOrNone(PickRandomIf(
        gTowns.begin(), gTowns.end(), [town](const AI_Town* t) { return t != town; }, *gen));
}

// Координаты города. Без узла тела пишут мягкий ассерт и выход не трогают.

int32 AI_Town::GetRouteNodeId() const {
    if (mUnloadNodeId != -1) {
        return mUnloadNodeId;
    }
    for (const TownNode& node : mNodes) {
        if (node.mNodeId != -1) {
            return node.mNodeId;
        }
    }
    return -1;
}

// Пустое имя уходит в ассерт как NULL.
static const char* TownNameOrNull(const AI_Town* town) {
    return town->mName.empty() ? nullptr : town->mName.data();
}

// 0x4366D0 - координаты узла дорожной сети во float.
static Vector3 GetNodePosF(int32 nodeId) {
    return gNodes[static_cast<size_t>(nodeId)]->mPos.ToVector3();
}

void GetAiTownCoordinates(Vector3* out, const AI_Town* town) {
    static const char* const kName = "getCoordinates(AI_Town * town)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    const int32 nodeId = town->GetRouteNodeId();
    if (nodeId == -1) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 16869, "No coordinates defined for town", TownNameOrNull(town), gPoolFreeListsText);
    } else {
        *out = GetNodePosF(nodeId);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x440800 - точка подписи города: узел-метка карты, иначе
// опорный узел.
static void GetTownLabelCoordinates(Vector3* out, const AI_Town* town) {
    static const char* const kName = "getNameCoordinates(AI_Town * town)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    int32 nodeId = town->mCenterNodeId;
    if (nodeId == -1) {
        nodeId = town->GetRouteNodeId();
    }
    if (nodeId == -1) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 16880, "No coordinates defined for town", TownNameOrNull(town), gPoolFreeListsText);
    } else {
        *out = GetNodePosF(nodeId);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

void GetTownCoordinates(Vector3* out, int32 town) {
    GetAiTownCoordinates(out, gTowns[static_cast<size_t>(town)]);
}

Vector3 GetTownNameCoordinates(int32 town, int32 mapResolution, uint32 screenResolution) {
    static const char* const kName = "getNameCoordinates(TownId town, int mapResolution, int screenResolution)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    // Без узла наружу уходит нулевой вектор.
    Vector3 pos;
    GetTownLabelCoordinates(&pos, gTowns[static_cast<size_t>(town)]);
    // Индекс - ступень экрана; сравнение с размером беззнаковое.
    const std::vector<int32>& labels = gTowns[static_cast<size_t>(town)]->mNodeLists[mapResolution];
    if (labels.size() > screenResolution && labels[screenResolution] != -1) {
        pos = GetNodePosF(labels[screenResolution]);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return pos;
}
