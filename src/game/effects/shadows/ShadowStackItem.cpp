#include "game/effects/shadows/ShadowStackItem.h"

#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/effects/shadows/ShadowHeightSampling.h"
#include "game/terrain/Terrain.h"
#include "game/world/CascadeShadows.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/Plane.h"
#include "ui/menu/MenuHost.h"

#include <cmath>
#include <vector>

namespace {

// Константы построителей
const float kGroundLift    = 0.1f;
const float kNormalUpEps   = 1e-5f;
const float kMinEdgeLength = 1.0f;
const double kGrazingTilt  = 0.349;
const float kWidenU        = 0.12f;
const float kWidenV        = 0.06f;
const float kTexScale      = 0.2f;
const float kAvgScale      = 0.25f;
const double kMaxContactDz = 3.0;

const uint32 kColumns = 6;

// Скрэтч-таблицы BuildHeightGrid: пространства запроса и плоский веер XY-треугольников
// граней типа 6
const uint32 kSpaceCapacity = 40;
const uint32 kFanCapacity   = 40;
ReflFanSpace gShadowFanSpaces[kSpaceCapacity];
const Matrix* gShadowFanMatrix[kFanCapacity];
const Plane* gShadowFanPlane[kFanCapacity];
float gShadowFanX[3 * kFanCapacity];
float gShadowFanY[3 * kFanCapacity];

// Опорный четырёхугольник сетки после расширения: угол origin и единичные оси
// вдоль столбцов (U, от corners[0] к corners[1]) и строк (V, к corners[2])
struct ShadowFootprint {
    Vector3 origin;
    Vector3 axisU;
    Vector3 axisV;
    float lengthU {};
    float lengthV {};
};

// Общая часть обоих построителей. Углы кладутся на плоскость z = 0; стороны, у которых
// опора выше соседней, отодвигаются наружу на extentZ * |dz| / длина ребра; почти вертикальная
// опора (наклон нормали меньше 0.349 рад) дополнительно расширяется на 12% по U и 6% по V.
// Угол corners[3] после расширения в сетку не попадает
ShadowFootprint BuildFootprint(const Vector3* corners, float extentZ) {
    Vector3 c0 = {corners[0].x, corners[0].y, 0.0f};
    Vector3 c1 = {corners[1].x, corners[1].y, 0.0f};
    Vector3 c2 = {corners[2].x, corners[2].y, 0.0f};

    const Vector3 edge01 = c1 - c0;
    const Vector3 edge02 = c2 - c0;
    const Vector3 dirU   = edge01 / (float)edge01.Length();
    const Vector3 dirV   = edge02 / (float)edge02.Length();
    const Vector3 normal = dirV.Cross(dirU);
    // acos без клампа: |normal.z| чуть больше 1 даёт NaN, и ветка расширения ниже его принимает
    const float tilt = (float)std::acos((double)normal.z);
    // NaN - не переворот
    const int32 flip = normal.z > kNormalUpEps;

    int32 padStartV = corners[0].z > corners[2].z;
    int32 padEndV   = !(corners[0].z >= corners[2].z);
    if (flip) {
        padStartV = !padStartV;
        padEndV   = !padEndV;
    }
    const Vector3 edgeV = corners[0] - corners[2];
    const double slopeV = std::fabs(edgeV.z) / edgeV.Length();
    const float startV  = padStartV ? (float)(slopeV * extentZ) : 0.0f;
    const float endV    = padEndV ? (float)(slopeV * extentZ) : 0.0f;

    int32 padStartU = corners[2].z >= corners[3].z;
    int32 padEndU   = !(corners[2].z > corners[3].z);
    if (flip) {
        padStartU = !padStartU;
        padEndU   = !padEndU;
    }
    const Vector3 edgeU = corners[2] - corners[3];
    const double slopeU = std::fabs(edgeU.z) / edgeU.Length();
    const float startU  = padStartU ? (float)(slopeU * extentZ) : 0.0f;
    const float endU    = padEndU ? (float)(slopeU * extentZ) : 0.0f;

    // Вырожденное ребро (короче 1, либо NaN) заменяется перпендикуляром к соседнему, развёрнутым по flip
    Vector3 axisU       = edge01;
    const float length1 = (float)axisU.Length();
    Vector3 axisV       = edge02;
    const float length2 = (float)axisV.Length();
    if (!(length1 >= kMinEdgeLength)) {
        const Vector3 perp = {axisV.y - 0.0f, 0.0f - axisV.x, 0.0f};
        const Vector3 unit = perp / (float)perp.Length();
        axisU              = flip ? -unit : unit;
    } else {
        axisU /= length1;
    }
    if (!(length2 >= kMinEdgeLength)) {
        const Vector3 perp = {axisU.y - 0.0f, 0.0f - axisU.x, 0.0f};
        const Vector3 unit = perp / (float)perp.Length();
        axisV              = flip ? -unit : unit;
    } else {
        axisV /= length2;
    }

    const Vector3 shiftStartV = axisV * startV;
    const Vector3 shiftEndV   = axisV * endV;
    const Vector3 shiftStartU = axisU * startU;
    const Vector3 shiftEndU   = axisU * endU;
    c0                        = (c0 - shiftStartV) - shiftStartU;
    c1                        = (c1 - shiftStartV) + shiftEndU;
    c2                        = (c2 + shiftEndV) - shiftStartU;
    Vector3 spanU             = c1 - c0;
    Vector3 spanV             = c2 - c0;

    // NaN-наклон тоже расширяет
    if (!((double)tilt >= kGrazingTilt)) {
        const Vector3 widenU = spanU * kWidenU;
        const Vector3 widenV = spanV * kWidenV;
        c0                   = (c0 - widenU) - widenV;
        c1                   = (c1 + widenU) - widenV;
        c2                   = (c2 - widenU) + widenV;
        spanU                = c1 - c0;
        spanV                = c2 - c0;
    }

    ShadowFootprint fp;
    fp.origin  = c0;
    fp.lengthU = (float)spanU.Length();
    fp.lengthV = (float)spanV.Length();
    fp.axisU   = spanU / fp.lengthU;
    fp.axisV   = spanV / fp.lengthV;
    return fp;
}

// Сетка rows x 6 вершин над опорой: нормаль (0,0,1), u = столбец * 0.2,
// v = строка / (rows - 1); высоту вершин ставит вызыватель
void FillGrid(EffectVertex* verts, const ShadowFootprint& fp, uint32 rows) {
    const float stepU  = fp.lengthU * kTexScale;
    const float rowsM1 = (float)(rows - 1);
    const float stepV  = fp.lengthV / rowsM1;
    const Vector3 up   = {0.0f, 0.0f, 1.0f};
    for (uint32 row = 0; row < rows; ++row) {
        const float rowF = (float)row;
        const float texV = rowF / rowsM1;
        for (uint32 col = 0; col < kColumns; ++col) {
            const float colF  = (float)col;
            const Vector3 pos = (fp.origin + (fp.axisU * stepU) * colF) + (fp.axisV * stepV) * rowF;
            verts[row * kColumns + col].Set(pos, up, colF * kTexScale, texV);
        }
    }
}

// Пропуск высоты: равенство сентинелу или NaN
bool IsHeightHole(double z) {
    return !(z < kReflNoGround || z > kReflNoGround);
}

} // namespace

