#include "TerrainSurface.h"

#include "TerrainRoam.h" // TerrainRoamFacet
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"

#include <math.h>

// 0x61BC20
float TerrainSurface::SampleHeight(const uint32* gridPair) {
    return mTileSelector->SampleHeight(gridPair[0], gridPair[1]);
}

// 0x615D30. Клетка шага 4 делится диагональю на два треугольника (диагональ - по
// биту 4 у gx0 ^ gy0), точка интерполируется по своему
double TerrainSurface::SampleHeightAt(const Vector3* pos) {
    // NaN на нижних границах даёт 450
    if (pos->x >= mMaxX || !(pos->x > mOffsetX) || pos->y >= mMaxY || !(pos->y > mOffsetY)) {
        return 450.0;
    }
    const float gxf  = (pos->x - mOffsetX) / mScaleX;
    const float gyf  = (pos->y - mOffsetY) / mScaleY;
    const uint32 gx0 = static_cast<uint32>(floor((double)gxf / 4.0) * 4.0);
    const uint32 gy0 = static_cast<uint32>(floor((double)gyf / 4.0) * 4.0);
    const uint32 gx1 = static_cast<uint32>(ceil((double)gxf / 4.0) * 4.0);
    const uint32 gy1 = static_cast<uint32>(ceil((double)gyf / 4.0) * 4.0);
    const double fxd = ((double)gxf - gx0) / 4.0; // без округления во float
    const float fx   = static_cast<float>(fxd);
    const float fy   = static_cast<float>(((double)gyf - gy0) / 4.0);

    const int32 diag = (((gx0 ^ gy0) & 4) != 0) ? 1 : 0;
    int32 half       = 2;
    if (diag) {
        if (fxd >= 1.0 - (double)fy) {
            half = 3;
        }
    } else if (!(fxd >= fy)) {
        half = 3;
    }

    const TerrainHeightTiles* const tiles = mTileSelector;
    if (!(fy < 0.0f || fy > 0.0f)) {
        const float h0 = tiles->SampleHeight(gx0, gy0);
        return ((double)tiles->SampleHeight(gx1, gy0) - h0) * fx + h0;
    }
    if (!(fy < 1.0f || fy > 1.0f)) {
        const float h0 = tiles->SampleHeight(gx0, gy1);
        return ((double)tiles->SampleHeight(gx1, gy1) - h0) * fx + h0;
    }

    // hA/hB - концы диагонали, hC - третья вершина, hBase - опорная для лерпа к ней
    float hA;
    float hB;
    float hC;
    float hBase;
    double t;
    if (diag) {
        hA = tiles->SampleHeight(gx1, gy0);
        hB = tiles->SampleHeight(gx0, gy1);
        if (half == 3) {
            hBase = hA;
            hC    = tiles->SampleHeight(gx1, gy1);
            t     = ((double)fy + fx - 1.0) / fy;
        } else {
            hBase = tiles->SampleHeight(gx0, gy0);
            hC    = hB;
            t     = fx / (1.0 - (double)fy);
        }
    } else {
        hA = tiles->SampleHeight(gx0, gy0);
        hB = tiles->SampleHeight(gx1, gy1);
        if (half == 3) {
            hBase = hA;
            hC    = tiles->SampleHeight(gx0, gy1);
            t     = (double)fx / fy;
        } else {
            hBase = tiles->SampleHeight(gx1, gy0);
            hC    = hB;
            t     = ((double)fx - fy) / (1.0 - (double)fy);
        }
    }
    const float tf  = static_cast<float>(t);
    const float vAB = static_cast<float>(((double)hB - hA) * fy + hA);
    const double vC = ((double)hC - hBase) * fy + hBase;
    if ((half == 2 && diag == 1) || (diag == 0 && half == 3)) {
        return vC + ((double)vAB - vC) * tf;
    }
    return (vC - (double)vAB) * tf + vAB;
}

