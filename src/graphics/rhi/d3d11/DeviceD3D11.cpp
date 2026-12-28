#include "graphics/rhi/d3d11/DeviceD3D11.h"

#include "core/Log.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/rhi/PipelineKeys.h"
#include "graphics/rhi/d3d11/ShadersD3D11.h"

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

#include <algorithm>
#include <cstring>

namespace rhi {

namespace {

template <typename T>
void SafeRelease(T*& object) {
    if (object) {
        object->Release();
        object = nullptr;
    }
}

// Форматы текстуры, вида для выборки, вида цели (цвета или глубины) и вида sRGB.
// Текстура без вида sRGB и без выборки глубины создаётся сразу в формате цели
struct DxgiFormats {
    DXGI_FORMAT mTexture {};
    DXGI_FORMAT mView {};
    DXGI_FORMAT mTarget {};
    DXGI_FORMAT mSrgb {};
};

DxgiFormats ToDxgi(Format format, uint32 flags) {
    const bool srgbView = (flags & kTextureSrgbView) != 0;
    const bool sampled  = (flags & kTextureSampled) != 0;
    switch (format) {
        case Format::BGRA8:
            return {srgbView ? DXGI_FORMAT_B8G8R8A8_TYPELESS : DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM_SRGB};
        case Format::RGBA8:
            return {srgbView ? DXGI_FORMAT_R8G8B8A8_TYPELESS : DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB};
        case Format::RGBA8Srgb:
            return {DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, DXGI_FORMAT_UNKNOWN};
        case Format::RGB10A2:
            return {DXGI_FORMAT_R10G10B10A2_UNORM, DXGI_FORMAT_R10G10B10A2_UNORM, DXGI_FORMAT_R10G10B10A2_UNORM, DXGI_FORMAT_UNKNOWN};
        case Format::R11G11B10F:
            return {DXGI_FORMAT_R11G11B10_FLOAT, DXGI_FORMAT_R11G11B10_FLOAT, DXGI_FORMAT_R11G11B10_FLOAT, DXGI_FORMAT_UNKNOWN};
        case Format::RGBA16F:
            return {DXGI_FORMAT_R16G16B16A16_FLOAT, DXGI_FORMAT_R16G16B16A16_FLOAT, DXGI_FORMAT_R16G16B16A16_FLOAT, DXGI_FORMAT_UNKNOWN};
        case Format::D24S8:
            return {sampled ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_D24_UNORM_S8_UINT, DXGI_FORMAT_R24_UNORM_X8_TYPELESS, DXGI_FORMAT_D24_UNORM_S8_UINT, DXGI_FORMAT_UNKNOWN};
        case Format::D32F:
            return {sampled ? DXGI_FORMAT_R32_TYPELESS : DXGI_FORMAT_D32_FLOAT, DXGI_FORMAT_R32_FLOAT, DXGI_FORMAT_D32_FLOAT, DXGI_FORMAT_UNKNOWN};
        case Format::RGBA32F:
            return {DXGI_FORMAT_R32G32B32A32_FLOAT, DXGI_FORMAT_R32G32B32A32_FLOAT, DXGI_FORMAT_R32G32B32A32_FLOAT, DXGI_FORMAT_UNKNOWN};
        case Format::R32UI:
            return {DXGI_FORMAT_R32_UINT, DXGI_FORMAT_R32_UINT, DXGI_FORMAT_R32_UINT, DXGI_FORMAT_UNKNOWN};
        case Format::R16UI:
            return {DXGI_FORMAT_R16_UINT, DXGI_FORMAT_R16_UINT, DXGI_FORMAT_R16_UINT, DXGI_FORMAT_UNKNOWN};
    }
    return {};
}

// Промежуточная текстура чтения глубины - в бестиповом формате той же группы
DXGI_FORMAT StagingFormat(DXGI_FORMAT format) {
    switch (format) {
        case DXGI_FORMAT_D24_UNORM_S8_UINT:
            return DXGI_FORMAT_R24G8_TYPELESS;
        case DXGI_FORMAT_D32_FLOAT:
            return DXGI_FORMAT_R32_TYPELESS;
        default:
            return format;
    }
}

// Вид для выборки всей текстуры
D3D11_SHADER_RESOURCE_VIEW_DESC ShaderViewDesc(DXGI_FORMAT format, TextureType type, uint32 layers) {
    D3D11_SHADER_RESOURCE_VIEW_DESC desc {};
    desc.Format = format;
    switch (type) {
        case TextureType::Tex2D:
            desc.ViewDimension       = D3D11_SRV_DIMENSION_TEXTURE2D;
            desc.Texture2D.MipLevels = static_cast<UINT>(-1);
            break;
        case TextureType::Tex2DArray:
            desc.ViewDimension            = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
            desc.Texture2DArray.MipLevels = static_cast<UINT>(-1);
            desc.Texture2DArray.ArraySize = layers;
            break;
        case TextureType::Cube:
            desc.ViewDimension         = D3D11_SRV_DIMENSION_TEXTURECUBE;
            desc.TextureCube.MipLevels = static_cast<UINT>(-1);
            break;
    }
    return desc;
}

DXGI_FORMAT ToDxgi(AttribFormat format) {
    switch (format) {
        case AttribFormat::Float2:
            return DXGI_FORMAT_R32G32_FLOAT;
        case AttribFormat::Float3:
            return DXGI_FORMAT_R32G32B32_FLOAT;
        case AttribFormat::Float4:
            return DXGI_FORMAT_R32G32B32A32_FLOAT;
        case AttribFormat::UByte4NormBgra:
            return DXGI_FORMAT_B8G8R8A8_UNORM;
    }
    return DXGI_FORMAT_UNKNOWN;
}

const char* SemanticName(VertexSemantic semantic) {
    switch (semantic) {
        case VertexSemantic::Position:
            return "POSITION";
        case VertexSemantic::Normal:
            return "NORMAL";
        case VertexSemantic::Color:
            return "COLOR";
        case VertexSemantic::TexCoord:
            return "TEXCOORD";
    }
    return "";
}

D3D11_BLEND ToD3D(BlendFactor factor) {
    switch (factor) {
        case BlendFactor::Zero:
            return D3D11_BLEND_ZERO;
        case BlendFactor::One:
            return D3D11_BLEND_ONE;
        case BlendFactor::SrcAlpha:
            return D3D11_BLEND_SRC_ALPHA;
        case BlendFactor::InvSrcAlpha:
            return D3D11_BLEND_INV_SRC_ALPHA;
    }
    return D3D11_BLEND_ONE;
}

D3D11_PRIMITIVE_TOPOLOGY ToD3D(Topology topology) {
    switch (topology) {
        case Topology::Points:
            return D3D11_PRIMITIVE_TOPOLOGY_POINTLIST;
        case Topology::Lines:
            return D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
        case Topology::LineStrip:
            return D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP;
        case Topology::Triangles:
            return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        case Topology::TriangleStrip:
            return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
    }
    return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
}

} // namespace

DeviceD3D11::~DeviceD3D11() {
    Shutdown();
}

bool DeviceD3D11::Init(const WindowHandles& window) {
    if (mDevice) {
        return true;
    }
    DXGI_SWAP_CHAIN_DESC desc {};
    // Модель flip отдаёт кадры по одному на обновление экрана; у модели blt
    // очередь кадров копится и ожидание приходит рывками. С двумя буферами
    // кадр, опоздавший к обновлению экрана, ждёт целый период: третий буфер
    // убирает эти пропуски
    desc.BufferCount       = 3;
    desc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.BufferUsage       = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.OutputWindow      = static_cast<HWND>(window.mNative);
    desc.SampleDesc.Count  = 1;
    desc.Windowed          = TRUE;
    desc.SwapEffect        = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &desc, &mSwapChain, &mDevice, nullptr, &mContext))) {
        desc.BufferCount = 1;
        desc.SwapEffect  = DXGI_SWAP_EFFECT_DISCARD;
        if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &desc, &mSwapChain, &mDevice, nullptr, &mContext))) {
            return false;
        }
    }
    // DXGI не следит за окном: иначе Present и ResizeBuffers в потоке рендера ждут
    // оконных сообщений, которые разбирает главный поток. Полный экран - окно
    // без рамки, его переключает игра
    IDXGIFactory* factory = nullptr;
    if (SUCCEEDED(mSwapChain->GetParent(__uuidof(IDXGIFactory), reinterpret_cast<void**>(&factory)))) {
        factory->MakeWindowAssociation(desc.OutputWindow, DXGI_MWA_NO_WINDOW_CHANGES | DXGI_MWA_NO_ALT_ENTER);
        factory->Release();
    }
    IDXGIDevice1* dxgiDevice = nullptr;
    if (SUCCEEDED(mDevice->QueryInterface(__uuidof(IDXGIDevice1), reinterpret_cast<void**>(&dxgiDevice)))) {
        dxgiDevice->SetMaximumFrameLatency(1);
        dxgiDevice->Release();
    }
    if (FAILED(mContext->QueryInterface(__uuidof(ID3D11DeviceContext1), reinterpret_cast<void**>(&mContext1)))) {
        mContext1 = nullptr;
    }
    D3D11_FEATURE_DATA_D3D11_OPTIONS options {};
    mConstantOffsets = mContext1 && SUCCEEDED(mDevice->CheckFeatureSupport(D3D11_FEATURE_D3D11_OPTIONS, &options, sizeof(options))) && options.ConstantBufferOffsetting &&
                       options.MapNoOverwriteOnDynamicConstantBuffer;
    DebugLog("D3D11: constant buffer offsets %s", mConstantOffsets ? "yes" : "no, copied per slot");
    mBackBuffer = Texture {mTextures.Add(TextureEntry {})};
    TargetEntry windowTarget;
    windowTarget.mColor[0]   = mBackBuffer;
    windowTarget.mColorCount = 1;
    windowTarget.mWindow     = true;
    mWindowTarget            = RenderTarget {mTargets.Add(windowTarget)};
    InvalidateState();
    return true;
}

