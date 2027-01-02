#include "BlockShadow.h"

#include "core/Log.h"
#include "game/blocks/BlockGenerator.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/CascadeShadows.h"
#include "game/world/GameModule.h"
#include "graphics/Renderer.h"
#include "graphics/TreeRender.h" // gTreeShadowRaycast
#include "graphics/scene3d/Scene3D.h"
#include "math/EngineAxes.h"
#include "math/Vector3.h"

#include <algorithm>
#include <cstdio>

// 0x70D8D8 / 0x70DEB8 - буферы двух варнингов Init
static char gShadowNoMaterialWarning[1024] = {};
static char gShadowNoParentWarning[1024]   = {};

BlockShadow::BlockShadow()
    : BlockEffectGroup("TreeShadow") {
    SetFlag(BlockFlag::Hidden);
}

BlockShadow::~BlockShadow() {
    SetFlag(BlockFlag::Hidden);
}

int BlockShadow::Init(BlockGenerator* node, Material* material, const Vector3* pos, float scale) {
    if (!node) {
        return 0;
    }
    BlockContainer* const parent = node->mParentBlock;
    if (!parent || !material) {
        const char* moduleName = node->mModule->mModuleName;
        if (!moduleName) {
            moduleName = "unknown";
        }
        const Vector3& coord = node->mPos.center;
        if (!parent) {
            sprintf(gShadowNoParentWarning, "vrNodeTreeShadow:node == NULL || vrNodeTreeShadow:root == NULL in module %s, coord (%f,%f,%f)", moduleName, static_cast<double>(coord.x), static_cast<double>(coord.y), static_cast<double>(coord.z));
            WriteDebugWarning(gShadowNoParentWarning, 0);
        } else {
            sprintf(gShadowNoMaterialWarning, "vrNodeTreeShadow:mat == NULL in module %s, coord (%f,%f,%f)", moduleName, static_cast<double>(coord.x), static_cast<double>(coord.y), static_cast<double>(coord.z));
            WriteDebugWarning(gShadowNoMaterialWarning, 0);
        }
        return 0;
    }

    parent->AddBlock(0, this);
    mOwnerNode  = node;
    mScale      = scale;
    mMaterial   = material;
    mPos.center = *pos;
    mPos.radius = scale;

    const TreeShadowRaycastFn raycast = reinterpret_cast<TreeShadowRaycastFn>(gTreeShadowRaycast);
    if (!raycast || !raycast(node->mParentBlock, pos, &mContactPos, &mGroundNormal)) {
        return 0;
    }
    mTangent   = mGroundNormal.Cross(gWorldFront);
    mBitangent = mGroundNormal.Cross(mTangent);
    ClearFlag(BlockFlag::Hidden);
    return 1;
}

// 0x5CDF10 - blob-тень дерева (TRIANGLESTRIP из 4 вершин), только у узла-владельца с 12 значениями состояния.
// Полуоси квада 0.7*scale вдоль тангенса и битангенса, подъём 0.1*normal, центр сдвинут под крону на 0.75*extent.
// Альфа - дневной свет погоды (кламп <= 0.8), RGB - серая интенсивность field_224. Скрытая тень и квад вне
// пирамиды вида не рисуются; возвращается результат BlockEffectGroup::Render
int BlockShadow::Render(int renderFlags, Renderer* renderer) {
    if (renderFlags & (kDrawDepthOnly | kDrawNoEffects)) {
        return 0;
    }
    BlockGenerator* node = mOwnerNode;
    // Тень рисуется только у живого дерева (12 значений состояния)
    if (!IsRenderable() || node->mParams.mValueCount != 12) {
        return BlockEffectGroup::Render(renderFlags, renderer);
    }

    // Полу-оси рисуемого квада и подъём над землёй
    Vector3 halfT = (mTangent * mScale) * 0.7f;
    Vector3 halfB = (mBitangent * mScale) * 0.7f;
    Vector3 lift  = mGroundNormal * 0.1f;

    // Смещение центра от точки контакта по экстентам footprint узла
    // Отклонения двух осей качания лежат числами с плавающей точкой в значениях 0 и 4
    const float* const sway = reinterpret_cast<const float*>(node->mParams.mValues);
    Vector3 offT            = (mTangent * sway[0]) * 0.75f;
    Vector3 offB            = (mBitangent * sway[4]) * 0.75f;

    Vector3 center = mContactPos - offT - offB + lift;

    // Альфа = дневной свет: max(R,G) (тай -> G), потом кламп снизу порогом
    // mBaseLightB и сверху 0.8. RGB = серая интенсивность тени.
    float light = (gWeatherTask->mBaseLightG >= gWeatherTask->mBaseLightR)
                      ? gWeatherTask->mBaseLightG
                      : gWeatherTask->mBaseLightR;
    if (light <= gWeatherTask->mBaseLightB) {
        light = gWeatherTask->mBaseLightB;
    }
    if (light > 0.8f) {
        light = 0.8f;
    }
    // Пятно под кроной в отложенном освещении уступает тени солнца от каскадов
    const float blobAlpha = gCascadeShadows.BlobAlpha(CascadeShadows::BlobKind::Tree);
    if (blobAlpha < 1.0f) {
        rhi::CountBlobShadow(blobAlpha);
    }
    if (blobAlpha <= 0.0f) {
        return BlockEffectGroup::Render(renderFlags, renderer);
    }
    int32 alpha     = (int32)(light * blobAlpha * 255.0f);
    int32 intensity = (int32)(gWeatherTask->mDayBrightness * 255.0f);
    uint32 color    = ((uint32)alpha << 24) | ((uint32)intensity << 16) | ((uint32)intensity << 8) | (uint32)intensity;

    // 4 угла TRIANGLESTRIP (center +- T +- B) с UV
    mVertices[0].pos   = center - halfT + halfB;
    mVertices[0].color = color;
    mVertices[0].u     = 0.0f;
    mVertices[0].v     = 1.0f;
    mVertices[1].pos   = center - halfT - halfB;
    mVertices[1].color = color;
    mVertices[1].u     = 0.0f;
    mVertices[1].v     = 0.0f;
    mVertices[2].pos   = center + halfT + halfB;
    mVertices[2].color = color;
    mVertices[2].u     = 1.0f;
    mVertices[2].v     = 1.0f;
    mVertices[3].pos   = center + halfT - halfB;
    mVertices[3].color = color;
    mVertices[3].u     = 1.0f;
    mVertices[3].v     = 0.0f;

    BoundSphere bounds;
    bounds.center = center;
    for (const scene3d::ColorVertex& vertex : mVertices) {
        bounds.radius = std::max(bounds.radius, static_cast<float>((vertex.pos - center).Length()));
    }
    scene3d::MaterialDesc material;
    if (renderer->IsPointVisible(&bounds) && renderer->DescribeMaterial(mMaterial, 0, &material)) {
        scene3d::DynamicDraw draw;
        draw.mTopology    = rhi::Topology::TriangleStrip;
        draw.mVertices    = mVertices;
        draw.mVertexCount = 4;
        rhi::CountEffectDraw(rhi::kEffectTreeShadow, draw.mVertexCount);
        renderer->GetScene().DrawDynamic(material, draw);
    }

    return BlockEffectGroup::Render(renderFlags, renderer);
}
