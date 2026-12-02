#include "Renderer.h"

#include "core/Log.h"
#include "graphics/DisplayState.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/GfxSurface.h"
#include "graphics/GraphicsPalette.h"
#include "graphics/Material.h"
#include "graphics/RendererInternal.h"
#include "graphics/Texture.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/DialMasks.h"
#include "graphics/scene3d/Scene3D.h"

#include <cmath>
#include <cstdio>

using scene3d::MaterialDesc;
using scene3d::StageDesc;
using scene3d::StageKind;

// Сброс кэша на проход: описание, собранное раньше, не годится
static uint32 gMaterialCachePass = 1;

void ResetMaterialCache() {
    ++gMaterialCachePass;
}

namespace {

void SetTextureStage(StageDesc& stage, const Material* mat) {
    const Texture* const tex = mat->mTexture;
    stage.mKind              = StageKind::Texture;
    stage.mSource            = mat;
    stage.mTexture           = tex->mSurface;
    stage.mTexCoord          = static_cast<uint8>(mat->mInternalTexCoordsId);
    // notileu и notilev материала - clamp только по своей оси, notile - по обеим
    const bool noTile = (tex->mFlags & TEXTURE_NOTILE) || (mat->mFlags & MATERIAL_NOTILE);
    stage.mClampU     = noTile || (mat->mFlags & MATERIAL_NOTILEU);
    stage.mClampV     = noTile || (mat->mFlags & MATERIAL_NOTILEV);
    stage.mLinear     = !((tex->mFlags & TEXTURE_COLOR_KEY) && !(gRenderStateFlags & kRenderNewKeying));
    stage.mMipLinear  = true;
}

} // namespace