void DeviceD3D11::Shutdown() {
    for (uint32 id = 1; id <= mTargets.mItems.size(); ++id) {
        if (TargetEntry* const entry = mTargets.Get(id)) {
            ReleaseTarget(*entry);
        }
    }
    for (uint32 id = 1; id <= mTextures.mItems.size(); ++id) {
        if (TextureEntry* const entry = mTextures.Get(id)) {
            ReleaseTexture(*entry);
        }
    }
    mTextures = {};
    for (uint32 id = 1; id <= mBuffers.mItems.size(); ++id) {
        if (BufferEntry* const entry = mBuffers.Get(id)) {
            SafeRelease(entry->mBuffer);
        }
    }
    mBuffers = {};
    for (uint32 slot = 0; slot < kConstantSlots; ++slot) {
        SafeRelease(mSlotConstants[slot]);
        mSlotConstantSizes[slot] = 0;
        mSlotSources[slot]       = {};
    }
    for (ID3D11SamplerState*& sampler : mSamplers) {
        SafeRelease(sampler);
    }
    mSamplers.clear();
    mPrograms.clear();
    for (Program& program : mScenePrograms) {
        program = {};
    }
    mPipelines.clear();
    for (ShaderEntry& shader : mShaders) {
        SafeRelease(shader.mShader);
    }
    mShaders.clear();
    for (InputLayoutEntry& entry : mInputLayouts) {
        SafeRelease(entry.mInputLayout);
    }
    mInputLayouts.clear();
    for (auto& entry : mBlendStates) {
        SafeRelease(entry.second);
    }
    mBlendStates.clear();
    for (auto& entry : mDepthStates) {
        SafeRelease(entry.second);
    }
    mDepthStates.clear();
    for (auto& entry : mRasterizerStates) {
        SafeRelease(entry.second);
    }
    mRasterizerStates.clear();
    memset(mBoundViewResources, 0, sizeof(mBoundViewResources));
    memset(mTargetResources, 0, sizeof(mTargetResources));
    mTargets          = {};
    mWindowTarget     = {};
    mPassTarget       = 0;
    mBackBuffer       = {};
    mBackBufferWidth  = 0;
    mBackBufferHeight = 0;
#ifdef KING_TEST_HARNESS
    SafeRelease(mPassQuery);
#endif
    SafeRelease(mSwapChain);
    SafeRelease(mContext1);
    SafeRelease(mContext);
    SafeRelease(mDevice);
    InvalidateState();
}

NativeHandles DeviceD3D11::GetNativeHandles() const {
    NativeHandles handles;
    handles.mDevice  = mDevice;
    handles.mContext = mContext;
    return handles;
}

// --- ресурсы ---

Buffer DeviceD3D11::CreateBuffer(const BufferDesc& desc, const void* initialData) {
    if (!mDevice) {
        return {};
    }
    BufferEntry entry;
    if (desc.mBind == BufferBind::ConstantStream && !mConstantOffsets) {
        entry.mShadow.resize(desc.mSize);
        return Buffer {mBuffers.Add(std::move(entry))};
    }
    D3D11_BUFFER_DESC buffer {};
    buffer.ByteWidth = desc.mSize;
    if (desc.mBind == BufferBind::ConstantStream) {
        // Привязка участка читает numConstants кратно 16 от его начала
        buffer.ByteWidth = (desc.mSize + 255) / 256 * 256;
    }
    if (desc.mUsage == BufferUsage::Dynamic) {
        buffer.Usage          = D3D11_USAGE_DYNAMIC;
        buffer.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    } else {
        buffer.Usage = D3D11_USAGE_DEFAULT;
    }
    if (desc.mBind == BufferBind::Vertex) {
        buffer.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    } else if (desc.mBind == BufferBind::Index) {
        buffer.BindFlags = D3D11_BIND_INDEX_BUFFER;
    } else {
        buffer.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    }
    D3D11_SUBRESOURCE_DATA data {};
    data.pSysMem = initialData;
    if (FAILED(mDevice->CreateBuffer(&buffer, initialData ? &data : nullptr, &entry.mBuffer))) {
        return {};
    }
    return Buffer {mBuffers.Add(entry)};
}

