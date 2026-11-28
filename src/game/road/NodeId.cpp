#include "game/road/NodeId.h"

#include "game/road/RoadGlobals.h"

static int NodeCount() {
    return (int)gNodes.size();
}

int NodeId::IsValid() {
    return mId >= 0 && mId < NodeCount();
}