// 0x61B9A0 - LOD-вес треугольника. mFrustum[0..3] - грубое усечение, [4..7] -
// половинный вес при частичном (dist >= 500, lod >= 8)
float TerrainSurface::TriWeight(const TerrainRoamFacet* facet) {
    if ((uint32)facet->mLodLevel >= (uint32)Terrain_GetMaxSubdivDepth()) {
        return 0.0f; // достигнут потолок дробления
    }
    const float cx   = facet->mCentroidX;
    const float cy   = facet->mCentroidY;
    const float er   = facet->mErrorRadius;
    const float dx   = cx - mViewPos.x;
    const float dy   = cy - mViewPos.y;
    const float dist = (float)(sqrt((double)dx * dx + (double)dy * dy) - er);
    if (dist <= 0.0f) {
        return 1000.0f; // камера внутри errorRadius
    }
    if (dist > 1500.0f) {
        return 0.0f; // слишком далеко
    }
    if (dist < 50.0f) {
        return 1000.0f; // очень близко
    }
    const float negER = -er;
    // Грубое усечение (2D сверху, пары планов [0,1] и [2,3])
    if (dy * mFrustum[0] - dx * mFrustum[1] < negER ||
        dy * mFrustum[2] - dx * mFrustum[3] < negER) {
        return 0.0f;
    }
    if ((uint32)facet->mLodLevel < 8u) {
        return 10.0f / (dist + 1.0f);
    }
    if (dist >= 500.0f) {
        // Частичное усечение (пары [4,5] и [6,7]) - половинный вес
        if (dy * mFrustum[4] - dx * mFrustum[5] < negER) {
            return facet->mError * 0.5f / dist;
        }
        if (dy * mFrustum[6] - dx * mFrustum[7] < negER) {
            return facet->mError * 0.5f / dist;
        }
    }
    return facet->mError / dist;
}

// 0x608BE0 - главный сэмплер:
//   dx/dy = (double)grid - originGrid; uv1 = (dx, dy) * 0.125; uv2 = (dx, dy) * 0.33333334;
//   world.x = (float)gx * scaleX + offsetX; world.y = (float)gy * scaleY + offsetY;
//   нормаль и высота - из тайла SelectTile
VertexData TerrainSurface::BuildVertexData(const uint32* gridPair) {
    VertexData out;
    const uint32 gx = gridPair[0];
    const uint32 gy = gridPair[1];

    const double gxD = (double)gx;
    const double gyD = (double)gy;
    const float gxF  = (float)gxD; // сырое grid как float
    const float gyF  = (float)gyD;
    const double dx  = gxD - (double)mUvOriginX;
    const double dy  = gyD - (double)mUvOriginY;

    // Множители - float-литералы, расширяемые до double перед умножением
    out.mU1x = (float)(dx * 0.125f);
    out.mU1y = (float)(dy * 0.125f);
    out.mU2x = (float)(dx * 0.33333334f);
    out.mU2y = (float)(dy * 0.33333334f);

    const TerrainTile* tile = mTileSelector->SelectTile(gx, gy);
    Vector3 normal;
    tile->SampleNormal(gx, gy, &normal);
    const float height = tile->SampleHeight(gx, gy);

    out.mPos.x  = gxF * mScaleX + mOffsetX;
    out.mPos.y  = gyF * mScaleY + mOffsetY;
    out.mPos.z  = height;
    out.mNormal = normal;
    return out;
}

// 0x6083D0. 1 - окружность внутри обеих полуплоскостей клина
int Terrain_CircleInWedge(const float* circle, float px, float py, float na, float nb, float nc, float nd) {
    const float dx = circle[0] - px;
    const float dy = circle[1] - py;
    const float nr = -circle[2];
    if (dy * na - dx * nb < nr) {
        return 0;
    }
    if (dy * nc - dx * nd < nr) {
        return 0;
    }
    return 1;
}

// 0x609740 - экранный вес фасета для рёберной очереди. За 1500 и вне грубого
// клина - 1e-5 / dist (не 0); lod-гейт - 8 (не глобальный потолок); формула
// mError / dist + 0.05, вдвое меньше вне внутреннего клина. mError рёберных
// фасетов никто не пишет, поэтому фактический вес - хвосты 0.05/0.025 и
// дистанционные ветки
float TerrainSurface::FacetWeight(const TerrainRoamFacet* facet) {
    const float cx   = facet->mCentroidX;
    const float cy   = facet->mCentroidY;
    const float er   = facet->mErrorRadius;
    const float dx   = cx - mViewPos.x;
    const float dy   = cy - mViewPos.y;
    const float dist = (float)(sqrt((double)dx * dx + (double)dy * dy) - er);
    if (dist <= 0.0f) {
        return 1000.0f;
    }
    if (dist > 1500.0f) {
        return 1e-5f / dist;
    }
    if (dist < 50.0f) {
        return 1000.0f;
    }
    const float nr = -er;
    if (dy * mFrustum[0] - dx * mFrustum[1] < nr || dy * mFrustum[2] - dx * mFrustum[3] < nr) {
        return 1e-5f / dist;
    }
    if ((uint32)facet->mLodLevel < 8u) {
        return (float)(10.0 / ((double)dist + 1.0));
    }
    if (dist < 500.0f || (dy * mFrustum[4] - dx * mFrustum[5] >= nr && dy * mFrustum[6] - dx * mFrustum[7] >= nr)) {
        return (float)((double)facet->mError / dist + 0.05f);
    }
    return (float)(((double)facet->mError / dist + 0.05f) * 0.5f);
}

