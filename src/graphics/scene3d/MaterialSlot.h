#pragma once
#include "core/common.h"
#include "graphics/rhi/RhiTypes.h"
#include "graphics/rhi/SceneShaderKey.h"

namespace scene3d {

// Постоянный блок констант материала в хранилище Scene3D (вариант с освещением
// или без) и то, от чего он собран. Время, прозрачность объекта, туман области и
// блик в блок не входят
struct MaterialSlot {
    uint32 mOffset {};
    // Круг хранилища и поколение материалов, при которых блок записан
    uint32 mLap {};
    uint32 mGeneration {};
    // Цвет палитры, прозрачность материала, фактор текстуры (коэффициент
    // отражения меняет погода), наличие текстур стадий и режим альфы отражения,
    // с которыми собран блок
    uint32 mColor {};
    float mTransparency {};
    uint32 mTextureFactor {};
    uint32 mPresent {};
    bool mAlphaMirror {};
    // Ключ программы без тумана и блика; программы по туману (бит 0), блику (бит 1),
    // G-проходу (бит 2), лужам (бит 3) и воде с кубом (бит 4)
    rhi::SceneShaderKey mKey {};
    rhi::Program mPrograms[32] {};
};

} // namespace scene3d
