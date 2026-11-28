#pragma once
#include "core/common.h"

class Material;

// Контур билборда для RenderGlowOutline: точки по осям right/up, смещения по
// нормали (может не быть), UV первого кольца (при kGlowHasRing), флаги
// BlockGlowElement
struct GlowOutline {
    const float* mPointsX {};
    const float* mPointsY {};
    const float* mPointOffsets {};
    const float* mRingU {};
    const float* mRingV {};
    int32 mPointCount {};
    uint16 mFlags {};
    Material* mMaterial {};
};
