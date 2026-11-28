#include "game/economy/ServiceNode.h"

ServiceNode::ServiceNode() {
    for (int32 i = 0; i < 19; ++i) {
        mCoeffs[i].mId    = 0;
        mCoeffs[i].mCoeff = 1.0;
    }
}

ServiceNode::~ServiceNode() = default;
