#include "game/terrain/TerrainHeightTiles.h"

#include "core/KingRand.h"
#include "game/terrain/TerrainTile.h"

#include <math.h>

static const uint32 kTileDim = 0x101; // узлов на сторону тайла

// Диагональный выбор LOD-тайла: xr = gridX / 257, yr = gridY / 257, каждый в {0..3}.
// Сравнения углов беззнаковые, поэтому арифметика 771-/257- ведётся в uint32
const TerrainTile* TerrainHeightTiles::SelectTile(uint32 gridX, uint32 gridY) const {
    const uint32 xr = gridX / kTileDim;
    const uint32 yr = gridY / kTileDim;
    if (xr == 3 || yr == 3) {
        return mTile1;
    }
    if (2 - xr != yr) { // xr + yr != 2
        return mTile2;
    }
    // xr + yr == 2
    if (xr != 0) {
        if (xr == 2 && yr == 0) {
            if (771u - gridX > 257u - gridY) {
                return mTile0;
            }
            return mTile1;
        }
        return mTile0; // xr == 1, yr == 1
    }
    // xr == 0 -> yr == 2
    if (yr == 2 && 771u - gridY <= 257u - gridX) {
        return mTile1;
    }
    return mTile0;
}

// 0x615230
float TerrainHeightTiles::SampleHeight(uint32 gridX, uint32 gridY) const {
    return SelectTile(gridX, gridY)->SampleHeight(gridX, gridY);
}

// 0x613AE0 - прочитать высоты 3 тайлов и посчитать per-vertex нормали конечными
// разностями по единому хайтфилду 771x771, шаг клетки 1000/257. На краях
// (gx == 0 / gy == 0) разность высот односторонняя, а шаг по координате двойной;
// тангенс по X направлен отрицательно; почти вертикальная нормаль дребезжится
// rand() игры и перенормализуется
int32 TerrainHeightTiles::LoadTileData(std::span<FILE* const> files) {
    if (files.size() != 3) {
        return 0;
    }
    if (!mTile0->ReadHeights(files[0])) {
        return 0;
    }
    if (!mTile1->ReadHeights(files[1])) {
        return 0;
    }
    if (!mTile2->ReadHeights(files[2])) {
        return 0;
    }

    const float kSpacing = 3.8910506f; // 1000/257
    for (int32 gx = 0; gx < 771; ++gx) {
        const double gxD = (double)gx;
        const float xm1w = (float)((gxD - 1.0) * kSpacing);
        const float xp1w = (float)((gxD + 1.0) * kSpacing);
        const float xw   = (float)(gxD * kSpacing);
        for (int32 gy = 0; gy < 771; ++gy) {
            const double gyD = (double)gy;
            const float yw   = (float)(gyD * kSpacing);
            const float yp1w = (float)((gyD + 1.0) * kSpacing);
            const float ym1w = (float)((gyD - 1.0) * kSpacing);

            const uint32 row = 257u * ((uint32)gx % 257u);

            // Тангенс A - вдоль Y. На краю gy == 0 разность высот односторонняя,
            // y-компонента остаётся двойным шагом
            Vector3 tanA;
            if (gy != 0) {
                const float hA0 = SelectTile(gx, gy - 1)
                                      ->GetRecord(row + ((uint32)(gy - 1) % 257u))
                                      .mHeight;
                const float hA1 = SelectTile(gx, gy + 1)
                                      ->GetRecord(row + ((uint32)(gy + 1) % 257u))
                                      .mHeight;
                tanA.x = xw - xw;
                tanA.y = yp1w - ym1w;
                tanA.z = hA1 - hA0;
            } else {
                const float hA0 = SelectTile(gx, 0)->GetRecord(row + 0).mHeight;
                const float hA1 = SelectTile(gx, 1)->GetRecord(row + 1).mHeight;
                tanA.x          = xw - xw;
                tanA.y          = yp1w - ym1w;
                tanA.z          = hA1 - hA0;
            }

            // Тангенс B - вдоль X, отрицательное направление; край gx == 0 -
            // односторонняя разность h(0) - h(1)
            Vector3 tanB;
            if (gx != 0) {
                const TerrainTile* const tp = SelectTile(gx + 1, gy);
                const float hB0             = tp->GetRecord(257u * ((uint32)(gx + 1) % 257u) + ((uint32)gy % 257u)).mHeight;
                const float hB1             = SelectTile(gx - 1, gy)->SampleHeight((uint32)(gx - 1), (uint32)gy);
                tanB.x                      = xm1w - xp1w; // -2*spacing
                tanB.y                      = yw - yw;     // 0.0
                tanB.z                      = hB1 - hB0;   // h(x-1) - h(x+1)
            } else {
                const float h1 = SelectTile(1, gy)->SampleHeight(1u, (uint32)gy);
                const float h0 = SelectTile(0, gy)->SampleHeight(0u, (uint32)gy);
                tanB.x         = xm1w - xp1w;
                tanB.y         = yw - yw;
                tanB.z         = h0 - h1;
            }

            // Порядок компонент кросса значим
            Vector3 cross;
            cross.x         = tanB.z * tanA.y - tanB.y * tanA.z;
            cross.y         = tanB.x * tanA.z - tanA.x * tanB.z;
            cross.z         = tanA.x * tanB.y - tanB.x * tanA.y;
            const float len = (float)sqrt((double)cross.x * cross.x + (double)cross.y * cross.y + (double)cross.z * cross.z);
            Vector3 normal;
            normal.x = cross.x / len;
            normal.y = cross.y / len;
            normal.z = cross.z / len;

            // Дребезг почти вертикальной нормали (плоская клетка)
            if (normal.x > -0.1f && normal.x < 0.1f && normal.y > -0.1f && normal.y < 0.1f) {
                const float r1   = (float)((double)KingRand() * 0.000030518509f);
                normal.x         = (float)(((double)KingRand() * 0.000030518509f - r1) * 0.5f);
                const float r2   = (float)((double)KingRand() * 0.000030518509f);
                normal.y         = (float)(((double)KingRand() * 0.000030518509f - r2) * 0.5f);
                const float len2 = (float)sqrt((double)normal.x * normal.x + (double)normal.y * normal.y + (double)normal.z * normal.z);
                const float nz   = normal.z / len2;
                const float ny   = normal.y / len2;
                const float nx   = normal.x / len2;
                normal.x         = nx;
                normal.y         = ny;
                normal.z         = nz;
            }
            const_cast<TerrainTile*>(SelectTile(gx, gy))
                ->GetRecord(row + ((uint32)gy % 257u))
                .mNormal = normal;
        }
    }
    return 1;
}