Texture DeviceD3D11::CreateTexture(const TextureDesc& desc) {
    if (!mDevice) {
        return {};
    }
    const DxgiFormats formats = ToDxgi(desc.mFormat, desc.mFlags);
    const uint32 layers       = desc.mType == TextureType::Cube ? 6 : std::max<uint32>(desc.mLayers, 1);
    // Вид с явным описанием нужен бестиповой текстуре и массивам
    const bool explicitViews = formats.mTexture != formats.mView || desc.mType != TextureType::Tex2D;
    D3D11_TEXTURE2D_DESC texture {};
    texture.Width            = desc.mWidth;
    texture.Height           = desc.mHeight;
    texture.MipLevels        = desc.mMipLevels;
    texture.ArraySize        = layers;
    texture.Format           = formats.mTexture;
    texture.SampleDesc.Count = 1;
    if (desc.mType == TextureType::Cube) {
        texture.MiscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE;
    }
    if (desc.mFlags & kTextureStream) {
        texture.Usage          = D3D11_USAGE_DYNAMIC;
        texture.BindFlags      = D3D11_BIND_SHADER_RESOURCE;
        texture.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    } else {
        texture.Usage = D3D11_USAGE_DEFAULT;
        if (desc.mFlags & kTextureSampled) {
            texture.BindFlags |= D3D11_BIND_SHADER_RESOURCE;
        }
        // Мипы строятся видеокартой как отрисовка в уровни
        if (desc.mFlags & (kTextureRenderTarget | kTextureGenerateMips)) {
            texture.BindFlags |= D3D11_BIND_RENDER_TARGET;
        }
        if (desc.mFlags & kTextureDepth) {
            texture.BindFlags |= D3D11_BIND_DEPTH_STENCIL;
        }
        if (desc.mFlags & kTextureGenerateMips) {
            texture.MiscFlags |= D3D11_RESOURCE_MISC_GENERATE_MIPS;
        }
    }
    TextureEntry entry;
    entry.mWidth  = desc.mWidth;
    entry.mHeight = desc.mHeight;
    entry.mFormat = desc.mFormat;
    entry.mType   = desc.mType;
    entry.mFlags  = desc.mFlags;
    if (FAILED(mDevice->CreateTexture2D(&texture, nullptr, &entry.mTexture))) {
        return {};
    }
    bool ok = true;
    if (desc.mFlags & (kTextureSampled | kTextureStream)) {
        const D3D11_SHADER_RESOURCE_VIEW_DESC view = ShaderViewDesc(formats.mView, desc.mType, layers);
        ok                                         = SUCCEEDED(mDevice->CreateShaderResourceView(entry.mTexture, explicitViews ? &view : nullptr, &entry.mView));
    }
    if (ok && (desc.mFlags & kTextureRenderTarget) && desc.mType == TextureType::Tex2D) {
        D3D11_RENDER_TARGET_VIEW_DESC view {};
        view.Format        = formats.mTarget;
        view.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
        ok                 = SUCCEEDED(mDevice->CreateRenderTargetView(entry.mTexture, explicitViews ? &view : nullptr, &entry.mTarget));
    }
    if (ok && (desc.mFlags & kTextureDepth) && desc.mType == TextureType::Tex2D) {
        D3D11_DEPTH_STENCIL_VIEW_DESC view {};
        view.Format        = formats.mTarget;
        view.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
        ok                 = SUCCEEDED(mDevice->CreateDepthStencilView(entry.mTexture, formats.mTexture != formats.mTarget ? &view : nullptr, &entry.mDepthView));
    }
    if (ok && (desc.mFlags & kTextureReadback)) {
        texture.Usage          = D3D11_USAGE_STAGING;
        texture.BindFlags      = 0;
        texture.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        texture.MiscFlags      = 0;
        texture.Format         = StagingFormat(texture.Format);
        // Читается уровень 0 слоя 0
        if (desc.mType != TextureType::Tex2D) {
            texture.ArraySize = 1;
            texture.MipLevels = 1;
        }
        ok = SUCCEEDED(mDevice->CreateTexture2D(&texture, nullptr, &entry.mStaging));
    }
    if (!ok) {
        ReleaseTexture(entry);
        return {};
    }
    return Texture {mTextures.Add(entry)};
}

Sampler DeviceD3D11::CreateSampler(const SamplerDesc& desc) {
    if (!mDevice) {
        return {};
    }
    D3D11_SAMPLER_DESC sampler {};
    sampler.Filter = static_cast<D3D11_FILTER>((desc.mMin == Filter::Linear ? 0x10 : 0) | (desc.mMag == Filter::Linear ? 0x4 : 0) | (desc.mMip == Filter::Linear ? 0x1 : 0));
    if (desc.mMaxAnisotropy > 1) {
        sampler.Filter        = D3D11_FILTER_ANISOTROPIC;
        sampler.MaxAnisotropy = desc.mMaxAnisotropy;
    }
    sampler.AddressU       = desc.mAddressU == Address::Clamp ? D3D11_TEXTURE_ADDRESS_CLAMP : D3D11_TEXTURE_ADDRESS_WRAP;
    sampler.AddressV       = desc.mAddressV == Address::Clamp ? D3D11_TEXTURE_ADDRESS_CLAMP : D3D11_TEXTURE_ADDRESS_WRAP;
    sampler.AddressW       = sampler.AddressU;
    sampler.ComparisonFunc = D3D11_COMPARISON_NEVER;
    if (desc.mCompare) {
        // Фильтры сравнения - те же со старшим битом 0x80
        sampler.Filter         = static_cast<D3D11_FILTER>(sampler.Filter | 0x80);
        sampler.ComparisonFunc = static_cast<D3D11_COMPARISON_FUNC>(static_cast<uint32>(desc.mCompareFunc) + D3D11_COMPARISON_NEVER);
    }
    sampler.MaxLOD            = desc.mMipmaps ? D3D11_FLOAT32_MAX : 0.0f;
    ID3D11SamplerState* state = nullptr;
    if (FAILED(mDevice->CreateSamplerState(&sampler, &state))) {
        return {};
    }
    mSamplers.push_back(state);
    return Sampler {static_cast<uint32>(mSamplers.size())};
}

ID3D11VertexShader* DeviceD3D11::GetVertexShader(const void* code, size_t size) {
    for (const ShaderEntry& shader : mShaders) {
        if (shader.mCode == code) {
            return static_cast<ID3D11VertexShader*>(shader.mShader);
        }
    }
    ID3D11VertexShader* vertexShader = nullptr;
    if (FAILED(mDevice->CreateVertexShader(code, size, nullptr, &vertexShader))) {
        return nullptr;
    }
    mShaders.push_back({code, vertexShader});
    return vertexShader;
}

ID3D11PixelShader* DeviceD3D11::GetPixelShader(const void* code, size_t size) {
    for (const ShaderEntry& shader : mShaders) {
        if (shader.mCode == code) {
            return static_cast<ID3D11PixelShader*>(shader.mShader);
        }
    }
    ID3D11PixelShader* pixelShader = nullptr;
    if (FAILED(mDevice->CreatePixelShader(code, size, nullptr, &pixelShader))) {
        return nullptr;
    }
    mShaders.push_back({code, pixelShader});
    return pixelShader;
}

Program DeviceD3D11::CreateProgram(ProgramId id) {
    if (!mDevice) {
        return {};
    }
    return CreateProgramFromSource(GetShaderSourceD3D11(id));
}

Program DeviceD3D11::CreateProgramFromSource(const ShaderSourceD3D11& source) {
    if (!source.mVertex.mCode || !source.mPixel.mCode) {
        return {};
    }
    ProgramEntry entry;
    entry.mVertexShader = GetVertexShader(source.mVertex.mCode, source.mVertex.mSize);
    if (!entry.mVertexShader) {
        return {};
    }
    entry.mPixelShader = GetPixelShader(source.mPixel.mCode, source.mPixel.mSize);
    if (!entry.mPixelShader) {
        return {};
    }
    entry.mVertexCode     = source.mVertex.mCode;
    entry.mVertexCodeSize = source.mVertex.mSize;
    mPrograms.push_back(entry);
    return Program {static_cast<uint32>(mPrograms.size())};
}

Program DeviceD3D11::CreateSceneProgram(const SceneShaderKey& key) {
    const ProgramId id         = SceneProgramId(key);
    const SceneSurface surface = SceneSurfaceOf(key);
    Program& program           = mScenePrograms[static_cast<uint32>(surface) * kSceneProgramCount + static_cast<uint32>(id)];
    if (!program.IsValid() && mDevice) {
        program = CreateProgramFromSource(GetSceneShaderSourceD3D11(id, surface));
    }
    return program;
}

ID3D11InputLayout* DeviceD3D11::GetInputLayout(const void* vertexCode, size_t vertexCodeSize, const VertexLayout& layout) {
    if (layout.mCount == 0) {
        return nullptr;
    }
    for (const InputLayoutEntry& entry : mInputLayouts) {
        if (entry.mVertexCode == vertexCode && SameLayout(entry.mLayout, layout)) {
            return entry.mInputLayout;
        }
    }
    D3D11_INPUT_ELEMENT_DESC elements[kMaxVertexAttribs] {};
    const uint32 count = layout.mCount < kMaxVertexAttribs ? layout.mCount : kMaxVertexAttribs;
    for (uint32 i = 0; i < count; ++i) {
        const VertexAttrib& attrib    = layout.mAttribs[i];
        elements[i].SemanticName      = SemanticName(attrib.mSemantic);
        elements[i].SemanticIndex     = attrib.mSemanticIndex;
        elements[i].Format            = ToDxgi(attrib.mFormat);
        elements[i].InputSlot         = 0;
        elements[i].AlignedByteOffset = attrib.mOffset;
        elements[i].InputSlotClass    = D3D11_INPUT_PER_VERTEX_DATA;
    }
    InputLayoutEntry entry;
    entry.mVertexCode = vertexCode;
    entry.mLayout     = layout;
    if (FAILED(mDevice->CreateInputLayout(elements, count, vertexCode, vertexCodeSize, &entry.mInputLayout))) {
        return nullptr;
    }
    mInputLayouts.push_back(entry);
    return entry.mInputLayout;
}

