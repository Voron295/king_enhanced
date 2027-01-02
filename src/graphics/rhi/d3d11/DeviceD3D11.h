#pragma once
#include "graphics/rhi/Device.h"
#include "graphics/rhi/HandleTable.h"

#include <d3d11_1.h>
#include <map>
#include <vector>

struct ShaderSourceD3D11;

namespace rhi {

class DeviceD3D11 final : public Device {
public:
    ~DeviceD3D11() override;

    bool Init(const WindowHandles& window) override;
    void Shutdown() override;
    Backend GetBackend() const override { return Backend::D3D11; }
    NativeHandles GetNativeHandles() const override;
    bool SupportsSrgbViews() const override { return mDevice != nullptr; }

    Buffer CreateBuffer(const BufferDesc& desc, const void* initialData) override;
    Texture CreateTexture(const TextureDesc& desc) override;
    Sampler CreateSampler(const SamplerDesc& desc) override;
    Program CreateProgram(ProgramId id) override;
    Program CreateSceneProgram(const SceneShaderKey& key) override;
    Pipeline CreatePipeline(const PipelineDesc& desc) override;
    Texture CreateSrgbView(Texture texture) override;
    void DestroyBuffer(Buffer buffer) override;
    void DestroyTexture(Texture texture) override;

    void* MapBuffer(Buffer buffer, uint32 offset, uint32 size, MapMode mode) override;
    void UnmapBuffer(Buffer buffer) override;
    void UpdateTexture(Texture texture, const void* data, uint32 pitch) override;
    void UpdateTextureRegion(Texture texture, uint32 x, uint32 y, uint32 width, uint32 height, const void* data, uint32 pitch) override;
    bool MapTexture(Texture texture, MappedData* mapped) override;
    void UnmapTexture(Texture texture) override;
    void GenerateMips(Texture texture) override;
    void CopyTexture(Texture dst, Texture src) override;
    bool MapReadback(Texture texture, MappedData* mapped) override;
    void UnmapReadback(Texture texture) override;

    RenderTarget CreateRenderTarget(const RenderTargetDesc& desc) override;
    void DestroyRenderTarget(RenderTarget target) override;
    RenderTarget GetWindowTarget() const override { return mWindowTarget; }
    bool ResizeBackBuffer(uint32 width, uint32 height) override;
    void BeginPass(RenderTarget target, const PassActions& actions) override;
    void EndPass() override;
    void SetPassStore(StoreAction colorStore, StoreAction depthStore) override;
    void ClearColor(const float* rgba) override;
    void ClearColorTarget(uint32 index, const float* rgba) override;
    void ClearDepth(float z) override;
    void SetViewport(const Viewport& viewport) override;

    void SetPipeline(Pipeline pipeline) override;
    void SetVertexBuffer(Buffer buffer, uint32 stride) override;
    void SetIndexBuffer(Buffer buffer, IndexFormat format) override;
    void SetConstantBuffer(uint32 stages, uint32 slot, Buffer buffer, uint32 offset, uint32 size) override;
    void SetTextures(uint32 first, uint32 count, const Texture* textures) override;
    void SetSamplers(uint32 first, uint32 count, const Sampler* samplers) override;
    void Draw(uint32 vertexCount, uint32 firstVertex) override;
    void DrawIndexed(uint32 indexCount, uint32 firstIndex, int32 baseVertex, uint32 vertexCount) override;

    void Present(bool vsync) override;
    void InvalidateState() override;

private:
    static constexpr uint32 kTextureSlots  = 16;
    static constexpr uint32 kConstantSlots = 8;

    struct BufferEntry {
        ID3D11Buffer* mBuffer {};
        // ConstantStream без привязки участков: содержимое в памяти процесса,
        // участок копируется в буфер слота при привязке
        std::vector<uint8> mShadow;
    };

    // Привязанный участок буфера констант; mCount == 0 - буфер целиком
    struct ConstantRange {
        ID3D11Buffer* mBuffer {};
        uint32 mFirst {};
        uint32 mCount {};

