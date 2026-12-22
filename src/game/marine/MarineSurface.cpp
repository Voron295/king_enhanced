#include "MarineSurface.h"

#include "MarineGlobals.h"
#include "MarineLut.h"
#include "MarineRoam.h"
#include "core/GameClock.h"
#include "game/blocks/BlockRoom.h"
#include "game/core/TheGame.h"
#include "game/marine/MarineFoam.h"
#include "game/marine/MaterialSequence.h"
#include "game/world/Room.h"
#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "math/Vector3.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

// Метка "вершина ещё не построена", которой EmitVertex помечает слот, а билдеры её
// сверяют. Значение точно представимо во float (0x47C34FB3)
static const float kVertexSentinel = 99999.3984375f;

// Нормаль направления потока; flowDir всегда ненулевой, длина не проверяется
static Vector3 MarineFlowNormal(const MarineSurface* s) {
    const Vector3 flow {s->mFlowDirX, s->mFlowDirY, s->mFlowDirZ};
    return flow / static_cast<float>(std::sqrt(flow.LengthSq()));
}

// 0x611E20 - аналитическая высота волны в мировой точке по табличным sin/cos.
// Читаются только x и y. Основная гармоника:
//   tangential = x*windCos + y*windSin    (усекается до float)
//   perp       = y*windCos - x*windSin    (не усекается)
//   phase1 = time/mWaveTimePerp       + perp/mWaveSpacePerp             -> cos
//   phase2 = time/mWaveTimeTangential + tangential/mWaveSpaceTangential -> sin
//   wave1  = sin(phase2) * (float)cos(phase1) * amplitude
// При amplitude >= 1.0 - wave1 без усечения, иначе плюс мелкая рябь:
//   phase3 = time*0.0013357127 + x*0.24241242
//   phase4 = time*0.00066785637 + x*0.72723728
//   return (float)wave1 + cos(phase4) * (float)cos(phase3) * 0.05
// Порядок и точки усечения до float значимы для детерминизма реплея
double MarineSurface::SampleWaveHeight(const Vector3* pos) {
    const float x     = pos->x;
    const float y     = pos->y;
    const double time = static_cast<double>(mTime);

    // tangential усекается до float, perp остаётся в double
    const float tangential = static_cast<float>(x * mWindCos + y * mWindSin);
    const double perp      = y * mWindCos - x * mWindSin;

    const double phase1 = time / mWaveTimePerp + perp / mWaveSpacePerp;
    const float cos1    = static_cast<float>(MarineCosLut(static_cast<float>(phase1)));
    const double phase2 = time / mWaveTimeTangential + tangential / mWaveSpaceTangential;
    const double sin2   = MarineSinLut(static_cast<float>(phase2));
    const double wave1  = sin2 * cos1 * mAmplitude;

    if (mAmplitude >= 1.0f) {
        return wave1;
    }

    const float wave1f  = static_cast<float>(wave1);
    const double phase3 = time * 0.0013357127f + x * 0.24241242f;
    const float cos3    = static_cast<float>(MarineCosLut(static_cast<float>(phase3)));
    const double phase4 = time * 0.00066785637f + x * 0.72723728f;
    const double cos4   = MarineCosLut(static_cast<float>(phase4));
    return cos4 * cos3 * 0.050000001f + wave1f;
}

// 0x611D50. Ленивый резерв следующего слота вершины под узел ROAM-сетки: в mPos.x -
// метка kVertexSentinel, в mPos.y/z - grid-координаты узла (беззнаковые); синтез
// вершины откладывается до EmitTriangle
void MarineSurface::EmitVertex(const MarineRoamNode* node) {
    const uint32 slot = mVertexCount;
    MarineVertex& vtx = mVertexBuffer[slot];
    vtx.mPos.x        = kVertexSentinel;
    vtx.mPos.y        = static_cast<float>(node->mGridX);
    vtx.mPos.z        = static_cast<float>(node->mGridY);
    mVertexCount      = slot + 1;
}