// Выключенное смешивание с записью всех каналов - состояние по умолчанию
ID3D11BlendState* DeviceD3D11::GetBlendState(const BlendState& blend) {
    if (!blend.mEnable && blend.mWriteMask == kWriteAll) {
        return nullptr;
    }
    const uint32 key = BlendKey(blend);
    auto found       = mBlendStates.find(key);
    if (found != mBlendStates.end()) {
        return found->second;
    }
    D3D11_BLEND_DESC desc {};
    D3D11_RENDER_TARGET_BLEND_DESC& target = desc.RenderTarget[0];
    target.BlendEnable                     = blend.mEnable ? TRUE : FALSE;
    target.SrcBlend                        = ToD3D(blend.mSrcColor);
    target.DestBlend                       = ToD3D(blend.mDstColor);
    target.BlendOp                         = D3D11_BLEND_OP_ADD;
    target.SrcBlendAlpha                   = ToD3D(blend.mSrcAlpha);
    target.DestBlendAlpha                  = ToD3D(blend.mDstAlpha);
    target.BlendOpAlpha                    = D3D11_BLEND_OP_ADD;
    target.RenderTargetWriteMask           = blend.mWriteMask;
    ID3D11BlendState* state                = nullptr;
    mDevice->CreateBlendState(&desc, &state);
    mBlendStates[key] = state;
    return state;
}

ID3D11DepthStencilState* DeviceD3D11::GetDepthState(const DepthState& depth) {
    const uint32 key = DepthKey(depth);
    auto found       = mDepthStates.find(key);
    if (found != mDepthStates.end()) {
        return found->second;
    }
    D3D11_DEPTH_STENCIL_DESC desc {};
    desc.DepthEnable               = depth.mTest ? TRUE : FALSE;
    desc.DepthWriteMask            = depth.mWrite ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc                 = static_cast<D3D11_COMPARISON_FUNC>(static_cast<uint32>(depth.mFunc) + D3D11_COMPARISON_NEVER);
    ID3D11DepthStencilState* state = nullptr;
    mDevice->CreateDepthStencilState(&desc, &state);
    mDepthStates[key] = state;
    return state;
}

ID3D11RasterizerState* DeviceD3D11::GetRasterizerState(const RasterState& raster) {
    for (const auto& entry : mRasterizerStates) {
        if (SameRaster(entry.first, raster)) {
            return entry.second;
        }
    }
    D3D11_RASTERIZER_DESC desc {};
    desc.FillMode = D3D11_FILL_SOLID;
    desc.CullMode = D3D11_CULL_NONE;
    if (raster.mCull == CullMode::Front) {
        desc.CullMode = D3D11_CULL_FRONT;
    } else if (raster.mCull == CullMode::Back) {
        desc.CullMode = D3D11_CULL_BACK;
    }
    desc.DepthClipEnable         = raster.mDepthClip ? TRUE : FALSE;
    desc.DepthBias               = raster.mDepthBias;
    desc.SlopeScaledDepthBias    = raster.mSlopeBias;
    ID3D11RasterizerState* state = nullptr;
    mDevice->CreateRasterizerState(&desc, &state);
    mRasterizerStates.emplace_back(raster, state);
    return state;
}

Pipeline DeviceD3D11::CreatePipeline(const PipelineDesc& desc) {
    if (!mDevice) {
        return {};
    }
    for (uint32 i = 0; i < mPipelines.size(); ++i) {
        if (SameDesc(mPipelines[i].mDesc, desc)) {
            return Pipeline {i + 1};
        }
    }
    if (desc.mProgram.mId == 0 || desc.mProgram.mId > mPrograms.size()) {
        return {};
    }
    const ProgramEntry& program = mPrograms[desc.mProgram.mId - 1];
    PipelineEntry entry;
    entry.mDesc         = desc;
    entry.mVertexShader = program.mVertexShader;
    entry.mPixelShader  = program.mPixelShader;
    entry.mLayout       = GetInputLayout(program.mVertexCode, program.mVertexCodeSize, desc.mLayout);
    entry.mRasterizer   = GetRasterizerState(desc.mRaster);
    entry.mDepth        = GetDepthState(desc.mDepth);
    entry.mBlend        = GetBlendState(desc.mBlend);
    entry.mTopology     = ToD3D(desc.mTopology);
    mPipelines.push_back(entry);
    return Pipeline {static_cast<uint32>(mPipelines.size())};
}

Texture DeviceD3D11::CreateSrgbView(Texture texture) {
    const TextureEntry* const source = mTextures.Get(texture.mId);
    if (!source || !source->mTexture || !(source->mFlags & kTextureSrgbView) || source->mType != TextureType::Tex2D) {
        return {};
    }
    const DxgiFormats formats = ToDxgi(source->mFormat, source->mFlags);
    D3D11_TEXTURE2D_DESC info {};
    source->mTexture->GetDesc(&info);
    const D3D11_SHADER_RESOURCE_VIEW_DESC view = ShaderViewDesc(formats.mSrgb, source->mType, info.ArraySize);
    TextureEntry entry;
    if (FAILED(mDevice->CreateShaderResourceView(source->mTexture, &view, &entry.mView))) {
        return {};
    }
    entry.mTexture = source->mTexture;
    entry.mTexture->AddRef();
    entry.mWidth  = source->mWidth;
    entry.mHeight = source->mHeight;
    entry.mFormat = source->mFormat;
    entry.mType   = source->mType;
    entry.mFlags  = kTextureSampled;
    return Texture {mTextures.Add(entry)};
}

void DeviceD3D11::DestroyBuffer(Buffer buffer) {
    BufferEntry* const entry = mBuffers.Get(buffer.mId);
    if (!entry) {
        return;
    }
    for (SlotSource& source : mSlotSources) {
        if (source.mBuffer == buffer.mId) {
            source = {};
        }
    }
    for (uint32 slot = 0; entry->mBuffer && slot < kConstantSlots; ++slot) {
        if (mBoundVertexConstants[slot].mValue.mBuffer == entry->mBuffer) {
            mBoundVertexConstants[slot].mKnown = false;
        }
        if (mBoundPixelConstants[slot].mValue.mBuffer == entry->mBuffer) {
            mBoundPixelConstants[slot].mKnown = false;
        }
    }
    if (mBoundVertexBuffer.mValue == entry->mBuffer) {
        mBoundVertexBuffer.mKnown = false;
    }
    if (mBoundIndexBuffer.mValue == entry->mBuffer) {
        mBoundIndexBuffer.mKnown = false;
    }
    SafeRelease(entry->mBuffer);
    mBuffers.Remove(buffer.mId);
}

void DeviceD3D11::ForgetView(const ID3D11ShaderResourceView* view) {
    if (!view) {
        return;
    }
    for (uint32 slot = 0; slot < kTextureSlots; ++slot) {
        if (mBoundViews[slot].mValue == view) {
            mBoundViews[slot].mKnown  = false;
            mBoundViewResources[slot] = nullptr;
        }
    }
}

