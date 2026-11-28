#pragma once
#include "core/common.h"

#include <vector>

class dRoad;
class dRoadSegmentBase;

// Комната дорожной сети.
class dRoom {
public:
    std::vector<char> mName;                  // имя комнаты (строка с NUL)
    int mId {};                               // пишет пасс
                                              // нумерации dRoad::InitNames
    std::vector<char> mModuleName;            // имя модуля (LoadAllFiles копирует
                                              // из Way после создания)
    std::vector<dRoadSegmentBase*> mSegments; // сегменты комнаты
                                              // (наполняет Way::FinalizeRoads)
    // Дороги, достижимые из этой комнаты: сначала все дороги, чьи сегменты
    // лежат в комнате, затем всё, что сходится в их концевых узлах. Список
    // отсортирован и уникализирован - его строит BuildRoomAdjacentRoads
    // в самом конце загрузки уровня; ctor только зануляет вектор.
    std::vector<dRoad*> mAdjacentRoads;

    // 0x480940 - имя (точная ёмкость).
    dRoom(const char* name);
};
