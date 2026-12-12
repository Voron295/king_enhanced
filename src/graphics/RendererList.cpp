#include "graphics/Renderer.h"

#include "game/blocks/BlockBase.h"
#include "graphics/DisplayState.h"
#include "graphics/RendererInternal.h"
#include "graphics/scene3d/Scene3D.h"

#include <cstring>

void Renderer::RenderTree(BlockBase* block, int renderFlags) {
    // Вложенный вызов рисует сразу: список один на рендерер
    if (mCollector.IsCollecting() || mReplaying) {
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
    block->Collect(renderFlags, mCollector);
}

void Renderer::EndList() {
    mCollector.EndList();
}

void Renderer::ReplayList(int renderFlags) {
    const RenderList& list = mCollector.GetList();
    const uint32 end       = mCollector.CaptureContext();
    rhi::gFrameCounters.mListRoots += static_cast<uint32>(list.mEntries.size());
    rhi::gFrameCounters.mListContexts += static_cast<uint32>(list.mContexts.size());
    rhi::gFrameCounters.mListCulled += list.mCulled;
    for (uint32 path = 0; path < rhi::kEffectPathCount; ++path) {
        rhi::gFrameCounters.mEffects.mDraws[path] += list.mEffectDraws[path];
    }
    mReplaying       = true;
    const uint8 fade = GetFadeAlpha();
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
                // Номера материалов корня - в массивах его модуля; у созданных игрой блоков без
                // модуля остаются текущие
                if (entry.mBlock->mModule && entry.mBlock->mModule != mCurrentGameModule) {
                    SetupFromGameModule(entry.mBlock->mModule);
                }
                SetFadeAlpha(entry.mFadeAlpha);
                {
                    const SubtreeAcceptScope accept(this, entry.mInside ? kClipInside : 0);
                    entry.mBlock->RenderListed(renderFlags, this);
                }
                break;
            case RenderList::Kind::LightPush:
                ApplyLight(entry.mLight, entry.mSubtree, entry.mSource);
                break;
            case RenderList::Kind::LightPop:
                PopLight();
                break;
            case RenderList::Kind::Overlay:
                entry.mBlock->RenderOverlay(this);
                break;
        }
    }
    mReplaying = false;
    SetFadeAlpha(fade);
    RestoreContext(end);
}

uint32 Renderer::CurrentContext() {
    return mCollector.CurrentContext();
}

void Renderer::RestoreContext(uint32 index) {
    mCollector.RestoreContext(index);
    // Флаг тумана - поправками области контекста
    ApplyFogToScene();
    ApplyAmbientToScene();
    gScene3D.SetWorld(mCollector.GetWorldMatrix());
}
