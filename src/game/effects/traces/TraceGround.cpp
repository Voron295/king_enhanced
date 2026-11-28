#include "game/effects/traces/TraceGround.h"

#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/effects/traces/TraceManager.h"
#include "game/terrain/Terrain.h"
#include "math/Matrix.h"
#include "math/Plane.h"

#include <cmath>

// Порог вырожденности 2^-23 в двух типах: сэмплер формы сравнивает в double,
// тест треугольника - во float
static const double kPlaneZEpsilon = 1.1920928955078125e-07;
static const float kCrossEpsilon   = 1.1920928955078125e-07f;

// 0x4BE1F0 - три знаковых произведения, все обязаны быть <= eps. NaN проходит тест;
// принимается только одна намотка, поэтому грань с обратной намоткой XY-проекции не даёт
// попадания никогда; при вырождении проекции в отрезок проходят все треугольники веера
int PointInTriangle2D(float px, float py, const Vector3* tri) {
    const Vector3& p0 = tri[0];
    const Vector3& p1 = tri[1];
    const Vector3& p2 = tri[2];

    const float cross0 = (p1.y - p0.y) * (px - p0.x) - (py - p0.y) * (p1.x - p0.x);
    if (cross0 > kCrossEpsilon) {
        return 0;
    }

    const float e12x   = p2.x - p1.x;
    const float e12y   = p2.y - p1.y;
    const float cross1 = (px - p1.x) * e12y - (py - p1.y) * e12x;
    if (cross1 > kCrossEpsilon) {
        return 0;
    }

    const float cross2 = (px - p2.x) * (p0.y - p2.y) - (p0.x - p2.x) * (py - p2.y);
    if (cross2 > kCrossEpsilon) {
        return 0;
    }
    return 1;
}

// Высота точки на плоскости: -((n.x*x + n.y*y + d) / n.z)
static float PlaneHeightAt(const Plane& plane, float x, float y) {
    return -((plane.normal.x * x + plane.normal.y * y + plane.dist) / plane.normal.z);
}

// 0x4BE3D0 - тип 5 - плоскость целиком, тип 6 - веер треугольников грани
float TraceSampleGroundRef(float x, float y, const TraceGroundRef* ref) {
    if (ref->mShapeType == ShapeData::kShapePlane) {
        Plane plane = *static_cast<const Plane*>(ref->mShapeGeometry);
        ref->mMatrix.TransformPlane(plane);
        if (fabs((double)plane.normal.z) > kPlaneZEpsilon) {
            return PlaneHeightAt(plane, x, y);
        }
        return kTraceNoGround;
    }

    if (ref->mShapeType == ShapeData::kShapeFaces) {
        // mHitFaceId - индекс от единицы
        const ShapeFace* const face =
            static_cast<const ShapeFace*>(ref->mShapeGeometry) + (ref->mHitFaceId - 1);
        if (face->mPointCount < 3) {
            return kTraceNoGround;
        }

        const Matrix& m   = ref->mMatrix;
        const uint32 last = (uint32)face->mPointCount - 1;
        for (uint32 i = 1; i < last; ++i) {
            Vector3 tri[3];
            tri[0] = m.TransformPoint(face->mPoints[0]);
            tri[1] = m.TransformPoint(face->mPoints[i]);
            tri[2] = m.TransformPoint(face->mPoints[i + 1]);

            if (PointInTriangle2D(x, y, tri)) {
                Plane plane = face->mPlane;
                m.TransformPlane(plane);
                if (fabs((double)plane.normal.z) > kPlaneZEpsilon) {
                    return PlaneHeightAt(plane, x, y);
                }
            }
        }
    }

    return kTraceNoGround;
}

// Высота по терраину. Привязка типа 8 хранит в mShapeGeometry сам Terrain*
static float TraceSampleTerrain(const TraceGroundRef* ref, float x, float y) {
    return (float)static_cast<Terrain*>(ref->mShapeGeometry)->SampleDetailHeight(x, y);
}

// 0x4BE020 - при типе 6 у свежей привязки первой пробуется свежая (g1), при типе 5 -
// предыдущая (g0); если один тип - терраин, а другой плоскость, плоскость игнорируется.
// Если одна из привязок пустая, результат второй отдаётся без фолбэка. Живая привязка
// опрашивается ровно один раз
float TraceSampleGroundPair(float x, float y, const TraceGroundRef* g1, const TraceGroundRef* g0) {
    const int32 t1 = g1->mShapeType;
    const int32 t0 = g0->mShapeType;

    if (t1 != ShapeData::kShapeNone && t0 != ShapeData::kShapeNone) {
        if (t1 == ShapeData::kShapeTerrain) {
            if (t0 == ShapeData::kShapeFaces) {
                const float h = TraceSampleGroundRef(x, y, g0);
                if (TraceGroundHit(h)) {
                    return h;
                }
            }
            return TraceSampleTerrain(g1, x, y);
        }
        if (t0 == ShapeData::kShapeTerrain) {
            if (t1 == ShapeData::kShapeFaces) {
                const float h = TraceSampleGroundRef(x, y, g1);
                if (TraceGroundHit(h)) {
                    return h;
                }
            }
            return TraceSampleTerrain(g0, x, y);
        }
        if (t1 == ShapeData::kShapeFaces) {
            const float h = TraceSampleGroundRef(x, y, g1);
            if (TraceGroundHit(h)) {
                return h;
            }
            return TraceSampleGroundRef(x, y, g0);
        }
        // t1 == kShapePlane: первой пробуется предыдущая привязка
        const float h = TraceSampleGroundRef(x, y, g0);
        if (TraceGroundHit(h)) {
            return h;
        }
        return TraceSampleGroundRef(x, y, g1);
    }

    if (t1 == ShapeData::kShapeNone && t0 == ShapeData::kShapeNone) {
        return kTraceNoGround;
    }
    if (t1 != ShapeData::kShapeNone) {
        // t0 == kShapeNone: опрашивается только свежая привязка, фолбэка нет
        return t1 == ShapeData::kShapeTerrain ? TraceSampleTerrain(g1, x, y) : TraceSampleGroundRef(x, y, g1);
    }
    // t1 == kShapeNone, t0 != kShapeNone: опрашивается только предыдущая привязка
    return t0 == ShapeData::kShapeTerrain ? TraceSampleTerrain(g0, x, y) : TraceSampleGroundRef(x, y, g0);
}
