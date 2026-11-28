#include "game/terrain/TerrainTile.h"

#include "io/GameFile.h"

static const uint32 kTileDim = 0x101; // узлов на сторону тайла

// 0x608DE0
float TerrainTile::SampleHeight(uint32 gridX, uint32 gridY) const {
    const uint32 row = gridX % kTileDim;
    const uint32 col = gridY % kTileDim;
    return mRecords[row * kTileDim + col].mHeight;
}

// 0x608E10
void TerrainTile::SampleNormal(uint32 gridX, uint32 gridY, Vector3* out) const {
    const uint32 row = gridX % kTileDim;
    const uint32 col = gridY % kTileDim;
    *out             = mRecords[row * kTileDim + col].mNormal;
}

// 0x613A10 - прочитать 257x257 u16-высот тайла.
// Высота = (raw / 65535 - 0.5) * 100 + 474.9, диапазон [424.9, 524.9]
int32 TerrainTile::ReadHeights(FILE* f) {
    if (!f) {
        return 0;
    }
    rewind(f);
    static const uint32 kCells = 257u * 257u;
    uint16 raw[257 * 257];
    for (uint32 i = 0; i < kCells; ++i) {
        raw[i] = static_cast<uint16>(ReadShortFromFile(f));
    }
    for (uint32 i = 0; i < kCells; ++i) {
        mRecords[i].mHeight =
            (float)(((double)raw[i] * 0.000015259022f - 0.5) * 100.0 + 474.9f);
    }
    return 1;
}
