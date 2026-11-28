#pragma once
#include "core/common.h"
#include "math/Matrix.h"

#include <stddef.h>

// Запись "trash box" - тела прицепов и грузов из секций [TECH%02d] .tch.
// Плоскости столкновения считает внешняя qhdll.dll.
struct TechDataAdd {
    char mNodeName[0x23];         // 0x000 - имя узла (tech "node", иначе "AnmObj02%02d")
    char mClassName[0x25];        // 0x023 - "Class_trash_box%02d"
    Matrix mMatrix;               // 0x048 - Identity + pos = tech "CenterMassInB3D"
    Matrix mMatrixInv;            // 0x078 - обратная к mMatrix
    Vector3 mInertia;             // 0x0A8 - тензор инерции (tech "I" либо m*(a^2+b^2)/12)
    Vector3 mCollisionCenter;     // 0x0B4 - tech "CollisionCenter"
    float mMass;                  // 0x0C0 - tech "mass"
    float mCollisionRadius;       // 0x0C4 - tech "CollisionRadius"
    float mRubberCollisionCoeff;  // 0x0C8 - tech "rubber_collision_coeff" (вне [0,1] -> 0.2)
    Vector3 mCornerMark[20];      // 0x0CC - tech "Corner_Mark_1".."_20"
    Vector3 mBodySize;            // 0x1BC - габариты AABB (max - min)
    Vector3 mBoundMax;            // 0x1C8
    Vector3 mBoundMin;            // 0x1D4
    int mCornerMarkCount;         // 0x1E0 - число заданных Corner_Mark
    int mShadowQuadCount;         // 0x1E4 - всегда 4
    Vector3 mShadowQuad[4];       // 0x1E8 - квад тени в плоскости XY (z всегда 0)
    float mCollisionPlane[20][4]; // 0x218 - плоскости от qhdll.dll (tech "CollisionPlane0".."19", шаг 0x10)
    int mCollisionPlaneCount;     // 0x358
    float mMaxCornerDist;         // 0x35C - макс. расстояние точки от mCollisionCenter
    float mMinPlaneDist;          // 0x360 - мин. расстояние плоскости от mCollisionCenter
    int mTextureBytes;            // 0x364 - tech "texture_Bytes"
    // Значения mCircularShadow - ось круглой тени
    enum : int32 {
        kCircularShadowOff = 0,
        kCircularShadowX   = 1,
        kCircularShadowY   = 2,
        kCircularShadowZ   = 3,
    };
    int mCircularShadow; // 0x368 - tech "circular_shadow"
};

VALIDATE_SIZE(TechDataAdd, 0x36C);

static_assert(offsetof(TechDataAdd, mMatrix) == 0x48, "TechDataAdd::mMatrix");
static_assert(offsetof(TechDataAdd, mCornerMark) == 0xCC, "TechDataAdd::mCornerMark");
static_assert(offsetof(TechDataAdd, mCollisionPlane) == 0x218, "TechDataAdd::mCollisionPlane");
