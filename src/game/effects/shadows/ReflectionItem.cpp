#include "game/effects/shadows/ReflectionItem.h"

#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/shadows/ShadowHeightSampling.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/terrain/Terrain.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/CollisionQuery.h"
#include "game/world/GameModule.h"
#include "graphics/DisplayState.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/Plane.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstring>
#include <iterator>
#include <new>

namespace {

// Приподнимание вершины над найденной поверхностью
const float kGroundLift = 0.1f;

// Скрэтч-буферы веера, которые читает сэмплер ReflFanSampleHeight

// Ёмкость веера: 40 треугольников
const uint32 kFanCapacity = 40;

// 0x694B28 - уникальные пространства запроса
ReflFanSpace gReflFanSpaces[42] = {};
// 0x694A84 - обратная матрица пространства, из которого пришёл треугольник
const Matrix* gReflFanMatrix[41] = {};
// 0x6953C8 - плоскость грани (ShapeFace::mPlane)
const Plane* gReflFanPlane[104] = {};
// 0x695568 / 0x695748 - X и Y трёх вершин каждого треугольника веера,
// раздельными массивами по 3 float на треугольник
float gReflFanX[120] = {};
float gReflFanY[120] = {};

} // namespace

// --- ReflectionItem ---

// 0x4C82F0
int ReflectionItem::Build(ColPoint* records, uint32 recordCount, const ReflectionVertex* tri, uint32 level) {
    // Пустой запрос и запрос длиннее ёмкости скрэтч-таблиц - отказ
    if (recordCount == 0 || recordCount >= 0x28) {
        return 0;
    }

    uint32 spaceCount      = 0;
    Terrain* terrain       = nullptr;
    int32 hasPlane         = 0;
    const Plane* planeData = nullptr;

    // --- (1) уникальные пространства запроса ---
    for (uint32 i = 0; i < recordCount; ++i) {
        ColPoint& cp = records[i];

        // Ключ дедупликации - пара (mHitShapeData, mHitFaceId)
        uint32 j = 0;
        for (; j < spaceCount; ++j) {
            const ColPoint* const other = gReflFanSpaces[j].mOwner;
            if (other->mHitShapeData == cp.mHitShapeData && other->mHitFaceId == cp.mHitFaceId) {
                break;
            }
        }
        if (j != spaceCount) {
            continue;
        }

        // Одна непригодная привязка отменяет всё отражение
        const ShapeParams* const params = cp.mHitShapeParams;
        if (params == nullptr) {
            return 0;
        }
        if (params->mFlags != 1) {
            return 0;
        }
        const int32 param = params->mParam;
        if (param != 1 && param != 5 && param != 8 && param != 9) {
            return 0;
        }

        // Терраин и плоскость запоминаются последние по массиву
        ShapeData* const shape = cp.mHitShapeData;
        if (shape != nullptr) {
            if (shape->mType == ShapeData::kShapeTerrain) {
                terrain = static_cast<Terrain*>(shape->mData);
            }
            if (shape->mType == ShapeData::kShapePlane) {
                hasPlane  = 1;
                planeData = static_cast<const Plane*>(shape->mData);
            }
        }

        gReflFanSpaces[spaceCount].mOwner     = &cp;
        gReflFanSpaces[spaceCount].mInvMatrix = cp.mMatrix.GetInverse();
        ++spaceCount;
    }

    // --- (2) тесселяция самого треугольника ---
    BuildReflectionTriangleMesh(mVerts, &mVertexCount, mIndices, &mIndexCount, &tri[0], &tri[1], &tri[2], level);

    // --- (3) плоский веер XY-треугольников из граней типа 6 ---
    uint32 fanCount = 0;
    for (uint32 k = 0; k < spaceCount; ++k) {
        if (fanCount >= kFanCapacity) {
            break;
        }
        const ReflFanSpace& space    = gReflFanSpaces[k];
        const ColPoint* const cp     = space.mOwner;
        const ShapeData* const shape = cp->mHitShapeData;
        if (shape == nullptr || shape->mType != ShapeData::kShapeFaces) {
            continue;
        }
        // mHitFaceId - индекс от единицы
        const ShapeFace* const face =
            static_cast<const ShapeFace*>(shape->mData) + (cp->mHitFaceId - 1);
        if (face->mPointCount < 3) {
            continue;
        }

        const Matrix& m             = space.mInvMatrix;
        const Vector3* const points = face->mPoints;
        for (uint32 pi = 1; pi < static_cast<uint32>(face->mPointCount) - 1; ++pi) {
            if (fanCount >= kFanCapacity) {
                break;
            }
            const Vector3& p0 = points[0];
            const Vector3& p1 = points[pi];
            const Vector3& p2 = points[pi + 1];

            const Vector3 w0 = m.TransformPoint(p0);
            const Vector3 w1 = m.TransformPoint(p1);
            const Vector3 w2 = m.TransformPoint(p2);

            gReflFanMatrix[fanCount]    = &m;
            gReflFanY[3 * fanCount]     = w0.y;
            gReflFanX[3 * fanCount]     = w0.x;
            gReflFanX[3 * fanCount + 1] = w1.x;
            gReflFanY[3 * fanCount + 1] = w1.y;
            gReflFanX[3 * fanCount + 2] = w2.x;
            gReflFanY[3 * fanCount + 2] = w2.y;
            gReflFanPlane[fanCount]     = &face->mPlane;
            ++fanCount;
        }
    }

    // --- (4) высота каждой вершины ---
    for (uint32 n = 0; n < mVertexCount; ++n) {
        ReflectionVertex& v = mVerts[n];

        float sampled = 0.0f;
        if (ReflFanSampleHeight(&sampled, v.pos.x, v.pos.y, gReflFanX, gReflFanY, gReflFanPlane, gReflFanMatrix, fanCount) != 0) {
            v.pos.z = static_cast<float>(static_cast<double>(sampled) + kGroundLift);
            continue;
        }
        if (terrain != nullptr) {
            v.pos.z = static_cast<float>(terrain->SampleDetailHeight(v.pos.x, v.pos.y) + kGroundLift);
            continue;
        }
        if (hasPlane != 0) {
            const double height = ReflPlaneHeight(v.pos.x, v.pos.y, planeData) + kGroundLift;
            // В вершину уходит округлённый float, а сравнивается неокруглённое значение
            v.pos.z = static_cast<float>(height);
            // Фолбэк при равенстве сентинелу или NaN
            if (height < kReflNoGround || height > kReflNoGround) {
                continue;
            }
        }
        v.pos.z = static_cast<float>(
            ReflNearestColPointHeight(v.pos.x, v.pos.y, records, recordCount) + kGroundLift);
    }

    return 1;
}

