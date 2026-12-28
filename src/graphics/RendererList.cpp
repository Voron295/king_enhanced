#include "graphics/Renderer.h"

#include "core/JobPool.h"
#include "game/blocks/BlockBase.h"
#include "graphics/CollectedView.h"
#include "graphics/DisplayState.h"
#include "graphics/RendererInternal.h"
#include "graphics/scene3d/Scene3D.h"

#include <cassert>
#include <cstring>

constexpr uint32 kNoListIndices = ~0u;

void Renderer::BeginView(const CollectedView& view) {
    assert(!JobPool::IsInJob());
    mView = view.GetView();
    mCollector.SetCamera(mView.mViewMatrix, mView.mProjection);
    ApplyFogToScene();
    ApplyAmbientToScene();
    ApplyCameraToScene();
}

void Renderer::ReplayView(const CollectedView& view, int renderFlags) {
    ReplayList(view.GetCollector().GetList(), renderFlags);
}

void Renderer::ReplayList(const RenderList& list, int renderFlags) {
    mCollector.SaveState(mReplayOuter);
    mBlockVisits += static_cast<int32>(list.mBlockVisits);
    rhi::gFrameCounters.mListRoots += static_cast<uint32>(list.mEntries.size());
    rhi::gFrameCounters.mListContexts += static_cast<uint32>(list.mContexts.size());
    rhi::gFrameCounters.mListCulled += list.mCulled;
    for (uint32 path = 0; path < rhi::kEffectPathCount; ++path) {
        rhi::gFrameCounters.mEffects.mDraws[path] += list.mEffectDraws[path];
    }
    CountModels(list.mModelStats);
    rhi::gFrameCounters.mListOpaque += static_cast<uint32>(list.mOpaque.GetItems().size());
    rhi::gFrameCounters.mListGroups += list.mOpaque.GetGroupCount();
    const std::vector<uint32>& indices = list.mOpaque.GetIndices();
    if (!indices.empty() && !mScene.UploadListIndices(indices, &mListFirstIndex)) {
        mListFirstIndex = kNoListIndices;
    }
    const uint8 fade = GetFadeAlpha();
    // Сбор в сцену ничего не ставит: первая запись восстанавливает свой контекст
    uint32 current = UINT32_MAX;
    // Корень может добавить блоки в дерево, но не в список: по номерам, не по ссылкам
    for (size_t i = 0; i < list.mEntries.size(); ++i) {
        const RenderList::Entry entry = list.mEntries[i];
        if (entry.mContext != current) {
            current = entry.mContext;
            RestoreContext(list, current);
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
                    entry.mBlock->Render(renderFlags, this);
                }
                break;
            case RenderList::Kind::Model:
                if (entry.mBlock->mModule != mCurrentGameModule) {
                    SetupFromGameModule(entry.mBlock->mModule);
                }
                SetFadeAlpha(entry.mFadeAlpha);
                for (uint32 k = 0; k < entry.mPieceCount; ++k) {
                    DrawPiece(list.mPieces[entry.mPieceBegin + k]);
                }
                break;
            case RenderList::Kind::Opaque:
                DrawOpaqueBlock(list, entry.mPieceBegin, current);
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
    SetFadeAlpha(fade);
    RestoreContext(mReplayOuter, 0);
}

void Renderer::DrawOpaqueBlock(const RenderList& list, uint32 block, uint32& current) {
    SetFadeAlpha(0xFF);
    list.mOpaque.VisitBlock(block, [&](const OpaqueQueue::Group& group) {
        const OpaqueQueue::Item& first = list.mOpaque.GetItem(group, 0);
        if (first.mContext != current) {
            current = first.mContext;
            RestoreContext(list, current);
        }
        if (first.mModule && first.mModule != mCurrentGameModule) {
            SetupFromGameModule(first.mModule);
        }
        if (group.mCount > 1 && mListFirstIndex != kNoListIndices) {
            DrawPiece(first.mPiece, &group);
            return;
        }
        for (uint32 i = 0; i < group.mCount; ++i) {
            DrawPiece(list.mOpaque.GetItem(group, i).mPiece);
        }
    });
}

void Renderer::PrepareListed(const CollectedView& view, int renderFlags) {
    const RenderList& list = view.GetCollector().GetList();
    if (list.mPrepared.empty()) {
        return;
    }
    const RenderView outer = mView;
    mCollector.SaveState(mReplayOuter);
    mView = view.GetView();
    mCollector.SetCamera(mView.mViewMatrix, mView.mProjection);
    uint32 current = UINT32_MAX;
    for (const uint32 index : list.mPrepared) {
        const RenderList::Entry& entry = list.mEntries[index];
        if (entry.mContext != current) {
            current = entry.mContext;
            mCollector.RestoreContext(list, current);
        }
        const SubtreeAcceptScope accept(this, entry.mInside ? kClipInside : 0);
        entry.mBlock->PrepareListed(renderFlags, this);
    }
    mView = outer;
    mCollector.RestoreContext(mReplayOuter, 0);
}

void Renderer::RestoreContext(const RenderList& list, uint32 index) {
    mCollector.RestoreContext(list, index);
    // Флаг тумана - поправками области контекста
    ApplyFogToScene();
    ApplyAmbientToScene();
    mScene.SetWorld(mCollector.GetWorldMatrix());
}