// 0x612080 - env-map отражение в текстурные UV для near-вершин:
//   N = normalize(upDir.x, upDir.y, upDir.z * 100);
//   V = normalize(eye - worldPos);
//   d = N.y*V.y + N.z*V.z + N.x*V.x;  (порядок y, z, x)
//   R = 2*N*d - V;  Rz' = |R.z| < 1e-5 ? 1e-5 : clamp(R.z, -1, 1); R.x clamp [-1, 1], R.y без клампа;
//   outU = R.x*0.03/|Rz'| + 0.5;  outV = R.y*0.03/|Rz'| + 0.5
void MarineSurface::ComputeReflectUV(float worldX, float worldY, float worldZ, const float* upDir, float* outReflU, float* outReflV) const {
    const Vector3 N = Vector3 {upDir[0], upDir[1], upDir[2] * 100.0f}.Normalized();
    const Vector3 V = (Vector3 {mViewX, mViewY, mViewZ} - Vector3 {worldX, worldY, worldZ}).Normalized();
    const float d   = static_cast<float>(static_cast<double>(N.y) * V.y + static_cast<double>(N.z) * V.z + static_cast<double>(N.x) * V.x);
    float Rx        = 2.0f * N.x * d - V.x;
    const float Ry  = 2.0f * N.y * d - V.y;
    const float Rz  = 2.0f * N.z * d - V.z;

    float Rzp; // защищённый знаменатель
    if (std::fabs(static_cast<double>(Rz)) < 1.0e-5) {
        Rzp = 0.00001f;
    } else if (Rz > 1.0f) {
        Rzp = 1.0f;
    } else if (Rz < -1.0f) {
        Rzp = -1.0f;
    } else {
        Rzp = Rz;
    }
    if (Rx < -1.0f) {
        Rx = -1.0f;
    } else if (Rx > 1.0f) {
        Rx = 1.0f;
    }

    const float denom = std::fabs(Rzp);
    *outReflU         = Rx * 0.03f / denom + 0.5f;
    *outReflV         = Ry * 0.03f / denom + 0.5f;
}

// Near-вершина (mLodLevel <= 7): плоский (z = 0) отражающий и пенный оверлей
void MarineSurface::BuildNearVertex(uint16 idx) {
    MarineVertex& vtx = mVertexBuffer[idx];
    if (vtx.mPos.x != kVertexSentinel) {
        return; // вершина уже построена
    }
    // До построения в mPos.y/z лежат grid-координаты, а не позиция
    const int gridX = static_cast<int>(vtx.mPos.y);
    const int gridY = static_cast<int>(vtx.mPos.z);

    // world = grid * cellSize + min
    const float worldX = static_cast<float>(static_cast<double>(gridX) * mCellSizeX + mMinX);
    const float worldY = static_cast<float>(static_cast<double>(gridY) * mCellSizeY + mMinY);

    // Пенные UV: (grid - origin) / div
    const float foamU  = static_cast<float>((static_cast<double>(gridX) - mUvOriginX) / mUvDivX);
    const float foamV  = static_cast<float>((static_cast<double>(gridY) - mUvOriginY) / mUvDivY);
    const float foamUs = foamU / 1.2f;
    const float foamVs = foamV / 1.2f;

    // Одна и та же нормаль {0, 0, 1} уходит в upDir отражения и в нормаль вершины
    float reflU, reflV;
    ComputeReflectUV(worldX, worldY, 0.0f, &gMarineUpNormal.x, &reflU, &reflV);

    // Упаковка: pos | normal | uv0 foam | uv1 foam / 1.2 | uv2 reflect
    vtx.mPos    = Vector3 {worldX, worldY, 0.0f};
    vtx.mNormal = gMarineUpNormal;
    vtx.mU0     = foamU;
    vtx.mV0     = foamV;
    vtx.mU1     = foamUs;
    vtx.mV1     = foamVs;
    vtx.mU2     = reflU;
    vtx.mV2     = reflV;
}