        bool operator==(const ConstantRange& other) const = default;
    };

    // Вид sRGB держит свою ссылку на mTexture исходной текстуры
    struct TextureEntry {
        ID3D11Texture2D* mTexture {};
        ID3D11ShaderResourceView* mView {};
        // Уровень 0 двумерной текстуры; слои массивов и кубов получают виды в целях
        ID3D11RenderTargetView* mTarget {};
        ID3D11DepthStencilView* mDepthView {};
        ID3D11Texture2D* mStaging {};
        uint32 mWidth {};
        uint32 mHeight {};
        Format mFormat {};
        TextureType mType {};
        uint32 mFlags {};
    };

    // Цель окна - задний буфер, его вид пересоздаётся при смене размера и
    // берётся из текстуры при начале прохода. Виды вложений - свои ссылки цели
    struct TargetEntry {
        Texture mColor[kMaxColorTargets];
        Texture mDepth;
        ID3D11RenderTargetView* mColorViews[kMaxColorTargets] {};
        ID3D11DepthStencilView* mDepthView {};
        uint32 mColorCount {};
        uint32 mWidth {};
        uint32 mHeight {};
        bool mWindow {};
    };

    // Вложения, выставленные в контексте
    struct BoundTargets {
        ID3D11RenderTargetView* mColor[kMaxColorTargets] {};
        ID3D11DepthStencilView* mDepth {};

        bool operator==(const BoundTargets& other) const = default;
    };

    struct ProgramEntry {
        ID3D11VertexShader* mVertexShader {};
        ID3D11PixelShader* mPixelShader {};
        // Байткод вершинной стадии для входной раскладки, вшит в exe
        const void* mVertexCode {};
        size_t mVertexCodeSize {};
    };

    struct PipelineEntry {
        PipelineDesc mDesc;
        ID3D11InputLayout* mLayout {};
        ID3D11VertexShader* mVertexShader {};
        ID3D11PixelShader* mPixelShader {};
        ID3D11RasterizerState* mRasterizer {};
        ID3D11DepthStencilState* mDepth {};
        ID3D11BlendState* mBlend {};
        D3D11_PRIMITIVE_TOPOLOGY mTopology {};
    };

    // Шейдер, созданный из вшитого байткода; ключ - адрес байткода
    struct ShaderEntry {
        const void* mCode {};
        ID3D11DeviceChild* mShader {};
    };

    struct InputLayoutEntry {
        const void* mVertexCode {};
        VertexLayout mLayout;
        ID3D11InputLayout* mInputLayout {};
    };

    // Значение, выставленное в контексте; mKnown == false - неизвестно
    template <typename T>
    struct Bound {
        T mValue {};
        bool mKnown {};

        bool Change(const T& value) {
            if (mKnown && mValue == value) {
                return false;
            }
            mValue = value;
            mKnown = true;
            return true;
        }
    };

    ID3D11VertexShader* GetVertexShader(const void* code, size_t size);
    ID3D11PixelShader* GetPixelShader(const void* code, size_t size);
    Program CreateProgramFromSource(const ShaderSourceD3D11& source);
    ID3D11InputLayout* GetInputLayout(const void* vertexCode, size_t vertexCodeSize, const VertexLayout& layout);
    ID3D11BlendState* GetBlendState(const BlendState& blend);
    ID3D11DepthStencilState* GetDepthState(const DepthState& depth);
    ID3D11RasterizerState* GetRasterizerState(const RasterState& raster);
    void ReleaseTexture(TextureEntry& entry);
    void ReleaseTarget(TargetEntry& entry);
    // Виды вложений цели; у окна - текущий вид заднего буфера
    BoundTargets GetTargetViews(const TargetEntry& entry);
    bool IsPassTexture(Texture texture);
    void ForgetView(const ID3D11ShaderResourceView* view);
    void BindConstants(uint32 stages, uint32 slot, const ConstantRange& range);
    ID3D11Buffer* UploadSlotConstants(uint32 slot, const uint8* data, uint32 size);

