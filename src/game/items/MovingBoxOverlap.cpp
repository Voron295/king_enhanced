#include "game/items/MovingBox.h"

#include "core/GameClock.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleList.h"
#include "game/world/CollisionQuery.h"
#include "math/EngineAxes.h"
#include "math/dVector3.h"

#include <algorithm>
#include <cmath>

namespace {

// Выталкивание перекрывшихся оболочек бокс-бокс. Сдвигается только своё тело и без
// изменения скорости: импульс и подвеска не раскачиваются.
const float kOverlapSlop         = 0.01f; // м, допуск перекрытия - тот же зазор, что у контакта
const float kOverlapPushFraction = 0.25f; // доля глубины сверх допуска за кадр
const float kOverlapPushMaxSpeed = 1.5f;  // м/с, предел скорости сдвига
const float kOverlapShareMutual  = 0.5f;  // доля глубины, когда сосед выталкивается и сам
const float kOverlapShareFull    = 1.0f;
// Ось перекрытия круче этого по вертикали - опора сверху или снизу, её держит контакт
const float kOverlapMaxNormalZ = 0.5f;

// Точка внутри оболочки соседа даёт контакт, только если её ход внутрь плоскости заметен:
// косинус с нормалью меньше -kMinInwardCos и путь внутрь больше kMinInwardStep. Скольжение
// вдоль борта с дрожью подвески и остаток шага после вычета хода в соседа контакта не дают
const double kMinInwardCos  = 0.05;
const double kMinInwardStep = 1.0e-4; // м

const int32 kMaxHullPoints = 20;
const int32 kMaxHullPlanes = 20;

} // namespace

// 0x58D190
int32 MovingBox::NextColPlaneBody(ColPlane* out) {
    const int32 i = mColPlaneCursor;
    if (i >= mColPlaneCount) {
        mColPlaneCursor = 0;
        return 0;
    }
    *out            = mColPlanesBody[i];
    mColPlaneCursor = i + 1;
    return mColPlaneCursor;
}

// 0x592960
int32 MovingBox::OverlapWithItem(MovingItem* a, const Matrix* aPose, const Matrix* aInv, MovingItem* b, float* depth) {
    if (a == nullptr || b == nullptr) {
        return 0;
    }
    const Matrix bPose = b->GetPosMatrix();
    const Matrix bInv  = b->GetPoseInverse();
    return OverlapByShape(a, aPose, aInv, b, &bPose, &bInv, depth);
}

// 0x592870
int32 MovingBox::OverlapByShape(MovingItem* a, const Matrix* aPose, const Matrix* aInv, MovingItem* b, const Matrix* bPose, const Matrix* bInv, float* depth) {
    if (a == nullptr || b == nullptr) {
        return 0;
    }
    const int32 shapeA = a->mShapeKind;
    const int32 shapeB = b->mShapeKind;
    if (shapeA == kShapeBox && shapeB == kShapeBox) {
        return OverlapBoxBox(static_cast<MovingBox*>(a), aPose, aInv, static_cast<MovingBox*>(b), bPose, bInv, depth);
    }
    if (shapeA == kShapeBall && shapeB == kShapeBall) {
        return OverlapSphereSphere(a, aPose, aInv, b, bPose, bInv, depth);
    }
    if (shapeA == kShapeBox && shapeB == kShapeBall) {
        return OverlapBoxSphere(static_cast<MovingBox*>(a), aPose, aInv, b, bPose, bInv, depth);
    }
    if (shapeB == kShapeBox && shapeA == kShapeBall) {
        return OverlapBoxSphere(static_cast<MovingBox*>(b), bPose, bInv, a, aPose, aInv, depth);
    }
    return 0;
}

