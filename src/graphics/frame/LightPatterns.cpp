#include "graphics/frame/LightPatterns.h"

#include "core/EmbeddedFile.h"
#include "core/Log.h"
#include "graphics/rhi/Programs.h"
#include "platform/Platform.h"

#include <vector>

extern const EmbeddedFile kAssetFiles[];
extern const uint32 kAssetFilesCount;

LightPatterns gLightPatterns;

namespace {

constexpr uint32 kSize = 512;

const char* const kFiles[LightPatterns::kCount] = {
    "lights/headlight_low.png",
    "lights/headlight_high.png",
};

bool LoadPattern(const char* path, std::vector<uint8>& pixels) {
    const EmbeddedFile* const file = FindEmbeddedFile(kAssetFiles, kAssetFilesCount, path);
    uint32 width                   = 0;
    uint32 height                  = 0;
    return file && platform::DecodePng(file->mData, file->mSize, pixels, width, height) && width == kSize && height == kSize;
}

} // namespace

bool LightPatterns::Init(rhi::Device* device) {
    static_assert(kCount == rhi::kLightPatternCount);
    mDevice = device;
    rhi::TextureDesc desc;
    desc.mWidth  = kSize * kCount;
    desc.mHeight = kSize;
    desc.mFormat = rhi::Format::RGBA8Srgb;
    desc.mFlags  = rhi::kTextureSampled;
    mTexture     = device->CreateTexture(desc);
    rhi::SamplerDesc sampler;
    sampler.mMipmaps = false;
    mSampler         = device->CreateSampler(sampler);
    if (!mTexture.IsValid() || !mSampler.IsValid()) {
        return false;
    }
    for (uint32 i = 0; i < kCount; ++i) {
        std::vector<uint8> pixels;
        if (!LoadPattern(kFiles[i], pixels)) {
            DebugLog("Headlights: pattern %s was not loaded, a plain cone is used", kFiles[i]);
            pixels.assign(static_cast<size_t>(kSize) * kSize * 4, 255);
        }
        device->UpdateTextureRegion(mTexture, i * kSize, 0, kSize, kSize, pixels.data(), kSize * 4);
    }
    return true;
}

void LightPatterns::Shutdown() {
    if (mDevice && mTexture.IsValid()) {
        mDevice->DestroyTexture(mTexture);
    }
    mTexture = {};
    mSampler = {};
    mDevice  = nullptr;
}

void LightPatterns::Bind() const {
    mDevice->SetTextures(rhi::kLightPatternSlot, 1, &mTexture);
    mDevice->SetSamplers(rhi::kLightPatternSlot, 1, &mSampler);
}
