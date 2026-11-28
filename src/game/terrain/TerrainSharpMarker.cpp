#include "game/terrain/TerrainSharpMarker.h"

TerrainSharpMarker::TerrainSharpMarker(void** slot)
    : BlockCollisionShape("sharpTerrainTree", 7) {
    mSlotBackPtr = slot;
}

// 0x619A70. Форму и параметры освобождает ~BlockCollisionShape
TerrainSharpMarker::~TerrainSharpMarker() {
    *mSlotBackPtr = nullptr;
}