// Порог высоты для бакета B: 474.9 - 15.0 - 0.5
static float gTerrainHeightSplit = 459.399994f; // 0x72C0FC

// Полууглы фрустума
static float gTerrainHalfFovOuter = 1.04719758f;  // 0x72C148
static float gTerrainHalfFovInner = 0.785398185f; // 0x72C14C

// 0x61B8B0. Освобождает только свои 3 тайла и селектор: mVertexArray принадлежит
// мешу, индекс-буферы встроены, материалы внешние
TerrainSurface::~TerrainSurface() {
    mIndexCountB = 0;
    mIndexCountA = 0;
    if (mTileSelector && !mSharedTiles) {
        if (mTileSelector->mTile0) {
            delete mTileSelector->mTile0;
            mTileSelector->mTile0 = nullptr;
        }
        if (mTileSelector->mTile1) {
            delete mTileSelector->mTile1;
            mTileSelector->mTile1 = nullptr;
        }
        if (mTileSelector->mTile2) {
            delete mTileSelector->mTile2;
            mTileSelector->mTile2 = nullptr;
        }
        delete mTileSelector;
        mTileSelector = nullptr;
    }
}

// 0x61BCD0 - селектор, 3 тайла 257x257 и загрузка данных
int TerrainSurface::InitTiles(uint32 gridSizeX, uint32 gridSizeY, std::span<FILE* const> tileFiles) {
    mTileGridX                         = gridSizeX;
    mTileGridY                         = gridSizeY;
    mUvOriginX                         = 30000.0f; // "origin ещё не ставился"
    mUvOriginY                         = 30000.0f;
    TerrainHeightTiles* const selector = new TerrainHeightTiles;
    selector->mTile0                   = new TerrainTile;
    selector->mTile1                   = new TerrainTile;
    selector->mTile2                   = new TerrainTile;
    mTileSelector                      = selector;
    if (mTileSelector->LoadTileData(tileFiles)) {
        return 1;
    }
    return 0;
}

// 0x61BB50, 0x61BF70
int TerrainSurface::BeginFrame() {
    mVertexCount = 0;
    mIndexCountA = 0;
    mIndexCountB = 0;
    return 0;
}

VertexData* TerrainSurface::SetVertexArray(VertexData* vertices) {
    mVertexArray = vertices;
    return vertices;
}

// 0x61BB60 - бакет по высоте Z вершин: любая >= порога - буфер B, иначе A.
// Порядок индексов i0, i2, i1; tri не используется; ёмкость 9999 не проверяется
void TerrainSurface::EmitTriangle(uint32 i0, uint32 i1, uint32 i2, TerrainRoamTriangle* /*triUnused*/) {
    VertexData* const v = mVertexArray;
    const float split   = gTerrainHeightSplit;
    if (v[i0].mPos.z >= split || v[i1].mPos.z >= split || v[i2].mPos.z >= split) {
        const uint32 c       = mIndexCountB;
        mIndexBufferB[c]     = (uint16)i0;
        mIndexBufferB[c + 1] = (uint16)i2;
        mIndexBufferB[c + 2] = (uint16)i1;
        mIndexCountB         = c + 3;
    } else {
        const uint32 c       = mIndexCountA;
        mIndexBufferA[c]     = (uint16)i0;
        mIndexBufferA[c + 1] = (uint16)i2;
        mIndexBufferA[c + 2] = (uint16)i1;
        mIndexCountA         = c + 3;
    }
}

// 0x61BEB0 - два бакета, каждый своим материалом
void TerrainSurface::Draw(Renderer* renderer) {
    DrawBucket(renderer, mMaterialA, mIndexBufferA, mIndexCountA);
    DrawBucket(renderer, mMaterialB, mIndexBufferB, mIndexCountB);
}

