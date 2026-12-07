#include "TreeRender.h"

#include "core/GameClock.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "core/common.h"
#include "game/blocks/BlockGenerator.h"
#include "game/blocks/BlockLamp.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockShadow.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/GameModule.h"
#include "graphics/CrownBuilder.h"
#include "graphics/CrownCluster.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/Texture.h"
#include "graphics/TreeCrownColor.h"
#include "graphics/TreeLampGrid.h"
#include "graphics/TreeVertex.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/frame/ShadowMaps.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/Vector3.h"
#include "math/Vector4.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <vector>

// Процедурный движок деревьев: ресурс-генератор "$$TreeGenerator1" (TreeGeneratorCallback1);
// на кадр строит и рисует растительность billboard'ами пакетом Scene3D.

// --- Общие глобалы движка деревьев ---
// Цвета вершин по яркости (пишет UpdateTreeColors): полный / 0.7x / 0.35x
static uint32 gTreeColorFull = 0xFFFFFFFF; // 0x67F940
static uint32 gTreeColorMid  = 0xFFB2B2B2; // 0x67F944
static uint32 gTreeColorDark = 0xFF595959; // 0x67F948
// Делитель ширины билборда (пишет DrawGeneratedTree: ширина текстуры ствола)
static float gTreeWidthDiv = 255.0f; // 0x67F93C
// Опорные оси крестового билборда - мировые константы (math/EngineAxes.h)

// Скретч-буферы ствола тип-A
static TreeVertex gTrunkVertsA[99] = {}; // 0x70CF90
static uint16 gTrunkIndicesA[116]  = {}; // 0x70DDD0
// Скретч-буферы ствола тип-B
static TreeVertex gTrunkVertsB[99] = {}; // 0x70E2B8
static uint16 gTrunkIndicesB[116]  = {}; // 0x70DCE8
// Нормали вершин ствола в G-фазе
static Vector3 sTrunkNormalsA[99];
static Vector3 sTrunkNormalsB[99];

// --- Освещаемые деревья G-прохода ---
// В G-буфер деревья идут листвой (DynamicDraw::mFoliage): цвет вершины - тон
// дерева при белом свете, свет кадра и фонари даёт проход освещения. Нормаль
// кроны и билбордов - сфера вокруг центра листвы с примесью "вверх", ствола - от
// его оси

// Доля "вверх" в нормали листвы: верх кроны светлее низа
constexpr float kFoliageUpMix = 0.3f;
// Центр сферы нормалей билборда - за его плоскостью от глаза, в долях половины
// высоты билборда: середина билборда смотрит на глаз, края - вбок
constexpr float kBillboardSphereDepth = 0.7f;
// Вершин в одной отрисовке дерева не больше, чем в буфере кроны
constexpr uint32 kTreeMaxDrawVertices = 801;

// Вершина листвы (VertexFormat::Color2): набор UV 1 - нормаль октаэдром в [0, 1]
struct TreeLitVertex {
    float mX;
    float mY;
    float mZ;
    uint32 mDiffuse;
    float mU;
    float mV;
    float mNormalU;
    float mNormalV;
};
static_assert(sizeof(TreeLitVertex) == 32, "TreeLitVertex - раскладка VertexFormat::Color2");

// Материал и отсечение отрисовок текущего дерева. Крона без своего материала
// рисуется материалом ствола; дерево без материала ствола не рисуется до кроны
struct TreeDrawState {
    scene3d::MaterialDesc mMaterial;
    bool mValid {};
    scene3d::CullOverride mCull {scene3d::CullOverride::Inherit};
    // Дерево рисуется в G-фазе: цвета вершин - тон дерева
    bool mLit {};
    // Свет кадра дерева без фонарей: им тон умножается у материала, который в
    // G-буфер не пишет
    float mLight[3] {1.0f, 1.0f, 1.0f};
    // Глаз главного вида и центр сферы нормалей листвы - в координатах дерева
    Vector3 mEye {};
    Vector3 mSphereCenter {};
};
static TreeDrawState sTreeDraw;
static TreeLitVertex sLitVertices[kTreeMaxDrawVertices];
static TreeVertex sShadedVertices[kTreeMaxDrawVertices];

static void BeginTreeDraw(Renderer* renderer, Material* trunk, scene3d::CullOverride cull) {
    sTreeDraw.mValid = trunk && renderer->DescribeMaterial(trunk, 0, &sTreeDraw.mMaterial);
    sTreeDraw.mCull  = cull;
}

// Режим цветов дерева; зовётся до UpdateTreeColors
static void BeginTreeLighting(Renderer* renderer) {
    sTreeDraw.mLit = gScene3D.GetDeferredPhase() == scene3d::DeferredPhase::GBuffer;
    if (sTreeDraw.mLit) {
        sTreeDraw.mEye = renderer->mWorldMatrixStack[renderer->mWorldMatrixTop].GetInverse().TransformPoint(renderer->GetLodWorldPos());
    }
}

// Сфера нормалей кроны: центр внутри объёма кроны
static void SetCrownSphere(const Vector3& center) {
    sTreeDraw.mSphereCenter = center;
}

// Сфера нормалей билборда от base до tip: плоский билборд изображает объёмную
// крону, обращённую к глазу
static void SetBillboardSphere(const Vector3& base, const Vector3& tip) {
    if (!sTreeDraw.mLit) {
        return;
    }
    const Vector3 center    = (base + tip) * 0.5f;
    const float halfHeight  = static_cast<float>((tip - base).Length()) * 0.5f;
    const Vector3 toEye     = (sTreeDraw.mEye - center).Normalized();
    sTreeDraw.mSphereCenter = center - toEye * (halfHeight * kBillboardSphereDepth);
}

static Vector3 FoliageNormal(const TreeVertex& vertex) {
    const Vector3 radial = (Vector3 {vertex.x, vertex.y, vertex.z} - sTreeDraw.mSphereCenter).Normalized();
    const Vector3 normal = (radial * (1.0f - kFoliageUpMix) + gWorldUp * kFoliageUpMix).Normalized();
    return normal.x == 0.0f && normal.y == 0.0f && normal.z == 0.0f ? gWorldUp : normal;
}

// Нормаль октаэдром в [0, 1] (DecodeOctahedron шейдера)
static void EncodeOctahedron(const Vector3& normal, float* u, float* v) {
    const float sum = std::fabs(normal.x) + std::fabs(normal.y) + std::fabs(normal.z);
    float x         = normal.x / sum;
    float y         = normal.y / sum;
    if (normal.z < 0.0f) {
        const float foldX = (1.0f - std::fabs(y)) * (x >= 0.0f ? 1.0f : -1.0f);
        const float foldY = (1.0f - std::fabs(x)) * (y >= 0.0f ? 1.0f : -1.0f);
        x                 = foldX;
        y                 = foldY;
    }
    *u = x * 0.5f + 0.5f;
    *v = y * 0.5f + 0.5f;
}

static uint32 LightTreeChannel(uint32 color, uint32 shift, float light) {
    return static_cast<uint32>(static_cast<float>((color >> shift) & 0xFF) * light + 0.5f) << shift;
}

// Нормали ствола от оси: сечение - треугольник из точки спайна и её сдвигов на
// ширину по x и по y, ось проходит через его центр
static void TrunkSegmentNormals(const TreeVertex* segment, float width, Vector3* normals) {
    const Vector3 axis {segment[0].x + width / 3.0f, segment[0].y + width / 3.0f, segment[0].z};
    for (uint32 i = 0; i < 3; ++i) {
        const Vector3 radial {segment[i].x - axis.x, segment[i].y - axis.y, segment[i].z - axis.z};
        normals[i] = (radial - gWorldUp * radial.Dot(gWorldUp)).Normalized();
    }
}

// Соседние отрисовки одного материала сливаются в одну (пакет Scene3D). В
// G-фазе непрозрачное дерево идёт листвой с нормалями normals (без них - сфера
// листвы), прочее - тоном, умноженным на свет кадра
static void SubmitTreeTriangles(const TreeVertex* vertices, uint32 vertexCount, const uint16* indices, uint32 indexCount, const Vector3* normals = nullptr) {
    if (!sTreeDraw.mValid) {
        return;
    }
    scene3d::DynamicDraw draw;
    draw.mVertices    = vertices;
    draw.mVertexCount = vertexCount;
    draw.mIndices     = indices;
    draw.mIndexCount  = indexCount;
    draw.mCull        = sTreeDraw.mCull;
    if (sTreeDraw.mLit && vertexCount <= kTreeMaxDrawVertices) {
        if (gScene3D.WritesGBuffer(sTreeDraw.mMaterial)) {
            for (uint32 i = 0; i < vertexCount; ++i) {
                const TreeVertex& in = vertices[i];
                TreeLitVertex& out   = sLitVertices[i];
                out                  = {in.x, in.y, in.z, in.diffuse, in.u, in.v, 0.0f, 0.0f};
                EncodeOctahedron(normals ? normals[i] : FoliageNormal(in), &out.mNormalU, &out.mNormalV);
            }
            draw.mVertices = sLitVertices;
            draw.mFormat   = scene3d::VertexFormat::Color2;
            draw.mFoliage  = true;
        } else {
            for (uint32 i = 0; i < vertexCount; ++i) {
                TreeVertex& out = sShadedVertices[i];
                out             = vertices[i];
                out.diffuse     = (out.diffuse & 0xFF000000u) | LightTreeChannel(out.diffuse, 16, sTreeDraw.mLight[0]) | LightTreeChannel(out.diffuse, 8, sTreeDraw.mLight[1]) |
                              LightTreeChannel(out.diffuse, 0, sTreeDraw.mLight[2]);
            }
            draw.mVertices = sShadedVertices;
        }
    }
    rhi::CountEffectDraw(rhi::kEffectTree, vertexCount, indexCount);
    gScene3D.DrawBatched(sTreeDraw.mMaterial, draw);
}

static void SubmitTreeFan(const TreeVertex (&fan)[6]) {
    uint16 indices[12];
    const uint32 indexCount = scene3d::AppendFanIndices(0, 6, indices);
    SubmitTreeTriangles(fan, 6, indices, indexCount);
}

