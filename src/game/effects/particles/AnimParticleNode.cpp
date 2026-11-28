#include "game/effects/particles/AnimParticleNode.h"

#include "game/blocks/BlockContainer.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"

AnimParticleNode::AnimParticleNode()
    : PoolNode(), BlockGlow(nullptr) {}

// 0x59A710
AnimParticleNode::AnimParticleNode(TheGame* game, BlockContainer* sortNode, Vector3 position, float width, float height, Material** frames, int32 frameCount, float frameDuration, float lifetime)
    : PoolNode(), BlockGlow("motionTexture") {
    mGame          = game;
    mFrameDuration = frameDuration;
    mSortNode      = sortNode;
    mLifetime      = lifetime;
    mFrames        = frames;
    mPosition.x    = position.x;
    mPosition.y    = position.y;
    mPosition.z    = position.z;

    // Квад-билборд - массив из одного элемента: ~BlockGlow освобождает его через delete[]
    BlockGlowElement* quad = new BlockGlowElement[1];
    quad->mFlags           = BlockGlowElement::kGlowHasRing;
    quad->mPointCount      = 4;

    quad->mRingU    = new float[4];
    quad->mRingU[0] = 0.0f;
    quad->mRingU[1] = 1.0f;
    quad->mRingU[2] = 1.0f;
    quad->mRingU[3] = 0.0f;

    quad->mRingV    = new float[4];
    quad->mRingV[0] = 1.0f;
    quad->mRingV[1] = 1.0f;
    quad->mRingV[2] = 0.0f;
    quad->mRingV[3] = 0.0f;

    quad->mPointsX    = new float[4];
    quad->mPointsX[0] = width * -0.5f;
    quad->mPointsX[1] = width * 0.5f;
    quad->mPointsX[2] = width * 0.5f;
    quad->mPointsX[3] = width * -0.5f;

    quad->mPointOffsets = nullptr;

    quad->mPointsY    = new float[4];
    quad->mPointsY[0] = height * -0.5f;
    quad->mPointsY[1] = height * -0.5f;
    quad->mPointsY[2] = height * 0.5f;
    quad->mPointsY[3] = height * 0.5f;

    // Бит 8 полного поля: билборд разворачивается целиком
    quad->mFlags |= BlockGlowElement::kGlowFullFacing;
    quad->mMaterialOverride = mFrames[0];

    BlockGlow::SetElements(quad, 1);
    BlockGlow::UpdateBoundingSphere();

    mSortNode->AddBlock(0, this);

    ClearFlag(BlockFlag::Hidden);

    mFrameCount = frameCount;
}

// 0x59AA20 - после тела цепочка зовёт ~BlockGlow (освобождение элементов) и ~PoolNode
AnimParticleNode::~AnimParticleNode() {
    // Снять блок с дерева рендера
    BlockBase::Remove();
}

// 0x59A9A0 - номер кадра усекается к нулю, остаток знаковый; гибель строго при
// age > life, NaN остаётся живым
void AnimParticleNode::Update() {
    const double frame =
        static_cast<double>(mAge) / mFrameDuration + static_cast<double>(mFrameBias);

    if (mFlags & 1) {
        mFrameIndex = static_cast<int32>(frame);
        // Клампа снизу нет: отрицательный кадр пропускается
        if (mFrameIndex >= mFrameCount) {
            mFrameIndex = mFrameCount - 1;
        }
    } else {
        mFrameIndex = static_cast<int32>(frame) % mFrameCount;
    }

    ++mTickCounter; // никем не читается
    mElements[0].mMaterialOverride = mFrames[mFrameIndex];

    if (mAge > mLifetime) {
        Kill();
        return;
    }
    mAge = static_cast<float>(mGame->mGlobalRate + mAge);
}

// 0x59A930 - бит Hidden не выставляется, UpdateBoundingSphere зовётся виртуально
int AnimParticleNode::Render(int renderFlags, Renderer* renderer) {
    return RenderParticle(renderFlags, renderer, nullptr);
}

int AnimParticleNode::RenderParticle(int renderFlags, Renderer* renderer, const EffectMaterialOverride* effect) {
    UpdateBoundingSphere();

    if (!renderer->IsPointVisible(&mPos)) {
        return 0;
    }
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    renderer->RenderGlowElement(mElements, mPosition, rhi::kEffectParticle, effect);
    return 1;
}