void TerrainSurface::DrawBucket(Renderer* renderer, Material* material, const uint16* indices, uint32 indexCount) {
    scene3d::MaterialDesc desc;
    if (!material || !renderer->DescribeMaterial(material, 1, &desc) || indexCount == 0) {
        return;
    }
    scene3d::DynamicDraw draw;
    draw.mFormat      = scene3d::VertexFormat::Lit2;
    draw.mVertices    = mVertexArray;
    draw.mVertexCount = mVertexCount;
    draw.mSource      = &mFrameVertices;
    draw.mIndices     = indices;
    draw.mIndexCount  = indexCount;
    draw.mUvCount     = 2;
    rhi::CountEffectDraw(rhi::kEffectTerrain, renderer->GetScene().IsFrameCurrent(mFrameVertices) ? 0 : mVertexCount, indexCount);
    renderer->GetScene().DrawDynamic(desc, draw);
}

// 0x607190 - позиция и up как есть, forward нормализуется
void TerrainSurface::StoreViewParams(const Vector3* pos, const Vector3* fwd, const Vector3* up) {
    mViewPos        = *pos;
    const float len = (float)sqrt((double)fwd->x * fwd->x + (double)fwd->y * fwd->y + (double)fwd->z * fwd->z);
    mViewDir.x      = fwd->x / len;
    mViewDir.y      = fwd->y / len;
    mViewDir.z      = fwd->z / len;
    mViewUp         = *up;
}

// 0x614C70 - сохранить вид, прокрутить тороидальный UV-origin с гистерезисом
// (порог mOriginStepX/Y = 24; перескок взводит mInitFlag - RebuildBuffers
// регенерирует UV) и построить 4 пары планов усечения из forward.xy, повёрнутого на
// +-полууглы конфига
void TerrainSurface::BuildFrustum(const Vector3* pos, const Vector3* fwd, const Vector3* up) {
    StoreViewParams(pos, fwd, up);
    if (mProbeView) {
        for (float& plane : mFrustum) {
            plane = 0.0f;
        }
        return;
    }

    // Grid-координаты камеры
    const float gx = (pos->x - mOffsetX) / mScaleX;
    const float gy = (pos->y - mOffsetY) / mScaleY;

    // Гистерезис origin X: |gx - origin| >= порога - шаг на +-порог (или прыжок
    // сразу в gx, если ушли дальше двух порогов), взвод mInitFlag
    {
        const float d = (float)fabs((double)gx - mUvOriginX);
        if (d >= mOriginStepX) {
            if (d < mOriginStepX * 2.0f) {
                if (gx - mUvOriginX >= 0.0f) {
                    mUvOriginX = mUvOriginX + mOriginStepX;
                } else {
                    mUvOriginX = mUvOriginX - mOriginStepX;
                }
            } else {
                mUvOriginX = gx;
            }
            mInitFlag = 1;
        }
    }
    {
        const float d = (float)fabs((double)gy - mUvOriginY);
        if (d >= mOriginStepY) {
            if (d < mOriginStepY * 2.0f) {
                if (gy - mUvOriginY >= 0.0f) {
                    mUvOriginY = mUvOriginY + mOriginStepY;
                } else {
                    mUvOriginY = mUvOriginY - mOriginStepY;
                }
            } else {
                mUvOriginY = gy;
            }
            mInitFlag = 1;
        }
    }

    // Планы усечения из нормализованного 2D-forward
    const float fx = mViewDir.x;
    const float fy = mViewDir.y;
    const float n  = (float)sqrt((double)fy * fy + (double)fx * fx);
    const float cx = fx / n;
    const float cy = fy / n;

    const float c1 = (float)cos((double)gTerrainHalfFovOuter);
    const float s1 = (float)sin((double)gTerrainHalfFovOuter);
    mFrustum[0]    = c1 * cx + s1 * cy;
    mFrustum[1]    = c1 * cy - s1 * cx;
    mFrustum[2]    = -(c1 * cx - s1 * cy);
    mFrustum[3]    = -(s1 * cx + c1 * cy);

    const float c2 = (float)cos((double)gTerrainHalfFovInner);
    const float s2 = (float)sin((double)gTerrainHalfFovInner);
    mFrustum[4]    = c2 * cx + s2 * cy;
    mFrustum[5]    = c2 * cy - s2 * cx;
    mFrustum[6]    = -(c2 * cx - s2 * cy);
    mFrustum[7]    = -(s2 * cx + c2 * cy);
}

void TerrainSurface::FollowUvOrigin(const TerrainSurface& source) {
    if (mUvOriginX != source.mUvOriginX || mUvOriginY != source.mUvOriginY) {
        mUvOriginX = source.mUvOriginX;
        mUvOriginY = source.mUvOriginY;
        mInitFlag  = 1;
    }
}