// 0x591BD0. Две симметричные фазы: точки a против плоскостей b, затем точки b
// против плоскостей a. Внутри фазы - все точки бокса, затем его центр.
int32 MovingBox::OverlapBoxBox(MovingBox* a, const Matrix* aPose, const Matrix* aInv, MovingBox* b, const Matrix* bPose, const Matrix* bInv, float* depth) {
    *depth = 0.0f;

    const Vector3 aCenter = aPose->TransformPoint(a->mBoxCenter);
    const Vector3 bCenter = bPose->TransformPoint(b->mBoxCenter);
    const double distSq   = (aCenter - bCenter).LengthSq();

    const double reach = (double)a->mBoxRadius + b->mBoxRadius;
    float bestOutside  = (float)reach;
    if (distSq > reach * reach) {
        return 0;
    }
    const double core = (double)a->mBoxHalfLenA + b->mBoxHalfLenA;
    *depth            = -a->mBoxHalfLenA;
    if (!(distSq >= core * core)) {
        return 1;
    }

    Vector3 p {};
    Vector3 q {};
    ColPlane plane;
    plane.Reset();
    int32 result = 0;

    // Фаза a -> b. Итерация, на которой точки кончились, ещё раз прогоняет плоскости по
    // последней (несменённой) точке.
    int32 pointPhase = 1;
    int32 more       = 1;
    do {
        if (more) {
            more = a->NextBoxPointColPoint_(&p);
            q    = bInv->TransformPoint(aPose->TransformPoint(p));
        } else {
            pointPhase = 0;
            q          = bInv->TransformPoint(aCenter);
        }
        int32 inside    = 1;
        float deepestIn = 0.0f;
        while (b->NextColPlaneBody(&plane)) {
            const Vector3 diff = q - plane.mPoint;
            const float dot    = diff.Dot(plane.mNormal);
            if (pointPhase) {
                if (dot > 0.0f) {
                    inside = 0;
                    if (!(deepestIn >= dot)) {
                        deepestIn = dot;
                    }
                } else if (!(*depth >= dot)) {
                    *depth = dot;
                }
            } else {
                if (dot > 0.0f) {
                    inside = 0;
                } else if (!(*depth >= dot)) {
                    *depth = (float)((double)dot - a->mBoxHalfLenA);
                }
            }
        }
        if (pointPhase && !(deepestIn >= bestOutside)) {
            bestOutside = deepestIn;
        }
        if (inside) {
            result = 1;
        }
    } while (pointPhase);

    if (result) {
        return result;
    }

    // Фаза b -> a.
    *depth     = -b->mBoxHalfLenA;
    pointPhase = 1;
    more       = 1;
    do {
        if (more) {
            more = b->NextBoxPointColPoint_(&p);
            q    = aInv->TransformPoint(bPose->TransformPoint(p));
        } else {
            pointPhase = 0;
            q          = aInv->TransformPoint(bCenter);
        }
        int32 inside    = 1;
        float deepestIn = 0.0f;
        while (a->NextColPlaneBody(&plane)) {
            const Vector3 diff = q - plane.mPoint;
            const float dot    = diff.Dot(plane.mNormal);
            if (pointPhase) {
                if (dot > 0.0f) {
                    inside = 0;
                    if (!(deepestIn >= dot)) {
                        deepestIn = dot;
                    }
                } else if (!(*depth >= dot)) {
                    *depth = dot;
                }
            } else {
                if (dot > 0.0f) {
                    inside = 0;
                } else if (!(*depth >= dot)) {
                    *depth = (float)((double)dot - b->mBoxHalfLenA);
                }
            }
        }
        if (pointPhase && !(deepestIn >= bestOutside)) {
            bestOutside = deepestIn;
        }
        if (inside) {
            result = 1;
        }
    } while (pointPhase);

    if (!result) {
        *depth = bestOutside;
    }
    return result;
}

// 0x5922F0
int32 MovingBox::OverlapSphereSphere(MovingItem* a, const Matrix* aPose, const Matrix* /*aInv*/, MovingItem* b, const Matrix* bPose, const Matrix* /*bInv*/, float* /*depth*/) {
    const Vector3 aCenter = aPose->TransformPoint(a->mBoxCenter);
    const Vector3 bCenter = bPose->TransformPoint(b->mBoxCenter);
    const double distSq   = (aCenter - bCenter).LengthSq();

    const double reach = (double)a->mBoxRadius + b->mBoxRadius;
    if (distSq > reach * reach) {
        return 0;
    }
    const double core = (double)a->mBoxHalfLenA + b->mBoxHalfLenA;
    return !(distSq >= core * core) ? 1 : 0;
}