// 0x5C77C0 - сужающийся билборд (ветка/лист) от base к tip в плоскости dir x axis: две
// грани-веера (base->mid тёмная->средняя, mid->tip средняя->яркая) с градиентом цвета и UV.
// flip зеркалит боковые U. Полуширина = |dir x axis| / widthDiv / 2.
static void TreeDrawBillboard(int flip, const Vector3* base, const Vector3* tip, const Vector3* axis, float widthDiv, float taper) {
    SetBillboardSphere(*base, *tip);
    float uvLo   = 1.0f / gTreeWidthDiv;
    float uvSpan = 0.94999999f - uvLo;
    float uMid   = uvSpan * 0.5f;
    float vBase  = 1.0f - taper;

    Vector3 dir {tip->x - base->x, tip->y - base->y, tip->z - base->z};
    // cross = dir x axis
    Vector3 cross {dir.y * axis->z - dir.z * axis->y, dir.z * axis->x - dir.x * axis->z, dir.x * axis->y - dir.y * axis->x};
    // полуширина вдоль перпендикуляра
    Vector3 hp {cross.x / widthDiv * 0.5f, cross.y / widthDiv * 0.5f, cross.z / widthDiv * 0.5f};
    // средняя точка (доля taper вдоль ствола сегмента)
    Vector3 mid {dir.x * taper + base->x, dir.y * taper + base->y, dir.z * taper + base->z};

    float uS1 = flip ? uvLo : uvLo + uvSpan; // боковые вершины 1/2
    float uS2 = flip ? uvLo + uvSpan : uvLo; // боковые вершины 4/5

    TreeVertex fan1[6] = {
        {mid.x, mid.y, mid.z, gTreeColorMid, uMid, vBase},
        {mid.x - hp.x, mid.y - hp.y, mid.z - hp.z, gTreeColorMid, uS1, vBase},
        {base->x - hp.x, base->y - hp.y, base->z - hp.z, gTreeColorDark, uS1, 1.0f},
        {base->x, base->y, base->z, gTreeColorDark, uMid, 1.0f},
        {base->x + hp.x, base->y + hp.y, base->z + hp.z, gTreeColorDark, uS2, 1.0f},
        {mid.x + hp.x, mid.y + hp.y, mid.z + hp.z, gTreeColorMid, uS2, vBase},
    };
    SubmitTreeFan(fan1);

    TreeVertex fan2[6] = {
        {tip->x, tip->y, tip->z, gTreeColorFull, uMid, 0.0f},
        {tip->x - hp.x, tip->y - hp.y, tip->z - hp.z, gTreeColorFull, uS1, 0.0f},
        {mid.x - hp.x, mid.y - hp.y, mid.z - hp.z, gTreeColorMid, uS1, vBase},
        {mid.x, mid.y, mid.z, gTreeColorMid, uMid, vBase},
        {mid.x + hp.x, mid.y + hp.y, mid.z + hp.z, gTreeColorMid, uS2, vBase},
        {tip->x + hp.x, tip->y + hp.y, tip->z + hp.z, gTreeColorFull, uS2, 0.0f},
    };
    SubmitTreeFan(fan2);
}

// 0x5C7D80 - лист-кластер крестом из 4 билбордов: оси front * 0.75, right * 0.75,
// norm(right + front) * 0.5, norm(front - right) * 0.5 - две мировые оси и две диагонали 45
// градусов между ними.
static void TreeDrawLeafCross(int flip, const Vector3* base, const Vector3* tip, float widthDiv, float taper) {
    Vector3 axis {gWorldFront.x * 0.75f, gWorldFront.y * 0.75f, gWorldFront.z * 0.75f};
    TreeDrawBillboard(flip, base, tip, &axis, widthDiv, taper);

    axis = Vector3 {gWorldRight.x * 0.75f, gWorldRight.y * 0.75f, gWorldRight.z * 0.75f};
    TreeDrawBillboard(flip, base, tip, &axis, widthDiv, taper);

    Vector3 n = (gWorldRight + gWorldFront).Normalized();
    axis      = Vector3 {n.x * 0.5f, n.y * 0.5f, n.z * 0.5f};
    TreeDrawBillboard(flip, base, tip, &axis, widthDiv, taper);

    Vector3 d {gWorldFront.x - gWorldRight.x, gWorldFront.y - gWorldRight.y, gWorldFront.z - gWorldRight.z};
    n    = d.Normalized();
    axis = Vector3 {n.x * 0.5f, n.y * 0.5f, n.z * 0.5f};
    TreeDrawBillboard(flip, base, tip, &axis, widthDiv, taper);
}

// 0x5C67F0 - ствол/ветка тип-A: труба списком треугольников, segCount + 1 сегментов по 3
// вершины (точка ствола + сдвиги +width по x и по y), спайн дрейфует на (driftX, driftY) за
// сегмент, длина по z - sqrt(segLen^2 - drift^2 * i^2). V-текстура = 1 - i/segCount. Точка
// ствола каждого сегмента пишется обратно в spine[i].
static void TreeDrawTrunkA(Vector3* spine, int segCount, float width, float segLen, float driftX, float driftY, float uBase) {
    int idxCount = 0;
    int seg      = 0;
    double zAcc = 0.0, xAcc = 0.0, yAcc = 0.0;
    if (segCount >= 0) {
        float segCountF = (float)segCount;
        for (seg = 0; seg <= segCount; ++seg) {
            double fi = (double)seg;
            xAcc      = xAcc + fi * driftX;
            yAcc      = yAcc + fi * driftY;
            if (seg > 0) {
                zAcc = zAcc + sqrt((double)segLen * segLen - ((double)driftX * driftX + (double)driftY * driftY) * (double)(seg * seg));
            }
            uint32 col    = gTreeColorFull;
            float vCoord  = (float)(1.0 - fi / segCountF);
            float px      = (float)(xAcc + spine->x);
            float py      = (float)(yAcc + spine->y);
            float pz      = (float)(zAcc + spine->z);
            TreeVertex* v = &gTrunkVertsA[3 * seg];
            v[0]          = {px, py, pz, col, uBase + 0.47999999f, vCoord};
            v[1]          = {px + width, py, pz, col, uBase + 0.465f, vCoord};
            v[2]          = {px, py + width, pz, col, uBase + 0.49900001f, vCoord};
            spine[seg].x  = px;
            spine[seg].y  = py;
            spine[seg].z  = pz;
            if (sTreeDraw.mLit) {
                TrunkSegmentNormals(v, width, &sTrunkNormalsA[3 * seg]);
            }
            if (seg > 0) {
                uint16* idx = &gTrunkIndicesA[idxCount];
                int b       = 3 * seg;
                idx[0]      = (uint16)(b - 3);
                idx[1]      = (uint16)(b - 2);
                idx[2]      = (uint16)(b + 1);
                idx[3]      = (uint16)(b - 3);
                idx[4]      = (uint16)(b + 1);
                idx[5]      = (uint16)b;
                idx[6]      = (uint16)(b - 1);
                idx[7]      = (uint16)(b - 3);
                idx[8]      = (uint16)b;
                idx[9]      = (uint16)(b - 1);
                idx[10]     = (uint16)b;
                idx[11]     = (uint16)(b + 2);
                idx[12]     = (uint16)(b - 2);
                idx[13]     = (uint16)(b - 1);
                idx[14]     = (uint16)(b + 2);
                idx[15]     = (uint16)(b - 2);
                idx[16]     = (uint16)(b + 2);
                idx[17]     = (uint16)(b + 1);
                idxCount += 18;
            }
        }
    }
    SubmitTreeTriangles(gTrunkVertsA, 3 * seg, gTrunkIndicesA, idxCount, sTrunkNormalsA);
}

// 0x5C73D0 - ствол/ветка тип-B: как тип-A, но V-текстура = i % 2 (чередование), и в конце
// добавляется вершина-апекс (кап) + 9 закрывающих индексов (3 треугольника к вершине).
static void TreeDrawTrunkB(Vector3* spine, int segCount, float width, float segLen, float driftX, float driftY, float uBase) {
    int idxCount = 0;
    int seg      = 0;
    double zAcc = 0.0, xAcc = 0.0, yAcc = 0.0;
    if (segCount >= 0) {
        for (seg = 0; seg <= segCount; ++seg) {
            double fi = (double)seg;
            xAcc      = xAcc + fi * driftX;
            yAcc      = yAcc + fi * driftY;
            if (seg > 0) {
                zAcc = zAcc + sqrt((double)segLen * segLen - ((double)driftX * driftX + (double)driftY * driftY) * (double)(seg * seg));
            }
            uint32 col    = gTreeColorFull;
            float vCoord  = (float)(seg % 2);
            float px      = (float)(xAcc + spine->x);
            float py      = (float)(yAcc + spine->y);
            float pz      = (float)(zAcc + spine->z);
            TreeVertex* v = &gTrunkVertsB[3 * seg];
            v[0]          = {px, py, pz, col, uBase + 0.47999999f, vCoord};
            v[1]          = {px + width, py, pz, col, uBase + 0.465f, vCoord};
            v[2]          = {px, py + width, pz, col, uBase + 0.49900001f, vCoord};
            spine[seg].x  = px;
            spine[seg].y  = py;
            spine[seg].z  = pz;
            if (sTreeDraw.mLit) {
                TrunkSegmentNormals(v, width, &sTrunkNormalsB[3 * seg]);
            }
            if (seg > 0) {
                uint16* idx = &gTrunkIndicesB[idxCount];
                int b       = 3 * seg;
                idx[0]      = (uint16)(b - 3);
                idx[1]      = (uint16)(b - 2);
                idx[2]      = (uint16)(b + 1);
                idx[3]      = (uint16)(b - 3);
                idx[4]      = (uint16)(b + 1);
                idx[5]      = (uint16)b;
                idx[6]      = (uint16)(b - 1);
                idx[7]      = (uint16)(b - 3);
                idx[8]      = (uint16)b;
                idx[9]      = (uint16)(b - 1);
                idx[10]     = (uint16)b;
                idx[11]     = (uint16)(b + 2);
                idx[12]     = (uint16)(b - 2);
                idx[13]     = (uint16)(b - 1);
                idx[14]     = (uint16)(b + 2);
                idx[15]     = (uint16)(b - 2);
                idx[16]     = (uint16)(b + 2);
                idx[17]     = (uint16)(b + 1);
                idxCount += 18;
            }
        }
    }
    // Вершина-апекс (кап): продолжение спайна на один шаг + смещение width/3
    float segF      = (float)seg; // seg == segCount + 1
    float wThird    = width * 0.33333334f;
    TreeVertex* cap = &gTrunkVertsB[3 * seg];
    cap->x          = (float)(segF * driftX + xAcc + wThird + spine->x);
    cap->y          = (float)(segF * driftY + yAcc + spine->y + wThird);
    cap->z          = (float)(sqrt((double)segLen * segLen - ((double)driftX * driftX + (double)driftY * driftY) * (double)(seg * seg)) + zAcc + spine->z);
    cap->diffuse    = gTreeColorFull;
    cap->u          = 0.98f;
    cap->v          = (float)(seg % 2);
    // 9 закрывающих индексов (последний сегмент -> апекс)
    int b       = 3 * seg;
    uint16* idx = &gTrunkIndicesB[idxCount];
    idx[0]      = (uint16)(b - 3);
    idx[1]      = (uint16)b;
    idx[2]      = (uint16)(b - 1);
    idx[3]      = (uint16)(b - 2);
    idx[4]      = (uint16)b;
    idx[5]      = (uint16)(b - 3);
    idx[6]      = (uint16)(b - 1);
    idx[7]      = (uint16)b;
    idx[8]      = (uint16)(b - 2);
    idxCount += 9;
    // Позиция апекса обратно в spine[seg]
    spine[seg].x            = cap->x;
    spine[seg].y            = cap->y;
    spine[seg].z            = cap->z;
    sTrunkNormalsB[3 * seg] = gWorldUp;
    SubmitTreeTriangles(gTrunkVertsB, 3 * seg + 1, gTrunkIndicesB, idxCount, sTrunkNormalsB);
}