// Без записи в устройство. Стадия 0 - база (цвет на диффуз, альфа по ALPHAMIR / TTX), дальше по
// цепочке mInternalId: слой интенсивности ITX, bump (BUMPENVMAP с матрицей от времени) или
// слой поверх текущего (смешивание по альфе отражения, фактору или текстуре).
MaterialDesc Renderer::BuildMaterialDesc(const Material* mat, int32 lightmapFlag, int32 showFaceMode, const EffectMaterialOverride* effect) const {
    MaterialDesc desc;
    desc.mLit = lightmapFlag != 0;

    const bool alphaMirror = (gRenderStateFlags & kRenderAlphaMirror) != 0;
    if (!(mat->mFlags & MATERIAL_HAS_TEXTURE)) {
        desc.mStages[0].mKind   = StageKind::DisabledNoTexture;
        desc.mStages[0].mSource = mat;
        desc.mStageCount        = 1;
    } else {
        // Стадия 0 ALPHAMIR оставляет альфу отражения следующим слоям
        bool pending        = false;
        bool alphaBlend     = false;
        const Material* cur = mat;
        uint32 stage        = 0;
        bool terminate      = true;
        for (;;) {
            if (!(cur->mFlags & MATERIAL_HAS_TEXTURE)) {
                // Слой без текстуры снимает текстуру и операции стадии 0, свою
                // стадию не трогает и обрывает цепочку без выключения следующей
                desc.mStages[0].mKind       = StageKind::DisabledNoTexture;
                desc.mStages[stage]         = {};
                desc.mStages[stage].mKind   = StageKind::Kept;
                desc.mStages[stage].mSource = cur;
                terminate                   = false;
                break;
            }
            const Texture* const tex = cur->mTexture;
            if (tex->HasAlpha() && !(cur->mFlags & MATERIAL_HAS_ALPHAMIR) && !pending) {
                desc.mBlendNeeded = true;
                // Альфу текстуры в итог несут стадия 0 и слой интенсивности
                alphaBlend = alphaBlend || stage == 0 || (cur->mFlags & MATERIAL_HAS_ITX);
            }
            StageDesc& st = desc.mStages[stage];
            SetTextureStage(st, cur);
            if (cur->mFlags & MATERIAL_HAS_REFLECTION) {
                desc.mHasTextureFactor = true;
                desc.mTextureFactor    = (uint32)(int64)(cur->mReflection * 255.0) << 24;
                if (stage > 0 && stage < rhi::kSceneStages && (cur->mFlags & MATERIAL_ENV) && cur->mEnvId == Material::kEnvPlanar) {
                    desc.mEnvReflect = true;
                    desc.mEnvStage   = static_cast<uint8>(stage);
                }
            }
            if (stage == 0) {
                st.mColorOp   = TEXOP_MODULATE;
                st.mColorArg1 = TEXARG_TEXTURE;
                st.mColorArg2 = TEXARG_DIFFUSE;
                pending       = false;
                if (cur->mFlags & MATERIAL_HAS_ALPHAMIR) {
                    if (alphaMirror) {
                        pending       = true;
                        st.mAlphaOp   = TEXOP_SELECTARG1;
                        st.mAlphaArg2 = TEXARG_DIFFUSE;
                    } else {
                        st.mAlphaOp   = TEXOP_MODULATE;
                        st.mAlphaArg2 = TEXARG_DIFFUSE;
                    }
                } else if (cur->mFlags & MATERIAL_HAS_TTX) {
                    st.mAlphaOp = TEXOP_SELECTARG1;
                } else {
                    st.mAlphaOp = TEXOP_MODULATE;
                }
            } else if (cur->mFlags & MATERIAL_HAS_ITX) {
                st.mColorOp = TEXOP_MODULATE;
                st.mAlphaOp = static_cast<uint8>(tex->HasAlpha() ? TEXOP_MODULATE : TEXOP_SELECTARG2);
            } else if (cur->mFlags & MATERIAL_HAS_BUMP) {
                st.mColorOp   = TEXOP_BUMPENVMAP;
                st.mAlphaOp   = TEXOP_SELECTARG1;
                st.mAlphaArg1 = TEXARG_CURRENT;
                double angle  = mTimePassed * 9.0;
                float m01     = (float)(sin(angle) * 0.03999999910593033);
                float m00     = (float)(cos(angle) * 0.03999999910593033);
                st.mBump[0]   = m00;
                st.mBump[1]   = m01;
                st.mBump[2]   = -m01;
                st.mBump[3]   = m00;
            } else {
                if (pending) {
                    st.mColorOp = TEXOP_BLENDCURRENTALPHA;
                } else if ((cur->mFlags & MATERIAL_HAS_REFLECTION) || !tex->HasAlpha()) {
                    st.mColorOp = TEXOP_BLENDFACTORALPHA;
                } else {
                    st.mColorOp = TEXOP_BLENDTEXTUREALPHA;
                }
                if (cur->mEnvId == Material::kEnvWorldPos) {
                    st.mColorOp = TEXOP_SELECTARG1;
                } else if (!desc.mEnvReflect && stage < rhi::kSceneStages && (cur->mFlags & MATERIAL_ENV) && cur->mEnvId == Material::kEnvPlanar && desc.mStages[stage - 1].mColorOp == TEXOP_BUMPENVMAP) {
                    desc.mWaterReflect = true;
                    desc.mEnvStage     = static_cast<uint8>(stage);
                }
                st.mAlphaOp   = TEXOP_SELECTARG2;
                st.mAlphaArg2 = static_cast<uint8>(pending ? TEXARG_DIFFUSE : TEXARG_CURRENT);
            }

            if ((cur->mFlags & MATERIAL_HAS_ALPHAMIR) && !alphaMirror) {
                break;
            }
            if (stage + 1 >= scene3d::kMaxStages) {
                terminate = false;
                break;
            }
            if (cur->mInternalId < 0 || (cur->mFlags & MATERIAL_SKIP_INTERNAL)) {
                break;
            }
            cur = &mMaterials[cur->mInternalId];
            ++stage;
        }
        desc.mStageCount = stage + 1;
        // Слой по фактору без отражающего слоя в цепочке: коэффициента
        // отражения нет, слой не виден
        if (!desc.mHasTextureFactor) {
            for (uint32 i = 1; i < desc.mStageCount; ++i) {
                if (desc.mStages[i].mKind == StageKind::Texture && desc.mStages[i].mColorOp == TEXOP_BLENDFACTORALPHA) {
                    desc.mHasTextureFactor = true;
                    desc.mTextureFactor    = 0;
                }
            }
        }
        if (terminate && desc.mStageCount < scene3d::kMaxStages) {
            desc.mStages[desc.mStageCount++].mKind = StageKind::Disabled;
        }
        // Текстура света подсветки приборов - вторая стадия, на месте ограничителя после единственной стадии текстуры:
        // шейдер обрабатывает свет только в стадии 1, у материала с отражением, картой смещений или другими слоями её нет
        if (desc.mStageCount == 2 && desc.mStages[1].mKind == StageKind::Disabled && desc.mStages[0].mKind == StageKind::Texture && mat->mTexture) {
            if (RenderSurface* const light = scene3d::DialMaskSurface(*mat->mTexture)) {
                StageDesc& st  = desc.mStages[desc.mStageCount - 1];
                st             = {};
                st.mKind       = StageKind::Texture;
                st.mTexture    = light;
                st.mTexCoord   = desc.mStages[0].mTexCoord;
                st.mColorOp    = TEXOP_ADD;
                st.mColorArg1  = TEXARG_TEXTURE;
                st.mColorArg2  = TEXARG_CURRENT;
                st.mAlphaOp    = TEXOP_SELECTARG2;
                st.mAlphaArg2  = TEXARG_CURRENT;
                st.mClampU     = true;
                st.mClampV     = true;
                st.mLinear     = true;
                desc.mDialMask = true;
            }
        }
        desc.mBlendLayerOnly = desc.mBlendNeeded && !alphaBlend;
    }

    GraphicsPalette* const pal = mSurface->GetPalette();
    const int32 flags          = effect ? effect->ApplyFlags(mat->mFlags) : mat->mFlags;
    const float transparency   = effect && effect->mHasTransparency ? effect->mTransparency : mat->mTransparency;
    RGB color                  = pal->mColors[effect && effect->mColorId >= 0 ? effect->mColorId : mat->mColorId];
    if (effect && effect->mHasColor) {
        color = effect->mColor;
    }
    double alpha = (1.0f - transparency) * (double)mFadeAlpha * 0.0039215689f;
    if (alpha > 0.99) {
        alpha = 1.0;
    }
    float dr = 0.0f;
    float dg = 0.0f;
    float db = 0.0f;
    if (flags & MATERIAL_HAS_TEXTURE) {
        switch (showFaceMode) {
            case kShowFaceRed:
                dr = 1.0f;
                break;
            case kShowFaceGreen:
                dg = 1.0f;
                break;
            case kShowFaceBlue:
                db = 1.0f;
                break;
            default:
                if (flags & MATERIAL_USE_COL) {
                    dr = (float)(color.r * 0.00390625);
                    dg = (float)(color.g * 0.00390625);
                    db = (float)(color.b * 0.00390625);
                } else {
                    dr = 1.0f;
                    dg = 1.0f;
                    db = 1.0f;
                }
                break;
        }
    } else {
        // Нетекстурный материал: всегда цвет палитры, showFaceMode не влияет
        dr = (float)(color.r * 0.00390625);
        dg = (float)(color.g * 0.00390625);
        db = (float)(color.b * 0.00390625);
    }
    RenderMaterial& material = desc.mMaterial;
    material.mDiffuse.mR     = dr;
    material.mDiffuse.mG     = dg;
    material.mDiffuse.mB     = db;
    material.mDiffuse.mA     = (float)alpha;
    material.mSpecular.mR    = mat->mSpecular;
    material.mSpecular.mG    = mat->mSpecular;
    material.mSpecular.mB    = mat->mSpecular;
    material.mPower          = (float)mat->mPower;
    if (lightmapFlag) {
        material.mAmbient = material.mDiffuse;
    }

    desc.mBlend          = (flags & MATERIAL_IS_TRANSPARENT) || mFadeAlpha != 0xFF || desc.mBlendNeeded;
    desc.mBlendLayerOnly = desc.mBlendLayerOnly && !(flags & MATERIAL_IS_TRANSPARENT) && mFadeAlpha == 0xFF;
    // Туман и глубину выключает и область поддерева: BlockEnv без тумана, группа noz
    if ((gRenderStateFlags & kRenderFog) && !(flags & MATERIAL_NOF)) {
        desc.mFog = scene3d::FogMode::On;
    }
    if (gRenderStateFlags & kRenderZBuffer) {
        if (flags & MATERIAL_NOZ) {
            desc.mDepth = scene3d::DepthMode::Off;
        } else if (flags & MATERIAL_NOZWRITE) {
            desc.mDepth = scene3d::DepthMode::TestNoWrite;
        } else {
            desc.mDepth = scene3d::DepthMode::TestWrite;
        }
    }
    return desc;
}