// Far-вершина (mLodLevel > 7): волновая вершина, z - высота волны. Проверка метки
// здесь: BuildVertexPlain строит безусловно
void MarineSurface::BuildFarVertex(uint16 idx, uint32 splitKey) {
    MarineVertex& vtx = mVertexBuffer[idx];
    if (vtx.mPos.x != kVertexSentinel) {
        return;
    }
    // До построения в mPos.y/z лежат grid-координаты, а не позиция
    uint32 gridPair[2];
    gridPair[0] = static_cast<uint32>(static_cast<int>(vtx.mPos.y));
    gridPair[1] = static_cast<uint32>(static_cast<int>(vtx.mPos.z));
    BuildVertexPlain(gridPair, idx);
    (void)splitKey; // не используется
}

// 0x610F00 - занести один треугольник: по mLodLevel фасета (беззнаково) выбрать
// LOD-бакет, достроить 3 вершины, если они ещё помечены, записать индексную тройку
// со сменой winding (i0, i2, i1) и нарастить счётчик бакета:
//   <= 7 - near: плоский отражающий и пенный оверлей, IB#1;
//   >  7 - far: волновая вершина (BuildVertexPlain), IB#2
void MarineSurface::EmitTriangle(uint16 i0, uint16 i1, uint16 i2, MarineRoamTriangle* triangle) {
    const uint32 splitKey = triangle->mFacet.mLodLevel;
    if (splitKey <= 7u) {
        BuildNearVertex(i0);
        BuildNearVertex(i1);
        BuildNearVertex(i2);
        uint16* const ib = mIndexBuffer1;
        const uint32 c   = mIndexCount1;
        ib[c]            = i0;
        ib[c + 1]        = i2;
        ib[c + 2]        = i1; // winding i0, i2, i1
        mIndexCount1     = c + 3;
        return;
    }
    BuildFarVertex(i0, splitKey);
    BuildFarVertex(i1, splitKey);
    BuildFarVertex(i2, splitKey);
    uint16* const ib = mIndexBuffer2;
    const uint32 c   = mIndexCount2;
    ib[c]            = i0;
    ib[c + 1]        = i2;
    ib[c + 2]        = i1;
    mIndexCount2     = c + 3;
}

