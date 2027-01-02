#include "BlockBase.h"

#include "BlockContainer.h"
#include "graphics/Renderer.h"

#include <cstring>

// 0x5EF5F0
BlockBase* BlockBase::GetRoot() {
    BlockBase* result = this;
    for (BlockBase* i = mParentBlock; i; i = i->mParentBlock) {
        result = i;
    }
    return result;
}

// 0x5EF680
BlockBase::BlockBase(const char* name, BlockType type) {
    if (name && *name) {
        mName = new char[strlen(name) + 1];
        strcpy(mName, name);
    } else {
        mName = nullptr;
    }

    mPos.radius  = 0.0f;
    mType        = type;
    flags        = 0;
    mParentBlock = nullptr;
    mModule      = nullptr;
}

// 0x5EF610
BlockBase::~BlockBase() {
    delete[] mName;
}

bool BlockBase::GetPos(Vector3& pos) {
    pos = mPos.center;
    return true;
}

// 0x4BD660
int BlockBase::TraverseTree(BlockVisitCallback callback, void* data) {
    return callback(this, data);
}

// 0x5EF730
int BlockBase::Remove() {
    if (mPrev) {
        // Не голова списка - обычное удаление из двусвязного списка
        DoubleLinkedNode::Remove();
        mParentBlock = nullptr;
        mModule      = nullptr;
        return 1;
    }

    // Голова списка - ищем себя в массиве под-блоков родителя
    BlockContainer* parent = mParentBlock;
    if (!parent) {
        return 0;
    }

    int i = 0;
    for (; i < parent->mChildrenCount; ++i) {
        if (parent->mChildren[i] == this) {
            break;
        }
    }

    if (i == parent->mChildrenCount) {
        return 0;
    }

    parent->mChildren[i] = static_cast<BlockBase*>(mNext);
    if (mNext) {
        mNext->mPrev = nullptr;
    }
    mPrev        = nullptr;
    mNext        = nullptr;
    mParentBlock = nullptr;
    return 1;
}

// 0x5EF7B0
int BlockBase::Render(int renderFlags, Renderer* renderer) {
    renderer->CountBlockVisit();
    return IsRenderable();
}

void BlockBase::Collect(int renderFlags, RenderCollector& collector) {
    CollectAsRoot(collector);
}

void BlockBase::CollectAsRoot(RenderCollector& collector, bool prepared) {
    if (IsExcludedByView(collector)) {
        return;
    }
    const int visibility = GetViewVisibility(collector);
    if (!visibility) {
        collector.CountCulled();
        return;
    }
    collector.AddRoot(this, visibility == kClipInside, prepared);
}

bool BlockBase::BeginCollect(RenderCollector& collector) {
    collector.CountBlockVisit();
    return IsRenderable() && !IsExcludedByView(collector);
}

bool BlockBase::IsExcludedByView(const RenderCollector& collector) const {
    return IsFlagSet(BlockFlag::SunGlare) && !collector.GetView().Has(kViewSunGlare);
}

// 0x5EF7D0
int BlockBase::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    return IsRenderable();
}
