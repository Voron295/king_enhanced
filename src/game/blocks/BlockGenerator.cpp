#include "BlockGenerator.h"

#include "game/blocks/collision/ColPoint.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Renderer.h"
#include "graphics/TreeRender.h"
#include "io/GameFile.h"

#include <cstring>
#include <utility>
#include <vector>

namespace {

std::vector<std::pair<GeneratorRenderCallback, GeneratorRenderCallback>> gPrepareCallbacks;

} // namespace

BlockGenerator::BlockGenerator(const char* name)
    : BlockBase(name, BlockType::Generator) {
    mRenderCallback   = nullptr;
    mColPointCallback = nullptr;
    mCollisionBlock   = nullptr;
}

// 0x57C2B0
BlockGenerator::~BlockGenerator() {
    TreeRender::ForgetTree(this);
    if (mParams.mValues) {
        delete[] mParams.mValues;
    }
}

// 0x5F35E0
// Формат: bounding-сфера, имя коллизии (32 байта), имя колбэка отрисовки
// (32 байта), параметры области
int BlockGenerator::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    char name[64];
    ReadNameFromFile(name, f);
    if (!strncmp(name, "$$", 2)) {
        gNamedResourceStorage.SetLink(name, &mColPointCallback);
        mCollisionBlock = nullptr;
    } else {
        gNamedResourceStorage.SetLink(name, &mCollisionBlock);
        mColPointCallback = nullptr;
    }

    ReadNameFromFile(name, f);
    gNamedResourceStorage.SetLink(name, &mRenderCallback);

    mParams.ReadFromFile(f);
    return 1;
}

// 0x5F3530
int BlockGenerator::Render(int renderFlags, Renderer* renderer) {
    if (BlockBase::Render(renderFlags, renderer) && renderer->IsPointVisible(&mPos) && mRenderCallback) {
        return mRenderCallback(renderFlags, renderer, this);
    }
    return 0;
}

void BlockGenerator::Collect(int renderFlags, RenderCollector& collector) {
    CollectAsRoot(collector, FindPrepareCallback() != nullptr);
    if (mTreeCrownMaterial && IsRenderable() && collector.IsPointVisible(&mPos)) {
        TreeRender::RequestCrown(this, collector);
    }
}

void BlockGenerator::PrepareListed(int renderFlags, Renderer* renderer) {
    const GeneratorRenderCallback prepare = FindPrepareCallback();
    if (prepare && IsRenderable() && renderer->IsPointVisible(&mPos)) {
        prepare(renderFlags, renderer, this);
    }
}

void BlockGenerator::SetPrepareCallback(GeneratorRenderCallback render, GeneratorRenderCallback prepare) {
    for (auto& entry : gPrepareCallbacks) {
        if (entry.first == render) {
            entry.second = prepare;
            return;
        }
    }
    gPrepareCallbacks.emplace_back(render, prepare);
}

GeneratorRenderCallback BlockGenerator::FindPrepareCallback() const {
    if (!mRenderCallback) {
        return nullptr;
    }
    for (const auto& entry : gPrepareCallbacks) {
        if (entry.first == mRenderCallback) {
            return entry.second;
        }
    }
    return nullptr;
}

// 0x5F3580 - коллизия по требованию: делегирует связанному блоку либо
// зовет генерирующий колбэк (здесь и появляются деревья)
int BlockGenerator::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    if ((colFlags & kColQueryGeometry) == 0) {
        return 0;
    }

    if (mCollisionBlock) {
        if ((colFlags & kColQueryInProxy) == 0) {
            return mCollisionBlock->ProcessColPoint(colFlags | kColQueryInProxy, point);
        }
        return 0;
    }

    if (mColPointCallback) {
        return mColPointCallback(colFlags, &point, this);
    }
    return 0;
}

// 0x5F0670
BlockBase* BlockGenerator::GetLinkedBlock() {
    return mCollisionBlock;
}
