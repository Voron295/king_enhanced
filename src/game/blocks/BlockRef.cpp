#include "BlockRef.h"

#include "game/blocks/ModelInstanceState.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"

#include <algorithm>
#include <cstring>

BlockRef::BlockRef(const char* name)
    : BlockContainer(name, BlockType::Ref, 0) {
    mActiveList = 0;
    mRefTarget  = nullptr;
}

int BlockRef::GetEffectiveList() {
    int id = mActiveList;
    if (mRefTarget) {
        id = mRefTarget->mActiveList;
    }

    int count = BlockContainer::GetSubBlocksCount();
    if (id > count) {
        id = count;
    }
    return id;
}

int BlockRef::GetRenderList(const RenderCollector& collector) {
    BlockRef* const source = mRefTarget ? mRefTarget : this;
    const int32 forced     = collector.GetForcedRefList();
    if (source == collector.GetForcedRefSource() && forced >= 0 && forced < source->GetSubBlocksCount()) {
        return std::min<int>(forced, BlockContainer::GetSubBlocksCount());
    }
    return GetInstanceList(collector.GetInstanceState());
}

int BlockRef::GetInstanceList(const ModelInstanceState* state) {
    if (state) {
        const int32 list = state->FindList(mRefTarget ? mRefTarget : this);
        if (list >= 0) {
            return std::min<int>(list, BlockContainer::GetSubBlocksCount());
        }
    }
    return GetEffectiveList();
}

// 0x5F9510
// Формат: bounding-сфера, realCount (число списков), номер активного списка,
// бюджет детей, дети. Имя из файла не читается - "refer <цель>" берется
// из собственного имени блока
int BlockRef::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    int32 realCount = ReadIntFromFile(f);
    mActiveList     = ReadIntFromFile(f);

    char name[64];
    strcpy(name, mName);
    if (!strncmp(name, "refer", 5)) {
        gNamedResourceStorage.SetLink(&name[6], &mRefTarget);
    }

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, realCount, data1, data2);
}

// 0x5F95C0
int BlockRef::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    RenderChildList(GetRenderList(renderer->GetCollector()), renderFlags, renderer);
    return 1;
}

void BlockRef::Collect(int renderFlags, RenderCollector& collector) {
    if (BeginCollect(collector)) {
        CollectChildList(GetRenderList(collector), renderFlags, collector);
    }
}

// 0x5F9670
int BlockRef::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    return ProcessColPointChildList(GetInstanceList(point.mInstanceState), colFlags, point);
}

// 0x5F9610
int BlockRef::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(GetRenderList(renderer->GetCollector()), renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}

// 0x5E1980
void BlockRef::SetActiveList(BlockBase* block, int32 list) {
    if (!block || block->mType != BlockType::Ref) {
        return;
    }
    if (list < 0 || list >= block->GetSubBlocksCount()) {
        return;
    }
    static_cast<BlockRef*>(block)->mActiveList = list;
}