// 0x5C6A80 - пара граней-вееров (скрещённый билборд ветки/листа) от P1 к P2 в плоскости
// D x axis, разбитая на середине M = P1 + D * w3: нижняя грань P1->M (цвет dark->mid), верхняя
// M->P2 (mid->full). w1 - база U (при w1 < 0: w1 = 0 и диапазон U шире - k = 0.95 вместо
// 0.45), w2 - делитель ширины, w3 - доля середины. flag зеркалит боковые U.
static void TreeDrawBillboardPair(int flag, float p1x, float p1y, float p1z, float p2x, float p2y, float p2z, float ax, float ay, float az, float w1, float w2, float w3) {
    float k = (w1 < 0.0f) ? 0.94999999f : 0.44999999f;
    if (w1 < 0.0f) {
        w1 = 0.0f;
    }
    float inv = 1.0f / gTreeWidthDiv;
    float u1  = w1 + inv;
    float kd  = k - inv;
    float u2  = u1 + kd;
    float uM  = u1 + 0.5f * kd;
    float vM  = 1.0f - w3;

    Vector3 D {p2x - p1x, p2y - p1y, p2z - p1z};
    Vector3 N {D.y * az - D.z * ay, D.z * ax - D.x * az, D.x * ay - D.y * ax};
    Vector3 HN {N.x / w2 * 0.5f, N.y / w2 * 0.5f, N.z / w2 * 0.5f};
    Vector3 M {p1x + D.x * w3, p1y + D.y * w3, p1z + D.z * w3};

    float uL = flag ? u1 : u2; // боковые вершины -HN (V1, V2)
    float uR = flag ? u2 : u1; // боковые вершины +HN (V4, V5)
    SetBillboardSphere(Vector3 {p1x, p1y, p1z}, Vector3 {p2x, p2y, p2z});

    TreeVertex fan1[6] = {
        {M.x, M.y, M.z, gTreeColorMid, uM, vM},
        {M.x - HN.x, M.y - HN.y, M.z - HN.z, gTreeColorMid, uL, vM},
        {p1x - HN.x, p1y - HN.y, p1z - HN.z, gTreeColorDark, uL, 1.0f},
        {p1x, p1y, p1z, gTreeColorDark, uM, 1.0f},
        {p1x + HN.x, p1y + HN.y, p1z + HN.z, gTreeColorDark, uR, 1.0f},
        {M.x + HN.x, M.y + HN.y, M.z + HN.z, gTreeColorMid, uR, vM},
    };
    SubmitTreeFan(fan1);

    TreeVertex fan2[6] = {
        {p2x, p2y, p2z, gTreeColorFull, uM, 0.0f},
        {p2x - HN.x, p2y - HN.y, p2z - HN.z, gTreeColorFull, uL, 0.0f},
        {M.x - HN.x, M.y - HN.y, M.z - HN.z, gTreeColorMid, uL, vM},
        {M.x, M.y, M.z, gTreeColorMid, uM, vM},
        {M.x + HN.x, M.y + HN.y, M.z + HN.z, gTreeColorMid, uR, vM},
        {p2x + HN.x, p2y + HN.y, p2z + HN.z, gTreeColorFull, uR, 0.0f},
    };
    SubmitTreeFan(fan2);
}

// 0x5C70D0 - крест из 4 скрещённых билбордов (те же оси, что TreeDrawLeafCross), но через
// TreeDrawBillboardPair (w1/w2/w3). Все 4 вызова безусловны.
static void TreeDrawCrossBillboard(int flag, float p1x, float p1y, float p1z, float p2x, float p2y, float p2z, float w1, float w2, float w3) {
    Vector3 a {gWorldFront.x * 0.75f, gWorldFront.y * 0.75f, gWorldFront.z * 0.75f};
    TreeDrawBillboardPair(flag, p1x, p1y, p1z, p2x, p2y, p2z, a.x, a.y, a.z, w1, w2, w3);

    a = Vector3 {gWorldRight.x * 0.75f, gWorldRight.y * 0.75f, gWorldRight.z * 0.75f};
    TreeDrawBillboardPair(flag, p1x, p1y, p1z, p2x, p2y, p2z, a.x, a.y, a.z, w1, w2, w3);

    Vector3 n = (gWorldRight + gWorldFront).Normalized();
    a         = Vector3 {n.x * 0.5f, n.y * 0.5f, n.z * 0.5f};
    TreeDrawBillboardPair(flag, p1x, p1y, p1z, p2x, p2y, p2z, a.x, a.y, a.z, w1, w2, w3);

    Vector3 d {gWorldFront.x - gWorldRight.x, gWorldFront.y - gWorldRight.y, gWorldFront.z - gWorldRight.z};
    n = d.Normalized();
    a = Vector3 {n.x * 0.5f, n.y * 0.5f, n.z * 0.5f};
    TreeDrawBillboardPair(flag, p1x, p1y, p1z, p2x, p2y, p2z, a.x, a.y, a.z, w1, w2, w3);
}

// --- Крона ---
// Крона дерева - набор кластеров-биллбордов (пуфов листвы), которые строит рекурсивный
// фрактальный генератор веток CrownBuilder. DrawTreeCrown строит кластеры, затем LOD-фильтром
// эмитит биллборды одной отрисовкой.

// Указатель на объект-строитель (создаёт TreeEngineInit)
static CrownBuilder* gCrownBuilder = nullptr; // 0x70EC04
// Построенные деревья (12-int инстансы), индекс - BlockGenerator::mLiveTreeIndex
static std::vector<BlockGenerator*> sLiveTrees;
// Модули выгружаются в потоке фоновой загрузки, ~BlockGenerator снимает дерево оттуда
static std::mutex sLiveTreesMutex;
// Свой поток случайных чисел для порывов ветра: число деревьев не сдвигает
// VisualRand дождя, капель и грязи на стекле
static uint32 sWindRandState = 0x57494E44u;

// Скретч-буферы кроны. Индексы заполняет TreeEngineInit, emit пишет только вершины.
static TreeVertex gCrownVerts[801] = {}; // 0x708470
static uint16 gCrownIndices[602]   = {}; // 0x707FBC

// 0x5C6540 - отрисовка кроны одного дерева: строит кластеры билдером, затем двумя
// LOD-проходами эмитит биллборды (ближе к камере - больше деталей) одной отрисовкой.
static void DrawTreeCrown(Renderer* renderer, Material* material, Vector3* spine, Vector3* a4, float a5, int treeType, float a6hi, float a7, int flag) {
    float fade = 1.0f;
    if (!flag) {
        // Дистанционный фейд от камеры: за пределом (dist>1) крона не рисуется.
        Vector3 worldBase = *spine;
        renderer->mWorldMatrixStack[renderer->mWorldMatrixTop].OffsetPoint(worldBase);
        const Vector3 eye  = renderer->GetLodWorldPos();
        const Vector3* cam = &eye;
        Vector3 d {cam->x - worldBase.x, cam->y - worldBase.y, cam->z - worldBase.z};
        double dist = d.Length() * 0.0099999998;
        if (dist > 1.0) {
            return;
        }
        double fadeOff = dist - 0.25;
        if (fadeOff < 0.0) {
            fadeOff = 0.0;
        }
        fade = (float)(1.0 - fadeOff);
    }

    SetCrownSphere((spine[0] + spine[3]) * 0.5f);
    gCrownBuilder->BuildTreeCrownClusters(spine, a4, a5, treeType, a6hi, flag);
    const int count = gCrownBuilder->count;

    float divisor = a5 * 3.0f;
    float refZ    = spine->z;
    int emitted   = 0;

    // Группы по 20 кластеров, последняя - остаток. Кластер base + j - 1 (j от размера
    // группы до 1) рисуется при fade выше порога LOD (30 - j)/30: вдали остаются
    // только старшие кластеры каждой группы
    for (int base = 0; base < count; base += 20) {
        const int size = std::min(20, count - base);
        for (int j = size; j > 0; --j) {
            float lod = (30.0f - (float)j) * 0.033333335f;
            if (fade <= lod) {
                break;
            }
            float scale = (fade - lod) * 30.0f;
            emitted     = gCrownBuilder->clusters[base + j - 1].EmitBillboard(gCrownVerts, emitted, scale, refZ, divisor, a7);
        }
    }

    if (emitted) {
        if (material) {
            sTreeDraw.mValid = renderer->DescribeMaterial(material, 0, &sTreeDraw.mMaterial);
        }
        SubmitTreeTriangles(gCrownVerts, 4 * emitted, gCrownIndices, 6 * emitted);
    }
}

// --- Отрисовщик одного дерева и цвета ---
// DrawGeneratedTree обновляет цвета кадра от мировой позиции, строит спайны ствола и кроны
// вдоль оси роста gWorldUp и по типу дерева (7 типов) зовёт эмиттеры ствола и кроны. Цвет =
// база погоды + (лампа солнца + лампа луны) * 0.7 + подсветка от ближних фонарей
// (TreeLampGrid).

// 0x5CB930 - подсветка деревьев от фонарей в точке pos (0 - список ещё не создан).
static double TreeLampBoost(const Vector3* pos) {
    if (gTreeLampGrid) {
        return gTreeLampGrid->SumLight(pos);
    }
    return 0.0;
}