// 0x592470
int32 MovingBox::OverlapBoxSphere(MovingBox* box, const Matrix* boxPose, const Matrix* boxInv, MovingItem* sphere, const Matrix* spherePose, const Matrix* /*sphereInv*/, float* depth) {
    *depth = 0.0f;

    const Vector3 sphereCenter = spherePose->TransformPoint(sphere->mBoxCenter);
    const Vector3 boxCenter    = boxPose->TransformPoint(box->mBoxCenter);
    const double distSq        = (boxCenter - sphereCenter).LengthSq();

    const double reach = (double)box->mBoxRadius + sphere->mBoxRadius;
    if (distSq > reach * reach) {
        return 0;
    }
    const double core = (double)sphere->mBoxHalfLenA + box->mBoxHalfLenA;
    if (!(distSq >= core * core)) {
        *depth = -box->mBoxHalfLenA;
        return 1;
    }

    const float radius   = sphere->mBoxHalfLenA;
    const float radiusSq = radius * radius;

    // Точки бокса обходятся все до конца - курсор должен сброситься.
    int32 result = 0;
    Vector3 p {};
    if (box->NextBoxPointColPoint_(&p)) {
        do {
            const Vector3 d = boxPose->TransformPoint(p) - sphereCenter;
            if (!(d.DotD(d) >= radiusSq)) {
                result = 1;
            }
        } while (box->NextBoxPointColPoint_(&p));
        if (result) {
            return result;
        }
    }

    ColPlane plane;
    plane.Reset();
    const Vector3 local = boxInv->TransformPoint(sphereCenter);
    int32 inside        = 1;
    while (box->NextColPlaneBody(&plane)) {
        const Vector3 diff = local - plane.mPoint;
        if (!(radius >= diff.DotD(plane.mNormal))) {
            inside = 0;
        }
    }
    return inside ? 1 : result;
}

// 0x592270
int32 MovingBox::OverlapBoxesAtPose(MovingBox* a, MovingBox* b, float* depth) {
    const Matrix aPose = a->GetPosMatrix();
    const Matrix bPose = b->GetPosMatrix();
    const Matrix aInv  = a->GetPoseInverse();
    const Matrix bInv  = b->GetPoseInverse();
    return OverlapBoxBox(a, &aPose, &aInv, b, &bPose, &bInv, depth);
}

// 0x58D1F0
int32 MovingBox::GetColPlaneBody(ColPlane* out, int32 index) {
    if (index >= mColPlaneCount || index < 0) {
        return 0;
    }
    *out = mColPlanesBody[index];
    return 1;
}

// 0x589E50. z концов не учитывается. Верхний порог Y - double, три остальных
// порога роняются во float.
int32 MovingBox::SegmentNearBoxXY(const Vector3* from, const Vector3* to) {
    const Matrix inv        = GetPoseInverse();
    const Vector3 fromLocal = inv.TransformPoint(*from);
    const Vector3 toLocal   = inv.TransformPoint(*to);
    const double maxY       = static_cast<double>(mBoxMaxY) + 0.01;
    const float minY        = static_cast<float>(mBoxMinY - 0.01);
    const float minX        = static_cast<float>(mBoxMinX - 0.01);
    const float maxX        = static_cast<float>(mBoxMaxX + 0.01);

    if (fromLocal.y > maxY && toLocal.y > maxY) {
        return 0;
    }
    if (!(fromLocal.y >= minY) && !(toLocal.y >= minY)) {
        return 0;
    }
    if (!(fromLocal.x >= minX) && !(toLocal.x >= minX)) {
        return 0;
    }
    if (fromLocal.x > maxX && toLocal.x > maxX) {
        return 0;
    }
    return 1;
}

