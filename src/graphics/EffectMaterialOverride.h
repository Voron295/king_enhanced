#pragma once
#include "core/common.h"
#include "graphics/GraphicsPalette.h"

// Прозрачность, флаги и цвет эффекта на одну отрисовку поверх общего материала:
// материал и палитра не меняются. Действует, только если цепочка родителей
// прохода не заменила материал
struct EffectMaterialOverride {
    // Задаются только MATERIAL_IS_TRANSPARENT и MATERIAL_USE_COL
    int32 mSetFlags {};
    int32 mClearFlags {};
    bool mHasTransparency {};
    float mTransparency {};
    // Цвет вместо палитры[mColorId]: явный или другой индекс палитры
    bool mHasColor {};
    RGB mColor {};
    int32 mColorId {-1};
    // Светящийся эффект: MaterialDesc::mEmissive
    bool mEmissive {};

    int32 ApplyFlags(int32 flags) const {
        return (flags | mSetFlags) & ~mClearFlags;
    }
    void SetTransparency(float transparency) {
        mHasTransparency = true;
        mTransparency    = transparency;
    }
    void SetColor(const RGB& color) {
        mHasColor = true;
        mColor    = color;
    }
};