// Копии каналов и цвета, которые пишет UpdateTreeColors; читателей нет.
static float gTreeColorRCopy     = 0.0f; // 0x70DCE0
static float gTreeColorGCopy     = 0.0f; // 0x70DCDC
static float gTreeColorBCopy     = 0.0f; // 0x70DCD8
static uint32 gTreeColorFullCopy = 0;    // 0x70CF88

// Канал [0,255] -> ARGB с альфой FF
static uint32 PackTreeColor(int32 r, int32 g, int32 b) {
    return 0xFF000000u | ((uint32)r << 16) | ((uint32)g << 8) | (uint32)b;
}

static uint32 PackTreeGray(double brightness) {
    const int32 channel = static_cast<int32>(brightness * 255.0f);
    return PackTreeColor(channel, channel, channel);
}

// Цвета G-фазы: тон дерева при белом свете (яркость 1/0.7/0.35 по высоте, у
// кроны - её спад по высоте), без подсветки фонарями. Свет кадра запоминается
static void SetTreeTone(const TaskWeatherAndTime* task) {
    if (task) {
        const LightData& sun  = task->mSunLampKey->mLight;
        const LightData& moon = task->mMoonLampKey->mLight;
        sTreeDraw.mLight[0]   = std::clamp((moon.mColorR + sun.mColorR) * 0.69999999f + task->mBaseLightR, 0.0f, 1.0f);
        sTreeDraw.mLight[1]   = std::clamp((moon.mColorG + sun.mColorG) * 0.69999999f + task->mBaseLightG, 0.0f, 1.0f);
        sTreeDraw.mLight[2]   = std::clamp((moon.mColorB + sun.mColorB) * 0.69999999f + task->mBaseLightB, 0.0f, 1.0f);
    } else {
        sTreeDraw.mLight[0] = sTreeDraw.mLight[1] = sTreeDraw.mLight[2] = 1.0f;
    }
    gTreeColorFull = PackTreeGray(1.0);
    gTreeColorMid  = PackTreeGray(0.69999999f);
    gTreeColorDark = PackTreeGray(0.34999999f);
    gCrownColorR   = 1.0f;
    gCrownColorG   = 1.0f;
    gCrownColorB   = 1.0f;
}

// 0x5CA620 - цвета движка деревьев на кадр: канал = clamp01(подсветка фонарей +
// (луна + солнце) * 0.7 + база погоды); gTreeColorFull/Mid/Dark - ARGB с яркостью
// 1/0.7/0.35, gCrownColorR/G/B - float-каналы для кроны. R/G округляются до float до клампа,
// B остаётся double до финальной записи.
static void UpdateTreeColors(const Vector3* worldPos) {
    TaskWeatherAndTime* task = gWeatherTask;
    if (sTreeDraw.mLit) {
        SetTreeTone(task);
        return;
    }
    if (!task) {
        return;
    }
    const LightData& sun  = task->mSunLampKey->mLight;
    const LightData& moon = task->mMoonLampKey->mLight;
    double boost          = TreeLampBoost(worldPos);

    float r  = (float)(boost + ((double)moon.mColorR + sun.mColorR) * 0.69999999f + task->mBaseLightR);
    float g  = (float)(boost + ((double)moon.mColorG + sun.mColorG) * 0.69999999f + task->mBaseLightG);
    double b = boost + ((double)moon.mColorB + sun.mColorB) * 0.69999999f + task->mBaseLightB;
    if (r > 1.0f) {
        r = 1.0f;
    }
    if (g > 1.0f) {
        g = 1.0f;
    }
    if (b > 1.0) {
        b = 1.0;
    }
    if (r < 0.0f) {
        r = 0.0f;
    }
    if (g < 0.0f) {
        g = 0.0f;
    }
    if (b < 0.0) {
        b = 0.0;
    }

    gTreeColorFull = PackTreeColor((int32)((double)r * 255.0f), (int32)((double)g * 255.0f), (int32)(b * 255.0f));
    gTreeColorMid  = PackTreeColor((int32)((double)r * 0.69999999f * 255.0f),
        (int32)((double)g * 0.69999999f * 255.0f),
        (int32)(b * 0.69999999f * 255.0f));
    gTreeColorDark = PackTreeColor((int32)((double)r * 0.34999999f * 255.0f),
        (int32)((double)g * 0.34999999f * 255.0f),
        (int32)(b * 0.34999999f * 255.0f));
    gCrownColorR   = r;
    gCrownColorG   = g;
    gCrownColorB   = (float)b;
    // Копии без читателей
    gTreeColorRCopy    = r;
    gTreeColorGCopy    = g;
    gTreeColorBCopy    = (float)b;
    gTreeColorFullCopy = gTreeColorFull;
}

// 0x5CA8A0 - отрисовка одного сгенерированного дерева, без отсечения граней. Первый аргумент
// не используется (сигнатура callback'а), возврат 0/1.
static int DrawGeneratedTree(int /*unused*/, Renderer* renderer, BlockGenerator* gen) {
    if (!gen) {
        return 0;
    }
    if (gen->mParams.mValueCount != 2 || gen->mParams.mParam != 1) {
        return 0;
    }
    Material* const materials[2] = {gen->mTreeTrunkMaterial, gen->mTreeCrownMaterial};
    uint32 flags                 = static_cast<uint32>(gen->mParams.mFlags);
    uint32 variant               = (uint32)(uint8)flags >> kTreeVariantShift;
    int treeType                 = (int)((flags >> kTreeTypeShift) & kTreeTypeMask);

    // Цвета кадра - от мировой позиции дерева (вершина стека мировых матриц)
    Vector3 worldPos = gen->mPos.center;
    renderer->mWorldMatrixStack[renderer->mWorldMatrixTop].OffsetPoint(worldPos);
    BeginTreeLighting(renderer);
    UpdateTreeColors(&worldPos);

    Vector3 pos = gen->mPos.center;
    float size  = gen->mPos.radius;
    // Псевдослучайный флип U по чётности произведения координат
    int flip     = (int)((int64)(pos.y * (double)pos.x) & 1);
    float segLen = size * 0.33333334f;    // длина сегмента ствола (size/3)
    float width  = segLen * 0.050000001f; // базовая ширина ствола

    if (materials[0] && materials[0]->mTexture) {
        gTreeWidthDiv = (float)materials[0]->mTexture->mWidth;
    }

    // Спайн ствола: 4 точки от корня вдоль оси роста gWorldUp с шагом
    // segLen. Trunk-эмиттеры пишут фактические точки (с дрейфом) обратно.
    Vector3 step {gWorldUp.x * segLen, gWorldUp.y * segLen, gWorldUp.z * segLen};
    Vector3 trunkSpine[4];
    trunkSpine[0] = pos;
    trunkSpine[1] = trunkSpine[0] + step;
    trunkSpine[2] = trunkSpine[1] + step;
    trunkSpine[3] = trunkSpine[2] + step;

    // Масштаб кроны и высота её базы вдоль оси роста - по типу дерева
    float crownScale; // полная длина кроны
    float crownBase;  // подъём базы кроны от корня
    switch (treeType) {
        case kTreeCrossBillboard: {
            crownScale = size;
            crownBase  = 0.0f;
            break;
        }
        case kTreeTrunkBHighCrown: {
            crownScale = size * 0.66666669f;
            crownBase  = size * 0.5f;
            break;
        }
        case kTreeTrunkBMidCrown: {
            crownScale = size * 1.0416666f;
            crownBase  = size * 0.20833333f;
            break;
        }
        case kTreeTrunkAWideCrown: {
            crownScale = size * 0.83333331f;
            crownBase  = size * 0.21666665f;
            break;
        }
        case kTreeWideBillboard: {
            crownScale = size * 0.89999998f;
            crownBase  = 0.0f;
            break;
        }
        case kTreeThickTrunkA: {
            crownScale = size * 0.625f;
            crownBase  = crownScale;
            break;
        }
        case kTreeVeryThickTrunk: {
            crownScale = size * 0.75f;
            crownBase  = size * 0.3125f;
            break;
        }
        default: {
            // Типы 7..15 не встречаются; для них crownScale и crownBase берутся из шага спайна ствола
            crownScale = step.z;
            crownBase  = step.y;
            break;
        }
    }
    float crownSegLen = crownScale * 0.33333334f; // шаг спайна кроны

    // Спайн кроны: 4 точки от (корень + crownBase вдоль оси) с шагом crownSegLen
    Vector3 crownStep {crownSegLen * gWorldUp.x, crownSegLen * gWorldUp.y, crownSegLen * gWorldUp.z};
    Vector3 crownSpine[4];
    crownSpine[0] = Vector3 {crownBase * gWorldUp.x + pos.x, crownBase * gWorldUp.y + pos.y, crownBase * gWorldUp.z + pos.z};
    crownSpine[1] = crownSpine[0] + crownStep;
    crownSpine[2] = crownSpine[1] + crownStep;
    crownSpine[3] = crownSpine[2] + crownStep;

    BeginTreeDraw(renderer, materials[0], scene3d::CullOverride::None);

    Vector3 base {};
    Vector3 tip {};
    Vector3 a4 {};                  // angleParams кроны - нули (билдер их игнорирует)
    switch (treeType) {
        case kTreeCrossBillboard: { // один скрещённый билборд на всю высоту
            base     = trunkSpine[0];
            tip      = trunkSpine[3];
            float w1 = (variant & 1) ? 0.5f : 0.0f;
            TreeDrawCrossBillboard(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, w1, 2.0f, 0.2f);
            if (flags & kTreeHasCrown) {
                DrawTreeCrown(renderer, materials[1], crownSpine, &a4, crownSegLen, treeType, 2.0f, 0.2f, 1);
            }
            break;
        }
        case kTreeTrunkBHighCrown: { // ствол-B (1 сегмент) + билборд от 2-й точки с продлением
            float w1 = (variant & 1) ? 0.5f : 0.0f;
            TreeDrawTrunkB(trunkSpine, 1, width, segLen, 0.0f, 0.0f, w1);
            base = trunkSpine[1];
            tip  = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) * 0.5f;
            TreeDrawCrossBillboard(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, w1, 2.0f, 0.2f);
            if (flags & kTreeHasCrown) {
                DrawTreeCrown(renderer, materials[1], crownSpine, &a4, crownSegLen, treeType, 2.0f, 0.2f, 1);
            }
            break;
        }
        case kTreeTrunkBMidCrown: { // ствол-B + билборд от середины 1-го сегмента
            float w1 = (variant & 1) ? 0.5f : 0.0f;
            TreeDrawTrunkB(trunkSpine, 1, width, segLen, 0.0f, 0.0f, w1);
            tip  = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) * 0.5f;
            base = trunkSpine[0] + (trunkSpine[1] - trunkSpine[0]) * 0.5f;
            TreeDrawCrossBillboard(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, w1, 1.5f, 0.30000001f);
            if (flags & kTreeHasCrown) {
                DrawTreeCrown(renderer, materials[1], crownSpine, &a4, crownSegLen, treeType, 2.0f, 0.30000001f, 1);
            }
            break;
        }
        case kTreeTrunkAWideCrown: { // ствол-A + широкий билборд (w1=-1: полный диапазон U)
            TreeDrawTrunkA(trunkSpine, 1, width, segLen, 0.0f, 0.0f, 0.5f);
            tip  = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) * 0.5f;
            base = trunkSpine[0] + (trunkSpine[1] - trunkSpine[0]) * 0.5f;
            TreeDrawCrossBillboard(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, -1.0f, 1.0f, 0.30000001f);
            if (flags & kTreeHasCrown) {
                DrawTreeCrown(renderer, materials[1], crownSpine, &a4, crownSegLen, treeType, 1.0f, 0.30000001f, 1);
            }
            break;
        }
        case kTreeWideBillboard: { // без ствола: широкий билборд на всю высоту
            base = trunkSpine[0];
            tip  = trunkSpine[3];
            TreeDrawCrossBillboard(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, -1.0f, 1.0f, 0.30000001f);
            if (flags & kTreeHasCrown) {
                DrawTreeCrown(renderer, materials[1], crownSpine, &a4, crownSegLen, treeType, 1.0f, 0.30000001f, 1);
            }
            break;
        }
        case kTreeThickTrunkA: { // толстый ствол-A (2 сегмента) + лист-крест
            TreeDrawTrunkA(trunkSpine, 2, width * 1.5600001f, segLen, 0.0f, 0.0f, 0.5f);
            tip  = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) * 0.5f;
            base = trunkSpine[1] + (trunkSpine[2] - trunkSpine[1]) / 2.0f;
            TreeDrawLeafCross(flip, &base, &tip, 1.0f, 0.5f);
            if (flags & kTreeHasCrown) {
                DrawTreeCrown(renderer, materials[1], crownSpine, &a4, crownSegLen, treeType, 1.0f, 0.5f, 1);
            }
            break;
        }
        case kTreeVeryThickTrunk: { // очень толстый ствол-B + лист-крест от четверти высоты
            TreeDrawTrunkB(trunkSpine, 1, width * 3.0f, segLen, 0.0f, 0.0f, 0.5f);
            tip  = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) / 2.0f;
            base = trunkSpine[0] + (trunkSpine[3] - trunkSpine[0]) / 4.0f;
            TreeDrawLeafCross(flip, &base, &tip, 1.0f, 0.40000001f);
            if (flags & kTreeHasCrown) {
                DrawTreeCrown(renderer, materials[1], crownSpine, &a4, crownSegLen, treeType, 1.0f, 0.40000001f, 1);
            }
            break;
        }
        default: {
            break;
        }
    }

    return 1;
}

