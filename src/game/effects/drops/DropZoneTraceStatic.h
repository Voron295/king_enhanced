#pragma once
#include "core/common.h"
#include "game/effects/drops/DropZoneTraceList.h"

// 0x64C5F0 - зона с пустым Refill: кольцо не наполняется никогда, PickRandom всегда возвращает 0
class DropZoneTraceStatic : public DropZoneTraceList {};
