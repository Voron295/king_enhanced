#ifndef MATERIAL_CLASS_H
#define MATERIAL_CLASS_H

#include "Mask.h"
#include "Texture.h"
#include "graphics/scene3d/MaterialSlot.h"

// Material flags
#define MATERIAL_HAS_TEXTURE    1
#define MATERIAL_HAS_TTX        2
#define MATERIAL_MOVE           4
#define MATERIAL_HAS_ROTATION   8
#define MATERIAL_HAS_MASK       0x10
#define MATERIAL_IS_TRANSPARENT 0x20
#define MATERIAL_HAS_ITX        0x40
#define MATERIAL_NOZ            0x80
#define MATERIAL_NOF            0x100
#define MATERIAL_NOTILE         0x200
#define MATERIAL_ATT            0x400
#define MATERIAL_ENV            0x800
#define MATERIAL_USE_COL        0x1000
#define MATERIAL_HAS_REFLECTION 0x2000
#define MATERIAL_HAS_ALPHAMIR   0x4000
#define MATERIAL_NOTILEU        0x8000
#define MATERIAL_NOTILEV        0x10000
// Внутренний материал (mInternalId) не ставится следующей стадией; никто не взводит
#define MATERIAL_SKIP_INTERNAL 0x20000
#define MATERIAL_NOZWRITE      0x40000 // Z-тест без записи
#define MATERIAL_HAS_WAVE      0x100000
#define MATERIAL_HAS_BUMP      0x80000
// Слой читает копию сцены под стеклом кабины, капли базового слоя её преломляют
#define MATERIAL_BACKDROP 0x200000
// Салон кабины: картина на цилиндре, свет один на весь салон
#define MATERIAL_INTERIOR 0x400000

class Material {
public:
    // 0x5EA7D0
    Material() = default;

    char mName[32] {};
    int32 mFlags {};
    int32 mPower {};
    int32 mColorId {};
    int32 mInternalId {-1};
    int32 mInternalTexCoordsId {};
    int32 mParentId {-1};
    int32 mTextureId {};
    int32 mMaskId {};
    // Место последнего элемента с этим материалом в дереве модуля
    uint32 mDrawRank {};
    // Развёртка env-текстуры: "env" - kEnvPlanar, "envN" - N
    enum : int32 {
        kEnvPlanar     = 0,
        kEnvSpherical  = 1,
        kEnvHemisphere = 2,
        kEnvWorldPos   = 3, // по позиции вершины
    };
    int32 mEnvId {};
    int32 mColor {};
    Mask* mMask {};
    Texture* mTexture {};
    float mMoveX {};
    float mMoveY {};
    float mTransparency {};
    float mSpecular {};
    float mEnv1 {1.0f};
    float mEnv2 {1.0f};
    float mReflection {};
    float mRotation {};
    float mRotationPointX {};
    float mRotationPointY {};
    // Блоки констант статических мешей: без освещения и с освещением, у
    // анимированной цепочки - отдельно для граней (свой вариант анимации)
    scene3d::MaterialSlot mSlots[4] {};
};

#endif

// Флаги материала mat и всех его слоёв по цепочке mInternalId; materials - материалы модуля
int32 GetMaterialChainFlags(const Material* materials, const Material* mat);
// Материал экземпляра с раскраской paint: шагов по цепочке родителей mParentId
Material* GetPaintedMaterial(Material* materials, Material* mat, int32 paint);
// Материал смешивается из-за альфы текстур своих слоёв
bool BlendsByTextures(const Material* materials, const Material* mat);
// В цепочке слоёв есть текстура с цветовым ключом: материал с вырезами
bool HasColorKeyTexture(const Material* materials, const Material* mat);
