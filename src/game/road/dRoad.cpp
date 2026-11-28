#include "game/road/dRoad.h"

#include "game/road/dRoadSegmentBase.h"

// 0x47FE70 - снос сегментов: у dRoadSegmentBase виртуальный деструктор, delete
// зовёт деструктор своего класса сегмента.
dRoad::~dRoad() {
    for (dRoadSegmentBase* segment : mSegments) {
        if (segment) {
            delete segment;
        }
    }
}
