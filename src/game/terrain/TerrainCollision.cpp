#include "Terrain.h"

#include "TerrainRoam.h"
#include "TerrainSurface.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"

#include <math.h>

// Смещения проб высоты вокруг середины отрезка
static const Vector3 kProbeOffsetX = {0.1f, 0.0f, 0.0f};
static const Vector3 kProbeOffsetY = {0.0f, 0.1f, 0.0f};

// 0x615730
int Terrain::CollideSphereSegment(const Vector3* p0, const Vector3* p1, float radius, Vector3* outPoint, Vector3* outNormal) {
    const Vector3 a           = *p0;
    const Vector3 b           = *p1;
    TerrainSurface* const srf = mMesh->mSurface;

    Vector3 mid       = (a + b) * 0.5f;
    const float hA    = static_cast<float>(srf->SampleHeightAt(&a));
    mid.z             = static_cast<float>((srf->SampleHeightAt(&b) + hA) * 0.5f);
    Vector3 probeXNeg = mid - kProbeOffsetX;
    Vector3 probeYPos = mid + kProbeOffsetY;
    Vector3 probeXPos = mid + kProbeOffsetX;
    Vector3 probeYNeg = mid - kProbeOffsetY;
    probeXNeg.z       = static_cast<float>(srf->SampleHeightAt(&probeXNeg));
    probeYPos.z       = static_cast<float>(srf->SampleHeightAt(&probeYPos));
    probeXPos.z       = static_cast<float>(srf->SampleHeightAt(&probeXPos));
    probeYNeg.z       = static_cast<float>(srf->SampleHeightAt(&probeYNeg));

    const Vector3 alongX = probeXNeg - probeXPos;
    const Vector3 alongY = probeYPos - probeYNeg;
    const Vector3 cross  = alongY.Cross(alongX);
    const Vector3 normal = cross / static_cast<float>(cross.Length());

    const double planeD = -normal.DotD(mid);
    const float distA   = static_cast<float>(normal.DotD(a) + planeD);
    const float distB   = static_cast<float>(normal.DotD(b) + planeD);

    if (!(distA >= -0.0001)) {
        return 0;
    }
    const double reach = radius + 0.0001;
    if (!(fabs(distA) > reach)) {
        *outPoint  = a;
        *outNormal = normal;
        *outPoint  = *outPoint - *outNormal * radius;
        return 1;
    }
    if (!(distA > reach)) {
        return 0;
    }
    if (!(radius - 0.0001 > distB)) {
        return 0;
    }

    const double tRaw = ((double)distA - radius) / ((double)distA - distB);
    float t           = static_cast<float>(tRaw);
    if (tRaw > 1.0) {
        t = 1.0f;
    } else if (!(t >= 0.0f)) {
        t = 0.0f;
    }
    *outPoint  = a * (1.0f - t) + b * t;
    *outNormal = normal;
    *outPoint  = *outPoint - *outNormal * radius;
    return 1;
}

// 0x6164B0. Счётчик шагов беззнаковый; x/y точки шага роняются во float до
// сложения со стартом, z - нет
int Terrain::SweepSphere(const Vector3* start, const Vector3* end, float radius, Vector3* outPoint, Vector3* outNormal) {
    const Vector3 delta    = *end - *start;
    const uint32 stepCount = static_cast<uint32>(static_cast<int64>(delta.Length() / 5.0f));
    const Vector3 step     = delta.Normalized() * 5.0f;

    auto stepPoint = [&](uint32 k) {
        const double kd = k;
        Vector3 p;
        p.x = static_cast<float>(step.x * kd) + start->x;
        p.y = static_cast<float>(step.y * kd) + start->y;
        p.z = static_cast<float>(step.z * kd + start->z);
        return p;
    };

    Vector3 to = *start;
    for (uint32 i = 0; i < stepCount; ++i) {
        const Vector3 from = stepPoint(i);
        to                 = stepPoint(i + 1);
        if (CollideSphereSegment(&from, &to, radius, outPoint, outNormal)) {
            return 1;
        }
    }
    return CollideSphereSegment(&to, end, radius, outPoint, outNormal) != 0 ? 1 : 0;
}

// 0x5694E0. Статики не освобождаются: mValues всегда 0, у формы типа 8 нет данных во владении
int CollisionOfTerrainCB(void* /*resource*/, ColPoint* point) {
    if (!gTerrain->SweepSphere(&point->mSegStart, &point->mSegEnd, point->mRadius, &point->mHitPoint, &point->mHitNormal)) {
        return 0;
    }
    static ShapeParams sParams;
    sParams.mFlags         = 1;
    sParams.mParam         = 10;
    sParams.mValueCount    = 0;
    sParams.mValues        = nullptr;
    point->mHitShapeParams = &sParams;

    static ShapeData sShape;
    sShape.mType         = ShapeData::kShapeTerrain;
    sShape.mData         = gTerrain;
    point->mHitShapeData = &sShape;
    return 1;
}
