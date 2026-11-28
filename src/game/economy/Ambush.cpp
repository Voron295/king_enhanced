#include "game/economy/Ambush.h"

#include "core/rsort.h"
#include "game/ai/AiWorldStart.h"  // SearchForNodeId, FindModuleIdByName
#include "game/ai/Player.h"        // PrintAimsLog, kAiMainFile/kAiMainId, gPlayersPool
#include "game/config/GameCnfLoad.h"
#include "game/core/Ran3.h"        // gAiRan3 - кубик markAmbushes
#include "game/items/LevelItemState.h"
#include "game/road/Road.h"        // dNode, GetRoadTangentD, GetPositionIdFromV
#include "game/road/RoadGlobals.h" // gNodes
#include "game/road/RouteTrace.h"
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h"
#include "net/InetDataRead.h"

#include <cmath>
#include <string.h>

// 0x413530 - скалярное произведение двух dVector3. Порядок сумм:
// (a.z*b.z + a.y*b.y) + a.x*b.x.
static double AmbushDot(const dVector3& a, const dVector3& b) {
    return (a.z * b.z + a.y * b.y) + a.x * b.x;
}

// Текст строкового элемента без проверки тега (тег проверен отдельным car'ом выше).
static const char* RawText(SchemeValue& value) {
    return static_cast<SchemeString*>(value.mObj)->GetText();
}

// Тег car'а текущего курсора: car берётся заново ради одной проверки и тут же
// отпускается, значение потом берётся ещё раз.
static uint8 CarTag(SchemeValue& cursor) {
    SchemeValue head = SchemePair_Car(cursor);
    return static_cast<uint8>(head.mTag);
}

// Имя символа car'а без проверки тега - текст для диагностики "Unknown ambush type".
static const char* CarSymbolNameRaw(SchemeValue& cursor) {
    SchemeValue head = SchemePair_Car(cursor);
    return static_cast<SchemeSymbol*>(head.mObj)->GetName();
}

// car(cursor) - символ с заданным именем?
static bool CarSymbolIs(SchemeValue& cursor, const char* name) {
    SchemeValue head = SchemePair_Car(cursor);
    return SchemeSymbol_NameEquals(&head, name);
}

AI_Ambush::AI_Ambush()
    : mPlayer(gPlayersPool.end()) {
}

