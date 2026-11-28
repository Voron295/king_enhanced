#include "graphics/rhi/RhiSelfTest.h"

#include "core/Log.h"
#include "graphics/rhi/ColorSpace.h"

#include <cmath>
#include <cstring>
#include <vector>

namespace rhi {

namespace {

constexpr uint32 kSize      = 4;
constexpr uint32 kReadWidth = 16;

const float kFaceColors[6][4] = {
    {1.0f, 0.0f, 0.0f, 1.0f},
    {0.0f, 1.0f, 0.0f, 1.0f},
    {0.0f, 0.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 0.0f, 1.0f},
    {0.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, 0.0f, 1.0f, 1.0f},
};

const float kLayerColors[3][4] = {
    {0.2f, 0.0f, 0.0f, 1.0f},
    {0.0f, 0.4f, 0.0f, 1.0f},
    {0.0f, 0.0f, 0.6f, 1.0f},
};

// Куб с мипами самотеста: уровней (4, 2, 1), грань +Z и цвет её уровня 1
constexpr uint32 kMipCubeLevels = 3;
constexpr uint16 kCubeFaceFront = 4;
const float kMipColor[4]        = {0.25f, 0.5f, 0.75f, 1.0f};
// Текстуры PSRead
constexpr uint32 kReadTextures = 9;

// Пиксель (0, 0) после PSWrite: uv центра пикселя цели 4x4
const float kWritten[4] = {0.125f, 0.125f, 0.2f, 0.8f};

const char* BackendName(Backend backend) {
    switch (backend) {
        case Backend::D3D11:
            return "D3D11";
        case Backend::OpenGL:
            return "OpenGL";
        case Backend::OpenGLES:
            return "OpenGL ES";
    }
    return "?";
}

float HalfToFloat(uint16 half) {
    const int32 exponent  = (half >> 10) & 31;
    const uint32 mantissa = half & 1023u;
    float value           = 0.0f;
    if (exponent == 0) {
        value = std::ldexp(static_cast<float>(mantissa), -24);
    } else if (exponent == 31) {
        value = mantissa != 0 ? NAN : INFINITY;
    } else {
        value = std::ldexp(static_cast<float>(mantissa | 1024u), exponent - 25);
    }
    return (half & 0x8000u) ? -value : value;
}

// Число без знака формата R11G11B10F: 5 бит порядка, mantissaBits бит мантиссы
float SmallFloatToFloat(uint32 bits, int32 mantissaBits) {
    const int32 exponent  = static_cast<int32>(bits >> mantissaBits);
    const uint32 mantissa = bits & ((1u << mantissaBits) - 1u);
    if (exponent == 0) {
        return std::ldexp(static_cast<float>(mantissa), -14 - mantissaBits);
    }
    if (exponent == 31) {
        return INFINITY;
    }
    return std::ldexp(static_cast<float>(mantissa | (1u << mantissaBits)), exponent - 15 - mantissaBits);
}

// Ресурсы проверки живут до её конца
class SelfTest {
public:
    explicit SelfTest(Device& device)
        : mDevice(device) {}
    ~SelfTest();
    SelfTest(const SelfTest&)            = delete;
    SelfTest& operator=(const SelfTest&) = delete;

    bool Run();

private:
    // Заливка и чтение по текселю текстур RGBA32F, R32UI, R16UI (полностью и строками),
    // старшие слоты текстур и констант, цель только с глубиной и участок вьюпорта,
    // сравнение с линейным фильтром
    void RunFetch(const float* clearColor);
    // Цель 4 x 4 только с глубиной: очистка 1, правая половина вьюпортом - 0.25
    Texture DrawDepthOnlyHalf();
    Texture NewTexture(uint32 width, uint32 height, Format format, uint32 flags, TextureType type = TextureType::Tex2D, uint32 layers = 1, uint32 mipLevels = 1);
    RenderTarget NewTarget(const RenderTargetDesc& desc);
    // Проход с очисткой цвета и глубины и одним полноэкранным треугольником
    void Pass(RenderTarget target, const PipelineDesc* pipeline, const float* clearColor, float clearDepth);
    // Пиксель текстуры с kTextureReadback в float по формату; false - не прочитан
    bool ReadPixel(Texture texture, Format format, uint32 x, uint32 y, float* out);
    void Expect(const char* name, const float* actual, const float* expected, uint32 channels, float tolerance);
    void ExpectPixel(const char* name, Texture texture, Format format, uint32 x, uint32 y, const float* expected, uint32 channels, float tolerance);
    void Fail(const char* name, const char* reason);