int32 Renderer::GetMaterialChainFlags(const Material* mat) const {
    int32 flags = 0;
    for (uint32 depth = 0; mat && depth < 16; ++depth) {
        flags |= mat->mFlags;
        mat = mat->mInternalId >= 0 ? &mMaterials[mat->mInternalId] : nullptr;
    }
    return flags;
}

bool Renderer::IsMaterialAnimated(const Material* mat) const {
    return (GetMaterialChainFlags(mat) & (MATERIAL_MOVE | MATERIAL_HAS_ROTATION | MATERIAL_ENV)) != 0;
}

bool Renderer::CanDrawStatic(const StaticMeshRange& range, bool lit) {
    if (!range.IsValid() || scene3d::MeshLayoutLit(range.mLayout) != lit) {
        return false;
    }
    StaticMeshArena* const arena = range.mArena;
    if (!arena->IsUploaded()) {
        if (!gScene3D.IsDeviceThread() || !arena->IsBuilt()) {
            return false;
        }
        arena->Upload();
    }
    return arena->GetVertexBuffer(range.mChunk).IsValid();
}

bool Renderer::BuildUvAnimation(const Material* mat, bool face, scene3d::UvAnimation* animation) const {
    *animation    = {};
    bool animated = false;
    for (uint32 depth = 0; mat && depth < 16; ++depth) {
        const int32 flags = mat->mFlags;
        const int32 set   = mat->mInternalTexCoordsId;
        if ((flags & (MATERIAL_MOVE | MATERIAL_HAS_ROTATION | MATERIAL_ENV)) && set >= 0 && set < 4) {
            int32 mode = (flags & MATERIAL_MOVE) ? scene3d::UvAnimation::kMove : 0;
            mode |= (flags & MATERIAL_HAS_ROTATION) ? scene3d::UvAnimation::kRotation : 0;
            mode |= (flags & MATERIAL_ENV) ? scene3d::UvAnimation::kEnv | (mat->mEnvId << scene3d::UvAnimation::kEnvShift) : 0;
            if (face) {
                mode |= scene3d::UvAnimation::kFace;
            } else if (flags & MATERIAL_HAS_WAVE) {
                mode |= scene3d::UvAnimation::kWave;
            }
            animation->mMode[set]      = mode;
            animation->mMove[set][0]   = mat->mMoveX;
            animation->mMove[set][1]   = mat->mMoveY;
            animation->mMove[set][2]   = mat->mRotation;
            animation->mMove[set][3]   = 0.0f;
            animation->mParams[set][0] = mat->mRotationPointX;
            animation->mParams[set][1] = mat->mRotationPointY;
            animation->mParams[set][2] = mat->mEnv1;
            animation->mParams[set][3] = mat->mEnv2;
            animated                   = true;
        }
        mat = mat->mInternalId >= 0 ? &mMaterials[mat->mInternalId] : nullptr;
    }
    for (int32 mode : animation->mMode) {
        animation->mEnv |= (mode & scene3d::UvAnimation::kEnv) != 0;
    }
    return animated;
}

