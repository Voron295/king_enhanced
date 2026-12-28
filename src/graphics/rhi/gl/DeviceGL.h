#pragma once
#include "graphics/rhi/Device.h"
#include "graphics/rhi/HandleTable.h"
#include "graphics/rhi/PersistentAccess.h"
#include "graphics/rhi/PersistentRing.h"
#include "graphics/rhi/gl/GlFunctions.h"

#include <unordered_map>
#include <vector>

namespace rhi {

// Устройство на OpenGL 3.3 core или OpenGL ES 3.0. Соглашения интерфейса (начало
// текстур и вьюпорта сверху, глубина [0, 1]) держатся так: в текстуры-цели
// рисуется с переворотом y, поэтому строка 0 памяти - верх кадра, а z клипа
// пересчитывается в вершинной стадии в [-w, w]
class DeviceGL final : public Device, public PersistentAccess {
public:
    explicit DeviceGL(bool es);
    ~DeviceGL() override;

    bool Init(const WindowHandles& window) override;
    void Shutdown() override;
    Backend GetBackend() const override { return mEs ? Backend::OpenGLES : Backend::OpenGL; }
    NativeHandles GetNativeHandles() const override;
    bool SetContextCurrent(bool current) override;
    void LockContext(bool lock) override;
    bool HasPersistentBuffers() const override { return mBufferStorage && gAllowPersistentBuffers; }
    uint32 GetConstantAlignment() const override { return mUniformAlignment; }
    bool SupportsSrgbViews() const override { return mSrgbViews; }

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

    bool GetPersistentMemory(Buffer buffer, PersistentMemory* memory) override;
    void SetRingOffset(Buffer buffer, uint32 offset) override;
    void WaitForGpu(PersistentRing::Wait wait) override;

private:
    static constexpr uint32 kTextureSlots  = 16;
    static constexpr uint32 kConstantSlots = 8;

    // Постоянно отображённый буфер пишется по кругу без вызовов GL
    struct BufferEntry {
        GLuint mBuffer {};
        uint32 mSize {};
        uint8* mPersistent {};
        PersistentRing mRing;
        // Константы: каждая запись Discard - новый кусок кольца, он и привязан
        bool mConstantRing {};
        uint32 mSlotOffset {};
        // ConstantStream: привязывается участками
        bool mConstantStream {};
    };

    struct TextureEntry {
        GLuint mTexture {};
        // GL_TEXTURE_2D, GL_TEXTURE_2D_ARRAY или GL_TEXTURE_CUBE_MAP
        GLenum mTarget {};
        uint32 mWidth {};
        uint32 mHeight {};
        uint32 mLevels {};
        uint32 mLayers {1};
        Format mFormat {};
        TextureType mType {};
        uint32 mFlags {};
        // Память под MapTexture и MapReadback
        std::vector<uint8> mCpuCopy;
        // Сэмплер, чьи параметры поставлены самой текстуре (mTextureSampling); 0 - свои
        uint32 mAppliedSampler {};
    };

    struct ProgramEntry {
        GLuint mProgram {};
        GLint mFlipLocation {-1};
        // Значение переворота y, выставленное в программе; 0 - ещё не выставлялось
        float mFlip {};
    };

    struct PipelineEntry {
        PipelineDesc mDesc;
        uint32 mLayout {}; // номер в mLayouts
        GLenum mMode {};
    };

    // Привязка атрибутов к буферам; mOffset - сдвиг указателей атрибутов в байтах
    struct VertexArrayEntry {
        uint32 mLayout {};
        GLuint mVertexBuffer {};
        GLuint mIndexBuffer {};
        uint32 mStride {};
        GLuint mVertexArray {};
        uintptr_t mOffset {};
        bool mPointersSet {};
    };

    // Цель окна - кадровый буфер окна (0, на iOS - буфер SDL) размером с окно
    struct TargetEntry {
        GLuint mFramebuffer {};
        GLuint mColor[kMaxColorTargets] {};
        uint32 mColorCount {};
        GLuint mDepth {};
        // GL_DEPTH_ATTACHMENT или GL_DEPTH_STENCIL_ATTACHMENT
        GLenum mDepthAttachment {};
        uint32 mWidth {};
        uint32 mHeight {};
        bool mWindow {};
        // Есть цвет sRGB: запись в проходе переводится из линейного
        bool mSrgb {};
    };

    // Вспомогательные кадровые буферы копирования и чтения: одна текстура цвета
    // или глубины, слой массива или грань куба
    struct ScratchFramebuffer {
        GLuint mFramebuffer {};
        GLuint mColor {};
        GLenum mAttachment {GL_COLOR_ATTACHMENT0};
        uint32 mLayer {};
    };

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