    ID3D11Device* mDevice {};
    ID3D11DeviceContext* mContext {};
    // Есть с D3D 11.1; без него сброс содержимого цели не делается
    ID3D11DeviceContext1* mContext1 {};
    // Привязка участков буфера констант и запись в него NoOverwrite (D3D 11.1, Windows 8+)
    bool mConstantOffsets {};
    // Буферы слотов для ConstantStream без привязки участков
    ID3D11Buffer* mSlotConstants[kConstantSlots] {};
    uint32 mSlotConstantSizes[kConstantSlots] {};
    // Участок, скопированный в буфер слота: он не меняется до записи Discard в
    // ConstantStream, и повторная привязка обходится без копии
    struct SlotSource {
        uint32 mBuffer {};
        uint32 mOffset {};
        uint32 mSize {};
    };
    SlotSource mSlotSources[kConstantSlots] {};
    IDXGISwapChain* mSwapChain {};
    uint32 mBackBufferWidth {};
    uint32 mBackBufferHeight {};
    Texture mBackBuffer;
    RenderTarget mWindowTarget;
    // Цель открытого прохода; 0 - прохода нет
    uint32 mPassTarget {};
    PassActions mPassActions;
#ifdef KING_TEST_HARNESS
    void WaitForGpuPass();
    ID3D11Query* mPassQuery {};
#endif

    HandleTable<BufferEntry> mBuffers;
    HandleTable<TextureEntry> mTextures;
    HandleTable<TargetEntry> mTargets;
    std::vector<ID3D11SamplerState*> mSamplers;
    std::vector<ProgramEntry> mPrograms;
    // Программа сцены на все состояния стадий: со светом и без, по вариантам
    // поверхности (номер варианта x kSceneProgramCount + программа)
    Program mScenePrograms[kSceneProgramCount * kSceneSurfaceCount];
    std::vector<PipelineEntry> mPipelines;
    std::vector<ShaderEntry> mShaders;
    std::vector<InputLayoutEntry> mInputLayouts;
    std::map<uint32, ID3D11BlendState*> mBlendStates;
    std::map<uint32, ID3D11DepthStencilState*> mDepthStates;
    std::vector<std::pair<RasterState, ID3D11RasterizerState*>> mRasterizerStates;

    Bound<uint32> mBoundPipeline;
    Bound<BoundTargets> mBoundTargets;
    // Текстуры вложений, выставленных в контексте: после конца прохода они ещё
    // привязаны как цели, и вид для выборки такой текстуры рантайм не привяжет
    ID3D11Resource* mTargetResources[kMaxColorTargets + 1] {};
    Bound<ID3D11InputLayout*> mBoundLayout;
    Bound<ID3D11VertexShader*> mBoundVertexShader;
    Bound<ID3D11PixelShader*> mBoundPixelShader;
    Bound<ID3D11RasterizerState*> mBoundRasterizer;
    Bound<ID3D11DepthStencilState*> mBoundDepth;
    Bound<ID3D11BlendState*> mBoundBlend;
    Bound<D3D11_PRIMITIVE_TOPOLOGY> mBoundTopology;
    Bound<ID3D11Buffer*> mBoundVertexBuffer;
    Bound<uint32> mBoundVertexStride;
    Bound<ID3D11Buffer*> mBoundIndexBuffer;
    IndexFormat mBoundIndexFormat {};
    Bound<ConstantRange> mBoundVertexConstants[kConstantSlots];
    Bound<ConstantRange> mBoundPixelConstants[kConstantSlots];
    Bound<ID3D11ShaderResourceView*> mBoundViews[kTextureSlots];
    // Текстуры привязанных видов: вид sRGB и исходный - одна текстура
    ID3D11Resource* mBoundViewResources[kTextureSlots] {};
    Bound<ID3D11SamplerState*> mBoundSamplers[kTextureSlots];
    bool mViewportKnown {};
    D3D11_VIEWPORT mBoundViewport {};
};

} // namespace rhi