// --- Хелперы постройки дерева ---
// Build-путь TreeGeneratorCallback1 перекраивает mValues из 10-int спеки в 12-int живой
// инстанс: [0..7] сид/фазы ветра двух групп качания, [8..11] не используются. Материалы, блок
// коллизии ствола и тень дерева лежат в полях mTree* генератора.

// --- Тень дерева ---
// Материалы тени: пишет TreeEngineInit ("shadtree1"/"shadtree0" из модуля common)
static Material* gTreeShadowMat1 = nullptr; // 0x707FB4 - типы 1,2,3,5,6
static Material* gTreeShadowMat0 = nullptr; // 0x707FB8 - типы 0,4
// Callback эмита тени дерева; ставит AEffectsInit вместе с gTreeShadowRaycast.
TreeShadowEmitFn gTreeShadowEmit = nullptr; // 0x70EC08
// Тени деревьев включены: 1 ставит AEffectsInit
int32 gTreeShadowsEnabled = 0; // 0x70EC14
// 0x70EC0C - парный callback raycast'а земли под тенью; движок деревьев его не читает.
void* gTreeShadowRaycast = nullptr;

// 0x5C7FD0 - шаг ветрового осциллятора одной группы качания дерева (X либо Z). Демпфированная
// пружина с фиксированным подшагом 0.01 с: за вызов делается (int)(dt * 100) подшагов (при
// dt <= 0.01 - один подшаг длиной dt).
//   offset += vel * h; vel += accel * h;
//   accel = amplitude * offset * (-3.5) - vel * damp + wind,
// где damp = 0.5 в рабочем диапазоне и 1.5 при клампе |offset| на amplitude/8;
// wind = amplitude * mWindStrength * amplitude * gust * 0.04 (без задачи погоды -
// amplitude^2 * gust * 0.32). Демпфер умножает неокруглённую скорость. Возврат - phase + dt.
static double TreeWindStep(float* accel, float* vel, float* offset, float amplitude, float gust, float phase, float dt) {
    int count   = 1;
    double step = dt;
    if (!(dt <= 0.0099999998f)) {
        count = (int)(int64)((double)dt * 100.0f);
        step  = 0.0099999998f;
        if (count <= 0) {
            return (double)phase + dt;
        }
    }
    float limit = amplitude * 0.125f;
    do {
        double newOff = step * *vel + *offset;
        double dampScale;
        if ((double)limit >= fabs(newOff)) {
            *offset   = (float)newOff;
            dampScale = 0.5;
        } else {
            *offset   = (newOff <= 0.0) ? amplitude * -0.125f : limit;
            dampScale = 1.5;
        }
        double newVel = step * *accel + *vel;
        *vel          = (float)newVel;
        *accel        = (float)((double)amplitude * *offset * -3.5f - newVel * dampScale);
        double wind;
        if (gWeatherTask) {
            wind = (double)amplitude * gWeatherTask->mWindStrength * amplitude * gust * 0.039999999f;
        } else {
            wind = (double)amplitude * amplitude * gust * 0.31999999f;
        }
        *accel = (float)(wind + *accel);
    } while (--count);
    return (double)phase + dt;
}

// 0x5C80F0 - раскладка ветрового дрейфа спайна по квадранту: квадрант = (int)(3.1426001 * sel)
// % 4 (знаковый остаток; "пи" движка - именно 3.1426001; sel - статичный пер-дерево селектор,
// длина сегмента = len/3), по нему четвёрка выходов {d0..d3} получает ротацию пары скоростей
// качания {velX, velZ} с коэффициентами +-0.125 / +-1/6. При отрицательном квадранте выходы
// не записываются.
static void TreeDriftFromQuadrant(float sel, float velX, float velZ, float* d0, float* d1, float* d2, float* d3) {
    const float pi = 3.1426001f;
    switch ((int)(int64)((double)pi * sel) % 4) {
        case 0: {
            *d0 = pi * velX * 0.125f;
            *d1 = pi * velZ * 0.16666667f;
            *d2 = pi * velX * -0.16666667f;
            *d3 = pi * velZ * -0.125f;
            break;
        }
        case 1: {
            *d3 = pi * velX * 0.125f;
            *d0 = pi * velZ * 0.16666667f;
            *d1 = pi * velX * -0.16666667f;
            *d2 = pi * velZ * -0.125f;
            break;
        }
        case 2: {
            *d2 = pi * velX * 0.125f;
            *d3 = pi * velZ * 0.16666667f;
            *d0 = pi * velX * -0.16666667f;
            *d1 = pi * velZ * -0.125f;
            break;
        }
        case 3: {
            *d1 = pi * velX * 0.125f;
            *d2 = pi * velZ * 0.16666667f;
            *d3 = pi * velX * -0.16666667f;
            *d0 = pi * velZ * -0.125f;
            break;
        }
        default: {
            break;
        }
    }
}

// 0x5C8460 - материал кроны "tree%d" в модуле генератора (variant - биты 4-7 mFlags инстанса).
static Material* FindTreeCrownMaterial(BlockGenerator* gen, int variant) {
    char name[32];
    sprintf(name, "tree%d", variant);
    int index;
    Material* mat = FindModuleMaterial(name, gen->mModule, &index);
    if (!mat) {
        char msg[256];
        sprintf(msg, "Tree material %s not found in module %s", name, gen->mModule->mModuleName);
        LogError(msg, nullptr);
    }
    return mat;
}

// 0x5C84E0 - материал ствола "tree%d%d" (пара индексов от варианта: (v-1, v) либо (v, v+1) по
// младшему биту).
static Material* FindTreeTrunkMaterial(BlockGenerator* gen, int hi, int lo) {
    char name[32];
    sprintf(name, "tree%d%d", hi, lo);
    int index;
    Material* mat = FindModuleMaterial(name, gen->mModule, &index);
    if (!mat) {
        char msg[256];
        sprintf(msg, "Tree material %s not found in module %s", name, gen->mModule->mModuleName);
        LogError(msg, nullptr);
    }
    return mat;
}

// 0x5C87B0 - регистрация тени дерева: материал (shadtree0 для типов 0/4, иначе shadtree1) и
// доля высоты по типу дерева, флаги материала 0x40200, callback с позицией дерева.
static BlockBase* EmitTreeShadow(BlockGenerator* gen, int treeType) {
    if (!gTreeShadowEmit || !gTreeShadowsEnabled) {
        return nullptr;
    }
    float scale;
    Material* mat;
    switch (treeType) {
        case kTreeCrossBillboard: {
            scale = 0.5f;
            mat   = gTreeShadowMat0;
            break;
        }
        case kTreeTrunkBHighCrown: {
            scale = 0.75f;
            mat   = gTreeShadowMat1;
            break;
        }
        case kTreeTrunkBMidCrown: {
            scale = 0.66666669f;
            mat   = gTreeShadowMat1;
            break;
        }
        case kTreeTrunkAWideCrown: {
            scale = 0.80000001f;
            mat   = gTreeShadowMat1;
            break;
        }
        case kTreeWideBillboard: {
            scale = 0.80000001f;
            mat   = gTreeShadowMat0;
            break;
        }
        case kTreeThickTrunkA: {
            scale = 0.55000001f;
            mat   = gTreeShadowMat1;
            break;
        }
        case kTreeVeryThickTrunk: {
            scale = 1.0f;
            mat   = gTreeShadowMat1;
            break;
        }
        default: {
            mat   = nullptr;
            scale = 0.0f;
            break;
        }
    }
    if (!mat) {
        char msg[256];
        sprintf(msg, "Tree material not found");
        WriteDebugWarning(msg, 0);
        return nullptr;
    }
    if ((mat->mFlags & (MATERIAL_NOTILE | MATERIAL_NOZWRITE)) != (MATERIAL_NOTILE | MATERIAL_NOZWRITE)) {
        mat->mFlags |= MATERIAL_NOTILE | MATERIAL_NOZWRITE;
        gScene3D.InvalidateMaterials();
    }
    const Vector3 pos = gen->mPos.center;
    return gTreeShadowEmit(gen, mat, &pos, gen->mPos.radius * scale);
}

