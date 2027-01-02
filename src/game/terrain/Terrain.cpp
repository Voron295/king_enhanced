#include "Terrain.h"

#include "TerrainDetailChunkLayer.h"
#include "TerrainDetailGridLayer.h"
#include "TerrainRoam.h"
#include "TerrainSurface.h"
#include "core/GameClock.h"
#include "game/core/TheGame.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"

#include <algorithm>
#include <cmath>
#include <math.h>

// Порог поворота камеры, cos(45 гр.)
static float gTerrainViewCosThreshold = 0.707106769f; // 0x728864

// Конфиг хвоста LoadTerrainData; mNearStepX/Y получаются делением на ноль = +inf
static const float kTerrainCfgB8 = 250.0f;        // 0x6532B8
static const float kTerrainCfgBC = 250.0f;        // 0x6532BC
static const float kTerrainCfgC0 = 750.0f;        // 0x6532C0
static const float kTerrainCfgC4 = 750.0f;        // 0x6532C4
static const float kTerrainCfgE8 = 0.0250000004f; // 0x6532E8
static float kTerrainZero        = 0.0f;          // 0x64C264

// 0x614280
Terrain* Terrain::LoadTerrainData(float posX, float posY, float posZ, float sizeX, float sizeY, std::span<FILE* const> tileFiles) {
    mCenter.x = posX;
    mCenter.y = posY;
    mCenter.z = posZ;
    mSizeX    = sizeX;
    mSizeY    = sizeY;

    TerrainRoam* const mesh = new TerrainRoam();
    mMesh                   = mesh;
    mesh->Build(&mCenter, sizeX, sizeY, tileFiles);

    mGridLayer = nullptr;
    for (int i = 0; i < 5; ++i) {
        mChunkLayers[i] = nullptr;
    }
    mNearCellsX = 0;
    mNearCellsY = 0;
    mNearStepX  = kTerrainCfgB8 / kTerrainZero; // 250 / 0 = +inf: ближняя сетка выключена
    mNearStepY  = kTerrainCfgBC / kTerrainZero;
    mFarCellsX  = 40;
    mFarCellsY  = 40;
    mFarStepX   = kTerrainCfgC0 * kTerrainCfgE8; // 750 * 0.025 = 18.75
    mFarStepY   = kTerrainCfgC4 * kTerrainCfgE8;
    return this;
}

// 0x614480. density считается один раз, затем два усечения к нулю; при count = 0
// шаг = +inf делением на ноль
void Terrain::SetDetailDensity(float grf, float dtl) {
    const double density = static_cast<double>(grf) * dtl;

    const int32 farCount = static_cast<int32>(density * 40.0);
    mFarCellsX           = farCount;
    mFarCellsY           = farCount;
    if (farCount < 5) {
        mFarCellsY = 0;
        mFarCellsX = 0;
    }
    mFarStepX = static_cast<float>(750.0 / static_cast<double>(mFarCellsX));
    mFarStepY = static_cast<float>(750.0 / static_cast<double>(mFarCellsY));

    const int32 nearCount = static_cast<int32>(density * 20.0);
    mNearCellsX           = nearCount;
    mNearCellsY           = nearCount;
    if (nearCount < 5) {
        mNearCellsY = 0;
        mNearCellsX = 0;
    }
    mNearStepX = static_cast<float>(250.0 / static_cast<double>(mNearCellsX));
    mNearStepY = static_cast<float>(250.0 / static_cast<double>(mNearCellsY));
}

// 0x614500. Grid-слой создаётся при пустом слоте, пятёрка чанк-слоёв - только если
// пусты все пять. Сетевой режим выбирает лишь модуль-источник мешей
void Terrain::CreateDetailLayers(TheGame* game) {
    if (!mGridLayer) {
        mGridLayer = new TerrainDetailGridLayer(game, this);
    }
    if (mChunkLayers[0] || mChunkLayers[1] || mChunkLayers[2] || mChunkLayers[3] || mChunkLayers[4]) {
        return;
    }
    const char* const module = gMenuControls->GetMultiplayerMode() ? "tr" : "aa";
    mChunkLayers[0]          = new TerrainDetailChunkLayer(game, mNearCellsY * mNearCellsX, "kust", module);
    mChunkLayers[1]          = new TerrainDetailChunkLayer(game, mFarCellsY * mFarCellsX, "tree23", module);
    mChunkLayers[2]          = new TerrainDetailChunkLayer(game, mFarCellsY * mFarCellsX, "tree45", module);
    mChunkLayers[3]          = new TerrainDetailChunkLayer(game, mFarCellsY * mFarCellsX, "aa2", module);
    mChunkLayers[4]          = new TerrainDetailChunkLayer(game, mFarCellsY * mFarCellsX, "aa3", module);
}