AI_Ambush* LoadAmbushFromScheme(SchemeValue entry) {
    AI_Ambush* rec = new AI_Ambush();

    int32 scratch = 0;

    // [0] - ключевое слово `ambush`.
    Scheme_AdvanceCdr(entry);

    // [1] - ключ записи. Берётся дважды из одного слота: сперва как handle в
    // mName, потом как текст имени символа в mKeyText.
    {
        SchemeValue head = SchemePair_Car(entry);
        rec->mName       = head;
    }
    {
        SchemeValue head = SchemePair_Car(entry);
        rec->mKeyText    = static_cast<SchemeSymbol*>(head.mObj)->mName;
    }

    Scheme_AdvanceCdr(entry); // -> [2]

    // [2] - род засады.
    if (CarSymbolIs(entry, "MAFIA")) {
        rec->mKind = AI_Ambush::kMafia;
    } else if (CarSymbolIs(entry, "POLICE")) {
        rec->mKind = AI_Ambush::kPolice;
    } else {
        // severity 100 - фатально.
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 3316, "Unknown ambush type", CarSymbolNameRaw(entry), "");
    }

    Scheme_AdvanceCdr(entry); // -> [3]

    // [3] - необязательная строка с именем модуля уровня. Не строка (в стоке
    // обычно nil) - mModuleId остаётся -1, а скретч не трогается.
    if (CarTag(entry) == 3) {
        SchemeValue head = SchemePair_Car(entry);
        scratch          = FindModuleIdByName(RawText(head));
        rec->mModuleId   = scratch;
    }

    Scheme_AdvanceCdr(entry); // -> [4]

    // [4] - необязательная строка ключа-триггера. Ветки else нет: при не-строке
    // вектор не очищается.
    if (CarTag(entry) == 3) {
        SchemeValue head = SchemePair_Car(entry);
        rec->mTriggerKey = static_cast<SchemeString*>(head.mObj)->mText;
    }

    Scheme_AdvanceCdr(entry); // -> [5]

    // [5] - имя узла засады.
    const char* nodeText;
    if (CarTag(entry) == 3) {
        // Handle отпускается до чтения строки по нему: текст жив, пока живо
        // дерево-владелец.
        {
            SchemeValue head = SchemePair_Car(entry);
            nodeText         = RawText(head);
        }
        if (strlen(nodeText)) {
            scratch      = SearchForNodeId(nodeText);
            rec->mNodeId = scratch;
        } else {
            rec->mNodeId = -1;
        }
    } else {
        PrintAimsLog(0, 256, kAiMainFile, kAiMainId, 3338, "Node not specified for ambush ", rec->mKeyText.data(), "");
        nodeText = "";
    }

    if (rec->mNodeId == -1) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 3347, "Fatal error: ambush node not present ", nodeText, "");
    } else {
        rec->mPos      = gNodes[static_cast<size_t>(rec->mNodeId)]->mPos;
        rec->mPosition = GetPositionIdFromV(&rec->mPos);
    }

    Scheme_AdvanceCdr(entry); // -> [6]

    // [6] - направление. Handle символа живёт до конца функции.
    SchemeSymbolPtr dirSym;
    {
        SchemeValue head = SchemePair_Car(entry);
        dirSym           = SchemeSymbolPtr(head);
    }

    // Те же орты, что у записи `nodeevent`.
    if (SchemeSymbol_NameEquals(&dirSym, "NORTH")) {
        rec->mDirection = AI_Ambush::kNorth;
        rec->mDir.x     = 0.0;
        rec->mDir.y     = 1.0;
        rec->mDir.z     = 0.0;
    } else if (SchemeSymbol_NameEquals(&dirSym, "SOUTH")) {
        rec->mDirection = AI_Ambush::kSouth;
        rec->mDir.x     = 0.0;
        rec->mDir.y     = -1.0;
        rec->mDir.z     = 0.0;
    } else if (SchemeSymbol_NameEquals(&dirSym, "EAST")) {
        rec->mDirection = AI_Ambush::kEast;
        rec->mDir.x     = 1.0;
        rec->mDir.y     = 0.0;
        rec->mDir.z     = 0.0;
    } else if (SchemeSymbol_NameEquals(&dirSym, "WEST")) {
        rec->mDirection = AI_Ambush::kWest;
        rec->mDir.x     = -1.0;
        rec->mDir.y     = 0.0;
        rec->mDir.z     = 0.0;
    } else {
        // severity 100 - фатально.
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 3376, "Unknown ambush direction", static_cast<SchemeSymbol*>(dirSym.Deref())->GetName(), "");
    }

    // Развёрнутая копия позиции: если касательная дороги смотрит против mDir,
    // у копии взводится бит реверса.
    rec->mPositionRev = rec->mPosition;
    {
        dVector3 tangent = GetRoadTangentD(rec->mPosition);
        // NaN уходит в реверс.
        if (!(AmbushDot(tangent, rec->mDir) >= 0.0)) {
            rec->mPositionRev.mDirFlags |= kPositionReversed;
        }
    }

    Scheme_AdvanceCdr(entry); // -> [7]

    // [7] - список id объектов уровня. Handle списка живёт до конца функции.
    SchemeValue objectList = SchemePair_Car(entry);
    if (static_cast<uint8>(objectList.mTag) == kSchemeTagPair) {
        SchemeValue cur;
        cur = objectList;
        while (static_cast<uint8>(cur.mTag) == kSchemeTagPair) {
            SchemeValue item = SchemePair_Car(cur);
            if (static_cast<uint8>(item.mTag) == kSchemeTagNumber) {
                SchemeNumberPtr num(item);
                const int64 value = static_cast<SchemeNumber*>(num.Deref())->ToInt64();
                rec->mObjectIds.push_back(static_cast<int32>(value));
            }
            Scheme_AdvanceCdr(cur);
        }
    }

    Scheme_AdvanceCdr(entry); // -> [8]

    // [8] - список символов-соседей: имена кладутся как есть, в указатели их
    // переводит отдельный проход уже после загрузки всех файлов.
    {
        SchemeValue neighbourList = SchemePair_Car(entry);
        if (static_cast<uint8>(neighbourList.mTag) == kSchemeTagPair) {
            SchemeValue cur;
            cur = neighbourList;
            while (static_cast<uint8>(cur.mTag) == kSchemeTagPair) {
                SchemeValue item = SchemePair_Car(cur);
                if (static_cast<uint8>(item.mTag) == kSchemeTagSymbol) {
                    SchemeSymbolPtr sym(item);
                    rec->mNeighborNames.push_back(
                        static_cast<SchemeSymbol*>(sym.Deref())->mName);
                }
                Scheme_AdvanceCdr(cur);
            }
        }
    }

    Scheme_AdvanceCdr(entry); // -> [9]

    // [9] - необязательное число: ограничение скорости для пойманного игрока.
    if (static_cast<uint8>(entry.mTag) == kSchemeTagPair) {
        if (CarTag(entry) == 6) {
            SchemeNumberPtr num;
            {
                SchemeValue head = SchemePair_Car(entry);
                num              = SchemeNumberPtr(head);
            }
            // Пустой handle (оба слота нулевые) значение не меняет.
            if (num.mTag != 0 || num.mObj != 0) {
                rec->mSpeedLimit = static_cast<SchemeNumber*>(num.Deref())->ToDouble();
            }
        }
    }

    return rec;
}

