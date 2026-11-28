#pragma once
#include "core/common.h"

#include <cstdio>
#include <span>

class TerrainTile;

// Селектор 3 LOD-тайлов: вместе они образуют хайтфилд шириной 771 (3*257);
// какой тайл сэмплить, решает диагональная логика SelectTile по (gridX/257, gridY/257)
struct TerrainHeightTiles {
    TerrainTile* mTile0;
    TerrainTile* mTile1;
    TerrainTile* mTile2;

    // 0x608A20 - выбор LOD-тайла по grid-координатам
    const TerrainTile* SelectTile(uint32 gridX, uint32 gridY) const;

    // 0x615230 - высота по grid-координатам
    float SampleHeight(uint32 gridX, uint32 gridY) const;

    // 0x613AE0 - высоты 3 тайлов и per-vertex нормали
    int32 LoadTileData(std::span<FILE* const> files);
};
