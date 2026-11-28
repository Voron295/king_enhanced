#include "game/marine/MarineRoamTriangle.h"

// mLodLevel фасета ctor не инициализирует
MarineRoamTriangle::MarineRoamTriangle() {
    mRightNeighbor = nullptr;
    mLeftNeighbor  = nullptr;
    mBaseNeighbor  = nullptr;
    mEdge          = nullptr;
}
