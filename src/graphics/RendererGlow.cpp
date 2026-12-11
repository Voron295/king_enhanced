#include "graphics/Renderer.h"

#include "game/blocks/BlockGlowElement.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/GfxSurface.h"
#include "graphics/GlowOutline.h"
#include "graphics/Material.h"
#include "graphics/RenderStats.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <cmath>

// Базис билборда. 0x702640 - forward камерного пространства, константа {0,1,0}; в HW-ветке
// прогоняется через inverse(world * view) и даёт направление взгляда в локальном пространстве.

// 0x5B2FA0 - billboard-рендер элемента: контур разворачивается по осям right (mPointsX) /
// up (mPointsY) билборда, ориентированного на камеру. Веер вершин списком треугольников
// (0, i, i + 1) через Scene3D; глубина - pos через полную матрицу, near-порог - жёсткая 1.0
// (не mView.mNearPlane).
void Renderer::RenderGlowElement(BlockGlowElement* elem, Vector3 pos, rhi::EffectPath path, const EffectMaterialOverride* effect) {
    GlowOutline outline;
    outline.mPointsX      = elem->mPointsX;
    outline.mPointsY      = elem->mPointsY;
    outline.mPointOffsets = elem->mPointOffsets;
    outline.mRingU        = elem->mRingU;
    outline.mRingV        = elem->mRingV;
    outline.mPointCount   = elem->mPointCount;
    outline.mFlags        = elem->mFlags;
    outline.mMaterial     = elem->mMaterialOverride ? elem->mMaterialOverride : &mMaterials[(int16)elem->mMaterialId];
    RenderGlowOutline(outline, pos, path, effect);
}

void Renderer::RenderGlowOutline(const GlowOutline& outline, Vector3 pos, rhi::EffectPath path, const EffectMaterialOverride* effect) {
    if (!mSurface || !mSurface->GetPalette()) {
        return;
    }

    Material* mat        = outline.mMaterial;
    const int32 matFlags = effect ? effect->ApplyFlags(mat->mFlags) : mat->mFlags;
    float alpha          = 1.0f;
    if (matFlags & MATERIAL_IS_TRANSPARENT) {
        alpha = 1.0f - (effect && effect->mHasTransparency ? effect->mTransparency : mat->mTransparency);
    }

    // Глубина точки (ось Y после полной матрицы), pos не трансформируется
    const double depth = mCollector.GetFullMatrix().TransformPoint(pos).y;
    if (depth <= 1.0 || depth >= mView.mFarPlane) {
        return;
    }

    Vector3 up = gWorldUp;
    // Нормаль билборда: взгляд экрана в локальном пространстве объекта
    const Matrix inv    = (mCollector.GetWorldMatrix() * mView.mViewMatrix).GetInverse();
    const Vector3 axisN = inv.TransformDir(gWorldFront).Normalized();

    Vector3 axisR;
    const Vector3 r = axisN.Cross(up);
    if (r.Length() >= 0.00001) {
        axisR = r.Normalized();
    } else {
        axisR = gWorldRight; // вырожденный right - фолбэк без нормализации
    }

    if (outline.mFlags & BlockGlowElement::kGlowFullFacing) {
        // Полностью ориентированный билборд: пересобрать up ортонормально
        up = axisR.Cross(axisN).Normalized();
    }

    RGB col = mSurface->GetPalette()->mColors[effect && effect->mColorId >= 0 ? effect->mColorId : mat->mColorId];
    if (effect && effect->mHasColor) {
        col = effect->mColor;
    }

    auto packArgb = [](uint32 a, uint32 r, uint32 g, uint32 b) { return (a << 24) | (r << 16) | (g << 8) | b; };
    // Цвет палитры с текстурой и mUseCol масштабируется на 255/256
    auto scaleChannel      = [](uint8 c) { return (uint32)(int64)((double)c * 0.00390625 * 255.0); };
    const uint32 alphaByte = (uint32)(int64)(alpha * 255.0f);
    uint32 vertexColor;
    if (!(matFlags & MATERIAL_HAS_TEXTURE)) {
        vertexColor = packArgb(0xFF, col.r, col.g, col.b);
    } else if (matFlags & MATERIAL_USE_COL) {
        vertexColor = packArgb(alphaByte, scaleChannel(col.r), scaleChannel(col.g), scaleChannel(col.b));
    } else {
        vertexColor = packArgb(alphaByte, 0xFF, 0xFF, 0xFF);
    }

    const int32 count = outline.mPointCount > 0 ? outline.mPointCount : 0;
    if (mGlowVertices.size() < static_cast<size_t>(count)) {
        mGlowVertices.resize(count);
    }
    // У элемента без колец UV в файле нет
    const bool ring = (outline.mFlags & BlockGlowElement::kGlowHasRing) != 0;
    for (int32 i = 0; i < count; ++i) {
        Vector3 p = pos + axisR * outline.mPointsX[i] + up * outline.mPointsY[i];
        if (outline.mPointOffsets) {
            // смещение вдоль нормали билборда
            p += axisN * outline.mPointOffsets[i];
        }
        scene3d::ColorVertex& out = mGlowVertices[i];
        out.pos                   = p;
        out.u                     = ring ? outline.mRingU[i] : 0.0f;
        out.v                     = ring ? outline.mRingV[i] : 0.0f;
        out.color                 = vertexColor;
    }

    scene3d::MaterialDesc material;
    if (!DescribeMaterial(mat, 0, &material, effect)) {
        return;
    }
    material.mEmissive = path == rhi::kEffectGlow || path == rhi::kEffectDynamicGlow || (effect && effect->mEmissive);
    mGlowIndices.clear();
    for (int32 i = 1; i + 1 < count; ++i) {
        mGlowIndices.push_back(0);
        mGlowIndices.push_back(static_cast<uint16>(i));
        mGlowIndices.push_back(static_cast<uint16>(i + 1));
    }
    const uint32 indexCount = static_cast<uint32>(mGlowIndices.size());
    rhi::CountEffectDraw(path, static_cast<uint32>(count), indexCount);
    if (indexCount == 0) {
        return;
    }
    scene3d::DynamicDraw draw;
    draw.mVertices    = mGlowVertices.data();
    draw.mVertexCount = static_cast<uint32>(count);
    draw.mIndices     = mGlowIndices.data();
    draw.mIndexCount  = indexCount;
    gScene3D.DrawBatched(material, draw);
}