// 0x6114F0 - far-билдер волновой вершины: мировая позиция и высота волны
// (waveBase = cos(ph2) * sin(ph1), height = waveBase * amp - ветка amp >= 1 из
// SampleWaveHeight без ряби), аналитическая нормаль, базовые и отражённые UV; при
// waveBase > 0.95 и CanSpawn спавнит 17 частиц пены на гребне. Скалярное
// произведение отражения - в порядке z, y, x. splitKey не используется
void MarineSurface::BuildVertexPlain(const uint32* gridPair, uint16 index) {
    const int gridX   = static_cast<int>(gridPair[0]);
    const int gridY   = static_cast<int>(gridPair[1]);
    const double time = static_cast<double>(mTime);

    const float worldX = static_cast<float>(static_cast<double>(gridX) * mCellSizeX + mMinX);
    const float worldY = static_cast<float>(static_cast<double>(gridY) * mCellSizeY + mMinY);

    // Высота волны; sin-член в tang первым
    const float tang     = static_cast<float>(worldY * mWindSin + worldX * mWindCos);
    const float perp     = static_cast<float>(worldY * mWindCos - worldX * mWindSin);
    const float ph1      = static_cast<float>(time / mWaveTimePerp + static_cast<double>(perp) / mWaveSpacePerp);
    const float cos1     = static_cast<float>(MarineCosLut(ph1));
    const float ph2      = static_cast<float>(time / mWaveTimeTangential + static_cast<double>(tang) / mWaveSpaceTangential);
    const float waveBase = static_cast<float>(MarineSinLut(ph2) * cos1);
    const float height   = waveBase * mAmplitude;

    // Нормаль по аналитическим градиентам h = amp * sin(ph2) * cos(ph1):
    // gradA = cos(ph1) * cos(ph2) * amp = dh/dph2, gradB = sin(ph1) * sin(ph2) * amp = -dh/dph1
    const float cosP1 = static_cast<float>(MarineCosLut(ph1));
    const float gradA = static_cast<float>(MarineCosLut(ph2) * cosP1 * mAmplitude);
    const float sinP1 = static_cast<float>(MarineSinLut(ph1));
    const float gradB = static_cast<float>(MarineSinLut(ph2) * sinP1 * mAmplitude);
    Vector3 nrm;
    nrm.x           = -(gradB * mWindSin + gradA * mWindCos);
    nrm.y           = -(gradA * mWindSin - gradB * mWindCos);
    nrm.z           = mNormalZScale;
    const float len = static_cast<float>(std::sqrt(nrm.LengthSq()));
    const Vector3 N = nrm / len; // len != 0

    // Базовые UV
    const float baseU = static_cast<float>((static_cast<double>(gridX) - mUvOriginX) / mUvDivX);
    const float baseV = static_cast<float>((static_cast<double>(gridY) - mUvOriginY) / mUvDivY);
    const float u2    = baseU / 1.2f;
    const float v2    = baseV / 1.2f;

    // Отражённые UV: Nn = normalize(N.x, N.y, N.z * 100); V = normalize(eye - surf);
    // d = DotD(Nn, V) (порядок z, y, x); R = 2 * Nn * d - V; клампы; UV = R.xy * 0.03 / |Rz'| + 0.5
    const Vector3 surf {worldX, worldY, height};
    const Vector3 Nn = Vector3 {N.x, N.y, N.z * 100.0f}.Normalized();
    const Vector3 V  = (Vector3 {mViewX, mViewY, mViewZ} - surf).Normalized();
    const float d    = Nn.Dot(V);
    const Vector3 R  = (Nn * 2.0f) * d - V;

    float Rzp;
    if (std::fabs(static_cast<double>(R.z)) < 1.0e-5) {
        Rzp = 0.00001f;
    } else if (R.z > 1.0f) {
        Rzp = 1.0f;
    } else if (R.z < -1.0f) {
        Rzp = -1.0f;
    } else {
        Rzp = R.z;
    }
    float Rx = R.x;
    if (Rx < -1.0f) {
        Rx = -1.0f;
    } else if (Rx > 1.0f) {
        Rx = 1.0f;
    }
    const float denom = std::fabs(Rzp);
    const float specU = Rx * 0.03f / denom + 0.5f;
    const float specV = R.y * 0.03f / denom + 0.5f; // R.y без клампа

    // Пена на гребне: waveBase > 0.95 и MarineFoam::CanSpawn; 17 частиц вдоль worldX + k
    if (waveBase > 0.95f && mFoam->CanSpawn()) {
        Vector3 dir;
        dir.x                           = mFoamDirA * mWindCos + mFoamDirB * mWindSin;
        dir.y                           = mFoamDirB * mWindCos - mFoamDirA * mWindSin;
        dir.z                           = 0.0f;
        static const float kOffsets[17] = {
            0.0f, -1.0f, 1.0f, 2.0f, -2.0f, 3.0f, -3.0f, 4.0f, -4.0f, -5.0f, 5.0f, 6.0f, -6.0f, 7.0f, -7.0f, 8.0f, -8.0f};
        for (int i = 0; i < 17; ++i) {
            Vector3 p {worldX + kOffsets[i], worldY, 0.0f};
            mFoam->SpawnParticle(&p, &dir);
        }
    }

    // Упаковка и запись VB[index]
    MarineVertex& vtx = mVertexBuffer[index];
    vtx.mPos          = Vector3 {worldX, worldY, height}; // z = высота волны
    vtx.mNormal       = N;
    vtx.mU0           = baseU;
    vtx.mV0           = baseV;
    vtx.mU1           = u2;
    vtx.mV1           = v2;
    vtx.mU2           = specU;
    vtx.mV2           = specV; // uv2 - отражение
}

