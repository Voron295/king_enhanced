#include "BlockEffectGroup.h"

#include "game/blocks/collision/ColPoint.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/DisplayState.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"

#include <cstring>

BlockEffectGroup::BlockEffectGroup(const char* name)
    : BlockContainer(name, BlockType::Container5, 1) {
    mCollisionProxy = nullptr;
    mCollisionOwner = nullptr;
}

// 0x5F3770 - блок предлагается каждому ребенку списка 0 (его PushBlock);
// если никто не принял - добавляется в список 0. При наличии прокси - отказ
int BlockEffectGroup::PushBlock(BlockBase* block) {
    if (mCollisionProxy) {
        return 0;
    }

    for (BlockBase* child = BlockContainer::GetSubBlockAt(0); child;
         child            = static_cast<BlockBase*>(child->mNext)) {
        if (child->PushBlock(block)) {
            return 1;
        }
    }

    AddBlock(0, block);
    return 1;
}

// 0x5F37C0
// Формат: bounding-сфера, имя прокси коллизии, бюджет детей
int BlockEffectGroup::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    char name[64];
    ReadNameFromFile(name, f);
    gNamedResourceStorage.SetLink(name, &mCollisionProxy);

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}

// 0x5F3690 - для имен "noz*" (при включенном kRenderZBuffer) список 0 рисуется
// без глубины: флаг области снимается на время детей, описание материала его читает
int BlockEffectGroup::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    const int visibility = renderer->IsPointVisible(&mPos);
    if (!visibility) {
        return 0;
    }
    const Renderer::SubtreeAcceptScope accept(renderer, visibility);

    const RenderCollector::RegionOverride oldRegion = renderer->GetRegionOverride();
    if (mName && (renderer->GetRegionFlags() & kRenderZBuffer) && !strncmp(mName, "noz", 3)) {
        renderer->OverrideRegionFlag(kRenderZBuffer, false);
    }

    RenderChildList(0, renderFlags, renderer);

    renderer->SetRegionOverride(oldRegion);
    return 1;
}

void BlockEffectGroup::Collect(int renderFlags, RenderCollector& collector) {
    if (!BeginCollect(collector)) {
        return;
    }
    const int visibility = collector.IsPointVisible(&mPos);
    if (!visibility) {
        return;
    }
    const RenderCollector::SubtreeAcceptScope accept(collector, visibility);

    const RenderCollector::RegionOverride oldRegion = collector.GetRegionOverride();
    if (mName && (collector.GetRegionFlags() & kRenderZBuffer) && !strncmp(mName, "noz", 3)) {
        collector.OverrideRegionFlag(kRenderZBuffer, false);
    }
    CollectChildList(0, renderFlags, collector);
    collector.SetRegionOverride(oldRegion);
}

// 0x5F3820 - с kColQueryGeometry коллизия делегируется прокси (бит 1 добавляется), при попадании
// ColPoint получает mCollisionOwner
int BlockEffectGroup::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    if (colFlags & kColQueryInProxy) {
        return ProcessColPointChildList(0, colFlags, point);
    }
    if (!mCollisionProxy || !(colFlags & kColQueryGeometry)) {
        return ProcessColPointChildList(0, colFlags, point);
    }

    int r = mCollisionProxy->ProcessColPoint(colFlags | kColQueryInProxy, point);
    if (r & kColHit) {
        point.mHitOwner = mCollisionOwner;
    }
    return r;
}

// 0x5FCBE0
int BlockEffectGroup::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}

// 0x5F0670
BlockBase* BlockEffectGroup::GetLinkedBlock() {
    return mCollisionProxy;
}
