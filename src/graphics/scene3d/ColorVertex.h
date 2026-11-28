#pragma once
#include "core/common.h"
#include "math/Vector3.h"

namespace scene3d {

// Вершина раскладки VertexFormat::PositionColorUv
struct ColorVertex {
    Vector3 pos;
    uint32 color {}; // ARGB
    float u {};
    float v {};
};
static_assert(sizeof(ColorVertex) == 24);

} // namespace scene3d