    Device& mDevice;
    std::vector<Texture> mTextures;
    std::vector<RenderTarget> mTargets;
    uint32 mChecks {};
    uint32 mFailures {};
};

SelfTest::~SelfTest() {
    for (RenderTarget target : mTargets) {
        mDevice.DestroyRenderTarget(target);
    }
    for (Texture texture : mTextures) {
        mDevice.DestroyTexture(texture);
    }
}

Texture SelfTest::NewTexture(uint32 width, uint32 height, Format format, uint32 flags, TextureType type, uint32 layers, uint32 mipLevels) {
    TextureDesc desc;
    desc.mWidth          = width;
    desc.mHeight         = height;
    desc.mFormat         = format;
    desc.mFlags          = flags;
    desc.mType           = type;
    desc.mLayers         = layers;
    desc.mMipLevels      = mipLevels;
    const Texture result = mDevice.CreateTexture(desc);
    if (result.IsValid()) {
        mTextures.push_back(result);
    }
    return result;
}

RenderTarget SelfTest::NewTarget(const RenderTargetDesc& desc) {
    const RenderTarget result = mDevice.CreateRenderTarget(desc);
    if (result.IsValid()) {
        mTargets.push_back(result);
    }
    return result;
}

void SelfTest::Pass(RenderTarget target, const PipelineDesc* pipeline, const float* clearColor, float clearDepth) {
    PassActions actions;
    actions.mColorLoad = LoadAction::Clear;
    memcpy(actions.mClearColor, clearColor, sizeof(actions.mClearColor));
    actions.mDepthLoad  = LoadAction::Clear;
    actions.mClearDepth = clearDepth;
    mDevice.BeginPass(target, actions);
    if (pipeline) {
        mDevice.SetPipeline(mDevice.CreatePipeline(*pipeline));
        mDevice.Draw(3, 0);
    }
    mDevice.EndPass();
}

bool SelfTest::ReadPixel(Texture texture, Format format, uint32 x, uint32 y, float* out) {
    MappedData mapped;
    if (!mDevice.MapReadback(texture, &mapped)) {
        return false;
    }
    const uint8* const pixel = static_cast<const uint8*>(mapped.mData) + static_cast<size_t>(y) * mapped.mPitch + static_cast<size_t>(x) * FormatBytes(format);
    uint32 bits              = 0;
    memcpy(&bits, pixel, sizeof(bits));
    out[0] = out[1] = out[2] = 0.0f;
    out[3]                   = 1.0f;
    switch (format) {
        case Format::RGBA8:
        case Format::RGBA8Srgb:
            for (uint32 i = 0; i < 4; ++i) {
                out[i] = static_cast<float>(pixel[i]) / 255.0f;
            }
            break;
        case Format::BGRA8:
            out[0] = static_cast<float>(pixel[2]) / 255.0f;
            out[1] = static_cast<float>(pixel[1]) / 255.0f;
            out[2] = static_cast<float>(pixel[0]) / 255.0f;
            out[3] = static_cast<float>(pixel[3]) / 255.0f;
            break;
        case Format::RGB10A2:
            out[0] = static_cast<float>(bits & 1023u) / 1023.0f;
            out[1] = static_cast<float>((bits >> 10) & 1023u) / 1023.0f;
            out[2] = static_cast<float>((bits >> 20) & 1023u) / 1023.0f;
            out[3] = static_cast<float>(bits >> 30) / 3.0f;
            break;
        case Format::R11G11B10F:
            out[0] = SmallFloatToFloat(bits & 2047u, 6);
            out[1] = SmallFloatToFloat((bits >> 11) & 2047u, 6);
            out[2] = SmallFloatToFloat(bits >> 22, 5);
            break;
        case Format::RGBA16F:
            for (uint32 i = 0; i < 4; ++i) {
                uint16 half = 0;
                memcpy(&half, pixel + i * 2, sizeof(half));
                out[i] = HalfToFloat(half);
            }
            break;
        case Format::D32F:
            memcpy(out, pixel, sizeof(float));
            break;
        case Format::RGBA32F:
            memcpy(out, pixel, sizeof(float) * 4);
            break;
        case Format::R32UI:
            out[0] = static_cast<float>(bits);
            break;
        case Format::R16UI:
            out[0] = static_cast<float>(bits & 0xFFFFu);
            break;
        case Format::D24S8:
            break;
    }
    mDevice.UnmapReadback(texture);
    return true;
}

void SelfTest::Fail(const char* name, const char* reason) {
    ++mChecks;
    ++mFailures;
    DebugLog("RHI self-test: %s FAILED - %s", name, reason);
}

void SelfTest::Expect(const char* name, const float* actual, const float* expected, uint32 channels, float tolerance) {
    ++mChecks;
    bool same = true;
    for (uint32 i = 0; i < channels; ++i) {
        same = same && std::fabs(actual[i] - expected[i]) <= tolerance;
    }
    if (!same) {
        ++mFailures;
    }
    DebugLog("RHI self-test: %s %s - got %.6f %.6f %.6f %.6f, expected %.6f %.6f %.6f %.6f", name, same ? "ok" : "FAILED", actual[0], channels > 1 ? actual[1] : 0.0f, channels > 2 ? actual[2] : 0.0f, channels > 3 ? actual[3] : 0.0f, expected[0], channels > 1 ? expected[1] : 0.0f, channels > 2 ? expected[2] : 0.0f, channels > 3 ? expected[3] : 0.0f);
}

void SelfTest::ExpectPixel(const char* name, Texture texture, Format format, uint32 x, uint32 y, const float* expected, uint32 channels, float tolerance) {
    float actual[4] {};
    if (!ReadPixel(texture, format, x, y, actual)) {
        Fail(name, "readback failed");
        return;
    }
    Expect(name, actual, expected, channels, tolerance);
}

bool SelfTest::Run() {
    const Program writeProgram = mDevice.CreateProgram(ProgramId::RhiTestWrite);
    const Program farProgram   = mDevice.CreateProgram(ProgramId::RhiTestFar);
    const Program readProgram  = mDevice.CreateProgram(ProgramId::RhiTestRead);
    if (!writeProgram.IsValid() || !farProgram.IsValid() || !readProgram.IsValid()) {
        Fail("programs", "not created");
        return false;
    }
    PipelineDesc color;
    color.mProgram = writeProgram;
    PipelineDesc depth;
    depth.mProgram              = writeProgram;
    depth.mDepth                = {true, true, CompareFunc::Always};
    PipelineDesc bias           = depth;
    bias.mRaster.mDepthBias     = 1000;
    PipelineDesc farClip        = depth;
    farClip.mProgram            = farProgram;
    PipelineDesc farClamp       = farClip;
    farClamp.mRaster.mDepthClip = false;
    PipelineDesc read;
    read.mProgram = readProgram;

    SamplerDesc pointDesc;
    pointDesc.mMin               = Filter::Point;
    pointDesc.mMag               = Filter::Point;
    pointDesc.mMip               = Filter::Point;
    pointDesc.mMipmaps           = false;
    SamplerDesc compareDesc      = pointDesc;
    compareDesc.mCompare         = true;
    compareDesc.mCompareFunc     = CompareFunc::LessEqual;
    SamplerDesc mipPointDesc     = pointDesc;
    mipPointDesc.mMipmaps        = true;
    const Sampler pointSampler   = mDevice.CreateSampler(pointDesc);
    const Sampler compareSampler = mDevice.CreateSampler(compareDesc);
    const Sampler mipSampler     = mDevice.CreateSampler(mipPointDesc);

    const float black[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    const uint32 target  = kTextureRenderTarget | kTextureReadback;

    // Четыре цели разных форматов и глубина D32F в одном проходе
    const Texture mrt[kMaxColorTargets] = {NewTexture(kSize, kSize, Format::RGBA8, target), NewTexture(kSize, kSize, Format::RGB10A2, target), NewTexture(kSize, kSize, Format::R11G11B10F, target), NewTexture(kSize, kSize, Format::RGBA16F, target)};
    const Texture mrtDepth              = NewTexture(kSize, kSize, Format::D32F, kTextureDepth | kTextureSampled | kTextureReadback);
    RenderTargetDesc mrtDesc;
    for (uint32 i = 0; i < kMaxColorTargets; ++i) {
        mrtDesc.mColor[i] = mrt[i];
    }
    mrtDesc.mDepth                = mrtDepth;
    const RenderTarget mrtTarget  = NewTarget(mrtDesc);
    const Texture srgbColor       = NewTexture(kSize, kSize, Format::RGBA8Srgb, target);
    const RenderTarget srgbTarget = NewTarget(RenderTargetDesc {{srgbColor}, {}});
    if (!mrtTarget.IsValid() || !srgbTarget.IsValid()) {
        Fail("targets", "multiple render targets or sRGB target were not created");
        return false;
    }
    Pass(mrtTarget, &depth, black, 1.0f);
    Pass(srgbTarget, &color, black, 1.0f);
    ExpectPixel("mrt RGBA8", mrt[0], Format::RGBA8, 0, 0, kWritten, 4, 0.006f);
    const float corner[4] = {0.875f, 0.375f, 0.2f, 0.8f};
    ExpectPixel("mrt RGBA8 pixel (3, 1)", mrt[0], Format::RGBA8, 3, 1, corner, 4, 0.006f);
    const float rgb10a2[4] = {0.2f, 0.4f, 0.6f, 1.0f / 3.0f};
    ExpectPixel("mrt RGB10A2", mrt[1], Format::RGB10A2, 0, 0, rgb10a2, 4, 0.002f);
    const float r11g11b10[4] = {1.5f, 0.25f, 2.0f, 1.0f};
    ExpectPixel("mrt R11G11B10F", mrt[2], Format::R11G11B10F, 0, 0, r11g11b10, 3, 0.001f);
    const float rgba16[4] = {-1.5f, 0.125f, 100.0f, 0.5f};
    ExpectPixel("mrt RGBA16F", mrt[3], Format::RGBA16F, 0, 0, rgba16, 4, 0.001f);
    const float quarter[4] = {0.25f, 0.0f, 0.0f, 0.0f};
    ExpectPixel("depth D32F readback", mrtDepth, Format::D32F, 0, 0, quarter, 1, 0.000001f);
    const float encoded[4] = {LinearToSrgb(0.125f), LinearToSrgb(0.125f), LinearToSrgb(0.2f), 0.8f};
    ExpectPixel("RGBA8Srgb target", srgbColor, Format::RGBA8Srgb, 0, 0, encoded, 4, 0.006f);

    // Очистка одной цели из четырёх
    PassActions load;
    mDevice.BeginPass(mrtTarget, load);
    const float grey[4] = {0.5f, 0.5f, 0.5f, 1.0f};
    mDevice.ClearColorTarget(2, grey);
    mDevice.EndPass();
    ExpectPixel("clear one target", mrt[2], Format::R11G11B10F, 0, 0, grey, 3, 0.001f);
    ExpectPixel("clear one target, others kept", mrt[0], Format::RGBA8, 0, 0, kWritten, 4, 0.006f);

    // Копия глубины
    const Texture depthCopy = NewTexture(kSize, kSize, Format::D32F, kTextureDepth | kTextureSampled | kTextureReadback);
    mDevice.CopyTexture(depthCopy, mrtDepth);
    ExpectPixel("depth copy", depthCopy, Format::D32F, 0, 0, quarter, 1, 0.000001f);

    // Куб: грани очищены своими цветами, на +X нарисован градиент
    const Texture cube = NewTexture(kSize, kSize, Format::RGBA8, kTextureRenderTarget | kTextureSampled, TextureType::Cube);
    for (uint16 face = 0; face < 6; ++face) {
        const RenderTarget faceTarget = NewTarget(RenderTargetDesc {{TargetAttachment(cube, face)}, {}});
        if (!faceTarget.IsValid()) {
            Fail("cube face target", "not created");
            return false;
        }
        Pass(faceTarget, face == 0 ? &color : nullptr, kFaceColors[face], 1.0f);
    }
    // Куб RGBA16F с мипами: грани очищены своими цветами, мипы построены, уровень 1
    // грани +Z очищен отдельно после построения
    const Texture mipCube = NewTexture(kSize, kSize, Format::RGBA16F, kTextureRenderTarget | kTextureSampled | kTextureGenerateMips, TextureType::Cube, 1, kMipCubeLevels);
    for (uint16 face = 0; face < 6; ++face) {
        const RenderTarget faceTarget = NewTarget(RenderTargetDesc {{TargetAttachment(mipCube, face)}, {}});
        if (!faceTarget.IsValid()) {
            Fail("mip cube face target", "not created");
            return false;
        }
        Pass(faceTarget, nullptr, kFaceColors[face], 1.0f);
    }
    mDevice.GenerateMips(mipCube);
    const RenderTarget mipTarget = NewTarget(RenderTargetDesc {{TargetAttachment(mipCube, kCubeFaceFront, 1)}, {}});
    if (!mipTarget.IsValid()) {
        Fail("cube face mip target", "not created");
        return false;
    }
    Pass(mipTarget, nullptr, kMipColor, 1.0f);
    // Массив цветов и массив глубины: слой на цель
    const Texture layers = NewTexture(kSize, kSize, Format::RGBA8, kTextureRenderTarget | kTextureSampled, TextureType::Tex2DArray, 3);
    for (uint16 layer = 0; layer < 3; ++layer) {
        const RenderTarget layerTarget = NewTarget(RenderTargetDesc {{TargetAttachment(layers, layer)}, {}});
        if (!layerTarget.IsValid()) {
            Fail("array layer target", "not created");
            return false;
        }
        Pass(layerTarget, nullptr, kLayerColors[layer], 1.0f);
    }
    const Texture depthLayers = NewTexture(kSize, kSize, Format::D32F, kTextureDepth | kTextureSampled | kTextureReadback, TextureType::Tex2DArray, 2);
    for (uint16 layer = 0; layer < 2; ++layer) {
        RenderTargetDesc desc;
        desc.mDepth                    = TargetAttachment(depthLayers, layer);
        const RenderTarget layerTarget = NewTarget(desc);
        if (!layerTarget.IsValid()) {
            Fail("depth array layer target", "not created");
            return false;
        }
        Pass(layerTarget, nullptr, black, layer == 0 ? 0.5f : 0.75f);
    }
    const float layerDepth[4] = {0.5f, 0.0f, 0.0f, 0.0f};
    ExpectPixel("depth array layer 0 readback", depthLayers, Format::D32F, 0, 0, layerDepth, 1, 0.000001f);

    // Текстура игры с видом sRGB (BGRA8 с мипами) и текстура формата sRGB
    const Texture game = NewTexture(kSize, kSize, Format::BGRA8, kTextureSampled | kTextureGenerateMips | kTextureSrgbView, TextureType::Tex2D, 1, 3);
    uint8 pixels[kSize * kSize * 4];
    for (uint32 i = 0; i < kSize * kSize; ++i) {
        pixels[i * 4]     = 0x40;
        pixels[i * 4 + 1] = 0x80;
        pixels[i * 4 + 2] = 0xC0;
        pixels[i * 4 + 3] = 0xFF;
    }
    mDevice.UpdateTexture(game, pixels, kSize * 4);
    mDevice.GenerateMips(game);
    const bool srgbViews = mDevice.SupportsSrgbViews();
    Texture gameSrgb     = srgbViews ? mDevice.CreateSrgbView(game) : Texture {};
    if (gameSrgb.IsValid()) {
        mTextures.push_back(gameSrgb);
    }
    const Texture srgbTexture = NewTexture(kSize, kSize, Format::RGBA8Srgb, kTextureSampled);
    memset(pixels, 0x80, sizeof(pixels));
    mDevice.UpdateTexture(srgbTexture, pixels, kSize * 4);

    // Строка результатов: пиксель на выборку
    const Texture results         = NewTexture(kReadWidth, 1, Format::RGBA16F, target);
    const RenderTarget readTarget = NewTarget(RenderTargetDesc {{results}, {}});
    if (!readTarget.IsValid()) {
        Fail("result target", "not created");
        return false;
    }
    const Texture textures[kReadTextures] = {mrtDepth, mrtDepth, depthLayers, cube, layers, gameSrgb.IsValid() ? gameSrgb : game, game, srgbTexture, mipCube};
    const Sampler samplers[kReadTextures] = {pointSampler, compareSampler, compareSampler, pointSampler, pointSampler, pointSampler, pointSampler, pointSampler, mipSampler};
    mDevice.SetTextures(0, kReadTextures, textures);
    mDevice.SetSamplers(0, kReadTextures, samplers);
    Pass(readTarget, &read, black, 1.0f);
    const Texture none[kReadTextures] {};
    mDevice.SetTextures(0, kReadTextures, none);

    struct ReadCheck {
        const char* mName;
        float mExpected[4];
        uint32 mChannels;
        float mTolerance;
    };
    const float decoded[3]   = {SrgbToLinear(192.0f / 255.0f), SrgbToLinear(128.0f / 255.0f), SrgbToLinear(64.0f / 255.0f)};
    const float half8        = SrgbToLinear(128.0f / 255.0f);
    const ReadCheck checks[] = {
        {"sample D32F depth", {0.25f}, 1, 0.001f},
        {"compare 0.2 <= 0.25", {1.0f}, 1, 0.001f},
        {"compare 0.3 <= 0.25", {0.0f}, 1, 0.001f},
        {"compare array layer 1: 0.7 <= 0.75", {1.0f}, 1, 0.001f},
        {"compare array layer 1: 0.8 <= 0.75", {0.0f}, 1, 0.001f},
        {"compare array layer 0: 0.45 <= 0.5", {1.0f}, 1, 0.001f},
        {"cube +X texel (0, 0)", {32.0f / 255.0f, 32.0f / 255.0f, 51.0f / 255.0f, 204.0f / 255.0f}, 4, 0.004f},
        {"cube -Y", {kFaceColors[3][0], kFaceColors[3][1], kFaceColors[3][2], 1.0f}, 4, 0.004f},
        {"cube +Z", {kFaceColors[4][0], kFaceColors[4][1], kFaceColors[4][2], 1.0f}, 4, 0.004f},
        {"array layer 2", {kLayerColors[2][0], kLayerColors[2][1], kLayerColors[2][2], 1.0f}, 4, 0.004f},
        {"array layer 1", {kLayerColors[1][0], kLayerColors[1][1], kLayerColors[1][2], 1.0f}, 4, 0.004f},
        {"BGRA8 sRGB view", {decoded[0], decoded[1], decoded[2], 1.0f}, 4, 0.006f},
        {"BGRA8 plain view", {192.0f / 255.0f, 128.0f / 255.0f, 64.0f / 255.0f, 1.0f}, 4, 0.004f},
        {"RGBA8Srgb texture", {half8, half8, half8, 128.0f / 255.0f}, 4, 0.006f},
        {"cube mip 1 of +Z drawn as a target", {kMipColor[0], kMipColor[1], kMipColor[2], 1.0f}, 4, 0.002f},
        {"cube mip 2 of -X from GenerateMips", {kFaceColors[1][0], kFaceColors[1][1], kFaceColors[1][2], 1.0f}, 4, 0.002f},
    };
    for (uint32 i = 0; i < sizeof(checks) / sizeof(checks[0]); ++i) {
        if (i == 11 && !gameSrgb.IsValid()) {
            ++mChecks;
            DebugLog("RHI self-test: %s skipped - %s", checks[i].mName, srgbViews ? "view was not created" : "the backend has no sRGB views");
            if (srgbViews) {
                ++mFailures;
            }
            continue;
        }
        ExpectPixel(checks[i].mName, results, Format::RGBA16F, i, 0, checks[i].mExpected, checks[i].mChannels, checks[i].mTolerance);
    }

    RunFetch(black);

    // Смещение глубины: значение растёт на единицы младшего разряда
    const Texture biasColor  = NewTexture(kSize, kSize, Format::RGBA8, kTextureRenderTarget);
    const Texture biasDepth  = NewTexture(kSize, kSize, Format::D32F, kTextureDepth | kTextureReadback);
    const RenderTarget biasT = NewTarget(RenderTargetDesc {{biasColor}, biasDepth});
    Pass(biasT, &bias, black, 1.0f);
    float biased[4] {};
    if (!ReadPixel(biasDepth, Format::D32F, 0, 0, biased)) {
        Fail("depth bias", "readback failed");
    } else {
        ++mChecks;
        const bool ok = biased[0] > 0.25f + 1.0e-7f && biased[0] < 0.26f;
        if (!ok) {
            ++mFailures;
        }
        DebugLog("RHI self-test: depth bias 1000 %s - depth %.9f (without bias 0.25)", ok ? "ok" : "FAILED", biased[0]);
    }

    // За дальней плоскостью: с отсечением ничего, с зажимом - рисуется на глубине 1
    const Texture clipColor   = NewTexture(kSize, kSize, Format::RGBA8, target);
    const Texture clipDepth   = NewTexture(kSize, kSize, Format::D32F, kTextureDepth);
    const Texture clampColor  = NewTexture(kSize, kSize, Format::RGBA8, target);
    const Texture clampDepth  = NewTexture(kSize, kSize, Format::D32F, kTextureDepth | kTextureReadback);
    const RenderTarget clipT  = NewTarget(RenderTargetDesc {{clipColor}, clipDepth});
    const RenderTarget clampT = NewTarget(RenderTargetDesc {{clampColor}, clampDepth});
    Pass(clipT, &farClip, black, 0.0f);
    Pass(clampT, &farClamp, black, 0.0f);
    ExpectPixel("depth clip on", clipColor, Format::RGBA8, 0, 0, black, 4, 0.004f);
    ExpectPixel("depth clip off: drawn", clampColor, Format::RGBA8, 0, 0, kWritten, 4, 0.006f);
    const float one[4] = {1.0f, 0.0f, 0.0f, 0.0f};
    ExpectPixel("depth clip off: depth clamped", clampDepth, Format::D32F, 0, 0, one, 1, 0.000001f);

    DebugLog("RHI self-test (%s): %u checks, %u failed", BackendName(mDevice.GetBackend()), mChecks, mFailures);
    return mFailures == 0;
}

void SelfTest::RunFetch(const float* clearColor) {
    const Program fetchProgram = mDevice.CreateProgram(ProgramId::RhiTestFetch);
    if (!fetchProgram.IsValid()) {
        Fail("texel fetch program", "not created");
        return;
    }
    constexpr uint32 kDataHeight = 2;
    const Texture wide           = NewTexture(kSize, kDataHeight, Format::RGBA32F, kTextureSampled);
    const Texture words          = NewTexture(kSize, kSize, Format::R32UI, kTextureSampled);
    const Texture halves         = NewTexture(kSize, kDataHeight, Format::R16UI, kTextureSampled);
    const Texture results        = NewTexture(kReadWidth, 1, Format::RGBA16F, kTextureRenderTarget | kTextureReadback);
    const RenderTarget target    = NewTarget(RenderTargetDesc {{results}, {}});
    const Texture depthHalf      = DrawDepthOnlyHalf();
    if (!wide.IsValid() || !words.IsValid() || !halves.IsValid() || !target.IsValid() || !depthHalf.IsValid()) {
        Fail("texel fetch textures", "not created");
        return;
    }
    float wideData[kDataHeight][kSize][4] {};
    const float origin[4] = {0.5f, 0.25f, 0.125f, 0.75f};
    const float exact[4]  = {100000.25f, -2.5f, 0.001234f, 1.0f};
    memcpy(wideData[0][0], origin, sizeof(origin));
    memcpy(wideData[1][2], exact, sizeof(exact));
    mDevice.UpdateTexture(wide, wideData, kSize * sizeof(wideData[0][0]));
    // Целые - строками: проверяется и заливка части уровня
    uint32 wordData[kSize][kSize] {};
    mDevice.UpdateTexture(words, wordData, sizeof(wordData[0]));
    uint32 wordRow[kSize] {};
    wordRow[1] = 0xA1B2C3D4u;
    mDevice.UpdateTextureRegion(words, 0, 2, kSize, 1, wordRow, sizeof(wordRow));
    uint16 halfRows[kDataHeight][kSize] {};
    halfRows[0][3] = 0xBEEF;
    halfRows[1][0] = 0x1234;
    mDevice.UpdateTextureRegion(halves, 0, 0, kSize, 1, halfRows[0], sizeof(halfRows[0]));
    mDevice.UpdateTextureRegion(halves, 0, 1, kSize, 1, halfRows[1], sizeof(halfRows[1]));

    SamplerDesc pointDesc;
    pointDesc.mMin                  = Filter::Point;
    pointDesc.mMag                  = Filter::Point;
    pointDesc.mMip                  = Filter::Point;
    pointDesc.mMipmaps              = false;
    const Sampler point             = mDevice.CreateSampler(pointDesc);
    SamplerDesc linearCompareDesc   = pointDesc;
    linearCompareDesc.mMin          = Filter::Linear;
    linearCompareDesc.mMag          = Filter::Linear;
    linearCompareDesc.mCompare      = true;
    linearCompareDesc.mCompareFunc  = CompareFunc::LessEqual;
    const Sampler linearCompare     = mDevice.CreateSampler(linearCompareDesc);
    const Texture textures[3]       = {wide, words, halves};
    const Sampler samplers[3]       = {point, point, point};
    const Texture highTextures[2]   = {wide, depthHalf};
    const Sampler highSamplers[2]   = {point, linearCompare};
    const RhiTestSlotConstants slot = {{0.125f, 0.25f, 0.5f, 1.0f}};
    BufferDesc slotDesc;
    slotDesc.mSize          = sizeof(slot);
    slotDesc.mBind          = BufferBind::Constant;
    slotDesc.mUsage         = BufferUsage::Static;
    const Buffer slotBuffer = mDevice.CreateBuffer(slotDesc, &slot);
    PipelineDesc fetch;
    fetch.mProgram = fetchProgram;
    mDevice.SetTextures(0, 3, textures);
    mDevice.SetSamplers(0, 3, samplers);
    mDevice.SetTextures(kRhiTestTextureSlot, 2, highTextures);
    mDevice.SetSamplers(kRhiTestTextureSlot, 2, highSamplers);
    mDevice.SetConstantBuffer(kStagePixel, kRhiTestConstantSlot, slotBuffer, 0, 0);
    Pass(target, &fetch, clearColor, 1.0f);
    const Texture none[3] {};
    mDevice.SetTextures(0, 3, none);
    mDevice.SetTextures(kRhiTestTextureSlot, 2, none);
    mDevice.SetConstantBuffer(kStagePixel, kRhiTestConstantSlot, Buffer {}, 0, 0);
    if (slotBuffer.IsValid()) {
        mDevice.DestroyBuffer(slotBuffer);
    }

    const float expectWide[4]   = {0.25f, -2.5f, 1.234f, 1.0f};
    const float expectWord[4]   = {212.0f, 195.0f, 178.0f, 161.0f};
    const float expectHalves[4] = {239.0f, 190.0f, 52.0f, 18.0f};
    ExpectPixel("fetch RGBA32F", results, Format::RGBA16F, 0, 0, expectWide, 4, 0.002f);
    ExpectPixel("fetch R32UI row", results, Format::RGBA16F, 1, 0, expectWord, 4, 0.001f);
    ExpectPixel("fetch R16UI rows", results, Format::RGBA16F, 2, 0, expectHalves, 4, 0.001f);
    ExpectPixel("fetch RGBA32F texel (0, 0)", results, Format::RGBA16F, 3, 0, origin, 4, 0.001f);
    ExpectPixel("texture slot 9", results, Format::RGBA16F, 4, 0, origin, 4, 0.001f);
    ExpectPixel("constant slot 7", results, Format::RGBA16F, 5, 0, slot.value, 4, 0.001f);
    const bool es = mDevice.GetBackend() == Backend::OpenGLES;
    if (es) {
        // D32F в GLES 3.0 не фильтруется и не читается процессором
        mChecks += 3;
        DebugLog("RHI self-test: depth-only target and linear compare skipped - OpenGL ES");
        return;
    }
    const float half[4] = {0.5f, 0.0f, 0.0f, 1.0f};
    ExpectPixel("linear compare at texel edge, slot 10", results, Format::RGBA16F, 6, 0, half, 4, 0.01f);
    const float cleared[4] = {1.0f, 0.0f, 0.0f, 0.0f};
    const float drawn[4]   = {0.25f, 0.0f, 0.0f, 0.0f};
    ExpectPixel("depth-only target outside viewport", depthHalf, Format::D32F, 0, 0, cleared, 1, 0.000001f);
    ExpectPixel("depth-only target in viewport", depthHalf, Format::D32F, 3, 0, drawn, 1, 0.000001f);
}

Texture SelfTest::DrawDepthOnlyHalf() {
    const Program writeProgram = mDevice.CreateProgram(ProgramId::RhiTestWrite);
    const Texture depth        = NewTexture(kSize, kSize, Format::D32F, kTextureDepth | kTextureSampled | kTextureReadback);
    RenderTargetDesc desc;
    desc.mDepth               = depth;
    const RenderTarget target = NewTarget(desc);
    if (!writeProgram.IsValid() || !target.IsValid()) {
        return {};
    }
    PipelineDesc pipeline;
    pipeline.mProgram          = writeProgram;
    pipeline.mDepth            = {true, true, CompareFunc::Always};
    pipeline.mBlend.mWriteMask = 0;
    PassActions actions;
    actions.mDepthLoad  = LoadAction::Clear;
    actions.mClearDepth = 1.0f;
    mDevice.BeginPass(target, actions);
    Viewport half;
    half.mX      = static_cast<float>(kSize / 2);
    half.mWidth  = static_cast<float>(kSize / 2);
    half.mHeight = static_cast<float>(kSize);
    mDevice.SetViewport(half);
    mDevice.SetPipeline(mDevice.CreatePipeline(pipeline));
    mDevice.Draw(3, 0);
    mDevice.EndPass();
    return depth;
}

} // namespace

bool RunSelfTest(Device& device) {
    SelfTest test(device);
    return test.Run();
}

} // namespace rhi