// 0x5C8560 - создать коллизионный блок "sharpTerrainTree": полилиния (mShape.mType 7) из 2
// точек вдоль оси роста (pos + saddle * 0.75 и pos + saddle * 1.5), параметры {ширина 5.0f,
// пара uint16 (2,2), 0}; генератор запоминается в mSourceBlock. Блок добавляется к корню
// дерева блоков и делается видимым.
static BlockCollisionShape* AddSharpTerrainTree(BlockGenerator* gen, const Vector3* pos) {
    BlockCollisionShape* block = new BlockCollisionShape("sharpTerrainTree", ShapeData::kShapePolyline);
    block->mParams.mParam      = 50;
    block->mParams.mValueCount = 3;
    int32* values              = new int32[3];
    block->mParams.mValues     = values;
    *(float*)&values[0]        = 5.0f; // ширина полилинии (как у way-дорог)
    *(uint16*)&values[1]       = 2;
    *((uint16*)&values[1] + 1) = 2;
    values[2]                  = 0;
    block->mSourceBlock        = gen;
    block->mShape.mCount       = 2;
    Vector3* points            = new Vector3[2];
    block->mShape.mData        = points;
    points[0]                  = Vector3 {gWorldUp.x * 0.75f + pos->x, gWorldUp.y * 0.75f + pos->y, gWorldUp.z * 0.75f + pos->z};
    points[1]                  = Vector3 {gWorldUp.x * 1.5f + pos->x, gWorldUp.y * 1.5f + pos->y, gWorldUp.z * 1.5f + pos->z};
    BlockBase* root            = gen->GetRoot();
    root->AddBlock(0, block);
    block->ClearFlag(BlockFlag::Hidden);
    return block;
}

// Ствол другого дерева на том же месте: модуль держит одно дерево в нескольких
// вариантах освещения (ILLUM_LEVEL_xx), коллизия у такого дерева одна
static bool HasSharpTreeAt(BlockBase* root, const Vector3& pos) {
    for (BlockBase* block = root->GetSubBlockAt(0); block; block = static_cast<BlockBase*>(block->mNext)) {
        if (block->mType != BlockType::CollisionShape) {
            continue;
        }
        const BlockBase* const source = static_cast<BlockCollisionShape*>(block)->mSourceBlock;
        if (source && source->mType == BlockType::Generator && source->mPos.center.x == pos.x && source->mPos.center.y == pos.y && source->mPos.center.z == pos.z) {
            return true;
        }
    }
    return false;
}

// 10-int спека -> живой 12-int инстанс: материалы, тень и коллизия ствола.
// [0..7] живого инстанса = спека[2..9] - стартовые фазы двух ветровых групп
void TreeRender::BuildTree(BlockGenerator* gen) {
    ShapeParams& params = gen->mParams;
    const int variant   = (uint8)params.mFlags >> kTreeVariantShift;
    const int treeType  = (int)(((uint32)params.mFlags >> kTreeTypeShift) & kTreeTypeMask);

    int32 values[12] = {};
    for (int i = 0; i < 8; ++i) {
        values[i] = params.mValues[i + 2];
    }
    if (variant & 1) {
        gen->mTreeTrunkMaterial = FindTreeTrunkMaterial(gen, variant - 1, variant);
    } else {
        gen->mTreeTrunkMaterial = FindTreeTrunkMaterial(gen, variant, variant + 1);
    }
    gen->mTreeCrownMaterial = (params.mFlags & kTreeHasCrown) ? FindTreeCrownMaterial(gen, variant) : nullptr;
    gen->mTreeShadow        = EmitTreeShadow(gen, treeType);
    gen->mTreeSharpBlock    = nullptr;
    if ((params.mFlags & kTreeSharp) && !HasSharpTreeAt(gen->GetRoot(), gen->mPos.center)) {
        Vector3 p            = gen->mPos.center;
        gen->mTreeSharpBlock = AddSharpTerrainTree(gen, &p);
    }
    delete[] params.mValues;
    params.mValueCount = 12;
    params.mParam      = 0;
    params.mValues     = new int32[12];
    memcpy(params.mValues, values, sizeof(values));
    const std::lock_guard<std::mutex> lock(sLiveTreesMutex);
    if (gen->mLiveTreeIndex < 0) {
        gen->mLiveTreeIndex = static_cast<int32>(sLiveTrees.size());
        sLiveTrees.push_back(gen);
    }
}

void TreeRender::ForgetTree(BlockGenerator* gen) {
    const std::lock_guard<std::mutex> lock(sLiveTreesMutex);
    const int32 index = gen->mLiveTreeIndex;
    if (index < 0) {
        return;
    }
    BlockGenerator* const last = sLiveTrees.back();
    sLiveTrees[index]          = last;
    last->mLiveTreeIndex       = index;
    sLiveTrees.pop_back();
    gen->mLiveTreeIndex = -1;
}

void TreeRender::ResetLamps() {
    if (gTreeLampGrid) {
        gTreeLampGrid->BeginFrame();
    }
}

// Ветер живых деревьев: [0..3] X-группа, [4..7] Z-группа {offset,vel,accel,time};
// амплитуда - длина сегмента ствола. Сломанное дерево (TreeBox) уходит в 2-int
// инстанс без ветра
void TreeRender::PrepareFrame(float dt) {
    ResetLamps();
    if (gCrownBuilder) {
        gCrownBuilder->SetSwayTime((float)(GameTimeMs() * 0.001));
    }
    const std::lock_guard<std::mutex> lock(sLiveTreesMutex);
    for (BlockGenerator* const gen : sLiveTrees) {
        if (gen->mParams.mValueCount != 12) {
            continue;
        }
        float* const w     = reinterpret_cast<float*>(gen->mParams.mValues);
        const float segLen = (float)((double)gen->mPos.radius * 0.33333334f);
        float gust         = (float)((double)MsvcRandNext(sWindRandState) * kKingRandScale);
        w[3]               = (float)TreeWindStep(&w[2], &w[1], &w[0], segLen, gust, w[3], dt);
        gust               = (float)((double)MsvcRandNext(sWindRandState) * kKingRandScale);
        w[7]               = (float)TreeWindStep(&w[6], &w[5], &w[4], segLen, gust, w[7], dt);
    }
}

// Обход в два прохода. Первый - как у отрисовки: скрытые поддеревья пропускаются, у
// блока-ссылки - только активный список. Второй достраивает остальное: скрытые
// поддеревья и неактивные списки. Коллизия ствола у дерева в нескольких вариантах
// одна, и её генератор - вариант, видимый при загрузке. Дети берутся до постройки:
// тень и коллизия ствола встают в голову списков родителя и корня. В модель
// BlockAnmObj обход не заходит: модель - блок верхнего уровня своего модуля, её
// деревья строит обход этого модуля
static void BuildTreesInBlock(BlockBase* block, bool visibleOnly) {
    if (visibleOnly && block->IsFlagSet(BlockFlag::Hidden)) {
        return;
    }
    if (block->mType == BlockType::Generator) {
        BlockGenerator* const gen = static_cast<BlockGenerator*>(block);
        if (gen->mRenderCallback == &TreeRender::TreeGeneratorCallback1 && gen->mParams.mValueCount == 10) {
            TreeRender::BuildTree(gen);
        }
        return;
    }
    const auto buildList = [block, visibleOnly](int32 list) {
        for (BlockBase* child = block->GetSubBlockAt(list); child;) {
            BlockBase* const next = static_cast<BlockBase*>(child->mNext);
            BuildTreesInBlock(child, visibleOnly);
            child = next;
        }
    };
    if (visibleOnly && block->mType == BlockType::Ref) {
        buildList(static_cast<BlockRef*>(block)->GetEffectiveList());
        return;
    }
    const int32 count = block->GetSubBlocksCount();
    for (int32 i = 0; i < count; ++i) {
        buildList(i);
    }
}

void TreeRender::BuildModuleTrees(GameModule* module) {
    if (!gCrownBuilder) {
        return;
    }
    for (const bool visibleOnly : {true, false}) {
        for (BlockBase* block = module->mRoomBlocks; block; block = static_cast<BlockBase*>(block->mNext)) {
            BuildTreesInBlock(block, visibleOnly);
        }
    }
}

// Шар целиком внутри пирамиды главной камеры отложенного освещения (по ближней
// плоскости и сторонам; несимметричный вид - по более узкой стороне)
static bool InsideMainView(const Vector3& center, float radius) {
    const scene3d::ViewBase& base = gScene3D.GetViewBase();
    const RenderMatrix& v         = base.mView;
    const RenderMatrix& p         = base.mProjection;
    if (!base.mValid || p._34 == 0.0f || p._11 == 0.0f || p._22 == 0.0f || p._33 == 0.0f) {
        return false;
    }
    const float x         = center.x * v._11 + center.y * v._21 + center.z * v._31 + v._41;
    const float y         = center.x * v._12 + center.y * v._22 + center.z * v._32 + v._42;
    const float z         = center.x * v._13 + center.y * v._23 + center.z * v._33 + v._43;
    const float nearPlane = -p._43 / p._33;
    if (z - radius <= nearPlane) {
        return false;
    }
    const float tanX = (1.0f - std::fabs(p._31)) / std::fabs(p._11);
    const float tanY = (1.0f - std::fabs(p._32)) / std::fabs(p._22);
    return z * tanX - std::fabs(x) >= radius * std::sqrt(1.0f + tanX * tanX) && z * tanY - std::fabs(y) >= radius * std::sqrt(1.0f + tanY * tanY);
}