// 0x6123E0 - рендер водной поверхности в каждом виде:
//   1) SetupFromGameModule(модуль текущей комнаты) - цепочка слоёв материала воды;
//   2) два прохода по одним вершинам с разными индексными бакетами (near #1, far #2);
//   3) SetupFromGameModule(прежний модуль рендерера) - восстановление;
//   4) пенный слой MarineFoam::Draw
void MarineSurface::Draw(Renderer* renderer) {
    // Модуль текущей комнаты: mCurrentRoom -> Room::mRoom -> BlockBase::mModule
    GameModule* roomModule          = gMarineTheGame->mCurrentRoom->GetRoom()->mModule;
    GameModule* const restoreModule = renderer->mCurrentGameModule;

    const MarineVertex* vertices   = mVertexBuffer;
    scene3d::FrameVertices* source = &mFrameVertices;
    if (renderer->GetView().mPass == RenderPass::EnvFace) {
        vertices = PrepareEnvVertices(renderer->GetScene(), *renderer->GetWorldCameraPos());
        source   = &mEnvFrameVertices;
    }

    renderer->SetupFromGameModule(roomModule);
    // mMaterialRef не проверяется: Draw идёт только после активации сегмента, где ref создан
    DrawBucket(renderer, vertices, source, mIndexBuffer1, mIndexCount1);
    DrawBucket(renderer, vertices, source, mIndexBuffer2, mIndexCount2);
    renderer->SetupFromGameModule(restoreModule);

    mFoam->Draw(renderer, mFoamMaterial);
}

const MarineVertex* MarineSurface::PrepareEnvVertices(const Scene3D& scene, const Vector3& eye) {
    const bool current = scene.IsFrameCurrent(mEnvFrameVertices) && mEnvFrameVertices.mCount == mVertexCount;
    if (current && mEnvEye.x == eye.x && mEnvEye.y == eye.y && mEnvEye.z == eye.z) {
        return mEnvVertices.data();
    }
    // Другая точка в том же кадре: вершины выгружаются заново
    mEnvFrameVertices = {};
    mEnvEye           = eye;
    mEnvVertices.assign(mVertexBuffer, mVertexBuffer + mVertexCount);
    for (MarineVertex& vtx : mEnvVertices) {
        if (vtx.mPos.x == kVertexSentinel) {
            continue;
        }
        const Vector3 n = Vector3 {vtx.mNormal.x, vtx.mNormal.y, vtx.mNormal.z * 100.0f}.Normalized();
        const Vector3 v = (eye - vtx.mPos).Normalized();
        const Vector3 r = (n * 2.0f) * n.Dot(v) - v;
        const float rz  = std::max(std::fabs(std::clamp(r.z, -1.0f, 1.0f)), 0.00001f);
        vtx.mU2         = std::clamp(r.x, -1.0f, 1.0f) * 0.03f / rz + 0.5f;
        vtx.mV2         = r.y * 0.03f / rz + 0.5f;
    }
    return mEnvVertices.data();
}

void MarineSurface::DrawBucket(Renderer* renderer, const MarineVertex* vertices, scene3d::FrameVertices* source, const uint16* indices, uint32 indexCount) {
    Material* const material = mMaterialRef->GetMaterial();
    scene3d::MaterialDesc desc;
    if (!material || !renderer->DescribeMaterial(material, 1, &desc) || indexCount == 0) {
        return;
    }
    scene3d::DynamicDraw draw;
    draw.mFormat       = scene3d::VertexFormat::Lit3;
    draw.mVertices     = vertices;
    draw.mVertexCount  = mVertexCount;
    draw.mSource       = source;
    draw.mIndices      = indices;
    draw.mIndexCount   = indexCount;
    draw.mUvCount      = 3;
    draw.mDepthInOrder = true;
    rhi::CountEffectDraw(rhi::kEffectWater, renderer->GetScene().IsFrameCurrent(*source) ? 0 : mVertexCount, indexCount);
    renderer->GetScene().DrawDynamic(desc, draw);
}

// 0x612500 - максимальная глубина дробления (11, ставит MarineConfig_Init)
int MarineSurface::GetMaxLodDepth() {
    return gMarineMaxLodDepth;
}

// 0x612510 - ёмкость N: VB = malloc(144 * N + 1), IB = malloc(8 * N) в Init
int MarineSurface::GetBufferCapacity() {
    return gMarineBufferCapacity;
}

// 0x6137A0 - коэффициент LOD по дистанции; всегда 1.0, аргументы не используются
static double MarineLodRatioStub(float /*dist*/, float /*maxDist*/) {
    return 1.0;
}