// Рантайм засад - два периодических job'а AI-мира: markAmbushes (период 300 с)
// бросает кубик mMayTrigger, updateAmbushes (период 1 с) по нему взводит и гасит.

// 0x45F520 - сортировка кандидатов по удалённости
// от center (ближние первыми); вызыватель берёт последнего, то есть самого
// дальнего.
static void OrderCandidatesByCenter(std::vector<PlayerId>& units, dVector3 center) {
    rsort(units.data(), units.data() + units.size(), [&center](PlayerId a, PlayerId b) {
        return Distance(center, GetCoordinatesByPosIdD(b->mPosition)) >
               Distance(center, GetCoordinatesByPosIdD(a->mPosition));
    });
}

// 0x45F390 (tractorType 5) и 0x45F9A0 (tractorType 6) - свободные записи роли, не
// занятые засадой и без заспавненного VR-слота.
static std::vector<PlayerId> CollectFreeUnits(int32 tractorType) {
    std::vector<PlayerId> units;
    const PlayerId last = gPlayersPool.end();
    for (PlayerId it = gPlayersPool.begin(); it != last; ++it) {
        if (it->mRole != tractorType) {
            continue;
        }
        if ((it->mFlags & AI_Player::kFlagHeld) != 0 || (it->mFlags & AI_Player::kFlagInAmbush) != 0) {
            continue;
        }
        if (it->mVrId != -1 && AiVrSlotSpawned(it->mVrId)) {
            continue;
        }
        if ((it->mFlags & AI_Player::kFlagVrDriven) != 0) {
            continue;
        }
        units.push_back(it);
    }
    return units;
}

// Захват свободной записи роли засадой.
static void captureFreeUnit(AI_Ambush* amb, int32 tractorType) {
    std::vector<PlayerId> units = CollectFreeUnits(tractorType);
    OrderCandidatesByCenter(units, gAiActivityCenter);
    if (units.empty()) {
        return;
    }
    const PlayerId unit = units.back();
    amb->mPlayer        = unit;
    amb->mPlayerName    = std::vector<char>();
    ResetPlayerRouteAndVr(unit, amb->mPositionRev);
    SetPlayerNoExpiry(&*unit);
    unit->mFlags |= AI_Player::kFlagInAmbush;
}