static_assert(sizeof(ReflectionVertex) == 32, "ReflectionVertex: раскладка Color2");

// 0x4C8740
void ReflectionItem::Draw(const scene3d::MaterialDesc& material) {
    if (mVertexCount == 0 || mIndexCount == 0) {
        return;
    }
    ReflectionVertex moved[std::size(mVerts)];
    const ReflectionVertex* verts = mVerts;
    if (gPoseInterpolation.IsFollowing(mAnchor)) {
        std::copy(mVerts, mVerts + mVertexCount, moved);
        for (uint32 i = 0; i < mVertexCount; ++i) {
            moved[i].pos = gPoseInterpolation.FollowPoint(mAnchor, mVerts[i].pos);
        }
        verts = moved;
    }
    scene3d::DynamicDraw draw;
    draw.mFormat      = scene3d::VertexFormat::Color2;
    draw.mVertices    = verts;
    draw.mVertexCount = mVertexCount;
    draw.mIndices     = mIndices;
    draw.mIndexCount  = mIndexCount;
    draw.mUvCount     = 2;
    draw.mCull        = scene3d::CullOverride::None;
    rhi::CountEffectDraw(rhi::kEffectReflection, mVertexCount, mIndexCount);
    scene3d::MaterialDesc glare = material;
    glare.mEmissive             = true;
    gScene3D.DrawDynamic(glare, draw);
}
