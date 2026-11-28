#include "BlockGlow.h"

#include "graphics/GfxSurface.h"
#include "graphics/Material.h"
#include "graphics/RenderStats.h"
#include "graphics/Renderer.h"
#include "graphics/Texture.h"
#include "io/GameFile.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <cmath>

BlockGlow::BlockGlow(const char* name)
    : BlockBase(name, BlockType::Glow) {
    mCount    = 0;
    mElements = nullptr;
    mPosition = {};
}

// 0x5FA660
BlockGlow::~BlockGlow() {
    delete[] mElements;
}

// 0x5FA560 - возвращает mPosition, а не mPos
bool BlockGlow::GetPos(Vector3& pos) {
    pos = mPosition;
    return true;
}

// 0x5FA4A0
int BlockGlow::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);
    ReadVectorFromFile(mPosition, f);

    mCount = ReadIntFromFile(f);

    mElements = new BlockGlowElement[mCount];

    for (int32 i = 0; i < mCount; ++i) {
        mElements[i].ReadFromFile(f);
    }
    return 1;
}

// 0x5FA720 - отсечение по mPos, затем рендер элементов billboard'ами
// в mPosition; kDrawReverse - обратный порядок обхода
int BlockGlow::Render(int renderFlags, Renderer* renderer) {
    if ((renderFlags & (kDrawDepthOnly | kDrawNoEffects)) || !BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    if (!renderer->IsPointVisible(&mPos)) {
        return 0;
    }

    if (renderFlags & kDrawReverse) {
        for (int32 i = mCount - 1; i >= 0; --i) {
            renderer->RenderGlowElement(&mElements[i], mPosition, rhi::kEffectGlow);
        }
    } else {
        for (int32 i = 0; i < mCount; ++i) {
            renderer->RenderGlowElement(&mElements[i], mPosition, rhi::kEffectGlow);
        }
    }
    return 1;
}

// 0x5FA580 - сфера элемента 0 (с опорой mPosition) инициализирует mPos,
// остальные элементы сливаются (merge наивный, порядок важен)
void BlockGlow::UpdateBoundingSphere() {
    if (mCount < 1) {
        return;
    }

    mPos.center = mPosition;
    mElements[0].ComputeBoundingSphere(mPos);
    for (int32 i = 1; i < mCount; ++i) {
        BoundSphere s {};
        s.center = mPosition;
        mElements[i].ComputeBoundingSphere(s);
        mPos.MergeBoundingSphere(s);
    }
}