// 0x42BAD0
static void releaseAttachedPlayer(AI_Ambush* amb) {
    static const char* const kName = "releaseAttachedPlayer(AI_Ambush * ambush)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (amb->mPlayer != gPlayersPool.end()) {
        ReleaseRaceRecordByNode(amb->mPlayer);
        amb->mPlayer->mFlags &= ~AI_Player::kFlagInAmbush;
        amb->mPlayer     = gPlayersPool.end();
        amb->mPlayerName = std::vector<char>();
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x42BDF0; on читается младшим байтом.
static void activateAmbush(AI_Ambush* amb, uint8 on) {
    static const char* const kName = "activateAmbush(AI_Ambush * ambush, bool v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    // Объекты уровня гасятся значением 0 и при взводе.
    if (on != 0) {
        if (amb->mActive == 0) {
            if (amb->mKind == AI_Ambush::kPolice) {
                if (amb->mPlayer == gPlayersPool.end()) {
                    captureFreeUnit(amb, kRolePolice);
                }
                for (const int32 id : amb->mObjectIds) {
                    SetPoliceAmbushObject(static_cast<uint32>(id) % 1000u, 0);
                }
            } else if (amb->mKind == AI_Ambush::kMafia) {
                if (amb->mPlayer == gPlayersPool.end()) {
                    captureFreeUnit(amb, kRoleMafia);
                }
                for (const int32 id : amb->mObjectIds) {
                    SetMafiaAmbushObject(static_cast<uint32>(id) % 1000u, 0);
                }
            }
        }
    } else if (amb->mActive != 0) {
        releaseAttachedPlayer(amb);
        if (amb->mKind == AI_Ambush::kPolice) {
            for (const int32 id : amb->mObjectIds) {
                SetPoliceAmbushObject(static_cast<uint32>(id) % 1000u, 0);
            }
        } else if (amb->mKind == AI_Ambush::kMafia) {
            for (const int32 id : amb->mObjectIds) {
                SetMafiaAmbushObject(static_cast<uint32>(id) % 1000u, 0);
            }
        }
    }

    amb->mActive = on;
    AiSvldApplyModuleTrigger(amb->mModuleId, amb->mTriggerKey, amb->mActive != 0);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x42B7B0 - игрок в 250..600 м от засады, его маршрут
// к её mPosition не короче двух хопов, и дорога в mPosition смотрит по mDir.
static uint8 isPlayerApproachingAmbush(AI_Ambush* amb) {
    if (!amb) {
        return 0;
    }
    PlayerId player = GetMainPlayer();
    if (player == gPlayersPool.end()) {
        return 0;
    }
    const double dist = Distance(amb->mPos, player->mCabPos);
    // NaN уходит в ноль.
    if (!(dist >= 250.0)) {
        return 0;
    }
    if (dist > 600.0) {
        return 0;
    }

    double cost           = 0.0;
    std::vector<Hop> hops = TraceRouteBetweenPositions(kRouteModeUnrestricted, player->mPosition, amb->mPosition, &cost);
    if (hops.size() < 2) {
        return 0;
    }
    NormalizeRouteHopDirections(&hops);

    dVector3 tangent = GetRoadTangentD(amb->mPosition);
    // Бит разворота берётся у предпоследнего хопа.
    if (hops[hops.size() - 2].mFlags & Hop::kHopReversed) {
        tangent.x = -tangent.x;
        tangent.y = -tangent.y;
        tangent.z = -tangent.z;
    }
    // NaN даёт 0.
    return AmbushDot(tangent, amb->mDir) > 0.0 ? 1 : 0;
}

// 0x429A70 - у главного игрока больше 20% рынка (mRatingShare, NaN - нет):
// мафия охотится на раскрутившегося игрока, а не на едущего.
// Главный игрок не проверяется на end(): без него разыменовывается end() пула.
static uint8 isMainPlayerRatingHigh() {
    const PlayerId main = GetMainPlayer();
    return main->mRatingShare > 0.2 ? 1 : 0;
}

// 0x42C590 - отпустить пойманного засадой игрока: выбрать случайную точку
// дорожной сети и проложить его туда.
static void releaseAmbushedPlayer(PlayerId player) {
    const PositionId pos = PickRandomReleasePosition();
    ResetPlayerRouteAndVr(player, pos);
    TraceToArbitraryDest(player, pos);
}

// 0x42B720 - засаду пора гасить: записи нет, главного игрока нет, либо
// он дальше 600 м от её точки.
static uint8 isAmbushOutOfPlayerRange(AI_Ambush* amb) {
    if (!amb) {
        return 1;
    }
    PlayerId player = GetMainPlayer();
    if (player == gPlayersPool.end()) {
        return 1;
    }
    // Мировые координаты кабины главного игрока.
    const double dist = Distance(amb->mPos, player->mCabPos);
    // Единица ровно при dist > 600.0; NaN даёт ноль.
    return dist > 600.0 ? 1 : 0;
}

double querySpeedLimit(PlayerId player) {
    static const char* const kName = "querySpeedLimit(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(11493);
    }
    double limit = 1e28;
    if (player->mRole == kRolePolice) {
        for (const AI_Ambush* amb : gAmbushes) {
            if (amb->mPlayer == player) {
                limit = amb->mSpeedLimit;
                break;
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return limit;
}

// Погасить засаду и отпустить пойманного ею игрока.
static void deactivateAmbush(AI_Ambush* amb) {
    // Пойманный читается до гашения: activateAmbush(0) роняет mPlayer в
    // gPlayersPool.end().
    const PlayerId captured = amb->mPlayer;
    activateAmbush(amb, 0);
    if (captured != gPlayersPool.end()) {
        releaseAmbushedPlayer(captured);
    }
}

// 0x42BD00 - погасить объекты уровня засады (состояние 0).
static void HideAmbushObjects(AI_Ambush* amb) {
    if (amb->mKind == AI_Ambush::kPolice) {
        for (const int32 id : amb->mObjectIds) {
            SetPoliceAmbushObject(static_cast<uint32>(id) % 1000u, 0);
        }
    } else if (amb->mKind == AI_Ambush::kMafia) {
        for (const int32 id : amb->mObjectIds) {
            SetMafiaAmbushObject(static_cast<uint32>(id) % 1000u, 0);
        }
    }
}

// 0x42BC80 - включить объекты уровня взведённой засады (состояние 1).
static void ShowAmbushObjects(AI_Ambush* amb) {
    if (!amb->mActive) {
        return;
    }
    if (amb->mKind == AI_Ambush::kPolice) {
        for (const int32 id : amb->mObjectIds) {
            SetPoliceAmbushObject(static_cast<uint32>(id) % 1000u, 1);
        }
    } else if (amb->mKind == AI_Ambush::kMafia) {
        for (const int32 id : amb->mObjectIds) {
            SetMafiaAmbushObject(static_cast<uint32>(id) % 1000u, 1);
        }
    }
}

void releaseAmbushPlayer(PlayerId player) {
    static const char* const kName = "releaseAmbushPlayer(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(11469);
    }
    for (AI_Ambush* amb : gAmbushes) {
        if (amb->mPlayer != player) {
            continue;
        }
        releaseAttachedPlayer(amb);
        ShowAmbushObjects(amb);
        TraceToPosition(player, GetMainPlayer()->mPosition, DsstData::kDestChase);
        player->mChaseTarget = GetMainPlayer();
        if (amb->mKind == AI_Ambush::kMafia) {
            MafiaOnHim(GetMainPlayer());
        } else if (amb->mKind == AI_Ambush::kPolice) {
            CopsOnHim(GetMainPlayer());
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

void hideMafiaAmbushes() {
    for (AI_Ambush* const amb : gAmbushes) {
        if (amb->mKind == AI_Ambush::kMafia) {
            HideAmbushObjects(amb);
        }
    }
}

void hidePoliceAmbushes() {
    for (AI_Ambush* const amb : gAmbushes) {
        if (amb->mKind == AI_Ambush::kPolice) {
            HideAmbushObjects(amb);
        }
    }
}

void markAmbushes() {
    static const char* const kName = "markAmbushes()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    for (AI_Ambush* amb : gAmbushes) {
        // Сбрасывается всем, включая записи с неопознанным родом.
        amb->mMayTrigger = 0;

        double roll;
        if (amb->mKind == AI_Ambush::kPolice) {
            // Полиция бросает кубик безусловно.
            roll = static_cast<double>(gAiRan3.Next() % 1000000u);
        } else if (amb->mKind == AI_Ambush::kMafia) {
            PlayerId player = GetMainPlayer();
            // Главный игрок не проверяется: без него поля читаются из end() пула.
            AI_Player* ai = &*player;
            // NaN долга тоже уводит в проверку груза.
            if (!(ai->mGuilt.mMafiaDebt.mAmount > 0.0) && ai->mGuilt.mHasMafiaCargo == 0) {
                continue;
            }
            if (!isMainPlayerRatingHigh()) {
                continue;
            }
            roll = static_cast<double>(gAiRan3.Next() % 1000000u);
        } else {
            continue;
        }

        // Шанс 30%; NaN roll даёт единицу.
        amb->mMayTrigger = !(roll >= 300000.0) ? 1 : 0;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

void updateAmbushes() {
    static const char* const kName = "updateAmbushes()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    for (AI_Ambush* amb : gAmbushes) {
        if (amb->mActive) {
            if (isAmbushOutOfPlayerRange(amb)) {
                deactivateAmbush(amb);
            }
            continue;
        }
        if (!amb->mMayTrigger || !isPlayerApproachingAmbush(amb)) {
            continue;
        }

        activateAmbush(amb, 1);
        // Соседние засады, к которым игрок уже не подходит, гасятся - цепочка
        // ловит его ровно одной точкой.
        for (AI_Ambush* neighbor : amb->mNeighbors) {
            if (neighbor->mActive && !isPlayerApproachingAmbush(neighbor)) {
                deactivateAmbush(neighbor);
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

AI_Ambush::~AI_Ambush() = default;
