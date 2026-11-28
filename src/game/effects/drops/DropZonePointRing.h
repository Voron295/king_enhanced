#pragma once
#include "core/common.h"
#include "game/effects/drops/DropZoneList.h"
#include "math/Vector3.h"

// Кольцо из 50 голых точек без привязки к геометрии
class DropZonePointRing : public DropZoneList {
public:
    Vector3 mPoints[50];
};
