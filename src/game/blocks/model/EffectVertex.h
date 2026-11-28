#pragma once
#include "core/common.h"
#include "math/Vector3.h"

// Вершина эффектов aeffects: FVF XYZ|NORMAL|TEX1, 32 байта. Тип общий: полоса горизонта моря
// (MarineNode::DrawHorizonQuad) и раскладка Lit1 Scene3D - тени машин, следы колёс, билборды людей
struct EffectVertex {
    Vector3 pos;    // 0x00
    Vector3 normal; // 0x0C
    float u {};     // 0x18
    float v {};     // 0x1C

    // 0x4BDFC0. Возврат this: вызыватели копируют результат в свой слот квада
    EffectVertex* Set(const Vector3& p, const Vector3& n, float tu, float tv) {
        pos    = p;
        normal = n;
        u      = tu;
        v      = tv;
        return this;
    }
};
VALIDATE_SIZE(EffectVertex, 0x20);
