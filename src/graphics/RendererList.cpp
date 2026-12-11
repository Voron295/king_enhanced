#include "graphics/Renderer.h"

#include "game/blocks/BlockBase.h"
#include "graphics/DisplayState.h"
#include "graphics/RendererInternal.h"
#include "graphics/scene3d/Scene3D.h"

#include <cstring>

void Renderer::RenderTree(BlockBase* block, int renderFlags) {
    // Вложенный вызов рисует сразу: список один на рендерер
    if (mCollector.IsCollecting() || mReplaying || !block->CollectsChildren()) {
        block->Render(renderFlags, this);
        return;
    }
    BeginList();
    CollectTree(block, renderFlags);
    EndList();
    ReplayList(renderFlags);
}

void Renderer::BeginList() {
    mCollector.BeginList();
}

void Renderer::CollectTree(BlockBase* block, int renderFlags) {
    CollectChild(block, renderFlags);
}

void Renderer::EndList() {
    mCollector.EndList();
}

void Renderer::ReplayList(int renderFlags) {
    const RenderList& list = mCollector.GetList();
    const uint32 end       = mCollector.CaptureContext(ContextKey());
    rhi::gFrameCounters.mListRoots += static_cast<uint32>(list.mEntries.size());
    rhi::gFrameCounters.mListContexts += static_cast<uint32>(list.mContexts.size());
    rhi::gFrameCounters.mListCulled += list.mCulled;
    mReplaying = true;
    // Сбор в сцену ничего не ставит: первая запись восстанавливает свой контекст
    uint32 current = UINT32_MAX;
    // Корень может добавить блоки в дерево, но не в список: по номерам, не по ссылкам
    for (size_t i = 0; i < list.mEntries.size(); ++i) {
        const RenderList::Entry entry = list.mEntries[i];
        if (entry.mContext != current) {
            current = entry.mContext;
            RestoreContext(current);
        }
        switch (entry.mKind) {
            case RenderList::Kind::Root:
                entry.mBlock->RenderListed(renderFlags, this);
                break;
            case RenderList::Kind::LightPush:
                ApplyLight(entry.mLight, entry.mSubtree, entry.mSource);
                break;
            case RenderList::Kind::LightPop:
                PopLight();
                break;
        }
    }
    mReplaying = false;
    RestoreContext(end);
}

void Renderer::RenderChild(BlockBase* child, int renderFlags) {
    if (mCollector.IsCollecting()) {
        CollectChild(child, renderFlags);
    } else {
        child->Render(renderFlags, this);
    }
}

void Renderer::CollectChild(BlockBase* child, int renderFlags) {
    if (child->CollectsChildren()) {
        child->Render(renderFlags, this);
        return;
    }
    if (child->IsOutOfView(this)) {
        mCollector.CountCulled();
        return;
    }
    RenderList::Entry& entry = mCollector.AddEntry(RenderList::Kind::Root, CurrentContext());
    entry.mBlock             = child;
}

RenderList::Key Renderer::ContextKey() const {
    RenderList::Key key;
    memset(&key, 0, sizeof(key));
    mCollector.FillKey(key);
    key.mMaterialPassSkip = mMaterialPassSkip;
    key.mFogColorIndex    = mFogColorIndex;
    key.mFadeAlpha        = mFadeAlpha;
    key.mModule           = mCurrentGameModule;
    key.mFogStart         = mFogStart;
    key.mFogEnd           = mFogEnd;
    key.mAmbientR         = mAmbientR;
    key.mAmbientG         = mAmbientG;
    key.mAmbientB         = mAmbientB;
    return key;
}

uint32 Renderer::CurrentContext() {
    return mCollector.CurrentContext(ContextKey());
}

void Renderer::RestoreContext(uint32 index) {
    const RenderList::Key& key = mCollector.RestoreContext(index);
    mMaterialPassSkip          = key.mMaterialPassSkip;
    mFadeAlpha                 = static_cast<uint8>(key.mFadeAlpha);
    if (key.mModule && key.mModule != mCurrentGameModule) {
        SetupFromGameModule(key.mModule);
    }
    // Флаг тумана читает SetFog
    SetFog(key.mFogStart, key.mFogEnd, key.mFogColorIndex);
    SetAmbient(key.mAmbientR, key.mAmbientG, key.mAmbientB);
    gScene3D.SetWorld(mCollector.GetWorldMatrix());
}
