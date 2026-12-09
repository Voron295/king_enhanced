#include "graphics/Renderer.h"

#include "game/blocks/BlockBase.h"
#include "graphics/DisplayState.h"
#include "graphics/RendererInternal.h"
#include "graphics/scene3d/Scene3D.h"

#include <algorithm>
#include <cassert>
#include <cstring>

namespace {

// Базовые уровни стеков ставит камера вида, окна порталов и пространства объектов
// лежат выше
constexpr int32 kBaseLevel = 1;

} // namespace

void Renderer::RenderTree(BlockBase* block, int renderFlags) {
    // Вложенный вызов рисует сразу: список один на рендерер
    if (mCollecting || mReplaying || !block->CollectsChildren()) {
        block->Render(renderFlags, this);
        return;
    }
    BeginList();
    CollectTree(block, renderFlags);
    ReplayList(renderFlags);
}

void Renderer::BeginList() {
    mRenderList.Clear();
}

void Renderer::CollectTree(BlockBase* block, int renderFlags) {
    mCollecting = true;
    CollectChild(block, renderFlags);
    mCollecting = false;
}

void Renderer::ReplayList(int renderFlags) {
    const uint32 end = CaptureContext();
    rhi::gFrameCounters.mListRoots += static_cast<uint32>(mRenderList.mEntries.size());
    rhi::gFrameCounters.mListContexts += static_cast<uint32>(mRenderList.mContexts.size());
    rhi::gFrameCounters.mListCulled += mRenderList.mCulled;
    mReplaying = true;
    // Сбор в сцену ничего не ставит: первая запись восстанавливает свой контекст
    uint32 current = UINT32_MAX;
    // Корень может добавить блоки в дерево, но не в список: по номерам, не по ссылкам
    for (size_t i = 0; i < mRenderList.mEntries.size(); ++i) {
        const RenderList::Entry entry = mRenderList.mEntries[i];
        if (entry.mContext != current) {
            current = entry.mContext;
            RestoreContext(current);
        }
        switch (entry.mKind) {
            case RenderList::Kind::Root:
                entry.mBlock->RenderListed(renderFlags, this);
                break;
            case RenderList::Kind::OvlNode:
                RenderOvlNode(entry.mOvlNode);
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
    if (mCollecting) {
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
        ++mRenderList.mCulled;
        return;
    }
    RenderList::Entry& entry = mRenderList.mEntries.emplace_back();
    entry.mKind              = RenderList::Kind::Root;
    entry.mContext           = CurrentContext();
    entry.mBlock             = child;
}

RenderList::Key Renderer::ContextKey() const {
    RenderList::Key key;
    memset(&key, 0, sizeof(key));
    key.mFullTop            = mFullMatrixTop;
    key.mProjTop            = mProjMatrixTop;
    key.mWorldTop           = mWorldMatrixTop;
    key.mViewportDepth      = mViewportStackDepth;
    key.mWorldOverflowDepth = mWorldOverflowDepth;
    key.mViewportX          = mViewportX;
    key.mViewportY          = mViewportY;
    key.mViewportHalfW      = mViewportHalfW;
    key.mViewportHalfH      = mViewportHalfH;
    key.mMirrorRoomDepth    = mMirrorRoomDepth;
    key.mMaterialPassSkip   = mMaterialPassSkip;
    key.mFogColorIndex      = mFogColorIndex;
    key.mTransformStamp     = static_cast<uint32>(mTransformStamp);
    key.mRegionOn           = mRegionOn;
    key.mRegionOff          = mRegionOff;
    key.mFadeAlpha          = mFadeAlpha;
    key.mModule             = mCurrentGameModule;
    key.mFogStart           = mFogStart;
    key.mFogEnd             = mFogEnd;
    key.mAmbientR           = mAmbientR;
    key.mAmbientG           = mAmbientG;
    key.mAmbientB           = mAmbientB;
    return key;
}

uint32 Renderer::CurrentContext() {
    if (!mRenderList.mContexts.empty()) {
        const RenderList::Key key = ContextKey();
        if (memcmp(&key, &mRenderList.mContexts.back().mKey, sizeof(key)) == 0) {
            return static_cast<uint32>(mRenderList.mContexts.size() - 1);
        }
    }
    return CaptureContext();
}

uint32 Renderer::CaptureContext() {
    // Области Vehicle сбор не открывает: машина - корень отрисовки
    assert(mPortalWindowsIgnored == 0);
    RenderList::Context context;
    context.mKey        = ContextKey();
    const int32 top     = std::max({mFullMatrixTop, mProjMatrixTop, mWorldMatrixTop, mViewportStackDepth});
    context.mLevelBegin = static_cast<uint32>(mRenderList.mLevels.size());
    context.mLevelCount = static_cast<uint32>(std::max(top - kBaseLevel, 0));
    for (int32 i = kBaseLevel + 1; i <= top; ++i) {
        RenderList::Level& level = mRenderList.mLevels.emplace_back();
        level.mFull              = mFullMatrixStack[i];
        level.mFullInv           = mFullMatrixInvStack[i];
        level.mProj              = mProjMatrixStack[i];
        level.mWorld             = mWorldMatrixStack[i];
        level.mViewportX         = mViewportStackX[i - 1];
        level.mViewportY         = mViewportStackY[i - 1];
        level.mViewportHalfW     = mViewportStackHalfW[i - 1];
        level.mViewportHalfH     = mViewportStackHalfH[i - 1];
    }
    mRenderList.mContexts.push_back(context);
    return static_cast<uint32>(mRenderList.mContexts.size() - 1);
}

void Renderer::RestoreContext(uint32 index) {
    const RenderList::Context& context = mRenderList.mContexts[index];
    const RenderList::Key& key         = context.mKey;
    for (uint32 i = 0; i < context.mLevelCount; ++i) {
        const RenderList::Level& level = mRenderList.mLevels[context.mLevelBegin + i];
        const int32 slot               = kBaseLevel + 1 + static_cast<int32>(i);
        mFullMatrixStack[slot]         = level.mFull;
        mFullMatrixInvStack[slot]      = level.mFullInv;
        mProjMatrixStack[slot]         = level.mProj;
        mWorldMatrixStack[slot]        = level.mWorld;
        mViewportStackX[slot - 1]      = level.mViewportX;
        mViewportStackY[slot - 1]      = level.mViewportY;
        mViewportStackHalfW[slot - 1]  = level.mViewportHalfW;
        mViewportStackHalfH[slot - 1]  = level.mViewportHalfH;
    }
    mFullMatrixTop      = key.mFullTop;
    mProjMatrixTop      = key.mProjTop;
    mWorldMatrixTop     = key.mWorldTop;
    mViewportStackDepth = key.mViewportDepth;
    mWorldOverflowDepth = key.mWorldOverflowDepth;
    mViewportX          = key.mViewportX;
    mViewportY          = key.mViewportY;
    mViewportHalfW      = key.mViewportHalfW;
    mViewportHalfH      = key.mViewportHalfH;
    mMirrorRoomDepth    = key.mMirrorRoomDepth;
    mMaterialPassSkip   = key.mMaterialPassSkip;
    mFadeAlpha          = static_cast<uint8>(key.mFadeAlpha);
    mTransformStamp     = ++gTransformGeneration;
    if (key.mModule && key.mModule != mCurrentGameModule) {
        SetupFromGameModule(key.mModule);
    }
    // Флаг тумана читает SetFog
    mRegionOn  = key.mRegionOn;
    mRegionOff = key.mRegionOff;
    SetFog(key.mFogStart, key.mFogEnd, key.mFogColorIndex);
    SetAmbient(key.mAmbientR, key.mAmbientG, key.mAmbientB);
    gScene3D.SetWorld(mWorldMatrixStack[mWorldMatrixTop]);
}