// 0x612520 - уровень детализации по дистанции камеры до центра патча:
// dist = sqrt(dx*dx + dy*dy + mViewZ + mViewZ) - mViewZ прибавляется дважды вместо dz*dz;
// результат = (int)(LodRatioStub(dist, 4000) * gMarineSubdivBudget), то есть всегда
// gMarineSubdivBudget
int MarineSurface::GetSubdivLevel() {
    const float dx     = mViewX - mCenterX;
    const float dy     = mViewY - mCenterY;
    const float dist   = static_cast<float>(std::sqrt(
        static_cast<double>(dx) * dx + static_cast<double>(dy) * dy + mViewZ + mViewZ));
    const double ratio = MarineLodRatioStub(dist, 4000.0f);
    const int32 count  = gMarineSubdivBudget;
    return static_cast<int>(ratio * count);
}

// 0x610EE0 - обнулить счётчики кадра (вершины и оба индексных бакета) перед
// перестройкой сетки
int MarineSurface::BeginFrame() {
    mIndexCount2 = 0;
    mIndexCount1 = 0;
    mVertexCount = 0;
    return 0;
}

// 0x611E00
void MarineSurface::FreeVB() {
    if (mVertexBuffer) {
        free(mVertexBuffer);
        mVertexBuffer = nullptr;
    }
}

// 0x611DC0 - освободить оба индексных буфера
void MarineSurface::FreeIB() {
    if (mIndexBuffer1) {
        free(mIndexBuffer1);
        mIndexBuffer1 = nullptr;
    }
    if (mIndexBuffer2) {
        free(mIndexBuffer2);
        mIndexBuffer2 = nullptr;
    }
}

// 0x611FB0 - сохранить время анимации и прогнать кадр последовательности материалов воды
int MarineSurface::Update(uint32 time) {
    mTime = time;
    if (mMaterialRef) {
        return static_cast<int>(mMaterialRef->Update(static_cast<int32>(time)));
    }
    return static_cast<int>(time); // нет материала: возврат time
}

// 0x612590 - позиция камеры и направление течения, затем сеточные координаты вида:
// mViewCol = clamp((eye.x - mMinX) / cellX, 0, mMaxCol), mViewRow аналогично по Y.
// Сдвиг больше 256 ячеек от origin последней перестройки переносит UV-origin. Порог
// строки при положительном смещении берёт cellSizeY, при отрицательном - cellSizeX
// (у столбца оба cellSizeX); при cellX == cellY это не видно
void MarineSurface::SetView(const Vector3* eye, const Vector3* dir) {
    mViewX    = eye->x;
    mViewY    = eye->y;
    mViewZ    = eye->z;
    mFlowDirX = dir->x;
    mFlowDirY = dir->y;
    mFlowDirZ = dir->z;

    // Сеточные координаты вида клампятся в [0, max]
    float viewCol = (eye->x - mMinX) / mCellSizeX;
    float viewRow = (eye->y - mMinY) / mCellSizeY;
    if (static_cast<double>(mMaxCol) < viewCol) {
        viewCol = static_cast<float>(mMaxCol);
    }
    if (static_cast<double>(mMaxRow) < viewRow) {
        viewRow = static_cast<float>(mMaxRow);
    }
    if (viewCol < 0.0f) {
        viewCol = 0.0f;
    }
    if (viewRow < 0.0f) {
        viewRow = 0.0f;
    }
    mViewCol = viewCol;
    mViewRow = viewRow;

    // Гистерезис: сдвиг > 256 ячеек - перенести UV-origin к текущему виду
    const float dCol = viewCol - mUvOriginX;
    if (dCol > mCellSizeX * 256.0f || dCol < mCellSizeX * -256.0f) {
        mUvOriginX = viewCol;
    }
    const float dRow = viewRow - mUvOriginY;
    if (dRow > mCellSizeY * 256.0f) {         // порог (+): cellSizeY
        mUvOriginY = viewRow;
    } else if (dRow < mCellSizeX * -256.0f) { // порог (-): cellSizeX
        mUvOriginY = viewRow;
    }
}

