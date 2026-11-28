#include "game/terrain/TerrainRoamNode.h"

// 0x61B830
uint16* TerrainRoamNode::Init(const uint32* gridPair, uint16 index) {
    uint16* const idx = new uint16;
    *idx              = index;
    mIndexPtr         = idx;
    mGridX            = gridPair[0];
    mGridY            = gridPair[1];
    mVertexRec        = nullptr;
    return idx;
}
