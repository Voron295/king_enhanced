#include "game/ai/AiNameIndex.h"

#include "game/ai/Player.h"        // StateDumpMark / StateDumpFile
#include "game/road/Road.h"        // dNode
#include "game/road/RoadGlobals.h" // gNodes
#include "game/road/WayRegistry.h" // dRoom / WayModule + GetRoom/GetWayModule
#include "math/dVector3.h"

// У одинаковых имён в индексе остаётся первое. Запись без имени в индекс не попадает
static void AddNameEntry(AiNameIndex& index, const std::vector<char>& name, int32 position) {
    if (name.empty()) {
        return;
    }
    index.try_emplace(name.data(), position);
}

// 0x402BE0
void InitAiNameIndexes() {
    gRoomNameIndex.clear();
    for (int32 i = 0; i < RoomCount(); ++i) {
        AddNameEntry(gRoomNameIndex, GetRoom(i)->mName, i);
    }

    gNodeNameIndex.clear();
    for (int32 i = 0; i < (int32)gNodes.size(); ++i) {
        AddNameEntry(gNodeNameIndex, gNodes[i]->mName, i);
    }

    gModuleNameIndex.clear();
    for (int32 i = 0; i < WayModuleCount(); ++i) {
        AddNameEntry(gModuleNameIndex, GetWayModule(i)->mName, i);
    }
}

// Номер по имени; имени нет в индексе - -1
static void LookupIdByName(const AiNameIndex& index, int32* out, const char* name) {
    *out = -1;
    if (!name) {
        return;
    }
    const auto found = index.find(name);
    if (found != index.end()) {
        *out = found->second;
    }
}

// 0x44A150
NodeId LookupNodeIdByName(const char* name) {
    NodeId id;
    LookupIdByName(gNodeNameIndex, &id.mId, name);
    return id;
}

// 0x44A410
void LookupModuleIdByName(int32* out, const char* name) {
    LookupIdByName(gModuleNameIndex, out, name);
}

// 0x436760
RoomId GetRoomIdByName(const char* name) {
    RoomId out;
    LookupIdByName(gRoomNameIndex, &out.mId, name);
    return out;
}

// 0x437490
PositionId GetPositionIdFromVecF(Vector3 v) {
    static const char* const kName = "getPositionId(vrVector _v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    const dVector3 pos(v);
    const PositionId out = GetPositionIdFromV(&pos);
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return out;
}
