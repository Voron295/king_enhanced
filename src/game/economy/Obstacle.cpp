#include "game/economy/Obstacle.h"

#include "core/GameHeap.h"         // gPoolFreeListsText
#include "game/ai/AiWorldStart.h"  // SearchForNodeId, FindModuleIdByName
#include "game/ai/Player.h"        // PrintAimsLog, GetMainPlayer, gPlayersPool
#include "game/ai/PresentLife.h"   // RemovePresent
#include "game/ai/PresentSpawn.h"  // SpawnRoadworkAtNode
#include "game/core/Ran3.h"        // gAiRan3 - жребий obstaclesTask
#include "game/road/Road.h"        // dNode
#include "game/road/RoadGlobals.h" // gNodes, gRoads
#include "game/road/RoadSegment.h" // dRoadSegmentBase::mFlags
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h"
#include "game/vehicle/VehicleGuilt.h" // RetracePlayerToNode
#include "net/InetDataRead.h"          // AiSvldApplyModuleTrigger
#include "ui/menu/ingame/InGameMenu.h" // ShowSomeMessageToPlayer

#include <cmath>
#include <string.h>

// Текст строкового элемента без проверки тега.
static const char* RawText(SchemeValue& value) {
    return static_cast<SchemeString*>(value.mObj)->GetText();
}

Obstacle::Obstacle() = default;

// Необязательная строка: слот берётся, только если список ещё не кончился и
// элемент действительно строка; иначе целевой вектор очищается (ёмкость
// сохраняется).
static void ParseOptionalText(SchemeValue& entry, std::vector<char>& dst) {
    // Проверка "список ещё не кончился" - заново, уже после продвижения.
    bool isString = false;
    if (static_cast<uint8>(entry.mTag) == kSchemeTagPair) {
        SchemeValue head = SchemePair_Car(entry);
        isString         = (static_cast<uint8>(head.mTag) == kSchemeTagString);
    }
    if (isString) {
        SchemeValue head = SchemePair_Car(entry);
        dst              = static_cast<SchemeString*>(head.mObj)->mText;
    } else {
        dst.clear();
    }
}

Obstacle* LoadObstacleFromScheme(SchemeValue entry) {
    Obstacle* rec = new Obstacle();

    // [0] - ключевое слово `obstacle`.
    Scheme_AdvanceCdr(entry);

    // [1] - ключ записи. Берётся дважды из одного слота: сперва как handle в
    // mName (тег не требуется), потом как текст имени символа в mKeyText.
    {
        SchemeValue head = SchemePair_Car(entry);
        rec->mName       = head;
    }
    {
        SchemeValue head = SchemePair_Car(entry);
        rec->mKeyText    = static_cast<SchemeSymbol*>(head.mObj)->mName;
    }

    Scheme_AdvanceCdr(entry); // -> [2], слот пропускается целиком
    Scheme_AdvanceCdr(entry); // -> [3]

    // [3] - модуль уровня.
    {
        SchemeValue head = SchemePair_Car(entry);
        rec->mModuleId   = FindModuleIdByName(RawText(head));
    }
    Scheme_AdvanceCdr(entry);

    // [4] - имя ключа-триггера.
    {
        SchemeValue head = SchemePair_Car(entry);
        rec->mTriggerKey = static_cast<SchemeString*>(head.mObj)->mText;
    }
    Scheme_AdvanceCdr(entry);

    // [5] и [6] - узлы завалов. Handle отпускается до чтения строки по нему:
    // текст жив, пока жив владелец-дерево.
    for (int32 i = 0; i < 2; ++i) {
        const char* text;
        {
            SchemeValue head = SchemePair_Car(entry);
            text             = RawText(head);
        }
        if (strlen(text)) {
            rec->mDebrisNodes[i] = SearchForNodeId(text);
        } else {
            rec->mDebrisNodes[i] = -1;
        }
        if (i == 0) {
            Scheme_AdvanceCdr(entry);
        }
    }

    // Необязательный хвост. Каждый следующий слот берётся, только если список
    // ещё не кончился.
    if (static_cast<uint8>(entry.mTag) == kSchemeTagPair) {
        Scheme_AdvanceCdr(entry); // -> [7]
        ParseOptionalText(entry, rec->mMessage);

        if (static_cast<uint8>(entry.mTag) == kSchemeTagPair) {
            Scheme_AdvanceCdr(entry); // -> [8]
            ParseOptionalText(entry, rec->mMessageAlt);

            if (static_cast<uint8>(entry.mTag) == kSchemeTagPair) {
                Scheme_AdvanceCdr(entry); // -> [9]
                if (static_cast<uint8>(entry.mTag) == kSchemeTagPair) {
                    bool isList;
                    {
                        SchemeValue head = SchemePair_Car(entry);
                        isList           = (static_cast<uint8>(head.mTag) == kSchemeTagPair);
                    }
                    if (isList) {
                        // Список узлов дорожных работ: здесь пары проверяются.
                        SchemePairPtr list;
                        {
                            SchemeValue head = SchemePair_Car(entry);
                            list             = SchemePairPtr(head);
                        }
                        while (static_cast<uint8>(list.mTag) == kSchemeTagPair) {
                            SchemeStringPtr name;
                            {
                                SchemeValue item = SchemePair_CarChecked(list);
                                name             = SchemeStringPtr(item);
                            }

                            const char* text =
                                static_cast<SchemeString*>(name.Deref())->GetText();
                            if (strlen(text)) {
                                // Ненайденный узел в список не попадает
                                const int32 nodeId = SearchForNodeId(text);
                                if (nodeId != -1) {
                                    rec->mWorkNodes.push_back(nodeId);
                                }
                            }

                            list = SchemePair_CdrChecked(list);
                        }
                    }
                }
            }
        }
    }

    // Позиция препятствия.
    if (rec->mDebrisNodes[0] == -1) {
        if (rec->mDebrisNodes[1] != -1) {
            rec->mPos = gNodes[static_cast<size_t>(rec->mDebrisNodes[1])]->mPos;
        }
        // Оба узла отсутствуют - позиция остаётся нулём конструктора.
    } else if (rec->mDebrisNodes[1] == -1) {
        rec->mPos = gNodes[static_cast<size_t>(rec->mDebrisNodes[0])]->mPos;
    } else {
        rec->mRoadId = FindRoadBetweenNodes(rec->mDebrisNodes[0], rec->mDebrisNodes[1]);
        // Середина отрезка: (a + b) * 0.5
        const dVector3& a = gNodes[static_cast<size_t>(rec->mDebrisNodes[0])]->mPos;
        const dVector3& b = gNodes[static_cast<size_t>(rec->mDebrisNodes[1])]->mPos;
        rec->mPos.x       = (a.x + b.x) * 0.5;
        rec->mPos.y       = (a.y + b.y) * 0.5;
        rec->mPos.z       = (a.z + b.z) * 0.5;
    }

    // При непустом списке узлов дорожных работ позиция затирается позицией
    // последнего узла.
    for (const int32 nodeId : rec->mWorkNodes) {
        rec->mPos = gNodes[static_cast<size_t>(nodeId)]->mPos;
    }

    return rec;
}

