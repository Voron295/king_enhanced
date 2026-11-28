#pragma once
#include "core/common.h"
#include "math/dVector3.h"

#include <cfloat>
#include <vector>

class dNode;
class dRoadSegmentBase;

// Кэш стоимости проезда дороги для маршрутизатора (4 штуки: индекс =
// направление + 2*режим). Пишет RoadRouteCost; сборщик Way и сброс таблиц
// зануляют mCost/mCached.
struct dRoadRouteCostSlot {
    double mCost;
    uint8 mCached;
};

// Дорога. Создаёт сборщик Way::BuildRoadFromAnchors: обход цепочки анкеров от
// узла, сегменты против направления дороги при этом разворачиваются (Reverse).
// Длины пишет Way::FinalizeRoads. mId до пасса dRoad::InitNames не
// инициализирован.
class dRoad {
public:
    // Биты mFlags
    enum : int32 {
        kFlagDiscovered = 0x200, // дорога открыта игроком (карта)
        kFlagRouteMark  = 0x400  // временная метка дороги маршрута в NormalizeRouteHopDirections
    };

    std::vector<char> mName;                  // имя дороги (сборщик делает Reset -> пусто;
                                              // наполняет пасс dRoad::InitNames)
    int mId;                                  // собственный id дороги (пасс dRoad::InitNames;
                                              // BuildRoadFromAnchors не инициализирует)
    int mFlags;                               // kFlagDiscovered ставит updatePlayerBoxes; уходит в сейв;
                                              // GetRoadParameters снимает kFlagHidden у rp.mFlags;
                                              // BuildRoadFromAnchors init 0
    double mLength;                           // полная длина дороги = сумма TotalLength всех
                                              // сегментов (FinalizeRoads); сборщик init 0.0
    double mCumLength;                        // накопленная длина сети до этой дороги
                                              // включительно (FinalizeRoads); сборщик init 0.0
    dRoadRouteCostSlot mRouteCost[4];         // кэш стоимости проезда
    dNode* mStartNode {};                     // узел начала дороги
    dNode* mEndNode {};                       // узел конца дороги
    std::vector<dRoadSegmentBase*> mSegments; // сегменты дороги
    dVector3 mBBoxMin;                        // AABB дороги (сборщик инициализирует +DBL_MAX)
    dVector3 mBBoxMax;                        // AABB дороги (init -DBL_MAX)

    // 0x47FE70 - снести все сегменты; буферы mSegments и mName освобождают
    // деструкторы членов.
    ~dRoad();

    // Init сборщика BuildRoadFromAnchors: mName/mSegments пустые, длины/флаги 0,
    // кэш стоимости - mCost/mCached, AABB +-DBL_MAX.
    dRoad() {
        mFlags     = 0;
        mLength    = 0.0;
        mCumLength = 0.0;
        for (int i = 0; i < 4; ++i) {
            mRouteCost[i].mCost   = 0.0;
            mRouteCost[i].mCached = 0;
        }
        mBBoxMin.x = mBBoxMin.y = mBBoxMin.z = DBL_MAX;
        mBBoxMax.x = mBBoxMax.y = mBBoxMax.z = -DBL_MAX;
    }

    int SegmentCount() { return (int)mSegments.size(); }
};
