#pragma once
#include "core/common.h"
#include "game/blocks/collision/BlockCollisionShape.h"

// Маркер крутого склона "sharpTerrainTree" в дереве комнаты room_aa_000/room_tr_000:
// форма типа 7 из двух точек, обратный указатель на свой слот в mMarkers
class TerrainSharpMarker : public BlockCollisionShape {
public:
    void** mSlotBackPtr; // адрес своего слота в mMarkers

    explicit TerrainSharpMarker(void** slot);
    ~TerrainSharpMarker() override; // 0x619A70
};