    GLuint CompileShader(GLenum type, const char* source, const char* defines);
    Program LinkProgram(GLuint vertexShader, GLuint fragmentShader);
    uint32 GetLayoutIndex(const VertexLayout& layout);
    // texture == nullptr - отцепить
    void BindScratch(ScratchFramebuffer& scratch, GLenum target, const TextureEntry* texture, uint32 layer);
    // Слой массива или грань куба в точку крепления кадрового буфера
    void AttachTexture(GLenum framebuffer, GLenum attachment, const TextureEntry& texture, uint32 layer, uint32 level);
    void ForgetObject(GLuint texture);
    bool IsPassTexture(GLuint texture);
    void InvalidateAttachments(const TargetEntry& entry, bool color, bool depth);
    void BindFramebuffer(GLuint framebuffer);
    void BindTextureForEdit(GLuint texture, GLenum target = GL_TEXTURE_2D);
    // Текстура на блок; привязка другого вида текстуры на том же блоке снимается
    void BindTextureUnit(uint32 slot, GLuint texture, GLenum target);
    void BindVertexArray(GLuint vertexArray);
    void UseProgram(GLuint program);
    void SetColorMask(uint8 mask);
    void SetDepthMask(bool write);
    void ApplyGlobalState();
    bool PrepareDraw(uintptr_t vertexOffset);
    void SwapRedBlue(const uint8* src, uint32 srcPitch, uint32 width, uint32 height);
    bool ProbeSamplerAnisotropy();
    bool ProbeTextureAnisotropy();
    // Параметры сэмплеров слотов - текстурам слотов (mTextureSampling)
    void ApplySamplersToTextures();
    bool ProbeSrgbView();
    uint8* ReservePersistent(BufferEntry& entry, uint32 offset, uint32 size);
    void UseConstantSlot(BufferEntry& entry, uint32 offset);
    void BindConstantRange(uint32 slot, const BufferEntry& entry);

    bool mEs {};
    GlFunctions mGl;
    void* mWindow {};
    void* mContext {};
    // Контекст CGL, заблокированный LockContext
    void* mLockedContext {};
    bool mHasAnisotropy {};
    // Сэмплер не принимает анизотропию, текстура принимает, а привязанный сэмплер
    // перекрывает её параметры: сэмплеры не привязываются, их параметры ставятся текстурам
    bool mTextureSampling {};
    float mMaxAnisotropy {1.0f};
    bool mSrgbViews {};
    // 1x1 вместо пустой привязки: программа сцены читает все свои текстуры, а
    // выборка из неполной текстуры 0 стоит драйверу проверок и предупреждений
    GLuint mBlankTexture {};
    GLsync mFrameFence {};
    // GL_EXT_buffer_storage в GLES: кольца вершин, индексов и констант без
    // отображения на каждую отрисовку
    PFNGLBUFFERSTORAGEPROC mBufferStorage {};
    // GLES 3.0, GL 4.3 или GL_ARB_invalidate_subdata
    PFNGLINVALIDATEFRAMEBUFFERPROC mInvalidateFramebuffer {};
    uint32 mUniformAlignment {256};
    int32 mSwapInterval {-1};

    RenderTarget mWindowTarget;

    HandleTable<BufferEntry> mBuffers;
    HandleTable<TextureEntry> mTextures;
    HandleTable<TargetEntry> mTargets;
    ScratchFramebuffer mReadScratch;
    ScratchFramebuffer mDrawScratch;
    std::vector<GLuint> mSamplers;
    std::vector<SamplerDesc> mSamplerDescs;
    std::vector<ProgramEntry> mPrograms;
    std::unordered_map<SceneShaderKey, Program, SceneShaderKeyHash> mScenePrograms;
    // Вершинные стадии сцены: со светом и без
    GLuint mSceneVertexShaders[kSceneProgramCount] {};
    std::vector<PipelineEntry> mPipelines;
    std::vector<VertexLayout> mLayouts;
    std::vector<VertexArrayEntry> mVertexArrays;
    // Перестановка каналов для GLES, у которого нет загрузки и чтения BGRA
    std::vector<uint8> mSwizzle;

    // Выбранное вызывающим; применяется к GL перед отрисовкой
    uint32 mPipeline {};
    GLuint mVertexBuffer {};
    uint32 mVertexStride {};
    GLuint mIndexBuffer {};
    IndexFormat mIndexFormat {};
    // Цель открытого прохода; 0 - прохода нет
    uint32 mPassTarget {};
    PassActions mPassActions;
    bool mTargetIsWindow {};
    Viewport mViewport;

    // Выставленное в GL; mKnown == false - неизвестно
    Bound<GLuint> mBoundFramebuffer;
    Bound<GLuint> mBoundProgram;
    Bound<GLuint> mBoundVertexArray;
    Bound<uint32> mBoundActiveUnit;
    Bound<GLuint> mBoundTextures[kTextureSlots];
    GLenum mBoundTextureTargets[kTextureSlots] {};
    Bound<GLuint> mBoundSamplers[kTextureSlots];
    // Запрошенные сэмплеры и текстуры слотов при mTextureSampling
    uint32 mSlotSamplers[kTextureSlots] {};
    uint32 mSlotTextures[kTextureSlots] {};
    Bound<GLuint> mBoundConstants[kConstantSlots];
    uint32 mBoundConstantOffsets[kConstantSlots] {};
    uint32 mBoundConstantSizes[kConstantSlots] {};
    Bound<bool> mBoundBlendEnable;
    Bound<uint32> mBoundBlendFunc;
    Bound<uint8> mBoundColorMask;
    Bound<bool> mBoundDepthTest;
    Bound<bool> mBoundDepthWrite;
    Bound<CompareFunc> mBoundDepthFunc;
    Bound<CullMode> mBoundCull;
    Bound<bool> mBoundFrontClockwise;
    Bound<bool> mBoundPolygonOffset;
    float mBoundOffset[2] {};
    Bound<bool> mBoundDepthClamp;
    Bound<bool> mBoundFramebufferSrgb;
    bool mViewportKnown {};
    GLint mBoundViewport[4] {};
    float mBoundDepthRange[2] {};
};

} // namespace rhi