void DeviceD3D11::ReleaseTexture(TextureEntry& entry) {
    ForgetView(entry.mView);
    const BoundTargets& bound = mBoundTargets.mValue;
    for (ID3D11RenderTargetView* const view : bound.mColor) {
        if (entry.mTarget && view == entry.mTarget) {
            mBoundTargets.mKnown = false;
        }
    }
    if (entry.mDepthView && bound.mDepth == entry.mDepthView) {
        mBoundTargets.mKnown = false;
    }
    SafeRelease(entry.mStaging);
    SafeRelease(entry.mDepthView);
    SafeRelease(entry.mTarget);
    SafeRelease(entry.mView);
    SafeRelease(entry.mTexture);
}

void DeviceD3D11::DestroyTexture(Texture texture) {
    if (texture == mBackBuffer) {
        return;
    }
    if (TextureEntry* const entry = mTextures.Get(texture.mId)) {
#ifndef NDEBUG
        for (uint32 id = 1; id <= mTargets.mItems.size(); ++id) {
            const TargetEntry* const target = mTargets.Get(id);
            for (uint32 i = 0; target && i < kMaxColorTargets; ++i) {
                assert(!(target->mColor[i] == texture));
            }
            assert(!target || !(target->mDepth == texture));
        }
#endif
        ReleaseTexture(*entry);
        mTextures.Remove(texture.mId);
    }
}

// --- запись и чтение ---

void* DeviceD3D11::MapBuffer(Buffer buffer, uint32 offset, uint32, MapMode mode) {
    BufferEntry* const entry = mBuffers.Get(buffer.mId);
    if (entry && !entry->mShadow.empty()) {
        if (mode == MapMode::Discard) {
            for (SlotSource& source : mSlotSources) {
                if (source.mBuffer == buffer.mId) {
                    source = {};
                }
            }
        }
        return offset < entry->mShadow.size() ? entry->mShadow.data() + offset : nullptr;
    }
    D3D11_MAPPED_SUBRESOURCE mapped;
    ++gBackendCounters.mBufferMaps;
    if (!entry || FAILED(mContext->Map(entry->mBuffer, 0, mode == MapMode::Discard ? D3D11_MAP_WRITE_DISCARD : D3D11_MAP_WRITE_NO_OVERWRITE, 0, &mapped))) {
        return nullptr;
    }
    return static_cast<uint8*>(mapped.pData) + offset;
}

void DeviceD3D11::UnmapBuffer(Buffer buffer) {
    if (BufferEntry* const entry = mBuffers.Get(buffer.mId); entry && entry->mBuffer) {
        mContext->Unmap(entry->mBuffer, 0);
    }
}

void DeviceD3D11::UpdateTexture(Texture texture, const void* data, uint32 pitch) {
    if (TextureEntry* const entry = mTextures.Get(texture.mId)) {
        mContext->UpdateSubresource(entry->mTexture, 0, nullptr, data, pitch, 0);
        ++gBackendCounters.mTextureUploads;
        gBackendCounters.mTextureUploadBytes += entry->mWidth * entry->mHeight * FormatBytes(entry->mFormat);
    }
}

void DeviceD3D11::UpdateTextureRegion(Texture texture, uint32 x, uint32 y, uint32 width, uint32 height, const void* data, uint32 pitch) {
    if (TextureEntry* const entry = mTextures.Get(texture.mId)) {
        const D3D11_BOX box = {x, y, 0, x + width, y + height, 1};
        mContext->UpdateSubresource(entry->mTexture, 0, &box, data, pitch, 0);
        ++gBackendCounters.mTextureUploads;
        gBackendCounters.mTextureUploadBytes += width * height * FormatBytes(entry->mFormat);
    }
}

bool DeviceD3D11::MapTexture(Texture texture, MappedData* mapped) {
    TextureEntry* const entry = mTextures.Get(texture.mId);
    D3D11_MAPPED_SUBRESOURCE data;
    if (!entry || !entry->mTexture || FAILED(mContext->Map(entry->mTexture, 0, D3D11_MAP_WRITE_DISCARD, 0, &data))) {
        return false;
    }
    mapped->mData  = data.pData;
    mapped->mPitch = data.RowPitch;
    return true;
}

void DeviceD3D11::UnmapTexture(Texture texture) {
    if (TextureEntry* const entry = mTextures.Get(texture.mId)) {
        mContext->Unmap(entry->mTexture, 0);
        ++gBackendCounters.mTextureUploads;
        gBackendCounters.mTextureUploadBytes += entry->mWidth * entry->mHeight * FormatBytes(entry->mFormat);
    }
}

void DeviceD3D11::GenerateMips(Texture texture) {
    assert(!IsPassTexture(texture));
    if (TextureEntry* const entry = mTextures.Get(texture.mId)) {
        mContext->GenerateMips(entry->mView);
    }
}

void DeviceD3D11::CopyTexture(Texture dst, Texture src) {
    TextureEntry* const to   = mTextures.Get(dst.mId);
    TextureEntry* const from = mTextures.Get(src.mId);
    assert(!IsPassTexture(dst) && !IsPassTexture(src));
    if (!to || !from) {
        return;
    }
    D3D11_TEXTURE2D_DESC toDesc {};
    D3D11_TEXTURE2D_DESC fromDesc {};
    to->mTexture->GetDesc(&toDesc);
    from->mTexture->GetDesc(&fromDesc);
    if (toDesc.MipLevels == fromDesc.MipLevels && toDesc.ArraySize == fromDesc.ArraySize) {
        mContext->CopyResource(to->mTexture, from->mTexture);
        return;
    }
    // Число уровней или слоёв разное: CopyResource не годится, уровень 0 - по слоям
    for (UINT layer = 0; layer < toDesc.ArraySize && layer < fromDesc.ArraySize; ++layer) {
        mContext->CopySubresourceRegion(to->mTexture, D3D11CalcSubresource(0, layer, toDesc.MipLevels), 0, 0, 0, from->mTexture, D3D11CalcSubresource(0, layer, fromDesc.MipLevels), nullptr);
    }
}

bool DeviceD3D11::MapReadback(Texture texture, MappedData* mapped) {
    TextureEntry* const entry = mTextures.Get(texture.mId);
    if (!entry || !entry->mTexture || !entry->mStaging) {
        return false;
    }
    assert(!IsPassTexture(texture));
    if (entry->mType == TextureType::Tex2D) {
        mContext->CopyResource(entry->mStaging, entry->mTexture);
    } else {
        mContext->CopySubresourceRegion(entry->mStaging, 0, 0, 0, 0, entry->mTexture, 0, nullptr);
    }
    D3D11_MAPPED_SUBRESOURCE data;
    if (FAILED(mContext->Map(entry->mStaging, 0, D3D11_MAP_READ, 0, &data))) {
        return false;
    }
    mapped->mData  = data.pData;
    mapped->mPitch = data.RowPitch;
    return true;
}

void DeviceD3D11::UnmapReadback(Texture texture) {
    if (TextureEntry* const entry = mTextures.Get(texture.mId)) {
        mContext->Unmap(entry->mStaging, 0);
    }
}

// --- цели ---

bool DeviceD3D11::ResizeBackBuffer(uint32 width, uint32 height) {
    assert(mPassTarget == 0);
    TextureEntry* const entry = mTextures.Get(mBackBuffer.mId);
    TargetEntry* const window = mTargets.Get(mWindowTarget.mId);
    if (!entry || !window || !mSwapChain) {
        return false;
    }
    if (width != mBackBufferWidth || height != mBackBufferHeight) {
        mContext->OMSetRenderTargets(0, nullptr, nullptr);
        mBoundTargets.Change(BoundTargets {});
        memset(mTargetResources, 0, sizeof(mTargetResources));
        SafeRelease(entry->mTarget);
        if (FAILED(mSwapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0))) {
            return false;
        }
        mBackBufferWidth  = width;
        mBackBufferHeight = height;
        window->mWidth    = width;
        window->mHeight   = height;
    }
    if (!entry->mTarget) {
        ID3D11Texture2D* backBuffer = nullptr;
        if (FAILED(mSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&backBuffer)))) {
            return false;
        }
        const HRESULT hr = mDevice->CreateRenderTargetView(backBuffer, nullptr, &entry->mTarget);
        backBuffer->Release();
        if (FAILED(hr)) {
            return false;
        }
    }
    return true;
}

