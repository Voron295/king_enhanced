#include "graphics/ImageTexture.h"

#include "graphics/ImageFile.h"

#include <algorithm>
#include <bit>

rhi::Texture CreateImageTexture(rhi::Device& device, const ImageFile& image, ImageColor color) {
    rhi::TextureDesc desc;
    desc.mWidth                = image.width;
    desc.mHeight               = image.height;
    desc.mMipLevels            = static_cast<uint32>(std::bit_width(std::max(image.width, image.height)));
    desc.mFormat               = color == ImageColor::Srgb ? rhi::Format::RGBA8Srgb : rhi::Format::RGBA8;
    desc.mFlags                = rhi::kTextureSampled | rhi::kTextureGenerateMips;
    const rhi::Texture texture = device.CreateTexture(desc);
    if (texture.IsValid()) {
        device.UpdateTexture(texture, image.pixels.data(), image.width * 4);
        device.GenerateMips(texture);
    }
    return texture;
}
