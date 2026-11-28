#include "GraphicsPalette.h"

#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/GraphicsDevice.h"

#include <cstdlib>

// 0x5BA360 - применить палитру к железу. Без включённого устройства палитра никуда не
// заливается
void GraphicsPalette::Upload() {
    if (gDisplayState == kDisplayDevice) {
        gGraphicsDevice.SetPaletteColors(mColors, 256);
    }
}

// У всех разностей диапазон [-255, 255], переполнения нет.
static int32 AbsDiff(int32 a, int32 b) {
    const int32 d = a - b;
    return d < 0 ? -d : d;
}

// 0x5B95F0. Ближайший цвет палитры по сумме модулей разностей каналов. Перебор всегда до 256,
// счётчики палитры не участвуют; при равенстве побеждает первый встреченный минимум.
uint8 GraphicsPalette::FindNearestColor(uint8 r, uint8 g, uint8 b) {
    int32 bestDist = AbsDiff(b, mColors[0].b) + AbsDiff(g, mColors[0].g) + AbsDiff(r, mColors[0].r);
    int32 best     = 0;

    for (int32 i = 1; i < 256; ++i) {
        const RGB& c  = mColors[i];
        const int32 d = AbsDiff(b, c.b) + AbsDiff(r, c.r) + AbsDiff(g, c.g);
        if (d < bestDist) {
            bestDist = d;
            best     = i;
        }
    }
    return (uint8)best;
}

// 0x5BA380
uint32 GraphicsPalette::IndexToColor(uint32 index) {
    const uint8 i = (uint8)index;
    if (mDepthMode == kDepth8) {
        return i;
    }
    const RGB& c = mColors[i];
    if (mDepthMode == kDepth16) {
        return ConvertRGB(c.r, c.g, c.b);
    }
    return ((uint32)c.r << 16) | ((uint32)c.g << 8) | c.b;
}
