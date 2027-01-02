#pragma once
#include "graphics/rhi/Device.h"

struct ImageFile;

enum class ImageColor : uint8 {
    Srgb,   // цвет: выборка отдаёт линейный
    Linear, // данные: маски, коэффициенты
};

// Текстура с мипами для выборки шейдером. Удаляет её вызывающий
rhi::Texture CreateImageTexture(rhi::Device& device, const ImageFile& image, ImageColor color);