// 0x614830. Сетка пробы - до основной: тайлы высот у них общие
Terrain::~Terrain() {
    delete mProbeMesh;
    delete mMesh;
    delete mGridLayer; // снос маркеров-блоков
    for (int32 i = 0; i < 5; ++i) {
        delete mChunkLayers[i];
    }
}

// 0x6148F0
Vector3* Terrain::SetView(const Vector3* pos, const Vector3* forward, const Vector3* up) {
    TerrainRoam* const mesh = mMesh;

    // Дельта-гейты: сдвиг камеры и косинус поворота forward
    const float dx        = pos->x - mLastViewPos.x;
    const float dy        = pos->y - mLastViewPos.y;
    const float dz        = pos->z - mLastViewPos.z;
    const float fwdLen    = (float)sqrt((double)forward->z * forward->z + (double)forward->y * forward->y + (double)forward->x * forward->x);
    const float dot       = (float)(((double)mLastForward.z * forward->z + (double)mLastForward.y * forward->y + (double)mLastForward.x * forward->x) / fwdLen);
    const float shiftDist = (float)sqrt((double)dz * dz + (double)dy * dy + (double)dx * dx);

    if (shiftDist >= 50.0f || fabs((double)dot) <= gTerrainViewCosThreshold) {
        // Резкий путь: полный дренаж и возможная подмена forward
        mesh->DrainAllEdges();
        if (gMenuControls->GetMultiplayerMode()) {
            mesh->mSavedViewPos = *pos;
            mesh->mSavedForward = *forward;
            mesh->mSavedUp      = *up;
        } else {
            // В одиночной игре у двух точек интереса forward форсируется по оси
            const float bx      = pos->x - 2050.0f;
            const float by      = pos->y + 3750.0f;
            const float distB   = (float)sqrt((double)bx * bx + (double)by * by);
            const float ax      = pos->x - 2500.0f;
            const float ay      = pos->y + 3000.0f;
            const float distA   = (float)sqrt((double)ax * ax + (double)ay * ay);
            mesh->mSavedViewPos = *pos;
            if (distB < 10.0f) {
                mesh->mSavedForward.x = 1.0f; // +X
                mesh->mSavedForward.y = 0.0f;
                mesh->mSavedForward.z = 0.0f;
            } else if (distA >= 10.0f) {
                mesh->mSavedForward = *forward; // реальный
            } else {
                mesh->mSavedForward.x = 0.0f;   // -Y
                mesh->mSavedForward.y = -1.0f;
                mesh->mSavedForward.z = 0.0f;
            }
            mesh->mSavedUp = *up;
        }
        mesh->mSurface->BuildFrustum(&mesh->mSavedViewPos, &mesh->mSavedForward, &mesh->mSavedUp);
        mesh->mNeedRecompute = 1;
        mesh->mNeedRefine    = 1;
        mesh->AdaptiveRefine(); // немедленный полный refine
    } else {
        // Плавный путь: вид реальный, refine отложен на кадр
        mesh->mSavedViewPos = *pos;
        mesh->mSavedForward = *forward;
        mesh->mSavedUp      = *up;
        mesh->mSurface->BuildFrustum(&mesh->mSavedViewPos, &mesh->mSavedForward, &mesh->mSavedUp);
        mesh->mNeedRecompute = 1;
        mesh->mNeedRefine    = 1;
        mesh->mNeedRefine    = 1;
        mesh->mNeedRecompute = 1;
    }

    // Собственные копии вида; forward нормализуется
    mLastViewPos   = *pos;
    const float n  = (float)sqrt((double)forward->z * forward->z + (double)forward->y * forward->y + (double)forward->x * forward->x);
    mLastForward.x = forward->x / n;
    mLastForward.y = forward->y / n;
    mLastForward.z = forward->z / n;
    return &mLastForward;
}