// 0x612290 - выделить буферы адаптивной ROAM-сетки и создать систему пены.
// N = GetBufferCapacity(): VB = malloc(144 * N + 1) (до 3N вершин по 48 байт),
// IB#1/IB#2 = malloc(8 * N) (до 4N индексов). Затем таблицы MarineLutInit, метка
// UV-origin 30000.0f, пена с mMinSize = -0.5f и mLifetime = 8000. 1 - успех, 0 -
// отказ malloc; проверяются только VB и IB#1, IB#2 - нет
int MarineSurface::Init(int maxCol, int maxRow) {
    mMaxCol = maxCol;
    mMaxRow = maxRow;

    // Размеры для malloc считаются беззнаково
    const uint32 n = static_cast<uint32>(gMarineBufferCapacity);
    mVertexBuffer  = static_cast<MarineVertex*>(malloc(144u * n + 1u)); // 3N вершин и 1 лишний байт
    mIndexBuffer1  = static_cast<uint16*>(malloc(8u * n));              // 4N индексов
    mIndexBuffer2  = static_cast<uint16*>(malloc(8u * n));

    if (!mVertexBuffer || !mIndexBuffer1) {
        return 0; // отказ malloc
    }

    MarineLutInit();
    mUvOriginX = 30000.0f; // "origin ещё не устанавливался"
    mUvOriginY = 30000.0f;

    MarineFoam* foam = new MarineFoam(gMarineFoamCapacity, // > mCapacity
        gMarineFoamDrawCount,                              // число точек облака
        0xFFFFFF,                                          // color облака точек всплеска
        this);                                             // parent surface
    mFoam            = foam;
    foam->mMinSize   = -0.5f;
    foam->mLifetime  = 8000; // переопределяет 6000 из ctor
    return 1;
}

// Метрики приоритета разбиения ROAM: управляют адаптивной тесселяцией. Обе считают
// центроид треугольника в мире, гейт по углу обзора (flow-нормаль . направление на
// центроид > gMarineWeightThreshold) и вес ~ 1 / (2D-дистанция от камеры + 1)

// 0x610920 - вес треугольника {n0, n1, n2}: 0, если mLodLevel >= GetMaxLodDepth;
// иначе при N.D > порога 1 / (dist + 1), иначе 0
double MarineSurface::TriWeight(MarineRoamNode* n0, MarineRoamNode* n1, MarineRoamNode* n2, MarineRoamFacet* facet) {
    // Сравнение беззнаковое, а GetMaxLodDepth читает тот же глобал со знаком
    if (facet->mLodLevel >= static_cast<uint32>(gMarineMaxLodDepth)) {
        return 0.0;
    }
    const double cellX = mCellSizeX, minX = mMinX;
    const double cellY = mCellSizeY, minY = mMinY;
    // Центроид; порядок суммирования X: n2, n0, n1; Y: n0, n1, n2
    const float cx = static_cast<float>(
        ((n2->mGridX * cellX + minX) + (n0->mGridX * cellX + minX) + (n1->mGridX * cellX + minX)) * 0.33333334f);
    const float cy = static_cast<float>(
        ((n0->mGridY * cellY + minY) + (n1->mGridY * cellY + minY) + (n2->mGridY * cellY + minY)) * 0.33333334f);
    const float dX = cx - mViewX;
    const float dY = cy - mViewY;

    const Vector3 N = MarineFlowNormal(this);
    const Vector3 e {dX, dY, -mViewZ};
    const Vector3 D = e / static_cast<float>(std::sqrt(e.LengthSq()));
    if (gMarineWeightThreshold < N.DotD(D)) { // порог < dot - считать вес
        return 1.0 / (std::sqrt(static_cast<double>(dX) * dX + static_cast<double>(dY) * dY) + 1.0);
    }
    return 0.0;
}