bool Renderer::DrawStatic(const StaticMeshRange& range, uint32 firstIndex, uint32 indexCount, uint32 uvCount, bool vertexSpecular, const Material* animation, bool faceAnimation, bool reverseCull) {
    if (!mAppliedMaterialValid || !range.IsValid() || mAppliedMaterial.mLit != scene3d::MeshLayoutLit(range.mLayout)) {
        return false;
    }
    StaticMeshArena* const arena = range.mArena;
    if (!arena->IsUploaded()) {
        if (!gScene3D.IsDeviceThread() || !arena->IsBuilt()) {
            return false;
        }
        arena->Upload();
    }
    scene3d::StaticDraw draw;
    draw.mVertexBuffer = arena->GetVertexBuffer(range.mChunk);
    draw.mIndexBuffer  = arena->GetIndexBuffer(range.mChunk);
    if (!draw.mVertexBuffer.IsValid() || (indexCount != 0 && !draw.mIndexBuffer.IsValid())) {
        return false;
    }
    draw.mLayout         = range.mLayout;
    draw.mBaseVertex     = range.mBaseVertex;
    draw.mVertexCount    = range.mVertexCount;
    draw.mFirstIndex     = firstIndex;
    draw.mIndexCount     = indexCount;
    draw.mUvCount        = static_cast<uint8>(uvCount < 4 ? uvCount : 4);
    draw.mVertexSpecular = vertexSpecular;
    draw.mCull           = reverseCull ? scene3d::CullOverride::Reverse : scene3d::CullOverride::Inherit;
    if (mDrawBounds) {
        draw.mBounds[0] = mDrawBounds->center.x;
        draw.mBounds[1] = mDrawBounds->center.y;
        draw.mBounds[2] = mDrawBounds->center.z;
        draw.mBounds[3] = mDrawBounds->radius;
    }
    // Альфа материала без прозрачности объекта - та же формула при mFadeAlpha 255
    double opaqueAlpha = (1.0f - mAppliedSource->mTransparency) * 255.0 * 0.0039215689f;
    if (opaqueAlpha > 0.99) {
        opaqueAlpha = 1.0;
    }
    draw.mFade         = mFadeAlpha;
    draw.mOpaqueAlpha  = (float)opaqueAlpha;
    draw.mTransparency = mAppliedSource->mTransparency;
    gScene3D.SetTime((float)mTimePassed);
    scene3d::UvAnimation uvAnimation;
    if (animation && BuildUvAnimation(animation, faceAnimation, &uvAnimation)) {
        draw.mUvAnimation = &uvAnimation;
        if (uvAnimation.mEnv) {
            gScene3D.SetEnvironmentTransform(&mFullMatrixStack[mFullMatrixTop].right.x, &mFullMatrixInvStack[mFullMatrixTop].pos.x);
        }
    }
    // Блок на отрисовку: отладочная раскраска; анимация чужой цепочки (материал
    // заменён родителем прохода) и отрисовка анимированного материала без
    // анимации (упрощённый путь граней) не ложатся в слот материала
    const bool ownAnimation = draw.mUvAnimation ? animation == mAppliedSource : !IsMaterialAnimated(mAppliedSource);
    if (!mAppliedShowFace && ownAnimation) {
        const RGB& color = mSurface->GetPalette()->mColors[mAppliedSource->mColorId];
        draw.mSlot       = &mAppliedSource->mSlots[(mAppliedLit ? 1 : 0) + (draw.mUvAnimation && faceAnimation ? 2 : 0)];
        draw.mColor      = (static_cast<uint32>(color.r) << 16) | (static_cast<uint32>(color.g) << 8) | color.b;
    }
    gScene3D.DrawStatic(mAppliedMaterial, draw);
    ++rhi::gFrameCounters.mMesh.mStatic;
    return true;
}