// 0x41FBC0 - убрать презент дорожной техники с узла nodeId; не
// нашёлся - сообщение severity 512.
static void RemoveRoadworkAtNode(int32 nodeId) {
    PresentId it = gPresents.begin();
    for (; it != gPresents.end(); ++it) {
        if ((*it)->mNodeId == nodeId) {
            break;
        }
    }
    if (it == gPresents.end()) {
        PrintAimsLog(0, 512, kAiMainFile, kAiMainId, 6980, "Internal error 07391", gPoolFreeListsText, gPoolFreeListsText);
        return;
    }
    RemovePresent(it);
}

// 0x42B2B0 - выставить/убрать завал (on читается младшим байтом): при
// смене состояния сообщение игроку и узлы дорожных работ, ключ-триггер
// модуля, флаг 0x40 сегментов перекрытой дороги.
static int32 setObstacleActive(Obstacle* obstacle, uint8 on) {
    if (on) {
        if (!obstacle->mActive) {
            if (!obstacle->mMessage.empty() && strlen(obstacle->mMessage.data())) {
                ShowSomeMessageToPlayer(obstacle->mMessage.data());
            }
            for (const int32 nodeId : obstacle->mWorkNodes) {
                SpawnRoadworkAtNode(nodeId);
            }
        }
    } else if (obstacle->mActive) {
        if (!obstacle->mMessageAlt.empty() && strlen(obstacle->mMessageAlt.data())) {
            ShowSomeMessageToPlayer(obstacle->mMessageAlt.data());
        }
        for (const int32 nodeId : obstacle->mWorkNodes) {
            RemoveRoadworkAtNode(nodeId);
        }
    }

    obstacle->mActive = on;
    AiSvldApplyModuleTrigger(obstacle->mModuleId, obstacle->mTriggerKey, obstacle->mActive != 0);

    const int32 roadId = obstacle->mRoadId;
    if (roadId == -1) {
        return 0;
    }
    if (on) {
        for (dRoadSegmentBase* seg : gRoads[roadId]->mSegments) {
            seg->mFlags |= dRoadSegmentBase::kFlagClosed;
        }
        return 0;
    }
    for (dRoadSegmentBase* seg : gRoads[roadId]->mSegments) {
        if ((seg->mFlags & dRoadSegmentBase::kFlagClosedPermanent) == 0) {
            seg->mFlags &= ~dRoadSegmentBase::kFlagClosed;
        }
    }
    return 0;
}

void DeactivateAllObstacles() {
    for (Obstacle* obstacle : gObstacles) {
        if (obstacle->mActive) {
            setObstacleActive(obstacle, 0);
        }
    }
}