// 0x614F00. Нижняя граница бокса по Y сравнивается с половиной sizeX, а не sizeY
void Terrain::SetViewBBox(const Vector3* pos, const Vector3* forward, const Vector3* up) {
    TerrainRoam* const mesh = mMesh;
    mesh->DrainAllEdges();

    const float halfX = mSizeX * 0.5f;
    const bool inside =
        halfX + mCenter.x >= pos->x && mCenter.x - halfX <= pos->x && mSizeY * 0.5f + mCenter.y >= pos->y && mCenter.y - halfX <= pos->y;

    mesh->mSavedViewPos = *pos;
    if (inside) {
        mesh->mSavedForward = *forward;
    } else {
        const float bx    = pos->x - 2050.0f;
        const float by    = pos->y + 3750.0f;
        const float distB = (float)sqrt((double)bx * bx + (double)by * by);
        const float ax    = pos->x - 2500.0f;
        const float ay    = pos->y + 3000.0f;
        const float distA = (float)sqrt((double)ax * ax + (double)ay * ay);
        if (distB < distA) {
            mesh->mSavedForward.x = 1.0f; // +X
            mesh->mSavedForward.y = 0.0f;
            mesh->mSavedForward.z = 0.0f;
        } else if (distB > distA) {
            mesh->mSavedForward.x = 0.0f; // -Y
            mesh->mSavedForward.y = -1.0f;
            mesh->mSavedForward.z = 0.0f;
        } else {
            mesh->mSavedForward.x = 1.0f; // диагональ при точном равенстве
            mesh->mSavedForward.y = -1.0f;
            mesh->mSavedForward.z = 0.0f;
        }
    }
    mesh->mSavedUp = *up;
    mesh->mSurface->BuildFrustum(&mesh->mSavedViewPos, &mesh->mSavedForward, &mesh->mSavedUp);
    mesh->mNeedRecompute = 1;
    mesh->mNeedRefine    = 1;
    mesh->AdaptiveRefine();
    mesh->RemoveUnusedNodes();
}

// Сэмплеры растительности: работают по хайтмапу TerrainSurface (границы и
// масштабы) и селектору LOD-тайлов

// 0x616BA0. Верхняя граница обеих осей с полем -60, нижняя - без
int Terrain::IsInsideDetailPatch(const Vector3* pos) {
    const float halfX = mSizeX * 0.5f;
    if (mCenter.x - halfX <= pos->x && halfX + mCenter.x - 60.0f >= pos->x) {
        const float halfY = mSizeY * 0.5f;
        if (mCenter.y - halfY <= pos->y && halfY + mCenter.y - 60.0f >= pos->y) {
            return 1;
        }
    }
    return 0;
}