void Renderer::CountMeshDraw(uint32 path, const Material* mat, bool cullCcw) {
    rhi::MeshDrawCounters& counters = rhi::gFrameCounters.mMesh;
    ++counters.mDraws[path];
    const int32 flags = GetMaterialChainFlags(mat);
    if (flags & (MATERIAL_MOVE | MATERIAL_HAS_ROTATION | MATERIAL_ENV)) {
        ++counters.mAnimated;
    }
    if (mFadeAlpha != 0xFF) {
        ++counters.mFaded;
    }
    if (flags & MATERIAL_HAS_BUMP) {
        ++counters.mBump;
    }
    if (cullCcw) {
        ++counters.mCullCcw;
    }
}

bool Renderer::DescribeMaterial(Material* mat, int32 lightmapFlag, MaterialDesc* desc, const EffectMaterialOverride* effect) {
    const Material* const own = mat;
    for (int32 pass = 0; mMaterialPassSkip > pass && mat->mParentId >= 0; ++pass) {
        mat = &mMaterials[mat->mParentId];
    }
    if (!mSurface->GetPalette()) {
        return false;
    }
    *desc = BuildMaterialDesc(mat, lightmapFlag, 0, mat == own ? effect : nullptr);
    return true;
}

void Renderer::BuildAppliedMaterial(Material* mat, int32 lightmapFlag, int32 showFaceMode) {
    mAppliedMaterial = BuildMaterialDesc(mat, lightmapFlag, showFaceMode);
    for (uint32 stage = 0; stage < mAppliedMaterial.mStageCount; ++stage) {
        const StageDesc& st       = mAppliedMaterial.mStages[stage];
        const Material* const src = st.mSource;
        if (!src) {
            continue;
        }
        if ((src->mFlags & MATERIAL_HAS_TEXTURE) && !src->mTexture->mDDSurface) {
            char buf[128];
            sprintf(buf, "CMAT ddsf==NULL(%s)", src->mName);
            WriteDebugWarning(buf, 0);
        }
    }
    mAppliedMaterialValid = true;
    mAppliedSource        = mat;
    mAppliedLit           = lightmapFlag != 0;
    mAppliedShowFace      = showFaceMode != 0;
    mAppliedPass          = gMaterialCachePass;
    mAppliedFade          = mFadeAlpha;
    mAppliedTransparency  = mat->mTransparency;
    mAppliedRegion        = gRenderStateFlags & (kRenderFog | kRenderZBuffer);
}

bool Renderer::PrepareStaticMaterial(Material* mat, int32 lightmapFlag, int32 showFaceMode, int32 passIdx) {
    while (mMaterialPassSkip > passIdx && mat->mParentId >= 0) {
        ++passIdx;
        mat = &mMaterials[mat->mParentId];
    }
    const int32 region = gRenderStateFlags & (kRenderFog | kRenderZBuffer);
    if (!(mAppliedMaterialValid && mAppliedPass == gMaterialCachePass && mAppliedSource == mat && mAppliedLit == (lightmapFlag != 0) && mAppliedFade == mFadeAlpha && mAppliedTransparency == mat->mTransparency &&
            mAppliedRegion == region)) {
        if (!mSurface->GetPalette()) {
            mAppliedMaterialValid = false;
            return false;
        }
        BuildAppliedMaterial(mat, lightmapFlag, showFaceMode);
    }
    return true;
}