// 0x40A320 - запись, у которой есть маршрут и цели, вернуть на маршрут
// до его последнего узла, если позиция стоит не на нём.
static void RetraceToRouteEnd(PlayerId p) {
    AI_Player& ai = *p;
    if (ai.mHops.empty()) {
        return;
    }
    const int32 lastNode = ai.mHops.back().mNodeId;
    if (ai.mDests.empty()) {
        return;
    }
    const int32 destNode = ai.mDests.back().mPosition.mNodeId;
    if (destNode != -1 && destNode != lastNode) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 2199, "Internal error 0753", gPoolFreeListsText, gPoolFreeListsText);
    }
    const PositionId pos = ai.mPosition;
    if (pos.mNodeId != lastNode) {
        RetracePlayerToNode(p, lastNode);
    }
    if (ai.mHops.empty()) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 2205, "Internal error 45712", gPoolFreeListsText, gPoolFreeListsText);
    }
}

// 0x42B3C0 - выставить завал: погасить все прочие, включить этот и
// перепроложить маршруты всем записям, чей путь идёт по перекрытой дороге.
static void activateObstacle(Obstacle* obstacle) {
    for (Obstacle* other : gObstacles) {
        if (other != obstacle) {
            setObstacleActive(other, 0);
        }
    }
    setObstacleActive(obstacle, 1);
    if (obstacle->mRoadId == -1) {
        return;
    }
    ResetAiRoutePasses();
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        dRoad* const road = gRoads[obstacle->mRoadId];
        bool usesRoad     = false;
        for (const Hop& hop : p->mHops) {
            if (hop.mRoad == road) {
                usesRoad = true;
                break;
            }
        }
        if (usesRoad) {
            RetraceToRouteEnd(p);
        }
    }
}

// 0x42B500 - первый выставленный сейчас завал либо nullptr.
static Obstacle* findActiveObstacle() {
    for (Obstacle* obstacle : gObstacles) {
        if (obstacle->mActive) {
            return obstacle;
        }
    }
    return nullptr;
}

// 0x42B530 - завал далеко от главного игрока: записи нет, игрока нет, либо
// расстояние от завала до кабины игрока больше 500.
static uint8 isObstacleFarFromPlayer(Obstacle* obstacle) {
    if (!obstacle) {
        return 1;
    }
    PlayerId player = GetMainPlayer();
    if (player == gPlayersPool.end()) {
        return 1;
    }
    const double dist = Distance(player->mCabPos, obstacle->mPos);
    // Единица ровно при dist > 500.0; NaN даёт ноль.
    return dist > 500.0 ? 1 : 0;
}

void obstaclesTask() {
    if (gObstacles.empty()) {
        return;
    }
    // Пока текущий завал у игрока перед носом, менять его не пробуем вовсе.
    Obstacle* current = findActiveObstacle();
    if (!isObstacleFarFromPlayer(current)) {
        return;
    }

    // До пяти попыток вытянуть жребием завал, который и от игрока далеко, и от
    // нынешнего дальше 500 - иначе этот тик пропускается.
    for (int32 tries = 0; tries < 5; ++tries) {
        const uint32 count  = static_cast<uint32>(gObstacles.size());
        Obstacle* candidate = gObstacles[static_cast<size_t>(gAiRan3.Next() % count)];

        if (isObstacleFarFromPlayer(candidate)) {
            if (!current) {
                activateObstacle(candidate);
                return;
            }
            const double dist = Distance(candidate->mPos, current->mPos);
            // Выставляем при dist > 500.0.
            if (dist > 500.0) {
                activateObstacle(candidate);
                return;
            }
        }
    }
}

Obstacle::~Obstacle() = default;

void GetObstacleInfo(int32 id, ObstacleInfo* out) {
    static const char* const kName = "getObstacleInfo(ObstacleId obstacle, ObstacleInfo & si)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    const Obstacle* const obstacle = gObstacles[static_cast<size_t>(id)];
    out->mPos                      = obstacle->mPos.ToVector3();
    out->mBlocksRoad               = obstacle->mActive;
    if (obstacle->mActive) {
        // Флаг дороги снимается, пока все дороги у обоих узлов завала несут
        // kFlagHidden в параметрах у своего дальнего конца.
        out->mBlocksRoad     = 0;
        auto allRoadsFlagged = [](int32 nodeId) {
            const dNode* const node = gNodes[static_cast<size_t>(nodeId)];
            for (int32 side = 0; side < 2; ++side) {
                const std::vector<dRoad*>& roads = side == 0 ? node->mList14 : node->mList20;
                for (dRoad* const road : roads) {
                    const PositionId pos = side == 0 ? GetRoadEndPositionFromRoad(road) : GetRoadStartPositionFromRoad(road);
                    LocalRoadParameters params;
                    GetRoadParameters(pos, &params);
                    if ((params.mFlags & dRoadSegmentBase::kFlagHidden) == 0) {
                        return false;
                    }
                }
            }
            return true;
        };
        for (int32 k = 0; k < 2; ++k) {
            const int32 nodeId = gObstacles[static_cast<size_t>(id)]->mDebrisNodes[k];
            if (nodeId == -1 || !allRoadsFlagged(nodeId)) {
                out->mBlocksRoad = 1;
                break;
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}