// 0x6167E0 - высота в мировой точке с диагональной билинейной интерполяцией по
// вершинам сетки шага 4 grid-единиц: клетка делится на два треугольника, диагональ
// выбирается битом 4 (gx ^ gy), точка интерполируется по своему треугольнику.
// fy == 0 и fy == 1 - чистый лерп по рёбрам. Вне границ surface - 450.0
double Terrain::SampleDetailHeight(float x, float y) {
    TerrainSurface* const s = mMesh->mSurface;
    // NaN на нижних границах даёт 450
    if (x >= s->mMaxX || !(x > s->mOffsetX) || y >= s->mMaxY || !(y > s->mOffsetY)) {
        return 450.0;
    }
    const float gxf  = (x - s->mOffsetX) / s->mScaleX;
    const float gyf  = (y - s->mOffsetY) / s->mScaleY;
    const uint32 gx0 = static_cast<uint32>(floor((double)gxf / 4.0) * 4.0);
    const uint32 gy0 = static_cast<uint32>(floor((double)gyf / 4.0) * 4.0);
    const uint32 gx1 = static_cast<uint32>(ceil((double)gxf / 4.0) * 4.0);
    const uint32 gy1 = static_cast<uint32>(ceil((double)gyf / 4.0) * 4.0);
    const double fxd = ((double)gxf - gx0) / 4.0; // без округления во float
    const float fx   = static_cast<float>(fxd);
    const float fy   = static_cast<float>(((double)gyf - gy0) / 4.0);

    // Диагональ клетки и половина-треугольник точки (2 - ближняя к опорному углу,
    // 3 - дальняя)
    const int32 diag = (((gx0 ^ gy0) & 4) != 0) ? 1 : 0;
    int32 half       = 2;
    if (diag) {
        if (fxd >= 1.0 - (double)fy) {
            half = 3;
        }
    } else if (!(fxd >= fy)) {
        half = 3;
    }

    TerrainHeightTiles* const tiles = s->mTileSelector;
    if (!(fy < 0.0f || fy > 0.0f)) {
        const float h0 = tiles->SelectTile(gx0, gy0)->SampleHeight(gx0, gy0);
        return ((double)tiles->SampleHeight(gx1, gy0) - h0) * fx + h0;
    }
    if (!(fy < 1.0f || fy > 1.0f)) {
        const float h0 = tiles->SampleHeight(gx0, gy1);
        return ((double)tiles->SampleHeight(gx1, gy1) - h0) * fx + h0;
    }

    // hA/hB - пара углов своей диагонали, hC - третий угол половины, t -
    // барицентрическая доля вдоль диагонального лерпа
    float hA;
    float hB;
    float hC3;
    float hAcopy;
    double t;
    if (diag) {
        hA = tiles->SampleHeight(gx1, gy0);
        hB = tiles->SampleHeight(gx0, gy1);
        if (half == 3) {
            hAcopy = hA;
            hC3    = tiles->SampleHeight(gx1, gy1);
            t      = ((double)fy + fx - 1.0) / fy;
        } else {
            hAcopy = tiles->SampleHeight(gx0, gy0);
            hC3    = hB;
            t      = fx / (1.0 - (double)fy);
        }
    } else {
        hA = tiles->SampleHeight(gx0, gy0);
        hB = tiles->SampleHeight(gx1, gy1);
        if (half == 3) {
            hAcopy = hA;
            hC3    = tiles->SampleHeight(gx0, gy1);
            t      = (double)fx / fy;
        } else {
            hAcopy = tiles->SampleHeight(gx1, gy0);
            hC3    = hB;
            t      = ((double)fx - fy) / (1.0 - (double)fy);
        }
    }
    const float tf  = static_cast<float>(t);
    const float vAB = static_cast<float>(((double)hB - hA) * fy + hA); // лерп вдоль диагонали
    const double vC = ((double)hC3 - hAcopy) * fy + hAcopy;            // лерп к третьей (double)
    if ((half == 2 && diag == 1) || (diag == 0 && half == 3)) {
        return vC + ((double)vAB - vC) * tf;
    }
    return (vC - (double)vAB) * tf + vAB;
}

// 0x6152E0 - билинейная интерполяция нормалей четырёх углов той же сетки шага 4:
// низ/верх по fx, затем по fy. Вне границ surface - (0, 0, 1)
void Terrain::SampleDetailNormal(float x, float y, Vector3* out) {
    TerrainSurface* const s = mMesh->mSurface;
    if (x >= s->mMaxX || x <= s->mOffsetX || y >= s->mMaxY || y <= s->mOffsetY) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 1.0f;
        return;
    }
    const float gxf  = (x - s->mOffsetX) / s->mScaleX;
    const float gyf  = (y - s->mOffsetY) / s->mScaleY;
    const uint32 gx0 = static_cast<uint32>(floor((double)gxf / 4.0) * 4.0);
    const uint32 gy0 = static_cast<uint32>(floor((double)gyf / 4.0) * 4.0);
    const uint32 gx1 = static_cast<uint32>(ceil((double)gxf / 4.0) * 4.0);
    const uint32 gy1 = static_cast<uint32>(ceil((double)gyf / 4.0) * 4.0);
    const float fx   = static_cast<float>((gxf - (double)gx0) / 4.0);
    const float fy   = static_cast<float>((gyf - (double)gy0) / 4.0);

    TerrainHeightTiles* const tiles = s->mTileSelector;
    Vector3 n00;
    Vector3 n10;
    Vector3 n01;
    Vector3 n11;
    tiles->SelectTile(gx0, gy0)->SampleNormal(gx0, gy0, &n00);
    tiles->SelectTile(gx1, gy0)->SampleNormal(gx1, gy0, &n10);
    tiles->SelectTile(gx0, gy1)->SampleNormal(gx0, gy1, &n01);
    tiles->SelectTile(gx1, gy1)->SampleNormal(gx1, gy1, &n11);

    Vector3 bottom;
    bottom.x = (n10.x - n00.x) * fx + n00.x;
    bottom.y = (n10.y - n00.y) * fx + n00.y;
    bottom.z = (n10.z - n00.z) * fx + n00.z;
    Vector3 top;
    top.x  = (n11.x - n01.x) * fx + n01.x;
    top.y  = (n11.y - n01.y) * fx + n01.y;
    top.z  = (n11.z - n01.z) * fx + n01.z;
    out->x = (top.x - bottom.x) * fy + bottom.x;
    out->y = (top.y - bottom.y) * fy + bottom.y;
    out->z = (top.z - bottom.z) * fy + bottom.z;
}