RenderTarget DeviceD3D11::CreateRenderTarget(const RenderTargetDesc& desc) {
    TargetEntry entry;
    bool sized = false;
    bool ok    = true;
    // Размер вложения - размер его уровня мипа
    const auto checkSize = [&](const TextureEntry& texture, uint32 level) {
        const uint32 width  = std::max<uint32>(texture.mWidth >> level, 1);
        const uint32 height = std::max<uint32>(texture.mHeight >> level, 1);
        if (!sized) {
            entry.mWidth  = width;
            entry.mHeight = height;
            sized         = true;
        } else if (width != entry.mWidth || height != entry.mHeight) {
            DebugLog("D3D11: render target attachment is %ux%u, expected %ux%u", width, height, entry.mWidth, entry.mHeight);
            ok = false;
        }
    };
    for (uint32 i = 0; ok && i < kMaxColorTargets; ++i) {
        const TargetAttachment& attachment = desc.mColor[i];
        TextureEntry* const color          = mTextures.Get(attachment.mTexture.mId);
        if (!color) {
            break;
        }
        if (!(color->mFlags & kTextureRenderTarget) || IsDepthFormat(color->mFormat)) {
            ok = false;
            break;
        }
        checkSize(*color, attachment.mLevel);
        ID3D11RenderTargetView*& view = entry.mColorViews[i];
        if (color->mType == TextureType::Tex2D && attachment.mLevel == 0 && color->mTarget) {
            view = color->mTarget;
            view->AddRef();
        } else {
            D3D11_RENDER_TARGET_VIEW_DESC viewDesc {};
            viewDesc.Format = ToDxgi(color->mFormat, color->mFlags).mTarget;
            if (color->mType == TextureType::Tex2D) {
                viewDesc.ViewDimension      = D3D11_RTV_DIMENSION_TEXTURE2D;
                viewDesc.Texture2D.MipSlice = attachment.mLevel;
            } else {
                viewDesc.ViewDimension                  = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
                viewDesc.Texture2DArray.MipSlice        = attachment.mLevel;
                viewDesc.Texture2DArray.FirstArraySlice = attachment.mLayer;
                viewDesc.Texture2DArray.ArraySize       = 1;
            }
            ok = SUCCEEDED(mDevice->CreateRenderTargetView(color->mTexture, &viewDesc, &view));
        }
        entry.mColor[i]   = attachment.mTexture;
        entry.mColorCount = i + 1;
    }
    TextureEntry* const depth = mTextures.Get(desc.mDepth.mTexture.mId);
    if (ok && depth) {
        if (!(depth->mFlags & kTextureDepth)) {
            ok = false;
        } else {
            checkSize(*depth, desc.mDepth.mLevel);
            if (depth->mType == TextureType::Tex2D && desc.mDepth.mLevel == 0 && depth->mDepthView) {
                entry.mDepthView = depth->mDepthView;
                entry.mDepthView->AddRef();
            } else {
                D3D11_DEPTH_STENCIL_VIEW_DESC viewDesc {};
                viewDesc.Format = ToDxgi(depth->mFormat, depth->mFlags).mTarget;
                if (depth->mType == TextureType::Tex2D) {
                    viewDesc.ViewDimension      = D3D11_DSV_DIMENSION_TEXTURE2D;
                    viewDesc.Texture2D.MipSlice = desc.mDepth.mLevel;
                } else {
                    viewDesc.ViewDimension                  = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
                    viewDesc.Texture2DArray.MipSlice        = desc.mDepth.mLevel;
                    viewDesc.Texture2DArray.FirstArraySlice = desc.mDepth.mLayer;
                    viewDesc.Texture2DArray.ArraySize       = 1;
                }
                ok = SUCCEEDED(mDevice->CreateDepthStencilView(depth->mTexture, &viewDesc, &entry.mDepthView));
            }
            entry.mDepth = desc.mDepth.mTexture;
        }
    }
    if (!ok || !sized) {
        DebugLog("D3D11: render target needs color target textures and/or a depth texture of one size");
        ReleaseTarget(entry);
        return {};
    }
    return RenderTarget {mTargets.Add(entry)};
}

void DeviceD3D11::ReleaseTarget(TargetEntry& entry) {
    const BoundTargets& bound = mBoundTargets.mValue;
    for (ID3D11RenderTargetView*& view : entry.mColorViews) {
        for (ID3D11RenderTargetView* const boundView : bound.mColor) {
            if (view && view == boundView) {
                mBoundTargets.mKnown = false;
            }
        }
        SafeRelease(view);
    }
    if (entry.mDepthView && entry.mDepthView == bound.mDepth) {
        mBoundTargets.mKnown = false;
    }
    SafeRelease(entry.mDepthView);
}

void DeviceD3D11::DestroyRenderTarget(RenderTarget target) {
    TargetEntry* const entry = mTargets.Get(target.mId);
    if (target == mWindowTarget || !entry) {
        return;
    }
    assert(target.mId != mPassTarget);
    ReleaseTarget(*entry);
    mTargets.Remove(target.mId);
}

DeviceD3D11::BoundTargets DeviceD3D11::GetTargetViews(const TargetEntry& entry) {
    BoundTargets views;
    if (entry.mWindow) {
        const TextureEntry* const backBuffer = mTextures.Get(mBackBuffer.mId);
        views.mColor[0]                      = backBuffer ? backBuffer->mTarget : nullptr;
        return views;
    }
    for (uint32 i = 0; i < entry.mColorCount; ++i) {
        views.mColor[i] = entry.mColorViews[i];
    }
    views.mDepth = entry.mDepthView;
    return views;
}

// Вид sRGB делит текстуру с исходной: сравниваются сами текстуры
bool DeviceD3D11::IsPassTexture(Texture texture) {
    const TargetEntry* const entry   = mTargets.Get(mPassTarget);
    const TextureEntry* const tested = mTextures.Get(texture.mId);
    if (!entry || !tested || !tested->mTexture) {
        return false;
    }
    for (uint32 i = 0; i < entry->mColorCount; ++i) {
        const TextureEntry* const color = mTextures.Get(entry->mColor[i].mId);
        if (color && color->mTexture == tested->mTexture) {
            return true;
        }
    }
    const TextureEntry* const depth = mTextures.Get(entry->mDepth.mId);
    return depth && depth->mTexture == tested->mTexture;
}

