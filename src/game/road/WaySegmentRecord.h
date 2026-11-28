#pragma once
#include "core/common.h"
#include "math/dVector3.h"

#include <vector>

// Промежуточная запись сегмента-источника. Загрузчик
// разворачивает её в сегмент: mSideMargin и mTrafficClass - в одноимённые поля,
// mFlags -> mFlags сегмента, mPoints -> геометрия, mWidth -> mWidthRange.
struct WaySegmentRecord {
    // Биты mFlags: класс сегмента и ATTR-флаги, которые загрузчик переносит в
    // dRoadSegmentBase::mFlags
    enum : int32 {
        kFlagClassB         = 0x1, // кривые по четырём контрольным точкам
        kFlagClassA         = 0x2, // полилиния
        kFlagOneWayForward  = 0x4,
        kFlagOneWayBackward = 0x8,
        kFlagHighway        = 0x10,
        kFlagHidden         = 0x20,
        kFlagClosed         = 0x40
    };

    double mSideMargin;            // ATTR (дефолт 1.0)
    int32 mTrafficClass;           // ATTR, RoadTrafficClass (дефолт -1)
    int32 mFlags;                  // ATTR-флаги | kFlagClassB / kFlagClassA
    std::vector<dVector3> mPoints; // VDAT (контрольные точки)
    std::vector<double> mWidth;    // WDTH (значения по 8 байт)
    std::vector<char> mName;       // RTEN (строка)

    // 0x488C10 - mSideMargin=1.0, mTrafficClass=-1, mFlags=flags. Бит класса
    // добавляет вызыватель. Удаляется из ~WayRoom.
    WaySegmentRecord(int32 flags);
};
