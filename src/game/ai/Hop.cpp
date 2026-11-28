#include "game/ai/Hop.h"

#include "game/road/RoadGlobals.h" // gRoads
#include "net/InetDataRead.h"

// 0x475800
Hop::Hop()
    : mNodeId(-1), mRoad(nullptr), mFlags(0), mLinkCode(dNode::kRouteCodeUnknown) {
}

// 0x486B80
Hop::Hop(int32 nodeId, dRoad* road)
    : mNodeId(nodeId), mRoad(road), mFlags(0), mLinkCode(dNode::kRouteCodeUnknown) {
}

// 0x471AD0. Поток (10 байт, без выравнивания): mFlags(2), mNodeId(4), индекс
// дороги в gRoads(4, -1 - терминальный шаг).
void Hop::ReadInetData(char** data) {
    InetReadRaw(data, &mFlags);
    InetReadRaw(data, &mNodeId);

    int32 roadIndex;
    InetReadRaw(data, &roadIndex);

    if (roadIndex == -1) {
        mRoad     = nullptr;
        mLinkCode = dNode::kRouteCodeUnknown;
    } else {
        mLinkCode = dNode::kRouteCodeUnknown;
        mRoad     = (roadIndex >= 0 && static_cast<size_t>(roadIndex) < gRoads.size()) ? gRoads[static_cast<size_t>(roadIndex)] : nullptr;
    }
}