// 0x591AF0. Плоскости оболочки сдвинуты наружу на eps. Отрезок, начатый снаружи,
// входит через последнюю пересечённую плоскость - её нормаль и берётся. Начатый внутри
// засчитывается, только если заметно уходит внутрь через одну из ближайших плоскостей
// (не дальше 2 * eps от самой ближней); из них берётся та, внутрь которой ход больше.
// Одна самая ближняя плоскость не годится: у одинаковых машин крайние точки корпуса
// лежат на ребре "бок - дно" оболочки соседа, дно оказывается чуть ближе бока, нормаль
// становится вертикальной, и боковое сближение не гасится.
int32 MovingBox::CheckSegmentInBox(const Vector3* from, const Vector3* to, MovingBox* box, ColPoint* col, float eps) {
    const Matrix inv       = box->GetPoseInverse();
    const Vector3 a        = inv.TransformPoint(*from);
    const Vector3 b        = inv.TransformPoint(*to);
    const dVector3 seg     = dVector3(b) - dVector3(a);
    const int32 planeCount = std::min(box->mColPlaneCount, kMaxHullPlanes);

    double fromDist[kMaxHullPlanes];
    double along[kMaxHullPlanes];
    bool fromInside    = true;
    bool toInside      = true;
    int32 enterIdx     = -1;
    double enterT      = 0.0;
    int32 nearestIdx   = -1;
    double nearestDist = 0.0;

    for (int32 i = 0; i < planeCount; ++i) {
        const ColPlane& pl = box->mColPlanesBody[i];
        const dVector3 n(pl.mNormal);
        const dVector3 p(pl.mPoint);
        const double da = (dVector3(a) - p).Dot(n) - eps;
        const double db = (dVector3(b) - p).Dot(n) - eps;
        fromDist[i]     = da;
        along[i]        = seg.Dot(n);
        if (db > 0.0) {
            toInside = false;
        }
        if (da > 0.0) {
            fromInside = false;
            if (!(db > 0.0)) {
                const double t = da / (da - db);
                if (enterIdx < 0 || t > enterT) {
                    enterIdx = i;
                    enterT   = t;
                }
            }
        } else if (nearestIdx < 0 || da > nearestDist) {
            nearestIdx  = i;
            nearestDist = da;
        }
    }

    int32 planeIdx = -1;
    Vector3 hitLocal;
    if (fromInside) {
        const double inwardMin = -std::max(kMinInwardCos * seg.Length(), kMinInwardStep);
        for (int32 i = 0; i < planeCount; ++i) {
            if (fromDist[i] > nearestDist - 2.0 * eps && along[i] < inwardMin && (planeIdx < 0 || along[i] < along[planeIdx])) {
                planeIdx = i;
            }
        }
        if (planeIdx < 0) {
            return 0;
        }
        hitLocal = a;
    } else {
        if (!toInside || enterIdx < 0) {
            return 0;
        }
        planeIdx = enterIdx;
        hitLocal = a + (b - a) * static_cast<float>(enterT);
    }

    const Matrix pose    = box->GetPosMatrix();
    col->mHitPoint       = fromInside ? *from : pose.TransformPoint(hitLocal);
    col->mHitNormal      = pose.TransformDir(box->mColPlanesBody[planeIdx].mNormal);
    col->mHitOwner       = box;
    col->mHitShapeParams = nullptr;
    col->mHitShapeData   = nullptr;
    col->mMatrix         = inv;
    return 1;
}

namespace {

// Наименьшая глубина перекрытия выпуклых оболочек по нормалям граней обеих; normal -
// направление сдвига self. Осей из пар рёбер нет, поэтому при касании рёбрами наискось
// глубина завышается; false - оболочки разделены.
bool FindHullPenetration(MovingBox* self, const Matrix& selfPose, MovingBox* other, const Matrix& otherPose, float* depth, Vector3* normal) {
    Vector3 selfPts[kMaxHullPoints];
    Vector3 otherPts[kMaxHullPoints];
    const int32 selfCount  = std::min(self->mColPointCount, kMaxHullPoints);
    const int32 otherCount = std::min(other->mColPointCount, kMaxHullPoints);
    for (int32 i = 0; i < selfCount; ++i) {
        selfPts[i] = selfPose.TransformPoint(self->mColPoints[i]);
    }
    for (int32 i = 0; i < otherCount; ++i) {
        otherPts[i] = otherPose.TransformPoint(other->mColPoints[i]);
    }

    bool found           = false;
    double best          = 0.0;
    const auto testFaces = [&](MovingBox* owner, const Matrix& ownerPose, const Vector3* pts, int32 count, float sign) {
        for (int32 i = 0; i < owner->mColPlaneCount; ++i) {
            const ColPlane& pl     = owner->mColPlanesBody[i];
            const Vector3 n        = ownerPose.TransformDir(pl.mNormal);
            const Vector3 planePos = ownerPose.TransformPoint(pl.mPoint);
            double minDist         = 0.0;
            for (int32 k = 0; k < count; ++k) {
                const double d = (pts[k] - planePos).DotD(n);
                if (k == 0 || d < minDist) {
                    minDist = d;
                }
            }
            const double pen = -minDist;
            if (!(pen > 0.0)) {
                return false;
            }
            if (!found || pen < best) {
                found   = true;
                best    = pen;
                *normal = n * sign;
            }
        }
        return true;
    };
    if (!testFaces(other, otherPose, selfPts, selfCount, 1.0f) || !testFaces(self, selfPose, otherPts, otherCount, -1.0f)) {
        return false;
    }
    *depth = static_cast<float>(best);
    return found;
}

} // namespace

