#pragma once
#include "core/common.h"
#include "math/Vector3.h"

#include <cstdio>

// Одна ячейка LOD-тайла высот
struct TerrainTileRecord { // 0x10
    float mHeight {};      // 0x00
    Vector3 mNormal;       // 0x04
    TerrainTileRecord() = default;
};

// LOD-тайл высот: 257x257 записей. Индекс записи =
// (gridX % 257) * 257 + (gridY % 257)
class TerrainTile {
public:
    // 0x608DE0
    float SampleHeight(uint32 gridX, uint32 gridY) const;
    // 0x608E10
    void SampleNormal(uint32 gridX, uint32 gridY, Vector3* out) const;
    // 0x613A10 - прочитать 257x257 u16-высот из .raw
    int32 ReadHeights(FILE* f);

    TerrainTileRecord& GetRecord(uint32 index) { return mRecords[index]; }
    const TerrainTileRecord& GetRecord(uint32 index) const { return mRecords[index]; }

private:
    TerrainTileRecord mRecords[257 * 257];
};