// Главный вид отложенного освещения отмечает нарисованные деревья номером вида.
// Тени рисуются до главного вида, поэтому теневой вид сверяется с отметкой прошлого
// кадра. Теневой вид обходит все комнаты загруженных модулей без порталов и доходит до
// деревьев, которых главный вид не рисует (его обход идёт от комнаты камеры через
// окна порталов). Такое дерево внутри пирамиды главной камеры тени не даёт: в кадре
// его нет. Дерево вне пирамиды (сзади, сбоку) тень даёт
static bool TreeCastsShadow(Renderer* renderer, BlockGenerator* gen) {
    const uint32 serial = gDeferredRenderer.GetViewSerial();
    if (renderer->GetPassKind() == Renderer::PassKind::Main) {
        if (gFrameRenderer.InGBufferPhase()) {
            gen->mMainViewSerial = serial;
        }
        return true;
    }
    if (renderer->GetPassKind() != Renderer::PassKind::Shadow || !gShadowSettings.treesMainView || serial - gen->mMainViewSerial <= 1) {
        return true;
    }
    // Шар с центром в основании и радиусом-высотой покрывает ствол и крону
    Vector3 base = gen->mPos.center;
    renderer->mWorldMatrixStack[renderer->mWorldMatrixTop].OffsetPoint(base);
    if (!InsideMainView(base, gen->mPos.radius)) {
        return true;
    }
    ++rhi::gFrameCounters.mShadows.mTreesHidden;
    return false;
}

// --- Диспетчер $$TreeGenerator1 ---
// 0x5C8AA0 - render-callback блока-генератора деревьев (renderFlags не используется).
// Маршрутизация по mParams.mValueCount:
//   2  - лёгкий инстанс: mParam == 1 -> целиком DrawGeneratedTree (ранний выход); иначе
//        mParam = 0, материалы берутся из полей генератора (нет - поиск по имени каждый кадр)
//        и общий draw-путь без ветра;
//   10 - постройка: спека перекраивается в живой 12-int инстанс и сразу рисуется;
//   12 - живой инстанс (draw-путь с ветром); прочие -> return 0.
// Живой mValues[12]: [0..7] - два ветровых осциллятора {offset,vel,accel,time} (X- и
// Z-группа качания). CULLMODE не трогается, CLIPPING ставится без восстановления.
int TreeRender::TreeGeneratorCallback1(int renderFlags, Renderer* renderer, BlockGenerator* gen) {
    if (!TreeCastsShadow(renderer, gen)) {
        return 0;
    }
    if (renderer->GetPassKind() == Renderer::PassKind::EnvFace && !gReflectionSettings.Active().probeTrees) {
        return 0;
    }
    ShapeParams& params = gen->mParams;
    int variant         = (uint8)params.mFlags >> kTreeVariantShift;
    int treeType        = (int)(((uint32)params.mFlags >> kTreeTypeShift) & kTreeTypeMask);

    // Шаблон живого инстанса на стеке (пути mValueCount 2/10)
    int32 values[12] = {};
    int32* v; // живые значения: mValues (12) либо стек-шаблон (2/10)
    Material* trunkMat = gen->mTreeTrunkMaterial;
    Material* crownMat = gen->mTreeCrownMaterial;

    if (params.mValueCount == 2) {
        if (params.mParam == 1) {
            // Лёгкий путь: инстанс целиком рисует DrawGeneratedTree
            return DrawGeneratedTree(renderFlags, renderer, gen);
        }
        params.mParam = 0;
        // Материал, которого у генератора нет, ищется по имени каждый кадр и не
        // запоминается
        if (!trunkMat) {
            if (variant & 1) {
                trunkMat = FindTreeTrunkMaterial(gen, variant - 1, variant);
            } else {
                trunkMat = FindTreeTrunkMaterial(gen, variant, variant + 1);
            }
        }
        if (!crownMat && (params.mFlags & kTreeHasCrown)) {
            crownMat = FindTreeCrownMaterial(gen, variant);
        }
        v = values;
    } else if (params.mValueCount == 10) {
        // Дерево, добавленное в мир после загрузки своего модуля. Постройка
        // заводит коллизию и пятно-тень - только в виде с логикой игры
        if (renderer->IsSideEffectFree()) {
            return 0;
        }
        BuildTree(gen);
        trunkMat = gen->mTreeTrunkMaterial;
        crownMat = gen->mTreeCrownMaterial;
        v        = params.mValues;
    } else if (params.mValueCount == 12) {
        v = params.mValues; // живой инстанс
    } else {
        return 0;
    }

    // --- Общий draw-путь ---
    // Геометрия строится в локальных координатах блока, цвета кадра и дистанция до
    // камеры - от мировой позиции (вершина стека мировых матриц)
    Vector3 pos      = gen->mPos.center;
    Vector3 worldPos = pos;
    renderer->mWorldMatrixStack[renderer->mWorldMatrixTop].OffsetPoint(worldPos);
    BeginTreeLighting(renderer);
    UpdateTreeColors(&worldPos);

    float size = gen->mPos.radius; // высота дерева
    // Псевдослучайный флип U по чётности произведения координат
    int flip = (int)((int64)(pos.y * (double)pos.x) & 1);
    // Ширина ствола умножается на неокруглённый segLen
    double segLen80 = (double)size * 0.33333334f;
    float segLen    = (float)segLen80;                  // длина сегмента ствола (size/3)
    float width     = (float)(segLen80 * 0.050000001f); // базовая ширина ствола

    // Дистанционный фейд от камеры: гейтит стволы типов 1-3
    const Vector3 eye  = renderer->GetLodWorldPos();
    const Vector3* cam = &eye;
    Vector3 d {cam->x - worldPos.x, cam->y - worldPos.y, cam->z - worldPos.z};
    double fade80 = 1.0 - d.Length() * 0.0099999998f;
    float fade    = (float)fade80;
    if (fade80 < 0.0) {
        fade = 0.0f;
    }

    // Ветер (только у живых 10/12-инстансов; у лёгких - нулевой дрейф)
    float driftX = 0.0f;                  // дрейф спайна за сегмент по X (offsetX/3)
    float driftY = 0.0f;                  // по Y (offsetZ-группа/3)
    Vector3 driftQuad {};                 // квадрант-раскладка скоростей качания (выходы 0..2)
    float driftQuadW = 0.0f;              // выход 3; уходят в DrawTreeCrown как angleParams, билдер кроны их игнорирует
    if (params.mValueCount != 2) {
        const float* w = (const float*)v; // шагает TreeRender::PrepareFrame
        driftX         = w[0] * 0.33333334f;
        driftY         = w[4] * 0.33333334f;
        TreeDriftFromQuadrant(segLen, w[1], w[5], &driftQuad.x, &driftQuad.y, &driftQuad.z, &driftQuadW);
    }

    if (trunkMat && trunkMat->mTexture) {
        gTreeWidthDiv = (float)trunkMat->mTexture->mWidth;
    }

    // Спайн ствола: 4 точки от корня вдоль оси роста с шагом segLen; дрейф (driftX, driftY)
    // накапливается треугольно (+1/+2/+3 шага) по x/y, z без дрейфа. X-цепочка без промежуточных
    // округлений (double), y/z округляются пошагово.
    double stepX = (double)segLen * gWorldUp.x;
    float stepY  = segLen * gWorldUp.y;
    float stepZ  = segLen * gWorldUp.z;
    Vector3 trunkSpine[4];
    trunkSpine[0]   = pos;
    trunkSpine[1].x = (float)(stepX + pos.x + driftX);
    trunkSpine[1].y = (stepY + pos.y) + driftY;
    trunkSpine[1].z = pos.z + stepZ;
    float dx2       = driftX + driftX;
    float dy2       = driftY + driftY;
    trunkSpine[2].x = (float)(stepX + trunkSpine[1].x + dx2);
    trunkSpine[2].y = dy2 + (trunkSpine[1].y + stepY);
    trunkSpine[2].z = trunkSpine[1].z + stepZ;
    float dx3       = driftX * 3.0f;
    float dy3       = driftY * 3.0f;
    trunkSpine[3].x = (float)(stepX + trunkSpine[2].x + dx3);
    trunkSpine[3].y = dy3 + (trunkSpine[2].y + stepY);
    trunkSpine[3].z = trunkSpine[2].z + stepZ;

    // Масштаб кроны/подъём базы + дрейф-факторы спайна кроны - по типу дерева
    float crownScale;      // полная длина кроны
    float crownBase;       // подъём базы кроны от корня
    float crownDriftBaseX; // статичный сдвиг всех точек спайна кроны (x)
    float crownDriftBaseY;
    float crownDriftX;     // пошаговый дрейф спайна кроны (x)
    float crownDriftY;
    switch (treeType) {
        case kTreeCrossBillboard: {
            crownScale      = size;
            crownBase       = 0.0f;
            crownDriftBaseX = 0.0f;
            crownDriftBaseY = 0.0f;
            crownDriftX     = driftX;
            crownDriftY     = driftY;
            break;
        }
        case kTreeTrunkBHighCrown: {
            crownScale      = size * 0.66666669f;
            crownBase       = size * 0.5f;
            crownDriftBaseX = driftX;
            crownDriftBaseY = driftY;
            crownDriftX     = driftX * 0.66666669f;
            crownDriftY     = driftY * 0.66666669f;
            break;
        }
        case kTreeTrunkBMidCrown: {
            crownScale      = size * 1.0416666f;
            crownBase       = size * 0.20833333f;
            crownDriftBaseX = driftX * 0.5f;
            crownDriftBaseY = driftY * 0.5f;
            crownDriftX     = driftX * 0.83333331f;
            crownDriftY     = driftY * 0.83333331f;
            break;
        }
        case kTreeTrunkAWideCrown: {
            crownScale      = size * 0.83333331f;
            crownBase       = size * 0.21666665f;
            crownDriftBaseX = driftX * 0.5f;
            crownDriftBaseY = driftY * 0.5f;
            crownDriftX     = driftX * 0.83333331f;
            crownDriftY     = driftY * 0.83333331f;
            break;
        }
        case kTreeWideBillboard: {
            crownScale      = size * 0.89999998f;
            crownBase       = 0.0f;
            crownDriftBaseX = 0.0f;
            crownDriftBaseY = 0.0f;
            crownDriftX     = driftX;
            crownDriftY     = driftY;
            break;
        }
        case kTreeThickTrunkA: {
            crownScale      = size * 0.625f;
            crownBase       = crownScale;
            crownDriftBaseX = driftX * 1.5f;
            crownDriftBaseY = driftY * 1.5f;
            crownDriftX     = driftX * 0.5f;
            crownDriftY     = driftY * 0.5f;
            break;
        }
        case kTreeVeryThickTrunk: {
            crownScale      = size * 0.75f;
            crownBase       = size * 0.3125f;
            crownDriftBaseX = driftX * 0.75f;
            crownDriftBaseY = driftY * 0.75f;
            crownDriftX     = crownDriftBaseX;
            crownDriftY     = crownDriftBaseY;
            break;
        }
        default: {
            // Типы 7..15 не встречаются, draw-switch для них ничего не рисует - нули
            crownScale      = 0.0f;
            crownBase       = 0.0f;
            crownDriftBaseX = 0.0f;
            crownDriftBaseY = 0.0f;
            crownDriftX     = 0.0f;
            crownDriftY     = 0.0f;
            break;
        }
    }
    float crownSegLen = crownScale * 0.33333334f; // шаг спайна кроны

    // Спайн кроны: 4 точки от (корень + crownBase вдоль оси) с шагом crownSegLen; дрейф:
    // статичный сдвиг (i+1) * crownDriftBase + треугольный по crownDrift. X-цепочки без
    // промежуточных округлений.
    double cStepX = (double)crownSegLen * gWorldUp.x;
    float cStepY  = crownSegLen * gWorldUp.y;
    float cStepZ  = crownSegLen * gWorldUp.z;
    Vector3 crownSpine[4];
    crownSpine[0].x = (float)((double)crownBase * gWorldUp.x + pos.x + crownDriftBaseX);
    crownSpine[0].y = crownDriftBaseY + (crownBase * gWorldUp.y + pos.y);
    crownSpine[0].z = pos.z + crownBase * gWorldUp.z;
    crownSpine[1].x = (float)(cStepX + crownSpine[0].x + (crownDriftX + crownDriftBaseX));
    crownSpine[1].y = (crownDriftY + crownDriftBaseY) + (crownSpine[0].y + cStepY);
    crownSpine[1].z = crownSpine[0].z + cStepZ;
    crownSpine[2].x =
        (float)(cStepX + crownSpine[1].x + crownDriftX + crownDriftX + crownDriftBaseX);
    crownSpine[2].y = (crownDriftY + crownDriftY + crownDriftBaseY) + (crownSpine[1].y + cStepY);
    crownSpine[2].z = crownSpine[1].z + cStepZ;
    crownSpine[3].x = (float)(cStepX + crownSpine[2].x + (crownDriftX * 3.0f + crownDriftBaseX));
    crownSpine[3].y = (crownDriftY * 3.0f + crownDriftBaseY) + (crownSpine[2].y + cStepY);
    crownSpine[3].z = crownSpine[2].z + cStepZ;

    BeginTreeDraw(renderer, trunkMat, scene3d::CullOverride::Inherit);

    // Отрисовка по типу. В отличие от DrawGeneratedTree: стволы с ветровым
    // дрейфом, LOD-гейт fade > 0.2 у типов 1-3, кроны с включённым фейдом
    // (flag=0), типы 5/6 - одиночный билборд (не лист-крест), тип 6 - TrunkA.
    Matrix invView;
    Vector3 axis;
    Vector3 base;
    Vector3 tip;
    float w1;
    switch (treeType) {
        case kTreeCrossBillboard: { // один скрещённый билборд на всю высоту
            tip     = trunkSpine[3];
            base    = trunkSpine[0];
            w1      = (variant & 1) ? 0.5f : 0.0f;
            invView = renderer->mViewMatrix.GetInverse();
            axis    = invView.TransformDir(-gWorldFront);
            TreeDrawBillboardPair(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, axis.x, axis.y, axis.z, w1, 2.0f, 0.2f);
            if (!(params.mFlags & kTreeHasCrown)) {
                return 1;
            }
            DrawTreeCrown(renderer, crownMat, crownSpine, &driftQuad, crownSegLen, treeType, 2.0f, 0.2f, 0);
            return 1;
        }
        case kTreeTrunkBHighCrown: { // ствол-B (1 сегмент) + билборд от 2-й точки с продлением
            if ((double)fade > 0.2) {
                w1 = (variant & 1) ? 0.5f : 0.0f;
                TreeDrawTrunkB(trunkSpine, 1, width, segLen, driftX, driftY, w1);
            }
            // Trunk-эмиттер переписал точки спайна - продление от фактических
            tip     = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) * 0.5f;
            base    = trunkSpine[1];
            w1      = (variant & 1) ? 0.5f : 0.0f;
            invView = renderer->mViewMatrix.GetInverse();
            axis    = invView.TransformDir(-gWorldFront);
            TreeDrawBillboardPair(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, axis.x, axis.y, axis.z, w1, 2.0f, 0.2f);
            if (!(params.mFlags & kTreeHasCrown)) {
                return 1;
            }
            DrawTreeCrown(renderer, crownMat, crownSpine, &driftQuad, crownSegLen, treeType, 2.0f, 0.2f, 0);
            return 1;
        }
        case kTreeTrunkBMidCrown: { // ствол-B + билборд от середины 1-го сегмента
            if ((double)fade > 0.2) {
                w1 = (variant & 1) ? 0.5f : 0.0f;
                TreeDrawTrunkB(trunkSpine, 1, width, segLen, driftX, driftY, w1);
            }
            tip     = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) * 0.5f;
            base    = trunkSpine[0] + (trunkSpine[1] - trunkSpine[0]) * 0.5f;
            w1      = (variant & 1) ? 0.5f : 0.0f;
            invView = renderer->mViewMatrix.GetInverse();
            axis    = invView.TransformDir(-gWorldFront);
            TreeDrawBillboardPair(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, axis.x, axis.y, axis.z, w1, 1.5f, 0.30000001f);
            if (!(params.mFlags & kTreeHasCrown)) {
                return 1;
            }
            DrawTreeCrown(renderer, crownMat, crownSpine, &driftQuad, crownSegLen, treeType, 2.0f, 0.30000001f, 0);
            return 1;
        }
        case kTreeTrunkAWideCrown: { // ствол-A + широкий билборд (w1=-1: полный диапазон U)
            if ((double)fade > 0.2) {
                TreeDrawTrunkA(trunkSpine, 1, width, segLen, driftX, driftY, 0.5f);
            }
            tip     = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) * 0.5f;
            base    = trunkSpine[0] + (trunkSpine[1] - trunkSpine[0]) * 0.5f;
            invView = renderer->mViewMatrix.GetInverse();
            axis    = invView.TransformDir(-gWorldFront);
            TreeDrawBillboardPair(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, axis.x, axis.y, axis.z, -1.0f, 1.0f, 0.30000001f);
            if (!(params.mFlags & kTreeHasCrown)) {
                return 1;
            }
            DrawTreeCrown(renderer, crownMat, crownSpine, &driftQuad, crownSegLen, treeType, 1.0f, 0.30000001f, 0);
            return 1;
        }
        case kTreeWideBillboard: { // без ствола: широкий билборд на всю высоту
            tip     = trunkSpine[3];
            base    = trunkSpine[0];
            invView = renderer->mViewMatrix.GetInverse();
            axis    = invView.TransformDir(-gWorldFront);
            TreeDrawBillboardPair(flip, base.x, base.y, base.z, tip.x, tip.y, tip.z, axis.x, axis.y, axis.z, -1.0f, 1.0f, 0.30000001f);
            if (params.mFlags & kTreeHasCrown) {
                DrawTreeCrown(renderer, crownMat, crownSpine, &driftQuad, crownSegLen, treeType, 1.0f, 0.30000001f, 0);
            }
            return 1;
        }
        case kTreeThickTrunkA: { // толстый ствол-A (2 сегмента) + одиночный билборд
            TreeDrawTrunkA(trunkSpine, 2, width * 1.5600001f, segLen, driftX, driftY, 0.5f);
            tip     = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) * 0.5f;
            base    = trunkSpine[1] + (trunkSpine[2] - trunkSpine[1]) * 0.5f;
            invView = renderer->mViewMatrix.GetInverse();
            axis    = invView.TransformDir(-gWorldFront);
            TreeDrawBillboard(flip, &base, &tip, &axis, 1.0f, 0.5f);
            if (!(params.mFlags & kTreeHasCrown)) {
                return 1;
            }
            DrawTreeCrown(renderer, crownMat, crownSpine, &driftQuad, crownSegLen, treeType, 1.0f, 0.5f, 0);
            return 1;
        }
        case kTreeVeryThickTrunk: { // очень толстый ствол-A + билборд от четверти высоты
            TreeDrawTrunkA(trunkSpine, 1, width * 3.0f, segLen, driftX, driftY, 0.5f);
            tip     = trunkSpine[3] + (trunkSpine[3] - trunkSpine[2]) / 2.0f;
            base    = trunkSpine[0] + (trunkSpine[3] - trunkSpine[0]) / 4.0f;
            invView = renderer->mViewMatrix.GetInverse();
            axis    = invView.TransformDir(-gWorldFront);
            TreeDrawBillboard(flip, &base, &tip, &axis, 1.0f, 0.40000001f);
            if (!(params.mFlags & kTreeHasCrown)) {
                return 1;
            }
            DrawTreeCrown(renderer, crownMat, crownSpine, &driftQuad, crownSegLen, treeType, 1.0f, 0.40000001f, 0);
            return 1;
        }
        default: {
            return 1;
        }
    }
}

