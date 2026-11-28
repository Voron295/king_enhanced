#include "game/effects/traces/TraceGroundRef.h"

#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"

// --- TraceGroundRef ---

// 0x4BD6A0
void TraceGroundRef::Clear() {
    mHitPoint      = Vector3();
    mHitNormal     = Vector3();
    mMatrix        = Matrix(); // единичная
    mShapeType     = ShapeData::kShapeNone;
    mHitFaceId     = 0;
    mShapeGeometry = nullptr;
    // mRoomBlock и mRoomModule не трогаются
}

// 0x4BD730 - при непригодном типе формы mHitFaceId и mShapeGeometry остаются
// от прошлого использования; читаются они только при пригодном mShapeType
void TraceGroundRef::SetFromContact(const ColPoint* contact) {
    mHitPoint  = Vector3();
    mHitNormal = Vector3();
    mMatrix    = Matrix();

    if (!contact) {
        return;
    }

    mHitPoint  = contact->mHitPoint;
    mHitNormal = contact->mHitNormal;

    const ShapeData* const shape = contact->mHitShapeData;
    const int32 type             = shape ? shape->mType : 0;
    if (shape && (type == ShapeData::kShapePlane || type == ShapeData::kShapeTerrain || type == ShapeData::kShapeFaces)) {
        mShapeType     = type;
        mHitFaceId     = contact->mHitFaceId;
        mShapeGeometry = shape->mData;
        mMatrix        = contact->mMatrix;
    } else {
        mShapeType = ShapeData::kShapeNone;
    }

    mRoomBlock = contact->mRoomBlock;
    if (mRoomBlock) {
        mRoomModule = mRoomBlock->mModule;
    }
}