// 0x610B30 - вес ребра между треугольниками {a0, a1, a2} и, если facetB != 0,
// {b0, b1, b2}: для каждого (порог < N.D ? 1.0 : 0.001) / (dist + 1), результат -
// максимум. facetA не используется
double MarineSurface::EdgeWeight(MarineRoamNode* a0, MarineRoamNode* a1, MarineRoamNode* a2, MarineRoamFacet* /*facetA*/, MarineRoamNode* b0, MarineRoamNode* b1, MarineRoamNode* b2, MarineRoamFacet* facetB) {
    const double cellX = mCellSizeX, minX = mMinX;
    const double cellY = mCellSizeY, minY = mMinY;
    const float threshold = gMarineWeightThreshold;
    const Vector3 N       = MarineFlowNormal(this);

    auto edgeWeight = [&](float cx, float cy) -> double {
        const float dX   = cx - mViewX;
        const float dY   = cy - mViewY;
        const float dist = static_cast<float>(std::sqrt(
            static_cast<double>(dX) * dX + static_cast<double>(dY) * dY));
        const Vector3 e {dX, dY, -mViewZ};
        const Vector3 D  = e / static_cast<float>(std::sqrt(e.LengthSq()));
        const double sel = (threshold < N.DotD(D)) ? 1.0f : 0.001f;
        return sel / (static_cast<double>(dist) + 1.0);
    };

    // Треугольник 1; порядок суммирования X: a0, a1, a2; Y: a0, a1, a2
    const float cx1 = static_cast<float>(
        ((a0->mGridX * cellX + minX) + (a1->mGridX * cellX + minX) + (a2->mGridX * cellX + minX)) * 0.33333334f);
    const float cy1 = static_cast<float>(
        ((a0->mGridY * cellY + minY) + (a1->mGridY * cellY + minY) + (a2->mGridY * cellY + minY)) * 0.33333334f);
    const double weight1 = edgeWeight(cx1, cy1);

    double weight2 = 0.0;
    if (facetB) { // есть соседний треугольник через ребро
        // Треугольник 2; порядок суммирования X: b2, b0, b1; Y: b0, b1, b2
        const float cx2 = static_cast<float>(
            ((b2->mGridX * cellX + minX) + (b0->mGridX * cellX + minX) + (b1->mGridX * cellX + minX)) * 0.33333334f);
        const float cy2 = static_cast<float>(
            ((b0->mGridY * cellY + minY) + (b1->mGridY * cellY + minY) + (b2->mGridY * cellY + minY)) * 0.33333334f);
        weight2 = edgeWeight(cx2, cy2);
    }
    return weight1 > weight2 ? weight1 : weight2;
}

// 0x607000. Тело зануляется целиком, затем константы базы; патч, сетку и параметры
// волны Build пишет после из своих аргументов
MarineSurface::MarineSurface() {
    std::memset(reinterpret_cast<char*>(this) + sizeof(void*), 0, sizeof(MarineSurface) - sizeof(void*));
    mWindCos      = 1.0f; // угол 0
    mNormalZScale = 1.0f;
    mUvDivX       = 10.0f;
    mUvDivY       = 10.0f;
}

// 0x610800. Порядок: VB -> IB#2 -> IB#1, material-ref, пена, затем FreeVB/FreeIB
// дочерних surface через их виртуалы
MarineSurface::~MarineSurface() {
    if (mVertexBuffer) {
        free(mVertexBuffer);
        mVertexBuffer = nullptr;
    }
    if (mIndexBuffer2) {
        free(mIndexBuffer2);
        mIndexBuffer2 = nullptr;
    }
    if (mIndexBuffer1) {
        free(mIndexBuffer1);
        mIndexBuffer1 = nullptr;
    }
    if (mMaterialRef) {
        delete mMaterialRef;
        mMaterialRef = nullptr;
    }
    if (mFoam) {
        delete mFoam;
        mFoam = nullptr;
    }
    // Дочерние surface освобождают свои буферы через свои виртуалы
    for (MarineSurface* c = mChildList; c; c = c->mChildList) {
        c->FreeVB();
        c->FreeIB();
    }
}

// 0x60E000 - создать последовательность материалов воды и привязать её к surface
MaterialSequence* MarineSurface::AllocSeaMaterialRef(uint32 count, Material* const* materials) {
    mMaterialRef = new MaterialSequence(count, materials);
    return mMaterialRef;
}