bool MovingBox::CanShiftOutOfOverlap() {
    return mIsGuest == 0 && mHitchPartner == nullptr && mShapeKind == kShapeBox && mBoxCollisionDetail == kBoxDetailBox &&
           mBoxKind != kBoxKindTree && mColPlaneCount > 0 && mColPointCount > 0;
}

bool MovingBox::ShiftsOutOfOverlapItself() {
    if (mIsAwake == 0 || !CanShiftOutOfOverlap()) {
        return false;
    }
    Vehicle* const vehicle = VehicleFromContactItem(this);
    return vehicle == nullptr || vehicle->IsAtRest() == 0;
}

bool MovingBox::OverlapShiftHitsWorld(const Matrix& pose, const Vector3& delta) {
    BlockContainer* const root = static_cast<BlockContainer*>(mBlockA);
    if (root == nullptr) {
        return true;
    }
    // Отрезок продлён на допуск: после сдвига точка не должна лечь вплотную к стене
    const Vector3 reach = delta + delta.Normalized() * kOverlapSlop;
    for (int32 i = 0; i < mColPointCount && i < kMaxHullPoints; ++i) {
        const Vector3 top    = pose.TransformPoint(mColPoints[i]);
        const Vector3 bottom = top + reach;
        BlockContainer* room = ResolveRoomForBoxSegment(root, &pose.pos, &top);
        if (room == nullptr) {
            room = root;
        }
        ColPoint q;
        if ((ProbeSceneSegment(room, &top, &bottom, &q) & kColHit) != 0) {
            return true;
        }
        Vector3 hitPoint;
        Vector3 hitNormal;
        if (ProbeObjSegmentHit(room, &top, &bottom, &hitPoint, &hitNormal) != 0) {
            return true;
        }
    }
    return false;
}

void MovingBox::ShiftOutOfNeighbourOverlap() {
    mOverlapShifted = false;
    if (!CanShiftOutOfOverlap()) {
        return;
    }

    Matrix pose          = mPosMatrixA;
    const float maxShift = static_cast<float>(kOverlapPushMaxSpeed * GetClampedFrameDt());
    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const item = mNeighbours[i];
        if (item == nullptr) {
            break;
        }
        if (item->mShapeKind != kShapeBox) {
            continue;
        }
        MovingBox* const nb = static_cast<MovingBox*>(item);
        if (nb->mBoxCollisionDetail != kBoxDetailBox || nb->mBoxKind == kBoxKindTree || nb->mColPlaneCount == 0 || nb->mColPointCount == 0) {
            continue;
        }
        const Matrix nbPose  = nb->GetPosMatrix();
        const Vector3 apart  = pose.TransformPoint(mBoxCenter) - nbPose.TransformPoint(nb->mBoxCenter);
        const double reachSq = (static_cast<double>(mBoxRadius) + nb->mBoxRadius) * (static_cast<double>(mBoxRadius) + nb->mBoxRadius);
        if (apart.LengthSq() > reachSq) {
            continue;
        }

        float depth = 0.0f;
        Vector3 normal;
        if (!FindHullPenetration(this, pose, nb, nbPose, &depth, &normal)) {
            continue;
        }
        if (!(depth > kOverlapSlop) || std::fabs(normal.DotD(gWorldUp)) > kOverlapMaxNormalZ) {
            continue;
        }
        const Vector3 flat = (normal - gWorldUp * static_cast<float>(normal.DotD(gWorldUp))).Normalized();
        const float share  = nb->ShiftsOutOfOverlapItself() ? kOverlapShareMutual : kOverlapShareFull;
        pose.pos += flat * ((depth - kOverlapSlop) * kOverlapPushFraction * share);
    }

    Vector3 delta     = pose.pos - mPosMatrixA.pos;
    const double size = delta.Length();
    if (!(size > 0.0)) {
        return;
    }
    if (size > maxShift) {
        delta *= static_cast<float>(maxShift / size);
    }
    if (OverlapShiftHitsWorld(mPosMatrixA, delta)) {
        return;
    }
    mPosMatrixA.pos += delta;
    mPosMatrixInv   = mPosMatrixA.GetInverse();
    mOverlapShifted = true;
}
