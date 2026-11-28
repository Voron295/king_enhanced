#pragma once
#include "core/common.h"
#include "game/road/PositionId.h" // NodeId / RoomId / PositionId
#include "math/Vector3.h"

#include <string>
#include <unordered_map>

// Три индекса "имя -> порядковый номер в реестре" AI-мира. Строит их
// InitAiNameIndexes после нумерации дорожной сети, чистит загрузчик уровня
// перед следующим уровнем.
typedef std::unordered_map<std::string, int32> AiNameIndex;

inline AiNameIndex gRoomNameIndex;   // 0x68D010
inline AiNameIndex gNodeNameIndex;   // 0x68D028
inline AiNameIndex gModuleNameIndex; // 0x68CF30

// 0x402BE0 - перестроить все три индекса.
void InitAiNameIndexes();

// 0x44A150 - позиция узла дорожной сети по имени, NodeId(-1) если нет.
NodeId LookupNodeIdByName(const char* name);

// 0x44A410 - номер модуля уровня по имени, -1 если нет.
void LookupModuleIdByName(int32* out, const char* name);

// 0x436760 - комната по имени, RoomId(-1) если нет.
RoomId GetRoomIdByName(const char* name);

// 0x437490 - позиция по точке с поиском по всем дорогам, с отметками state-dump.
PositionId GetPositionIdFromVecF(Vector3 v);