// 0x5799C0 - сетка и опоры уже построены: прозрачность пятна в отложенном освещении
// меняет только отрисовку
void ShadowStackItem::Draw(Renderer* renderer) {
    if (!mVertexCount || !mIndexCount || !mMaterial) {
        return;
    }
    const float alpha = gCascadeShadows.BlobAlpha(CascadeShadows::BlobKind::Contact);
    if (alpha < 1.0f) {
        rhi::CountBlobShadow(alpha);
    }
    if (alpha <= 0.0f) {
        return;
    }

    scene3d::MaterialDesc material;
    if (!renderer->DescribeMaterial(mMaterial, 1, &material)) {
        return;
    }
    if (alpha < 1.0f) {
        scene3d::ScaleAlpha(material, alpha);
    }
    // Буфер один на поток: тень рисуется без захвата вершин, а массив на стеке инициализировался бы в каждом вызове
    static thread_local std::vector<EffectVertex> moved;
    const EffectVertex* verts = mVerts;
    if (gPoseInterpolation.IsFollowing(mAnchor)) {
        moved.resize(mVertexCount);
        for (uint32 i = 0; i < mVertexCount; ++i) {
            moved[i].Set(gPoseInterpolation.FollowPoint(mAnchor, mVerts[i].pos), gPoseInterpolation.FollowDir(mAnchor, mVerts[i].normal), mVerts[i].u, mVerts[i].v);
        }
        verts = moved.data();
    }
    scene3d::DynamicDraw draw;
    draw.mFormat      = scene3d::VertexFormat::Lit1;
    draw.mVertices    = verts;
    draw.mVertexCount = mVertexCount;
    draw.mIndexBuffer = gScene3D.GetIndexPattern(scene3d::IndexPattern::ShadowGrid);
    draw.mIndexCount  = mIndexCount;
    draw.mCull        = scene3d::CullOverride::None;
    rhi::CountEffectDraw(rhi::kEffectShadow, mVertexCount);
    gScene3D.DrawDynamic(material, draw);
}