void DeviceD3D11::BeginPass(RenderTarget target, const PassActions& actions) {
    assert(mPassTarget == 0);
    const TargetEntry* const entry = mTargets.Get(target.mId);
    if (!entry) {
        assert(false);
        return;
    }
    ++gBackendCounters.mPasses;
    mPassTarget              = target.mId;
    mPassActions             = actions;
    const BoundTargets views = GetTargetViews(*entry);
    // Текстура не может одновременно читаться шейдером и быть целью
    ID3D11Resource* attached[kMaxColorTargets + 1] {};
    for (uint32 i = 0; i < entry->mColorCount; ++i) {
        const TextureEntry* const color = mTextures.Get(entry->mColor[i].mId);
        attached[i]                     = color ? color->mTexture : nullptr;
    }
    const TextureEntry* const depthEntry = mTextures.Get(entry->mDepth.mId);
    attached[kMaxColorTargets]           = depthEntry ? depthEntry->mTexture : nullptr;
    ID3D11ShaderResourceView* const none = nullptr;
    for (uint32 slot = 0; slot < kTextureSlots; ++slot) {
        Bound<ID3D11ShaderResourceView*>& bound = mBoundViews[slot];
        if (!bound.mValue || !mBoundViewResources[slot]) {
            continue;
        }
        for (ID3D11Resource* const resource : attached) {
            if (resource && resource == mBoundViewResources[slot]) {
                mContext->PSSetShaderResources(slot, 1, &none);
                bound.Change(nullptr);
                mBoundViewResources[slot] = nullptr;
                break;
            }
        }
    }
    if (mBoundTargets.Change(views)) {
        const uint32 count = entry->mWindow ? 1 : entry->mColorCount;
        mContext->OMSetRenderTargets(count, count != 0 ? views.mColor : nullptr, views.mDepth);
        ++gBackendCounters.mTargetSwitches;
        memcpy(mTargetResources, attached, sizeof(mTargetResources));
    }
    Viewport viewport;
    viewport.mWidth  = static_cast<float>(entry->mWidth);
    viewport.mHeight = static_cast<float>(entry->mHeight);
    SetViewport(viewport);

    if (actions.mColorLoad == LoadAction::Clear) {
        for (ID3D11RenderTargetView* const color : views.mColor) {
            if (color) {
                mContext->ClearRenderTargetView(color, actions.mClearColor);
            }
        }
    }
    if (views.mDepth && actions.mDepthLoad == LoadAction::Clear) {
        mContext->ClearDepthStencilView(views.mDepth, D3D11_CLEAR_DEPTH, actions.mClearDepth, 0);
    }
}

void DeviceD3D11::EndPass() {
    assert(mPassTarget != 0);
    const TargetEntry* const entry = mTargets.Get(mPassTarget);
    mPassTarget                    = 0;
#ifdef KING_TEST_HARNESS
    if (harness::WaitsForGpuPasses()) {
        WaitForGpuPass();
    }
#endif
    if (!entry || !mContext1) {
        return;
    }
    const BoundTargets views = GetTargetViews(*entry);
    if (mPassActions.mColorStore == StoreAction::Discard) {
        for (ID3D11RenderTargetView* const color : views.mColor) {
            if (color) {
                mContext1->DiscardView(color);
            }
        }
    }
    if (views.mDepth && mPassActions.mDepthStore == StoreAction::Discard) {
        mContext1->DiscardView(views.mDepth);
    }
}

#ifdef KING_TEST_HARNESS
void DeviceD3D11::WaitForGpuPass() {
    const D3D11_QUERY_DESC desc {D3D11_QUERY_EVENT, 0};
    if (!mPassQuery && FAILED(mDevice->CreateQuery(&desc, &mPassQuery))) {
        return;
    }
    mContext->End(mPassQuery);
    BOOL done = FALSE;
    while (mContext->GetData(mPassQuery, &done, sizeof(done), 0) == S_FALSE) {
    }
}
#endif

void DeviceD3D11::SetPassStore(StoreAction colorStore, StoreAction depthStore) {
    assert(mPassTarget != 0);
    mPassActions.mColorStore = colorStore;
    mPassActions.mDepthStore = depthStore;
}

void DeviceD3D11::ClearColor(const float* rgba) {
    const TargetEntry* const entry = mTargets.Get(mPassTarget);
    assert(entry);
    if (!entry) {
        return;
    }
    for (ID3D11RenderTargetView* const color : GetTargetViews(*entry).mColor) {
        if (color) {
            mContext->ClearRenderTargetView(color, rgba);
        }
    }
}

void DeviceD3D11::ClearColorTarget(uint32 index, const float* rgba) {
    const TargetEntry* const entry = mTargets.Get(mPassTarget);
    assert(entry);
    if (!entry || index >= kMaxColorTargets) {
        return;
    }
    if (ID3D11RenderTargetView* const color = GetTargetViews(*entry).mColor[index]) {
        mContext->ClearRenderTargetView(color, rgba);
    }
}

void DeviceD3D11::ClearDepth(float z) {
    const TargetEntry* const entry = mTargets.Get(mPassTarget);
    assert(entry);
    if (entry && entry->mDepthView) {
        mContext->ClearDepthStencilView(entry->mDepthView, D3D11_CLEAR_DEPTH, z, 0);
    }
}

void DeviceD3D11::SetViewport(const Viewport& viewport) {
    D3D11_VIEWPORT d3dViewport {};
    d3dViewport.TopLeftX = viewport.mX;
    d3dViewport.TopLeftY = viewport.mY;
    d3dViewport.Width    = viewport.mWidth;
    d3dViewport.Height   = viewport.mHeight;
    d3dViewport.MinDepth = viewport.mMinDepth;
    d3dViewport.MaxDepth = viewport.mMaxDepth;
    if (mViewportKnown && memcmp(&d3dViewport, &mBoundViewport, sizeof(d3dViewport)) == 0) {
        return;
    }
    mContext->RSSetViewports(1, &d3dViewport);
    mBoundViewport = d3dViewport;
    mViewportKnown = true;
}

// --- отрисовка ---