// Кадровый шаг по камере игры: вид ROAM, пересборка буферов и раскладка
// растительности. forward = gWorldFront, повёрнутый матрицей вида
void Terrain::StepFrame() {
    const Matrix view = gMenuControls->GetTheGame()->GetViewMatrix();
    Vector3 fwd;
    fwd.x = view.up.x * gWorldFront.z + view.front.x * gWorldFront.y + gWorldFront.x * view.right.x;
    fwd.y = view.up.y * gWorldFront.z + view.front.y * gWorldFront.y + view.right.y * gWorldFront.x;
    fwd.z = view.up.z * gWorldFront.z + view.front.z * gWorldFront.y + view.right.z * gWorldFront.x;
    SetView(&view.pos, &fwd, &gWorldUp);

    mMesh->mRenderTime = MmTimeGetTime();
    mMesh->RebuildBuffers();
    if (HasDetailLayers()) {
        TerrainDetailChunkLayer* layers[6] = {mChunkLayers[0], mChunkLayers[1], mChunkLayers[2], mChunkLayers[3], mChunkLayers[4], nullptr};
        mGridLayer->Driver(layers);
    }
}

// Бюджет треугольников сетки пробы: грани куба мельче главного вида, но смотрят во
// все стороны
static constexpr int32 kProbeTriBudget = 2000;
// Сдвиг точки пробы, с которого сетка уточняется заново целиком, м
static constexpr float kProbeJumpDistance = 50.0f;

void Terrain::StepProbe(const Vector3& pos) {
    const TerrainSurface* const main = mMesh->mSurface;
    bool jump                        = false;
    if (!mProbeMesh) {
        mProbeMesh = new TerrainRoam();
        mProbeMesh->BuildShared(*main, pos, kProbeTriBudget);
    } else {
        jump = (pos - mProbeViewPos).LengthSq() >= kProbeJumpDistance * kProbeJumpDistance;
    }
    mProbeViewPos = pos;

    TerrainRoam* const mesh    = mProbeMesh;
    TerrainSurface* const surf = mesh->mSurface;
    surf->mMaterialA           = main->mMaterialA;
    surf->mMaterialMid         = main->mMaterialMid;
    surf->mMaterialB           = main->mMaterialB;
    // UV вершин - от origin основной сетки, иначе текстура рельефа в отражении
    // сдвинута относительно главного вида
    surf->FollowUvOrigin(*main);

    if (jump) {
        mesh->DrainAllEdges();
    }
    mesh->mSavedViewPos = pos;
    mesh->mSavedForward = gWorldFront;
    mesh->mSavedUp      = gWorldUp;
    surf->BuildFrustum(&mesh->mSavedViewPos, &mesh->mSavedForward, &mesh->mSavedUp);
    mesh->mNeedRecompute = 1;
    mesh->mNeedRefine    = 1;
    if (jump) {
        mesh->AdaptiveRefine();
    }
    mesh->mRenderTime = MmTimeGetTime();
    mesh->RebuildBuffers();
}

bool Terrain::IsInRange(const Vector3& pos, double range) const {
    const double dx = std::max(0.0, std::fabs(static_cast<double>(pos.x) - mCenter.x) - mSizeX * 0.5);
    const double dy = std::max(0.0, std::fabs(static_cast<double>(pos.y) - mCenter.y) - mSizeY * 0.5);
    return dx * dx + dy * dy <= range * range;
}

// 0x615600
void Terrain::Draw(Renderer* renderer) {
    if (renderer->GetView().mTerrainSkipped) {
        return;
    }
    TerrainRoam* const mesh = renderer->GetView().mPass == RenderPass::EnvFace && mProbeMesh ? mProbeMesh : mMesh;
    mesh->mSurface->Draw(renderer);
    if (HasDetailLayers()) {
        for (TerrainDetailChunkLayer* layer : mChunkLayers) {
            layer->Render(renderer);
        }
    }
}

// 0x5693E0
int GeneratorOfTerrainCB(void* /*resource*/, Renderer* renderer) {
    gTerrain->Draw(renderer);
    return 1;
}