// --- Сессия движка деревьев ---

// 0x5C63C0. Индексы кроны - 100 квадов по два треугольника {4i, 4i+1, 4i+2, 4i, 4i+2, 4i+3}.
// Список фонарей создаётся, только если его ещё нет
void TreeEngineInit(Material* shadTree1, Material* shadTree0) {
    gCrownBuilder   = new CrownBuilder();
    gTreeShadowMat1 = shadTree1;
    gTreeShadowMat0 = shadTree0;
    for (int32 i = 0; i < 100; ++i) {
        const uint16 base        = (uint16)(4 * i);
        gCrownIndices[6 * i]     = base;
        gCrownIndices[6 * i + 1] = (uint16)(base + 1);
        gCrownIndices[6 * i + 2] = (uint16)(base + 2);
        gCrownIndices[6 * i + 3] = base;
        gCrownIndices[6 * i + 4] = (uint16)(base + 2);
        gCrownIndices[6 * i + 5] = (uint16)(base + 3);
    }
    if (!gTreeLampGrid) {
        gTreeLampGrid = new TreeLampGrid();
    }
}

// 0x5C64B0
void TreeEngineShutdown() {
    if (gCrownBuilder) {
        delete gCrownBuilder;
        gCrownBuilder = nullptr;
    }
    if (gTreeLampGrid) {
        delete gTreeLampGrid;
        gTreeLampGrid = nullptr;
    }
    gTreeShadowMat1 = nullptr;
    gTreeShadowMat0 = nullptr;
}
