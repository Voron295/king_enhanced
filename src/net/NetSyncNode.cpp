#include "NetSyncNode.h"

#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/items/NetItem.h"
#include "math/Matrix.h"

// 0x5C2F10 - голова-часовой. mPrev/mNext зануляет ctor базы.
NetSyncNode::NetSyncNode()
    : mId(-1), mKind(-1), mTarget(nullptr) {
}

NetSyncNode::NetSyncNode(int32 id, int32 kind, void* target)
    : mId(id), mKind(kind), mTarget(target) {
}

NetSyncNode::NetSyncNode(int32 id, void* target, uint32 size)
    : mId(id), mKind(kKindData), mTarget(target), mSize(size) {
}

NetSyncNode::NetSyncNode(int32 id, void* target, NetSyncCallback callback, uint32 size)
    : mId(id), mKind(kKindCallback), mTarget(target), mSize(size), mCallback(callback) {
}

// 0x5C3690 - применить srcSize байт из src к цели записи.
// Неизвестный род и индекс переключателя вне границ возвращают 1 без записи;
// род 6 копирует min(mSize, srcSize) без знака
int NetSyncNode::Deliver(const void* src, uint32 srcSize) {
    if (!mTarget) {
        return 0;
    }
    if (!src) {
        return 0;
    }

    if (mKind == kKindSpace) {
        reinterpret_cast<BlockSpace*>(mTarget)->MultiplyMatrix(
            reinterpret_cast<Matrix*>(const_cast<void*>(src)), BlockSpace::kMatrixSet);
        return 1;
    }

    if (mKind == kKindSwitch) {
        BlockRef* const target = static_cast<BlockRef*>(mTarget);
        const int32 value      = *reinterpret_cast<const int32*>(src);
        const int32 limit      = target->GetSubBlocksCount();
        if (value < limit && value >= 0) {
            target->mActiveList = value;
        }
        return 1;
    }

    if (mKind == kKindInt) {
        *reinterpret_cast<int32*>(mTarget) = *reinterpret_cast<const int32*>(src);
        return 1;
    }

    if (mKind == kKindDouble) {
        *reinterpret_cast<double*>(mTarget) = *reinterpret_cast<const double*>(src);
        return 1;
    }

    if (mKind == kKindItem) {
        static_cast<NetItem*>(mTarget)->CreateNode(0);
        mTarget = nullptr;
        return 1;
    }

    if (mKind == kKindCallback) {
        mCallback(mTarget, src, mSize);
        return 1;
    }

    if (mKind == kKindData) {
        uint32 count = mSize;
        if (count > srcSize) {
            count = srcSize;
        }
        memcpy(mTarget, src, count);
        return 1;
    }

    return 1;
}
