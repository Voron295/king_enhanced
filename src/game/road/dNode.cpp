#include "game/road/dNode.h"

#include "core/StringHelpers.h"
#include "game/road/NodeEvent.h" // ~dNode сносит событие узла
#include "game/road/Road.h"      // CompareObjectName

// 0x470B40
dNode::dNode(const char* name) {
    AssignCString(mName, name);
    mFlags = 0;
    // mList14/mList20 обнулены member-ctor'ами std::vector.
    mPos.x          = 0.0;
    mPos.y          = 0.0;
    mPos.z          = 0.0;
    mBasisRight.x   = 1.0;
    mBasisRight.y   = 0.0;
    mBasisRight.z   = 0.0;
    mBasisTop.x     = 0.0;
    mBasisTop.y     = 1.0;
    mBasisTop.z     = 0.0;
    mBasisAt.x      = 0.0;
    mBasisAt.y      = 0.0;
    mBasisAt.z      = 1.0;
    mBasisPos.x     = 0.0;
    mBasisPos.y     = 0.0;
    mBasisPos.z     = 0.0;
    mTownIndex      = -1;
    mParkingId      = -1;
    mDataId         = -1;
    mDataInternalId = -1;
    mRoom           = 0;
    mModule         = 0;
    mNodeEvent      = 0;
    mRouteTables[0] = 0;
    mRouteTables[1] = 0;
}

// 0x470C70. Таблицы маршрутов mRouteTables не освобождаются: утечка.
dNode::~dNode() {
    delete mNodeEvent;
}

// 0x407470. У this читается только начало mName: предикат общий с объектами
// другого типа.
int dNode::CompareNames(const dNode* other) const {
    return CompareObjectName(other->mName, mName.data());
}
