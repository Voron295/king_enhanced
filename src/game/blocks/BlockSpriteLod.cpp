#include "BlockSpriteLod.h"

#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

BlockSpriteLod::BlockSpriteLod(const char* name)
    : BlockBase(name, BlockType::SpriteLod) {
    mProjectByCamera = 0;
    mAlignType       = 0;
    mAnchor          = {};
    mMaskCount       = 0;
    mBlendDistances  = nullptr;
    mMaskIds         = nullptr;
}

// 0x5A7220
BlockSpriteLod::~BlockSpriteLod() {
    delete[] mBlendDistances;
    delete[] mMaskIds;
}

// 0x5FAD30
bool BlockSpriteLod::GetPos(Vector3& pos) {
    pos = mPosition;
    return true;
}

// 0x5FAB40
// Формат: bounding-сфера, число масок, якорь (Vector4), int флагов
// (бит 0 - НЕ проецировать камерой, остальное - выравнивание), позиция,
// затем пары (порог, id маски)
int BlockSpriteLod::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    mMaskCount = ReadIntFromFile(f);
    ReadVector4FromFile(mAnchor, f);

    int32 rawFlags   = ReadIntFromFile(f);
    mProjectByCamera = (rawFlags & 1) == 0;
    mAlignType       = rawFlags >> 1;

    ReadVectorFromFile(mPosition, f);

    mBlendDistances = new float[mMaskCount];
    mMaskIds        = new int32[mMaskCount];
    for (int32 i = 0; i < mMaskCount; ++i) {
        mBlendDistances[i] = ReadFloatFromFile(f);
        mMaskIds[i]        = ReadIntFromFile(f);
    }
    return 1;
}

// 0x5FABF0 - w-глубина якоря по y-столбцу полной матрицы, отсев за камерой и слишком мелких, выбор маски
// по порогам mBlendDistances от экранного размера (сверху вниз), блит
int BlockSpriteLod::Render(int renderFlags, Renderer* renderer) {
    if ((renderFlags & (kDrawDepthOnly | kDrawNoEffects)) || !BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    const Matrix& full = renderer->mFullMatrixStack[renderer->mFullMatrixTop];
    float depth        = full.up.y * mAnchor.center.z + mAnchor.center.y * full.front.y + full.right.y * mAnchor.center.x + full.pos.y;
    double scaledSize  = renderer->mProjMatrixStack[renderer->mProjMatrixTop].right.x * mAnchor.radius;
    if (depth + scaledSize <= 1.0) {
        return 0;
    }

    int idx;
    if (depth <= 0.01f) {
        idx = mMaskCount - 1;
    } else {
        int width = (renderer->mViewportHalfW >> 19) + 1;
        idx       = mMaskCount - 1;
        if (idx < 0) {
            return 0;
        }
        float screenSize = (float)((double)(width / 2) * ((scaledSize + scaledSize) / depth));
        while (mBlendDistances[idx] >= screenSize) {
            if (--idx < 0) {
                return 0;
            }
        }
    }
    if (idx < 0 || idx >= mMaskCount) {
        return 0;
    }

    renderer->BlitMask(mProjectByCamera, mAlignType, mPosition.x, mPosition.y, mPosition.z, mMaskIds[idx]);
    return 1;
}
