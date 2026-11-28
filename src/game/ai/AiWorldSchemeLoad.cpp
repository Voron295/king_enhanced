#include "game/ai/AiWorldSchemeLoad.h"

#include "game/ai/AiWorldStart.h"     // SearchForNodeId
#include "game/ai/Player.h"           // PrintAimsLog, kAiMainFile/kAiMainId
#include "game/config/SchemeConfigLoad.h"
#include "game/economy/AiTown.h"      // gTowns
#include "game/economy/Ambush.h"      // gAmbushes, LoadAmbushFromScheme
#include "game/economy/Obstacle.h"    // gObstacles
#include "game/economy/Parking.h"     // gParkings
#include "game/economy/People.h"      // LoadPeopleFromScheme
#include "game/economy/Service.h"     // gServices
#include "game/road/NodeEvent.h"
#include "game/road/Road.h"           // dNode
#include "game/road/RoadGlobals.h"    // gNodes, gWayDirPrefix
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemePair.h"   // SchemePair_Car/Cdr, Scheme_Nth
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h" // SchemeSymbol_NameEquals
#include "io/FilePath.h"

#include <algorithm>
#include <string>
#include <vector>

static bool RecordIs(SchemeValue& record, const char* keyword) {
    SchemeValue head = SchemePair_Car(record);
    return SchemeSymbol_NameEquals(&head, keyword);
}

static SchemeSymbolPtr NthSymbol(SchemeValue& record, int index) {
    SchemeValue nth = Scheme_Nth(index, record);
    return SchemeSymbolPtr(nth);
}
static SchemeStringPtr NthString(SchemeValue& record, int index) {
    SchemeValue nth = Scheme_Nth(index, record);
    return SchemeStringPtr(nth);
}

// ( nodeevent <ключ> <тип> "<имя узла>" <направление> "<текст>" )
// Ключ не читается.
static void LoadNodeEventFromScheme(SchemeValue& record) {
    SchemeSymbolPtr type      = NthSymbol(record, 2);
    SchemeStringPtr nodeName  = NthString(record, 3);
    SchemeSymbolPtr direction = NthSymbol(record, 4);
    SchemeStringPtr message   = NthString(record, 5);

    NodeEvent* ev = new NodeEvent();

    if (SchemeSymbol_NameEquals(&type, "STATEBORDER")) {
        ev->mType = NodeEvent::kStateBorder;
    } else if (!SchemeSymbol_NameEquals(&type, "UNCONDITIONAL")) {
        // severity 100 - фатально.
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 3518, "Unknown node event type", static_cast<SchemeSymbol*>(type.Deref())->GetName(), "");
    }

    if (SchemeSymbol_NameEquals(&direction, "NORTH")) {
        ev->mDirection = NodeEvent::kNorth;
        ev->mDir.x     = 0.0;
        ev->mDir.y     = 1.0;
        ev->mDir.z     = 0.0;
    } else if (SchemeSymbol_NameEquals(&direction, "SOUTH")) {
        ev->mDirection = NodeEvent::kSouth;
        ev->mDir.x     = 0.0;
        ev->mDir.y     = -1.0;
        ev->mDir.z     = 0.0;
    } else if (SchemeSymbol_NameEquals(&direction, "EAST")) {
        ev->mDirection = NodeEvent::kEast;
        ev->mDir.x     = 1.0;
        ev->mDir.y     = 0.0;
        ev->mDir.z     = 0.0;
    } else if (SchemeSymbol_NameEquals(&direction, "WEST")) {
        ev->mDirection = NodeEvent::kWest;
        ev->mDir.x     = -1.0;
        ev->mDir.y     = 0.0;
        ev->mDir.z     = 0.0;
    } else if (SchemeSymbol_NameEquals(&direction, "ALL")) {
        ev->mDirection = NodeEvent::kAll;
    } else {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 3560, "Unknown node event direction", static_cast<SchemeSymbol*>(direction.Deref())->GetName(), "");
    }

    ev->mMessage = static_cast<SchemeString*>(message.Deref())->mText;

    const NodeId nodeId =
        SearchForNodeId(static_cast<SchemeString*>(nodeName.Deref())->GetText());
    if (nodeId != -1) {
        gNodes[nodeId]->mNodeEvent = ev;
    }
    // Узел не нашёлся - событие не удаляется и утекает.
}

// 0x413570 - весь файл - один список записей.
void LoadAiWorldSchemeFile(const char* path) {
    SchemeValue port  = SchemeConfig_OpenFile(path, 3456);
    SchemeValue datum = SchemeConfig_ReadDatum(port);

    SchemeValue cur = datum;
    while (static_cast<uint8>(cur.mTag) == kSchemeTagPair) {
        SchemeValue record = SchemePair_Car(cur);

        if (RecordIs(record, "town")) {
            gTowns.push_back(LoadTownFromScheme(record));
        } else if (RecordIs(record, "parking")) {
            gParkings.push_back(LoadParkingFromScheme(record));
        } else if (RecordIs(record, "service")) {
            gServices.push_back(LoadServiceFromScheme(record));
        } else if (RecordIs(record, "obstacle")) {
            gObstacles.push_back(LoadObstacleFromScheme(record));
        } else if (RecordIs(record, "people")) {
            LoadPeopleFromScheme(record);
        } else if (RecordIs(record, "ambush")) {
            gAmbushes.push_back(LoadAmbushFromScheme(record));
        } else if (RecordIs(record, "nodeevent")) {
            LoadNodeEventFromScheme(record);
        }
        // Неизвестное ключевое слово пропускается молча.

        Scheme_AdvanceCdr(cur);
    }
}

// 0x4142A0. Сортировка путей побайтовая, регистрозависимая: от неё зависит
// порядок загрузки записей.
void LoadAiWorldSchemeFiles() {
    // gWayDirPrefix - каталог уровня без завершающего NUL, всегда с '\' на конце.
    const std::string dir(gWayDirPrefix.data(), gWayDirPrefix.size());

    std::vector<std::string> paths;
    for (const FileEntry& file : FilePath::ListFiles(dir.c_str(), "mod_*.sch")) {
        paths.push_back(dir + file.mName);
    }

    std::sort(paths.begin(), paths.end());

    for (std::vector<std::string>::iterator it = paths.begin(); it != paths.end(); ++it) {
        LoadAiWorldSchemeFile(it->c_str());
    }
}
