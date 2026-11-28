#pragma once
#include "core/common.h"
#include "game/effects/drops/DropZoneTraceList.h"

class TheGame;

// 0x64C650 - зона, принимающая любое попадание луча
class DropZoneTraceRayAlt : public DropZoneTraceList {
public:
    // 0x4C19E0
    void Refill(TheGame* game) override;
};