void DeviceD3D11::SetPipeline(Pipeline pipeline) {
    if (pipeline.mId == 0 || pipeline.mId > mPipelines.size()) {
        return;
    }
    if (mBoundPipeline.Change(pipeline.mId)) {
        ++gBackendCounters.mPipelineChanges;
    }
    const PipelineEntry& entry = mPipelines[pipeline.mId - 1];
    if (mBoundLayout.Change(entry.mLayout)) {
        mContext->IASetInputLayout(entry.mLayout);
    }
    if (mBoundVertexShader.Change(entry.mVertexShader)) {
        mContext->VSSetShader(entry.mVertexShader, nullptr, 0);
    }
    if (mBoundPixelShader.Change(entry.mPixelShader)) {
        mContext->PSSetShader(entry.mPixelShader, nullptr, 0);
    }
    if (mBoundRasterizer.Change(entry.mRasterizer)) {
        mContext->RSSetState(entry.mRasterizer);
    }
    if (mBoundDepth.Change(entry.mDepth)) {
        mContext->OMSetDepthStencilState(entry.mDepth, 0);
    }
    if (mBoundBlend.Change(entry.mBlend)) {
        const float factor[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        mContext->OMSetBlendState(entry.mBlend, factor, 0xFFFFFFFF);
    }
    if (mBoundTopology.Change(entry.mTopology)) {
        mContext->IASetPrimitiveTopology(entry.mTopology);
    }
}

void DeviceD3D11::SetVertexBuffer(Buffer buffer, uint32 stride) {
    BufferEntry* const entry   = mBuffers.Get(buffer.mId);
    ID3D11Buffer* const object = entry ? entry->mBuffer : nullptr;
    const bool bufferChanged   = mBoundVertexBuffer.Change(object);
    const bool strideChanged   = mBoundVertexStride.Change(stride);
    if (bufferChanged || strideChanged) {
        const UINT offset = 0;
        mContext->IASetVertexBuffers(0, 1, &object, &stride, &offset);
    }
}

void DeviceD3D11::SetIndexBuffer(Buffer buffer, IndexFormat format) {
    BufferEntry* const entry   = mBuffers.Get(buffer.mId);
    ID3D11Buffer* const object = entry ? entry->mBuffer : nullptr;
    if (mBoundIndexBuffer.Change(object) || mBoundIndexFormat != format) {
        mBoundIndexFormat = format;
        mContext->IASetIndexBuffer(object, format == IndexFormat::Uint32 ? DXGI_FORMAT_R32_UINT : DXGI_FORMAT_R16_UINT, 0);
    }
}

void DeviceD3D11::SetConstantBuffer(uint32 stages, uint32 slot, Buffer buffer, uint32 offset, uint32 size) {
    if (slot >= kConstantSlots) {
        return;
    }
    BufferEntry* const entry = mBuffers.Get(buffer.mId);
    ConstantRange range;
    if (entry && !entry->mShadow.empty()) {
        if (size == 0 || offset >= entry->mShadow.size()) {
            return;
        }
        size                     = std::min<uint32>(size, static_cast<uint32>(entry->mShadow.size()) - offset);
        SlotSource& source       = mSlotSources[slot];
        const SlotSource current = {buffer.mId, offset, size};
        if (source.mBuffer == current.mBuffer && source.mOffset == current.mOffset && source.mSize == current.mSize && mSlotConstants[slot]) {
            range.mBuffer = mSlotConstants[slot];
        } else {
            range.mBuffer = UploadSlotConstants(slot, entry->mShadow.data() + offset, size);
            source        = range.mBuffer ? current : SlotSource {};
        }
    } else {
        range.mBuffer = entry ? entry->mBuffer : nullptr;
        if (size != 0 && range.mBuffer) {
            range.mFirst = offset / 16;
            range.mCount = (size + 255) / 256 * 16;
        }
    }
    BindConstants(stages, slot, range);
}

void DeviceD3D11::BindConstants(uint32 stages, uint32 slot, const ConstantRange& range) {
    ID3D11Buffer* const object = range.mBuffer;
    if ((stages & kStageVertex) && mBoundVertexConstants[slot].Change(range)) {
        if (range.mCount != 0) {
            mContext1->VSSetConstantBuffers1(slot, 1, &object, &range.mFirst, &range.mCount);
        } else {
            mContext->VSSetConstantBuffers(slot, 1, &object);
        }
    }
    if ((stages & kStagePixel) && mBoundPixelConstants[slot].Change(range)) {
        if (range.mCount != 0) {
            mContext1->PSSetConstantBuffers1(slot, 1, &object, &range.mFirst, &range.mCount);
        } else {
            mContext->PSSetConstantBuffers(slot, 1, &object);
        }
    }
}

// Буфер слота под участок ConstantStream; содержимое заменяется целиком
ID3D11Buffer* DeviceD3D11::UploadSlotConstants(uint32 slot, const uint8* data, uint32 size) {
    const uint32 capacity = (size + 15) / 16 * 16;
    if (mSlotConstantSizes[slot] < capacity) {
        for (Bound<ConstantRange>* bound : {&mBoundVertexConstants[slot], &mBoundPixelConstants[slot]}) {
            if (bound->mValue.mBuffer == mSlotConstants[slot]) {
                bound->mKnown = false;
            }
        }
        SafeRelease(mSlotConstants[slot]);
        mSlotConstantSizes[slot] = 0;
        D3D11_BUFFER_DESC desc {};
        desc.ByteWidth      = capacity;
        desc.Usage          = D3D11_USAGE_DYNAMIC;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        desc.BindFlags      = D3D11_BIND_CONSTANT_BUFFER;
        if (FAILED(mDevice->CreateBuffer(&desc, nullptr, &mSlotConstants[slot]))) {
            return nullptr;
        }
        mSlotConstantSizes[slot] = capacity;
    }
    D3D11_MAPPED_SUBRESOURCE mapped;
    ++gBackendCounters.mBufferMaps;
    if (FAILED(mContext->Map(mSlotConstants[slot], 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
        return nullptr;
    }
    memcpy(mapped.pData, data, size);
    mContext->Unmap(mSlotConstants[slot], 0);
    return mSlotConstants[slot];
}

// Набор привязывается одним вызовом, если отличается хоть один слот
void DeviceD3D11::SetTextures(uint32 first, uint32 count, const Texture* textures) {
    if (first >= kTextureSlots) {
        return;
    }
    if (count > kTextureSlots - first) {
        count = kTextureSlots - first;
    }
    ID3D11ShaderResourceView* views[kTextureSlots] {};
    ID3D11Resource* resources[kTextureSlots] {};
    bool changed = false;
    for (uint32 i = 0; i < count; ++i) {
        TextureEntry* const entry                     = mTextures.Get(textures[i].mId);
        views[i]                                      = entry ? entry->mView : nullptr;
        resources[i]                                  = entry && entry->mView ? entry->mTexture : nullptr;
        const Bound<ID3D11ShaderResourceView*>& bound = mBoundViews[first + i];
        changed                                       = changed || !bound.mKnown || bound.mValue != views[i];
    }
    if (!changed) {
        return;
    }
    // Вне прохода цели прошлого прохода ещё привязаны: снимаются, если читается их текстура
    for (uint32 i = 0; mPassTarget == 0 && i < count; ++i) {
        for (ID3D11Resource*& resource : mTargetResources) {
            if (resources[i] && resource == resources[i]) {
                mContext->OMSetRenderTargets(0, nullptr, nullptr);
                mBoundTargets.Change(BoundTargets {});
                memset(mTargetResources, 0, sizeof(mTargetResources));
                break;
            }
        }
    }
    mContext->PSSetShaderResources(first, count, views);
    ++gBackendCounters.mTextureBinds;
    for (uint32 i = 0; i < count; ++i) {
        mBoundViews[first + i].Change(views[i]);
        mBoundViewResources[first + i] = resources[i];
    }
}

void DeviceD3D11::SetSamplers(uint32 first, uint32 count, const Sampler* samplers) {
    if (first >= kTextureSlots) {
        return;
    }
    if (count > kTextureSlots - first) {
        count = kTextureSlots - first;
    }
    ID3D11SamplerState* states[kTextureSlots] {};
    bool changed = false;
    for (uint32 i = 0; i < count; ++i) {
        const uint32 id                         = samplers[i].mId;
        states[i]                               = (id != 0 && id <= mSamplers.size()) ? mSamplers[id - 1] : nullptr;
        const Bound<ID3D11SamplerState*>& bound = mBoundSamplers[first + i];
        changed                                 = changed || !bound.mKnown || bound.mValue != states[i];
    }
    if (!changed) {
        return;
    }
    mContext->PSSetSamplers(first, count, states);
    for (uint32 i = 0; i < count; ++i) {
        mBoundSamplers[first + i].Change(states[i]);
    }
}

void DeviceD3D11::Draw(uint32 vertexCount, uint32 firstVertex) {
    assert(mPassTarget != 0);
    mContext->Draw(vertexCount, firstVertex);
}

void DeviceD3D11::DrawIndexed(uint32 indexCount, uint32 firstIndex, int32 baseVertex, uint32) {
    assert(mPassTarget != 0);
    mContext->DrawIndexed(indexCount, firstIndex, baseVertex);
}

void DeviceD3D11::Present(bool vsync) {
    assert(mPassTarget == 0);
    // DXGI_STATUS_OCCLUDED у свёрнутого или закрытого окна - не ошибка, кадр просто не виден
    const uint64 waitStart = gFrameTiming ? platform::PerfCounter() : 0;
    mSwapChain->Present(vsync ? 1 : 0, 0);
    if (waitStart != 0) {
        gBackendCounters.mWaitTicks += platform::PerfCounter() - waitStart;
    }
    // Модель flip отвязывает задний буфер от конвейера при выводе
    mBoundTargets.mKnown = false;
    PublishBackendCounters();
}

void DeviceD3D11::InvalidateState() {
    mBoundPipeline.mKnown     = false;
    mBoundTargets.mKnown      = false;
    mBoundLayout.mKnown       = false;
    mBoundVertexShader.mKnown = false;
    mBoundPixelShader.mKnown  = false;
    mBoundRasterizer.mKnown   = false;
    mBoundDepth.mKnown        = false;
    mBoundBlend.mKnown        = false;
    mBoundTopology.mKnown     = false;
    mBoundVertexBuffer.mKnown = false;
    mBoundVertexStride.mKnown = false;
    mBoundIndexBuffer.mKnown  = false;
    for (uint32 slot = 0; slot < kConstantSlots; ++slot) {
        mBoundVertexConstants[slot].mKnown = false;
        mBoundPixelConstants[slot].mKnown  = false;
    }
    for (uint32 slot = 0; slot < kTextureSlots; ++slot) {
        mBoundViews[slot].mKnown    = false;
        mBoundSamplers[slot].mKnown = false;
    }
    mViewportKnown = false;
}

} // namespace rhi
