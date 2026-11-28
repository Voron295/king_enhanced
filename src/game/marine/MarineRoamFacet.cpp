#include "game/marine/MarineRoamFacet.h"

MarineRoamFacet::MarineRoamFacet() = default;

// 0x61C140
int MarineRoamFacet::Setup(MarineRoamNode* n0, MarineRoamNode* n1, MarineRoamNode* n2, MarineBinCell* cell) {
    mNode0 = n0;
    mNode1 = n1;
    mNode2 = n2;
    mCell  = cell; // mPriority не пишется
    return 1;
}