// 0x579A30 - пустой запрос и запрос не короче ёмкости таблицы пространств - отказ.
// Материал ставится до проверки разброса опор, так что отказ по разбросу оставляет его в элементе
int ShadowStackItem::BuildHeightGrid(ColPoint* records, uint32 count, const Vector3* corners, uint32 rows, float extentZ, Material* material) {
    if (count == 0 || count >= kSpaceCapacity) {
        return 0;
    }
    mFlatMesh = 0;
    mMaterial = material;

    // Опора с перепадом больше 3 от средней высоты углов - тени нет; NaN-перепад отказом не считается
    const float avgZ = (float)(((((double)corners[1].z + corners[2].z) + corners[3].z) + corners[0].z) * kAvgScale);
    for (uint32 i = 0; i < count; ++i) {
        if (std::fabs((double)records[i].mHitPoint.z - avgZ) > kMaxContactDz) {
            return 0;
        }
    }

    // --- уникальные пространства запроса (ключ - mHitShapeData + mHitFaceId);
    // терраин и плоскость запоминаются последние по массиву
    uint32 spaceCount  = 0;
    Terrain* terrain   = nullptr;
    int32 hasPlane     = 0;
    const Plane* plane = nullptr;
    for (uint32 i = 0; i < count; ++i) {
        ColPoint& cp = records[i];
        uint32 j     = 0;
        for (; j < spaceCount; ++j) {
            const ColPoint* const other = gShadowFanSpaces[j].mOwner;
            if (other->mHitShapeData == cp.mHitShapeData && other->mHitFaceId == cp.mHitFaceId) {
                break;
            }
        }
        if (j != spaceCount) {
            continue;
        }

        ShapeData* const shape = cp.mHitShapeData;
        if (shape) {
            if (shape->mType == ShapeData::kShapeTerrain) {
                terrain = static_cast<Terrain*>(shape->mData);
            }
            if (shape->mType == ShapeData::kShapePlane) {
                hasPlane = 1;
                plane    = static_cast<const Plane*>(shape->mData);
            }
        }
        gShadowFanSpaces[spaceCount].mOwner     = &cp;
        gShadowFanSpaces[spaceCount].mInvMatrix = cp.mMatrix.GetInverse();
        ++spaceCount;
    }

    const ShadowFootprint fp = BuildFootprint(corners, extentZ);
    mVertexCount             = rows * kColumns;
    mIndexCount              = rows * 30 - 30;
    FillGrid(mVerts, fp, rows);

    // --- плоский веер XY-треугольников из граней типа 6 ---
    uint32 fanCount = 0;
    for (uint32 k = 0; k < spaceCount; ++k) {
        if (fanCount >= kFanCapacity) {
            break;
        }
        const ReflFanSpace& space    = gShadowFanSpaces[k];
        const ShapeData* const shape = space.mOwner->mHitShapeData;
        if (!shape || shape->mType != ShapeData::kShapeFaces) {
            continue;
        }
        // mHitFaceId - индекс от единицы
        const ShapeFace* const face = static_cast<const ShapeFace*>(shape->mData) + (space.mOwner->mHitFaceId - 1);
        if (face->mPointCount < 3) {
            continue;
        }
        const Vector3* const points = face->mPoints;
        for (uint32 pi = 1; pi < static_cast<uint32>(face->mPointCount) - 1; ++pi) {
            if (fanCount >= kFanCapacity) {
                break;
            }
            const Vector3 p0              = space.mInvMatrix.TransformPoint(points[0]);
            const Vector3 p1              = space.mInvMatrix.TransformPoint(points[pi]);
            const Vector3 p2              = space.mInvMatrix.TransformPoint(points[pi + 1]);
            gShadowFanX[3 * fanCount]     = p0.x;
            gShadowFanY[3 * fanCount]     = p0.y;
            gShadowFanX[3 * fanCount + 1] = p1.x;
            gShadowFanY[3 * fanCount + 1] = p1.y;
            gShadowFanX[3 * fanCount + 2] = p2.x;
            gShadowFanY[3 * fanCount + 2] = p2.y;
            gShadowFanPlane[fanCount]     = &face->mPlane;
            gShadowFanMatrix[fanCount]    = &space.mInvMatrix;
            ++fanCount;
        }
    }

    // --- высота каждой вершины ---
    int32 hasHoles = 0;
    for (uint32 n = 0; n < mVertexCount; ++n) {
        Vector3& pos = mVerts[n].pos;
        float sampled;
        if (ReflFanSampleHeight(&sampled, pos.x, pos.y, gShadowFanX, gShadowFanY, gShadowFanPlane, gShadowFanMatrix, fanCount)) {
            pos.z = (float)((double)sampled + kGroundLift);
        } else if (terrain) {
            pos.z = (float)(terrain->SampleDetailHeight(pos.x, pos.y) + kGroundLift);
        } else if (hasPlane) {
            // Сравнивается высота уже с подъёмом, поэтому сентинел плоскости пропуском не считается -
            // ловится только NaN
            const double height = ReflPlaneHeight(pos.x, pos.y, plane) + kGroundLift;
            pos.z               = (float)height;
            if (IsHeightHole(height)) {
                hasHoles = 1;
            }
        } else {
            pos.z    = kReflNoGround;
            hasHoles = 1;
        }
    }
    if (!hasHoles) {
        return 1;
    }

    // --- заполнение пропусков по столбцам ---
    auto vertexAt      = [&](uint32 row, uint32 col) -> EffectVertex& { return mVerts[row * kColumns + col]; };
    auto nearestHeight = [&](uint32 row, uint32 col) -> double {
        const Vector3& p = vertexAt(row, col).pos;
        return ReflNearestColPointHeight(p.x, p.y, records, count) + kGroundLift;
    };
    for (uint32 col = 0; col < kColumns; ++col) {
        for (uint32 row = 0; row < rows; ++row) {
            if (!IsHeightHole(vertexAt(row, col).pos.z)) {
                continue;
            }
            uint32 end = row;
            while (end < rows && IsHeightHole(vertexAt(end, col).pos.z)) {
                ++end;
            }

            // Столбец пуст целиком (или почти) - высота каждой вершины берётся от ближайшей точки контакта
            if ((end == rows && row <= 1) || (row == 0 && end == rows - 1)) {
                for (uint32 i = 0; i < rows; ++i) {
                    vertexAt(i, col).pos.z = (float)nearestHeight(i, col);
                }
                break;
            }

            uint32 lo;
            uint32 hi;
            float zLo;
            float zHi;
            if (end != rows && row != 0) {
                // Дыра внутри столбца: линейно между соседями
                lo  = row - 1;
                hi  = end;
                zLo = vertexAt(lo, col).pos.z;
                zHi = vertexAt(hi, col).pos.z;
            } else {
                // Дыра у края: экстраполяция по двум (трём) известным вершинам за краем; при заметно
                // большем перепаде у ближней пары опора сдвигается на одну вершину дальше
                const int32 atStart = end != rows;
                const uint32 base   = atStart ? end : row - 1;
                const uint32 next   = atStart ? end + 1 : row - 2;
                float h0            = vertexAt(base, col).pos.z;
                float h1            = vertexAt(next, col).pos.z;
                if (IsHeightHole(h1)) {
                    h1 = (float)nearestHeight(next, col);
                }
                const int32 hasThird = atStart ? end < rows - 1 : row - 1 > 1;
                if (hasThird) {
                    const uint32 third = atStart ? end + 2 : row - 3;
                    double h2          = vertexAt(third, col).pos.z;
                    if (IsHeightHole(h2)) {
                        h2 = nearestHeight(third, col);
                    }
                    if (std::fabs((double)h0 - h1) > std::fabs(h2 - h1)) {
                        h0 = h1;
                        h1 = (float)h2;
                    }
                }
                if (atStart) {
                    lo  = 0;
                    hi  = end;
                    zHi = h0;
                    zLo = (float)(((double)h0 - h1) * (int32)end + h0);
                } else {
                    lo  = row - 1;
                    hi  = rows - 1;
                    zLo = h0;
                    zHi = (float)(((double)h0 - h1) * (int32)(hi - lo) + h0);
                }
            }

            if (lo >= hi) {
                return 0;
            }
            // Вершина hi тоже перезаписывается (при t = 1 даёт zHi)
            const double span = (double)(hi - lo);
            const double dz   = (double)zHi - zLo;
            for (uint32 i = lo; i <= hi; ++i) {
                vertexAt(i, col).pos.z = (float)((double)(i - lo) / span * dz + zLo);
            }
            row = hi;
        }
    }
    return 1;
}

// 0x57B260 - отказ: пустой запрос, больше 15 точек контакта или нет материала.
// Высота вершины - терраин в режиме заезда "trial", иначе плоскость ближайшей точки контакта
int ShadowStackItem::BuildShadowMesh(ColPoint* records, uint32 count, const Vector3* corners, uint32 rows, float extentZ, Material* material) {
    if (count == 0 || count > 15 || !material) {
        return 0;
    }
    mMaterial = material;
    mFlatMesh = 1;

    const ShadowFootprint fp = BuildFootprint(corners, extentZ);
    mVertexCount             = rows * kColumns;
    mIndexCount              = rows * 30 - 30;
    FillGrid(mVerts, fp, rows);

    for (uint32 n = 0; n < mVertexCount; ++n) {
        Vector3& pos = mVerts[n].pos;
        double height;
        if (gMenuHost->GetRaceType() == MenuHost::kRaceTrial) {
            height = gTerrain->SampleDetailHeight(pos.x, pos.y);
        } else {
            height = ReflNearestColPointHeight(pos.x, pos.y, records, count);
        }
        pos.z = (float)(height + kGroundLift);
    }
    return 1;
}
