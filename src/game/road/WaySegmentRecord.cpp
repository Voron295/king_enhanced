#include "game/road/WaySegmentRecord.h"

#include "game/road/dRoadSegmentBase.h" // kTrafficClassDefault

WaySegmentRecord::WaySegmentRecord(int32 flags) {
    mSideMargin   = 1.0;
    mTrafficClass = kTrafficClassDefault;
    mFlags        = flags;
}
