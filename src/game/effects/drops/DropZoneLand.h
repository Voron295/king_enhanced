#pragma once
#include "core/common.h"
#include "game/effects/drops/DropZonePointRing.h"
#include "math/Vector3.h"

class TheGame;

// 0x64C758 - наземное кольцо точек
class DropZoneLand : public DropZonePointRing {
public:
    // 0x4C3DF0
    DropZoneLand();

    // 0x4C3E20 - джиттер разложен по gWorldRight/gWorldFront, Z берётся из хранимой точки
    int Sample(int32 idx, Vector3* outPos, Vector3* outNormal) override;

    // 0x4C3F20 - луч по комнате и обход форм: XY от луча, Z от геометрии сцены
    void Refill(TheGame* game) override;
};
