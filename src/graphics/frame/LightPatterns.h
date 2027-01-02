#pragma once
#include "core/common.h"
#include "graphics/rhi/Device.h"

// Рисунки пятна фар: сила света по направлениям внутри конуса, одна текстура со
// столбцом на рисунок. Файл - квадратный PNG, assets lights/headlight_*.png;
// середина - ось луча, край вписанного круга - край конуса
class LightPatterns {
public:
    enum Pattern : int32 {
        kPlain = -1, // ровный конус без картинки
        kLowBeam,
        kHighBeam,
        kCount,
    };

    bool Init(rhi::Device* device);
    void Shutdown();
    // Слот текстуры rhi::kLightPatternSlot
    void Bind() const;

private:
    rhi::Device* mDevice {};
    rhi::Texture mTexture;
    rhi::Sampler mSampler;
};

extern LightPatterns gLightPatterns;
