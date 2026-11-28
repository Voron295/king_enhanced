#pragma once
#include "core/common.h"

struct RGB {
    uint8 r;
    uint8 g;
    uint8 b;
};

struct GraphicsPalette {
    RGB mColors[256] {};
    int mDepthMode {1}; // байт на пиксель режима, под который загружена палитра (kDepth8 / kDepth16)

    // 0x5BA360 - залить mColors[0..256) в палитру устройства
    void Upload();

    // 0x5B95F0 - индекс ближайшего к (r, g, b) цвета палитры по манхэттенскому расстоянию;
    // перебираются все 256 записей.
    uint8 FindNearestColor(uint8 r, uint8 g, uint8 b);

    // 0x5BA380 - значение пикселя для индекса палитры (берётся младший байт index): 8 бит - сам
    // индекс, mDepthMode 2 - ConvertRGB, иначе 0x00RRGGBB.
    uint32 IndexToColor(uint32 index);
};
