#include "game/effects/drops/DropZoneTraceList.h"

#include "core/KingRand.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectRandom.h"
#include "game/effects/drops/DropZoneInternal.h"
#include "game/marine/MarineNode.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/terrain/Terrain.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/CollisionQuery.h"
#include "game/world/Room.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/dVector3.h"

#include <cmath>

namespace {

// Втрое более узкий разлёт для форм 5 и 8: ровно 5/32767
const float kFaceJitterScale = 5.0f / 32767.0f;

// Дистанция, дальше которой запись кольца считается протухшей
const float kMaxSampleDist = 100.0f;

} // namespace

// --- Кольцо привязок к земле ---

// 0x4C17C0 / 0x4C1E70 / 0x4C1900
DropZoneTraceList::DropZoneTraceList() = default;

// 0x4C1390 - три гейта, затем четыре независимых if по типу формы. Возврат после
// гейтов всегда 1: если ни одна ветка не сработала, выходные векторы остаются нетронутыми
int DropZoneTraceList::Sample(int32 idx, Vector3* outPos, Vector3* outNormal) {
    TraceGroundRef& ref = mZones[idx];

    // Гейт 1: запись ещё не заполнялась
    if (!ref.mRoomBlock) {
        return 0;
    }
    // Гейт 2: запись из другого модуля, чем встроенный блок машины игрока
    if (ref.mRoomModule != gViewerInstance->mAttachedVehicle->GetEmbeddedBlock()->mModule) {
        return 0;
    }
    // Гейт 3: дальше 100 метров от камеры; NaN не проходит, запись остаётся живой
    const Vector3 toCamera = (dVector3(ref.mHitPoint) - gTheGamePtr->mViewPos).ToVector3();
    if (toCamera.Length() >= kMaxSampleDist) {
        return 0;
    }

    // --- Форма 5: плоскость. Точка = попадание + разлёт по двум касательным
    if (ref.mShapeType == ShapeData::kShapePlane) {
        const float u  = static_cast<float>(static_cast<double>(VisualRand()) * kFaceJitterScale);
        const double v = static_cast<double>(VisualRand()) * kFaceJitterScale;

        // A = v * cross(gWorldFront, n), B = u * cross(gWorldRight, n)
        const Vector3& n    = ref.mHitNormal;
        const Vector3 axisA = Vector3 {n.z, 0.0f, -n.x} * static_cast<float>(v);
        const Vector3 axisB = Vector3 {0.0f, -n.z, n.y} * u;
        *outPos             = (ref.mHitPoint + axisB) + axisA;

        *outNormal = ref.mHitNormal;
    }

    // --- Форма 6: веер граней ShapeFace. Случайный треугольник веера
    if (ref.mShapeType == ShapeData::kShapeFaces) {
        *outNormal = ref.mHitNormal;

        // mHitFaceId - индекс грани от единицы
        const ShapeFace& face =
            static_cast<const ShapeFace*>(ref.mShapeGeometry)[ref.mHitFaceId - 1];

        if (face.mPointCount < 3u) {
            *outPos = ref.mHitPoint;
        } else {
            // Диапазон 1..count-3: последний треугольник веера не выбирается никогда
            const int32 i = static_cast<int32>(
                static_cast<double>(VisualRand()) * static_cast<double>(face.mPointCount - 3) * kKingRandScale + 1.0);

            const Matrix& m   = ref.mMatrix;
            const Vector3& pt = face.mPoints[i + 1];

            const Vector3 c = m.TransformPoint(pt);
            const Vector3 b = m.TransformPoint(face.mPoints[i]);
            const Vector3 a = m.TransformPoint(face.mPoints[0]);

            *outPos = RandomPointInTriangle(&a, &b, &c);
        }
    }

    // --- Форма 8: терраин. XY с разлётом, Z - из детального хайтмапа
    if (ref.mShapeType == ShapeData::kShapeTerrain) {
        outPos->x     = static_cast<float>(static_cast<double>(VisualRand()) * kFaceJitterScale + ref.mHitPoint.x);
        const float x = outPos->x;
        const float y = static_cast<float>(static_cast<double>(VisualRand()) * kFaceJitterScale + ref.mHitPoint.y);
        outPos->y     = y;
        outPos->z     = static_cast<float>(
            static_cast<Terrain*>(ref.mShapeGeometry)->SampleDetailHeight(x, y));

        // Литерал (0, 0, 1), не gWorldUp
        outNormal->x = 0.0f;
        outNormal->y = 0.0f;
        outNormal->z = 1.0f;
    }

    // --- Формы без разлёта: точка попадания как есть
    if (!ref.mShapeType) {
        *outPos    = ref.mHitPoint;
        *outNormal = ref.mHitNormal;
    }

    return 1;
}

// Запись собирается во временном TraceGroundRef и копируется целиком: поля,
// которых SetFromContact не касается, приходят обнулёнными
void DropZoneTraceList::StoreContact(const ColPoint& contact, BlockRoom* room) {
    const uint32 idx = static_cast<uint32>(mCount) % 50u;

    TraceGroundRef ref;
    ref.SetFromContact(&contact);
    mZones[idx] = ref;

    if (!mZones[idx].mRoomBlock) {
        mZones[idx].mRoomBlock = room;
    }
    if (!mZones[idx].mRoomModule) {
        mZones[idx].mRoomModule = mZones[idx].mRoomBlock->mModule;
    }
    ++mCount;
}
