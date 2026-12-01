#include "graphics/frame/FrameRenderer.h"

#include "core/Log.h"
#include "graphics/DisplayState.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/EnvProbe.h"
#include "graphics/frame/Puddles.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"

#include <cassert>
#include <cmath>
#include <cstring>
#include <vector>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

FrameRenderer gFrameRenderer;

namespace {

rhi::VertexAttrib Attrib(rhi::VertexSemantic semantic, uint8 index, rhi::AttribFormat format, uint16 offset) {
    rhi::VertexAttrib attrib;
    attrib.mSemantic      = semantic;
    attrib.mSemanticIndex = index;
    attrib.mFormat        = format;
    attrib.mOffset        = offset;
    return attrib;
}

} // namespace

bool FrameRenderer::Init(rhi::Device* device) {
    mDevice = device;

    mLayout2D.mStride     = sizeof(CanvasVertex);
    mLayout2D.mCount      = 4;
    mLayout2D.mAttribs[0] = Attrib(rhi::VertexSemantic::Position, 0, rhi::AttribFormat::Float2, 0);
    mLayout2D.mAttribs[1] = Attrib(rhi::VertexSemantic::TexCoord, 0, rhi::AttribFormat::Float2, 8);
    mLayout2D.mAttribs[2] = Attrib(rhi::VertexSemantic::Color, 0, rhi::AttribFormat::Float4, 16);
    mLayout2D.mAttribs[3] = Attrib(rhi::VertexSemantic::TexCoord, 1, rhi::AttribFormat::Float4, 32);

    mFrameProgram      = mDevice->CreateProgram(rhi::ProgramId::Frame);
    mFrameSharpProgram = mDevice->CreateProgram(rhi::ProgramId::FrameSharp);
    mColorProgram      = mDevice->CreateProgram(rhi::ProgramId::Color2D);
    mCaptureProgram    = mDevice->CreateProgram(rhi::ProgramId::Capture2D);
    if (!mFrameProgram.IsValid() || !mFrameSharpProgram.IsValid() || !mColorProgram.IsValid() || !mCaptureProgram.IsValid()) {
        return false;
    }

    rhi::SamplerDesc sampler;
    sampler.mAddressU = rhi::Address::Clamp;
    sampler.mAddressV = rhi::Address::Clamp;
    mSamplerLinear    = mDevice->CreateSampler(sampler);
    sampler.mMin      = rhi::Filter::Point;
    sampler.mMag      = rhi::Filter::Point;
    sampler.mMip      = rhi::Filter::Point;
    mSamplerPoint     = mDevice->CreateSampler(sampler);

    rhi::BufferDesc buffer;
    buffer.mUsage     = rhi::BufferUsage::Dynamic;
    buffer.mBind      = rhi::BufferBind::Constant;
    buffer.mSize      = sizeof(rhi::CaptureConstants);
    mConstantsCapture = mDevice->CreateBuffer(buffer, nullptr);
    mVertexCapacity2D = kMaxVertices2D * (mDevice->HasPersistentBuffers() ? kPersistentRingFrames : 1);
    mVertexOffset2D   = 0;
    buffer.mBind      = rhi::BufferBind::Vertex;
    buffer.mSize      = mVertexCapacity2D * sizeof(CanvasVertex);
    mVertexBuffer2D   = mDevice->CreateBuffer(buffer, nullptr);
    if (mDeferredLighting && !gDeferredRenderer.Init(mDevice)) {
        mDeferredLighting = false;
    }
    if (mDeferredLighting) {
        mCaptureLightProgram = mDevice->CreateProgram(rhi::ProgramId::DeferredCapture);
    }
    return mSamplerLinear.IsValid() && mSamplerPoint.IsValid() && mConstantsCapture.IsValid() && mVertexBuffer2D.IsValid();
}

void FrameRenderer::Shutdown() {
    if (!mDevice) {
        return;
    }
    ClosePass();
    ReleaseTargets();
    gDeferredRenderer.Shutdown();
    mDevice               = nullptr;
    mFrameProgram         = {};
    mFrameSharpProgram    = {};
    mColorProgram         = {};
    mCaptureProgram       = {};
    mCaptureLightProgram  = {};
    mDepthClearPipeline   = {};
    mCapturePipeline      = {};
    mCaptureLightPipeline = {};
    mFramePipeline        = {};
    mFrameSharpPipeline   = {};
    mSamplerLinear        = {};
    mSamplerPoint         = {};
    mVertexBuffer2D       = {};
    mConstantsCapture     = {};
    mVertexCapacity2D     = 0;
    mVertexOffset2D       = 0;
}

void FrameRenderer::Resize(uint32 width, uint32 height, uint32 bytesPerPixel) {
    mWidth  = width;
    mHeight = height;
    if (!mDevice || mSceneTexture.IsValid()) {
        return;
    }
    rhi::TextureDesc desc;
    desc.mWidth   = width;
    desc.mHeight  = height;
    desc.mFormat  = rhi::Format::BGRA8;
    desc.mFlags   = rhi::kTextureSampled | rhi::kTextureRenderTarget | rhi::kTextureReadback;
    mSceneTexture = mDevice->CreateTexture(desc);
    // В палитровом кадре меню трёхмерной сцены нет
    const float scale = gRenderScale < 0.5f ? 0.5f : gRenderScale;
    if (scale < 1.0f && bytesPerPixel != 1) {
        rhi::TextureDesc scaled = desc;
        scaled.mWidth           = static_cast<uint32>(std::lround(static_cast<float>(width) * scale));
        scaled.mHeight          = static_cast<uint32>(std::lround(static_cast<float>(height) * scale));
        scaled.mFlags           = rhi::kTextureSampled | rhi::kTextureRenderTarget;
        if (scaled.mWidth != 0 && scaled.mHeight != 0) {
            mScene3D = mDevice->CreateTexture(scaled);
        }
        if (mScene3D.IsValid()) {
            mScene3DWidth  = scaled.mWidth;
            mScene3DHeight = scaled.mHeight;
            desc.mWidth    = scaled.mWidth;
            desc.mHeight   = scaled.mHeight;
        }
    }
    if (!mSceneDepth.IsValid()) {
        desc.mFormat = rhi::Format::D24S8;
        desc.mFlags  = rhi::kTextureDepth;
        mSceneDepth  = mDevice->CreateTexture(desc);
    }
    rhi::RenderTargetDesc target;
    target.mColor[0] = SceneColor();
    target.mDepth    = mSceneDepth;
    mSceneTarget     = mDevice->CreateRenderTarget(target);
    if (IsSceneScaled()) {
        target.mColor[0] = mSceneTexture;
        target.mDepth    = {};
        mFullFrameTarget = mDevice->CreateRenderTarget(target);
    }
    if (mSceneDepth.IsValid() && UsePass(mSceneTarget)) {
        mDevice->ClearDepth(1.0f);
    }
    const float black[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    if (mSceneTexture.IsValid() && UsePass(IsSceneScaled() ? mFullFrameTarget : mSceneTarget)) {
        mDevice->ClearColor(black);
    }
    if (mScene3D.IsValid() && UsePass(mSceneTarget)) {
        mDevice->ClearColor(black);
    }
}

void FrameRenderer::ReleaseTargets() {
    ReleaseMirrorTarget();
    gDeferredRenderer.ReleaseTargets();
    if (mDevice) {
        DestroyTarget(&mSceneTarget);
        DestroyTarget(&mFullFrameTarget);
        mDevice->DestroyTexture(mSceneDepth);
        mDevice->DestroyTexture(mSceneTexture);
        mDevice->DestroyTexture(mScene3D);
    }
    mSceneDepth    = {};
    mSceneTexture  = {};
    mScene3D       = {};
    mScene3DWidth  = 0;
    mScene3DHeight = 0;
}

void FrameRenderer::Clear(uint32 count, const Rect* rects, uint32 flags, uint32 color, float z) {
    rhi::DeviceTimeScope timeScope;
    if (!mSceneTexture.IsValid()) {
        return;
    }
    gScene3D.FlushBatch();
    const bool all   = count == 0 || !rects;
    const bool whole = all || (count == 1 && rects[0].left <= 0 && rects[0].top <= 0 && rects[0].right >= static_cast<int32>(mWidth) &&
                                  rects[0].bottom >= static_cast<int32>(mHeight));
    // Прямоугольник цветом встаёт в очередь 2D. Очередь G-фазы ждёт приведения
    const bool gbufferPhase = InGBufferPhase();
    if (!gbufferPhase && ((flags & CLEAR_ZBUFFER) || all || InMirrorTarget())) {
        gCanvas.Flush();
    }
    if ((flags & CLEAR_ZBUFFER) && InMirrorTarget()) {
        if (UsePass(mMirrorTarget)) {
            mDevice->ClearDepth(z);
        }
    } else if ((flags & CLEAR_ZBUFFER) && gbufferPhase) {
        if (whole) {
            if (UsePass(gDeferredRenderer.GetGBufferTarget())) {
                mDevice->ClearDepth(z);
            }
        } else {
            for (uint32 i = 0; i < count; ++i) {
                ClearDepthRect(rects[i], z, gDeferredRenderer.GetGBufferTarget());
            }
        }
    } else if ((flags & CLEAR_ZBUFFER) && mSceneDepth.IsValid()) {
        if (mSceneTargetFresh && (!mDepthClearPending || mDepthClearValue == z)) {
            // Первое открытие прохода сцены очистит глубину целиком: до него кадр
            // не трогается, и снимок прошлого кадра ещё цел. Глубина вне
            // прямоугольника в начале кадра - прошлый кадр, её очистка безвредна
            mDepthClearPending = true;
            mDepthClearValue   = z;
        } else if (whole || mView == FrameView::Cab) {
            if (UsePass(mSceneTarget)) {
                mDevice->ClearDepth(z);
            }
        } else {
            for (uint32 i = 0; i < count; ++i) {
                ClearDepthRect(rects[i], z, mSceneTarget);
            }
        }
    }
    if (!(flags & CLEAR_TARGET)) {
        return;
    }
    // Очередь 2D G-фазы рисуется поверх освещённой сцены: заливка закрыла бы её
    if (gbufferPhase) {
        DebugLog("FrameRenderer: the scene color clear inside the G-buffer phase is skipped");
        return;
    }
    if (all || (whole && IsSceneScaled())) {
#ifdef KING_TEST_HARNESS
        harness::OnColorClear("C", 0, 0, static_cast<int32>(mWidth), static_cast<int32>(mHeight), color);
#endif
        const float rgba[4]            = {((color >> 16) & 0xFF) / 255.0f, ((color >> 8) & 0xFF) / 255.0f, (color & 0xFF) / 255.0f, 1.0f};
        const rhi::RenderTarget target = CurrentTarget();
        const bool fresh               = IsFresh(target);
        if (UsePass(target, rgba) && !fresh) {
            mDevice->ClearColor(rgba);
        }
        return;
    }
    for (uint32 i = 0; i < count; ++i) {
#ifdef KING_TEST_HARNESS
        harness::OnColorClear(mPhase == FramePhase::Scene ? "F3d" : "F", rects[i].left, rects[i].top, rects[i].right, rects[i].bottom, color);
#endif
        const RectF fill = {static_cast<float>(rects[i].left), static_cast<float>(rects[i].top), static_cast<float>(rects[i].right), static_cast<float>(rects[i].bottom)};
        gCanvas.FillRect(fill, color | 0xFF000000u);
    }
}

bool FrameRenderer::Bind3D(const Rect* viewport) {
    if (IsSceneScaled() && mPhase != FramePhase::Scene && !InMirrorTarget() && !mLate3DLogged) {
        // Кадр уже растянут: трёхмерное рисуется в него без глубины
        mLate3DLogged = true;
        DebugLog("FrameRenderer: 3D drawn after the scene was stretched into the frame");
    }
    if (mDeferredLighting && mView == FrameView::Main && mPhase == FramePhase::Scene && gScene3D.GetDeferredPhase() == scene3d::DeferredPhase::Off && !InOffscreenView()) {
        ++rhi::gFrameCounters.mDeferred.mBackground;
    }
    return BindCurrent(viewport);
}

// Очередь 2D G-фазы рисуется после освещения; сброс посреди G-фазы или
// отложенного прозрачного рисует в кадр сцены, который затрёт приведение
bool FrameRenderer::BindCanvas() {
    if (gScene3D.GetDeferredPhase() != scene3d::DeferredPhase::Off) {
        ++rhi::gFrameCounters.mDeferred.mCanvasLost;
        if (!mCanvasLostLogged) {
            mCanvasLostLogged = true;
            DebugLog("FrameRenderer: 2D queue flushed inside the G-buffer phase");
        }
        return BindTarget(mSceneTarget, nullptr);
    }
    return BindCurrent(nullptr);
}

bool FrameRenderer::InGBufferPhase() const {
    return gScene3D.GetDeferredPhase() == scene3d::DeferredPhase::GBuffer;
}

bool FrameRenderer::IsSceneSized(rhi::RenderTarget target) const {
    return target == mSceneTarget || target == gDeferredRenderer.GetGBufferTarget() || target == gDeferredRenderer.GetLightTarget() || target == gDeferredRenderer.GetLateTarget();
}

void FrameRenderer::BeforeCanvasFlush() {
    gScene3D.FlushBatch();
}

void FrameRenderer::BeforeImageChange(rhi::Texture texture) {
    gScene3D.FlushBatchUsing(texture);
}

rhi::RenderTarget FrameRenderer::CurrentTarget() const {
    if (InOffscreenView()) {
        return mOffscreenTarget;
    }
    if (InMirrorTarget()) {
        return mMirrorTarget;
    }
    if (IsSceneScaled() && mPhase != FramePhase::Scene) {
        return mFullFrameTarget;
    }
    if (mPhase == FramePhase::Scene) {
        switch (gScene3D.GetDeferredPhase()) {
            case scene3d::DeferredPhase::GBuffer:
                return gDeferredRenderer.GetGBufferTarget();
            case scene3d::DeferredPhase::Late:
                return gDeferredRenderer.GetLateTarget();
            case scene3d::DeferredPhase::Off:
                break;
        }
    }
    return mSceneTarget;
}

bool FrameRenderer::BindCurrent(const Rect* viewport) {
    return BindTarget(CurrentTarget(), viewport);
}

bool FrameRenderer::BindTarget(rhi::RenderTarget target, const Rect* viewport) {
    if (!UsePass(target)) {
        return false;
    }
    uint32 width  = mWidth;
    uint32 height = mHeight;
    float scaleX  = 1.0f;
    float scaleY  = 1.0f;
    float offsetX = 0.0f;
    float offsetY = 0.0f;
    if (InOffscreenView() && target == mOffscreenTarget) {
        width   = static_cast<uint32>(mOffscreenRegion.right - mOffscreenRegion.left);
        height  = static_cast<uint32>(mOffscreenRegion.bottom - mOffscreenRegion.top);
        offsetX = static_cast<float>(mOffscreenRegion.left);
        offsetY = static_cast<float>(mOffscreenRegion.top);
        scaleX  = static_cast<float>(width) / static_cast<float>(mWidth);
        scaleY  = static_cast<float>(height) / static_cast<float>(mHeight);
    } else if (target == mMirrorTarget) {
        width  = mMirrorWidth;
        height = mMirrorHeight;
    } else if (IsSceneSized(target) && IsSceneScaled()) {
        width  = mScene3DWidth;
        height = mScene3DHeight;
        scaleX = static_cast<float>(mScene3DWidth) / static_cast<float>(mWidth);
        scaleY = static_cast<float>(mScene3DHeight) / static_cast<float>(mHeight);
    }
    rhi::Viewport out;
    out.mX = offsetX;
    out.mY = offsetY;
    // Вьюпорт рендерера - окно 3D кадра (под панелью интерфейса); вид, заполняющий
    // цель, иначе получил бы сверху пустую полосу. Тени вьюпорт учитывают в выборке
    if (viewport && !(InOffscreenView() && target == mOffscreenTarget && mOffscreenFill)) {
        out.mX += static_cast<float>(static_cast<uint32>(viewport->left)) * scaleX;
        out.mY += static_cast<float>(static_cast<uint32>(viewport->top)) * scaleY;
        out.mWidth  = static_cast<float>(static_cast<uint32>(viewport->right - viewport->left)) * scaleX;
        out.mHeight = static_cast<float>(static_cast<uint32>(viewport->bottom - viewport->top)) * scaleY;
    } else {
        out.mWidth  = static_cast<float>(width);
        out.mHeight = static_cast<float>(height);
    }
    mDevice->SetViewport(out);
    return true;
}

Rect FrameRenderer::GetViewArea() const {
    if (InMirrorTarget()) {
        return {0, 0, static_cast<int32>(mMirrorWidth), static_cast<int32>(mMirrorHeight)};
    }
    return {0, 0, static_cast<int32>(mWidth), static_cast<int32>(mHeight)};
}

void FrameRenderer::DrawFrameImage(rhi::Texture texture) {
    const rhi::Texture none;
    mDevice->SetTextures(0, 1, &none);
    if (BindCurrent(nullptr)) {
        DrawFullscreen(texture, mSamplerPoint);
    }
}

void FrameRenderer::CopyFrame(rhi::Texture dst) {
    gScene3D.FlushBatch();
    gCanvas.Flush();
    if (IsFrameStarted() && !mFrameComplete) {
        DebugLog("CopyFrameToTexture: the frame is cleared and only partly drawn");
        assert(!"CopyFrameToTexture: the frame is cleared and only partly drawn");
    }
    if (InScaledScene() && !mSceneTargetFresh) {
        DebugLog("FrameRenderer: frame copied before the scene was stretched into it");
        StretchScene();
    }
    ClosePass();
    mDevice->CopyTexture(dst, mSceneTexture);
}

void GlassCapture::SetSourceRect(float x, float y, float width, float height) {
    for (uint32 i = 0; i < kGridSize; ++i) {
        for (uint32 j = 0; j < kGridSize; ++j) {
            for (uint32 corner = 0; corner < 4; ++corner) {
                mGridX[i][j][corner] = x + width * static_cast<float>(i + (corner & 1)) / kGridSize;
                mGridY[i][j][corner] = y + height * static_cast<float>(j + (corner >> 1)) / kGridSize;
            }
        }
    }
}

void FrameRenderer::CaptureGlass(const GlassCapture& capture, bool fromLight) {
    const float size = static_cast<float>(capture.mSize);
    // Источник - сцена в её размере: при уменьшенной сцене точки сетки
    // пересчитываются в её пиксели. Цель света - тоже в размере сцены
    const bool scaled                      = InScaledScene();
    const float scaleX                     = scaled ? static_cast<float>(mScene3DWidth) / static_cast<float>(mWidth) : 1.0f;
    const float scaleY                     = scaled ? static_cast<float>(mScene3DHeight) / static_cast<float>(mHeight) : 1.0f;
    const rhi::Texture sceneColor          = fromLight ? gDeferredRenderer.GetLightTexture() : (scaled ? mScene3D : mSceneTexture);
    rhi::CaptureConstants* const constants = static_cast<rhi::CaptureConstants*>(mDevice->MapBuffer(mConstantsCapture, 0, sizeof(rhi::CaptureConstants), rhi::MapMode::Discard));
    if (!constants) {
        return;
    }
    constants->params[0] = static_cast<float>(capture.mTick & 0xFFFF);
    constants->params[1] = fromLight ? gDeferredExposure : 0.0f;
    constants->params[2] = 0.0f;
    constants->params[3] = 0.0f;
    for (uint32 i = 0; i < 256; ++i) {
        constants->wobble[i] = static_cast<float>(capture.mWobble[i]);
    }
    mDevice->UnmapBuffer(mConstantsCapture);

    // Клетка сетки - квад цели, в развёртке вершин - точка кадра
    constexpr uint32 n                = GlassCapture::kGridSize;
    constexpr uint32 kVertexCount     = n * n * 6;
    static constexpr uint8 kCorner[6] = {0, 1, 2, 1, 3, 2};
    std::vector<CanvasVertex> grid(kVertexCount);
    for (uint32 i = 0; i < n; ++i) {
        for (uint32 j = 0; j < n; ++j) {
            CanvasVertex* const quad = &grid[(i * n + j) * 6];
            MakeQuad(quad, static_cast<float>(mWidth * i) / n, static_cast<float>(mHeight * j) / n, static_cast<float>(mWidth * (i + 1)) / n, static_cast<float>(mHeight * (j + 1)) / n);
            for (uint32 k = 0; k < 6; ++k) {
                quad[k].mU = capture.mGridX[i][j][kCorner[k]] * scaleX;
                quad[k].mV = capture.mGridY[i][j][kCorner[k]] * scaleY;
            }
        }
    }
    uint32 baseVertex = 0;
    if (!Upload2D(grid.data(), kVertexCount, &baseVertex)) {
        return;
    }
    const rhi::Texture none[rhi::kSceneStages] {};
    mDevice->SetTextures(0, rhi::kSceneStages, none);
    if (!UsePass(capture.mTarget)) {
        return;
    }
    rhi::Viewport viewport;
    viewport.mWidth  = size;
    viewport.mHeight = size;
    mDevice->SetViewport(viewport);
    mDevice->SetPipeline(GetCapturePipeline(fromLight));
    mDevice->SetConstantBuffer(rhi::kStagePixel, 0, mConstantsCapture, 0, 0);
    mDevice->SetTextures(0, 1, &sceneColor);
    ++rhi::gFrameCounters.mDraws2D;
    mDevice->Draw(kVertexCount, baseVertex);
    mDevice->SetTextures(0, 1, none);
    ClosePass();
    if (capture.mMipmapped) {
        mDevice->GenerateMips(capture.mTexture);
    }
}

void FrameRenderer::FlushQueues() {
    gScene3D.FlushBatch();
    if (gCanvas.HasPending()) {
        gCanvas.Flush();
    }
}

bool FrameRenderer::MapFrame(rhi::MappedData* mapped) {
    gScene3D.FlushBatch();
    gCanvas.Flush();
    if (!mSceneTexture.IsValid()) {
        return false;
    }
    if (InScaledScene() && !mSceneTargetFresh) {
        DebugLog("FrameRenderer: frame read before the scene was stretched into it");
        StretchScene();
    }
    ClosePass();
    return mDevice->MapReadback(mSceneTexture, mapped);
}

void FrameRenderer::UnmapFrame() {
    mDevice->UnmapReadback(mSceneTexture);
}

#ifdef KING_TEST_HARNESS
bool FrameRenderer::BeginFrameOverlay() {
    if (mPhase == FramePhase::Scene) {
        EndScene();
    }
    if (!mSceneTexture.IsValid()) {
        return false;
    }
    return UsePass(IsSceneScaled() ? mFullFrameTarget : mSceneTarget);
}

bool FrameRenderer::MapOutputFrame(OutputFrame* frame) {
    *frame         = {};
    frame->mWidth  = mWidth;
    frame->mHeight = mHeight;
    rhi::MappedData mapped;
    if (!mDevice || !MapFrame(&mapped)) {
        return false;
    }
    frame->mData  = static_cast<const uint8*>(mapped.mData);
    frame->mPitch = mapped.mPitch;
    return true;
}
#endif

void FrameRenderer::DrawToWindow(bool sharp) {
    if (mPhase == FramePhase::Scene) {
        EndScene();
    }
    const rhi::Texture none;
    mDevice->SetTextures(0, 1, &none);
    if (!UsePass(mDevice->GetWindowTarget())) {
        return;
    }
    const float black[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    mDevice->ClearColor(black);
    if (!mSceneTexture.IsValid()) {
        return;
    }
    rhi::Viewport viewport;
    viewport.mX      = static_cast<float>(gFrameViewX);
    viewport.mY      = static_cast<float>(gFrameViewY);
    viewport.mWidth  = static_cast<float>(gFrameViewWidth);
    viewport.mHeight = static_cast<float>(gFrameViewHeight);
    mDevice->SetViewport(viewport);
    DrawFullscreen(mSceneTexture, mSamplerLinear, sharp);
    mDevice->SetTextures(0, 1, &none);
}

bool FrameRenderer::ClearWindow() {
    if (!UsePass(mDevice->GetWindowTarget())) {
        return false;
    }
    const float black[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    mDevice->ClearColor(black);
    ClosePass();
    return true;
}

void FrameRenderer::BeginView(FrameView view, const Rect* area) {
    gScene3D.FlushBatch();
    if (view == FrameView::MirrorTop) {
        // Очередь 2D строит вершины в координатах цели своего вида. Цель начинается
        // в углу кадра: вьюпорт и вершины те же, что при рисовании прямо в кадр, и
        // растеризация совпадает до бита (сдвиг начала координат меняет округления)
        gCanvas.Flush();
        PrepareMirrorTarget(static_cast<uint32>(area->right), static_cast<uint32>(area->bottom));
        mMirrorTargetFresh = true;
    }
    if (view == FrameView::Main) {
        gDeferredRenderer.BeginView();
    }
    mView = view;
    ++mViewSerial;
}

void FrameRenderer::BeginOffscreenView(rhi::RenderTarget target, uint32 width, uint32 height) {
    OffscreenView view;
    view.mTarget = target;
    view.mWidth  = width;
    view.mHeight = height;
    view.mFill   = true;
    BeginOffscreenView(view);
}

void FrameRenderer::BeginOffscreenView(const OffscreenView& view) {
    assert(!InOffscreenView());
    // SaveState выключает фазу G-буфера, а очередь 2D этой фазы ждёт приведения
    const bool gbufferPhase = InGBufferPhase();
    gScene3D.SaveState();
    if (!gbufferPhase) {
        gCanvas.Flush();
    }
    const Rect whole = {0, 0, static_cast<int32>(view.mWidth), static_cast<int32>(view.mHeight)};
    const Rect& area = view.mRegion;
    const bool part  = area.right > area.left && area.bottom > area.top && (area.left > 0 || area.top > 0 || area.right < whole.right || area.bottom < whole.bottom);
    mOffscreenTarget = view.mTarget;
    mOffscreenRegion = part ? area : whole;
    mOffscreenFill   = view.mFill;
    mOffscreenDraws  = rhi::gFrameCounters.mDraws3D;
    if (view.mClear == OffscreenView::Clear::Region && part) {
        rhi::Viewport viewport;
        viewport.mX        = static_cast<float>(area.left);
        viewport.mY        = static_cast<float>(area.top);
        viewport.mWidth    = static_cast<float>(area.right - area.left);
        viewport.mHeight   = static_cast<float>(area.bottom - area.top);
        viewport.mMinDepth = 1.0f;
        viewport.mMaxDepth = 1.0f;
        FillDepth(viewport);
        return;
    }
    if (!UsePass(view.mTarget)) {
        return;
    }
    if (view.mClear == OffscreenView::Clear::All) {
        const float black[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        mDevice->ClearColor(black);
    }
    if (view.mClear != OffscreenView::Clear::None) {
        mDevice->ClearDepth(1.0f);
    }
}

void FrameRenderer::ClearOffscreenDepth(float z) {
    if (!InOffscreenView()) {
        return;
    }
    gScene3D.FlushBatch();
    if (UsePass(mOffscreenTarget)) {
        mDevice->ClearDepth(z);
    }
}

void FrameRenderer::EndOffscreenView() {
    if (!InOffscreenView()) {
        return;
    }
    gScene3D.FlushBatch();
    ClosePass();
    mGlassCaptureDraws += rhi::gFrameCounters.mDraws3D - mOffscreenDraws;
    mOffscreenTarget = {};
    gScene3D.RestoreSavedState();
}

void FrameRenderer::DrawImage(rhi::Texture texture, const Rect& rect) {
    gScene3D.FlushBatch();
    gCanvas.Flush();
    const rhi::Texture none;
    mDevice->SetTextures(0, 1, &none);
    if (!UsePass(CurrentTarget())) {
        return;
    }
    rhi::Viewport viewport;
    viewport.mX      = static_cast<float>(rect.left);
    viewport.mY      = static_cast<float>(rect.top);
    viewport.mWidth  = static_cast<float>(rect.right - rect.left);
    viewport.mHeight = static_cast<float>(rect.bottom - rect.top);
    mDevice->SetViewport(viewport);
    DrawFullscreen(texture, mSamplerLinear);
    mDevice->SetTextures(0, 1, &none);
}

void FrameRenderer::BeginLitScene() {
    if (!mDeferredLighting || mPhase != FramePhase::Scene || mView != FrameView::Main || gScene3D.GetDeferredPhase() != scene3d::DeferredPhase::Off || !mSceneTexture.IsValid()) {
        return;
    }
    gScene3D.FlushBatch();
    gCanvas.Flush();
    if (!gDeferredRenderer.PrepareTargets(SceneWidth(), SceneHeight())) {
        return;
    }
    // Первое открытие цели сцены за кадр её очищает: фона могло и не быть
    if (!UsePass(mSceneTarget) || !UsePass(gDeferredRenderer.GetGBufferTarget())) {
        return;
    }
    SetSceneViewport();
    gDeferredRenderer.DrawImport(SceneColor());
    mDevice->ClearDepth(1.0f);
    gScene3D.ResetViewBase();
    gScene3D.SetDeferredPhase(scene3d::DeferredPhase::GBuffer);
    gScene3D.SetWetReflections(gReflectionSettings.WetActive() && gEnvProbe.IsReady());
    gScene3D.SetWaterReflections(gReflectionSettings.WaterActive() && gEnvProbe.IsReady());
    gPuddles.Update();
    gScene3D.SetPuddles(gReflectionSettings.PuddlesActive() && gEnvProbe.IsReady());
    gDeferredRenderer.BeginWaterReflections();
}

// Копия для отражений по экрану и резкий проход SSR шероховатых - между светом и
// отражениями, копия для стекла кабины - до отложенного прозрачного
void FrameRenderer::FinishLitScene() {
    gScene3D.FlushBatch();
    if (UsePass(gDeferredRenderer.GetLightTarget())) {
        SetSceneViewport();
        gDeferredRenderer.DrawLighting(static_cast<float>(SceneWidth()) / static_cast<float>(mWidth), static_cast<float>(SceneHeight()) / static_cast<float>(mHeight));
        if (gDeferredRenderer.PrepareScreenReflections() && UsePass(gDeferredRenderer.GetScreenReflectionTarget())) {
            SetSceneViewport();
            const bool drawn = gDeferredRenderer.DrawScreenReflectionSource();
            ClosePass();
            if (drawn) {
                gDeferredRenderer.FinishScreenReflectionSource();
                if (gDeferredRenderer.PrepareScreenReflectionTrace() && UsePass(gDeferredRenderer.GetScreenReflectionTraceTarget())) {
                    const bool traced = gDeferredRenderer.DrawScreenReflectionTrace();
                    ClosePass();
                    if (traced) {
                        gDeferredRenderer.FinishScreenReflectionTrace();
                    }
                }
            }
        }
        if (UsePass(gDeferredRenderer.GetLightTarget())) {
            SetSceneViewport();
            gDeferredRenderer.DrawReflections();
        }
        mLitSceneDrawn = true;
    }
    if (mView == FrameView::Main && mGlassCapturePending && mCaptureLightProgram.IsValid()) {
        mGlassCapturePending = false;
        CaptureGlass(mGlassCapture, true);
    }
    gScene3D.SetDeferredPhase(scene3d::DeferredPhase::Late);
    gDeferredRenderer.BindLateShadows(true);
    gScene3D.ReplayLate();
    gDeferredRenderer.BindLateShadows(false);
    gDeferredRenderer.UnbindWaterReflections();
    gScene3D.SetDeferredPhase(scene3d::DeferredPhase::Off);
    if (UsePass(mSceneTarget)) {
        SetSceneViewport();
        gDeferredRenderer.DrawResolve();
    }
    gCanvas.Flush();
}

void FrameRenderer::SetSceneViewport() {
    rhi::Viewport viewport;
    viewport.mWidth  = static_cast<float>(SceneWidth());
    viewport.mHeight = static_cast<float>(SceneHeight());
    mDevice->SetViewport(viewport);
}

void FrameRenderer::EndView() {
    gScene3D.FlushBatch();
    if (InMirrorTarget()) {
        gCanvas.Flush();
        DiscardDepth(mMirrorTarget);
    }
    if (mView == FrameView::Main && InGBufferPhase()) {
        FinishLitScene();
    }
    if (mView == FrameView::Main && mGlassCapturePending) {
        mGlassCapturePending = false;
        // Отложенное прозрачное главного вида рисуется после заявки
        if (rhi::gFrameCounters.mDraws3D != mGlassCaptureDraws && !mDeferredLighting) {
            DebugLog("FrameRenderer: 3D drawn between the glass capture request and the end of the main view");
        }
        gCanvas.Flush();
        CaptureGlass(mGlassCapture, false);
    }
    mView = FrameView::Main;
    ++mViewSerial;
}

void FrameRenderer::RequestGlassCapture(const GlassCapture& request) {
    gScene3D.FlushBatch();
    mGlassCapture        = request;
    mGlassCapturePending = true;
    mGlassCaptureDraws   = rhi::gFrameCounters.mDraws3D;
}

void FrameRenderer::EndScene() {
    if (InGBufferPhase()) {
        FinishLitScene();
    }
    gScene3D.FlushBatch();
    if (mPhase == FramePhase::Scene) {
        gCanvas.Flush();
        DrawGBufferView();
        if (IsSceneScaled()) {
            DiscardDepth(mSceneTarget);
            if (!mSceneTargetFresh) {
                StretchScene();
            }
        }
    }
    mPhase = FramePhase::Overlay;
}

void FrameRenderer::DrawGBufferView() {
    if (!mLitSceneDrawn || gGBufferViewMask == 0 || !UsePass(mSceneTarget)) {
        return;
    }
    SetSceneViewport();
    if (gDeferredRenderer.DrawDebugView(DeferredRenderer::LayoutDebugView(gGBufferViewMask))) {
        mGBufferViewDrawn = gGBufferViewMask;
    }
}

void FrameRenderer::FinishFrame() {
    gScene3D.FlushBatch();
    gCanvas.Flush();
    if (mPhase == FramePhase::Scene) {
        EndScene();
    }
    // Следующий кадр открывает сцену очисткой глубины
    DiscardDepth(mSceneTarget);
}

void FrameRenderer::DiscardDepth(rhi::RenderTarget target) {
    if (mPassOpen && mPassTarget == target) {
        mDevice->SetPassStore(rhi::StoreAction::Keep, rhi::StoreAction::Discard);
    }
}

void FrameRenderer::EndFrame() {
    mPhase                = FramePhase::Idle;
    mSceneTargetFresh     = true;
    mFullFrameTargetFresh = true;
    mFrameComplete        = false;
    mLitSceneDrawn        = false;
    mGBufferViewDrawn     = 0;
    mView                 = FrameView::Main;
    ++mViewSerial;
}

// Проход по цели; открытый по другой цели закрывается. Содержимое цели
// сохраняется между проходами, кроме первого за кадр открытия целей сцены: оно
// очищает цвет чёрным, а глубину - запрошенным значением. Недорисованное тогда
// видно одинаково на всех API, и прошлый кадр не грузится в тайловую память.
// false - цели нет
bool FrameRenderer::UsePass(rhi::RenderTarget target, const float* fillColor) {
    assert(gCanvas.IsFlushing() || !gCanvas.HasPending() || InGBufferPhase() || InOffscreenView());
    assert(gScene3D.IsFlushingBatch() || !gScene3D.HasBatch());
    if (mPassOpen && mPassTarget == target) {
        return true;
    }
    ClosePass();
    if (!target.IsValid()) {
        return false;
    }
    rhi::PassActions actions;
    bool* const fresh = FreshFlag(target);
    if (fresh && *fresh) {
        *fresh             = false;
        actions.mColorLoad = rhi::LoadAction::Clear;
        if (fillColor) {
            for (uint32 i = 0; i < 4; ++i) {
                actions.mClearColor[i] = fillColor[i];
            }
        } else if (target == mFullFrameTarget && mPhase == FramePhase::Scene) {
            // Кадр целиком перезапишет растяжение сцены
            actions.mColorLoad = rhi::LoadAction::DontCare;
        } else {
#ifdef KING_TEST_HARNESS
            harness::OnFreshTargetClear(actions.mClearColor);
#endif
        }
        if (target == mSceneTarget) {
            actions.mDepthLoad  = rhi::LoadAction::Clear;
            actions.mClearDepth = mDepthClearPending ? mDepthClearValue : 1.0f;
            mDepthClearPending  = false;
        } else if (target == mMirrorTarget) {
            actions.mDepthLoad = rhi::LoadAction::Clear;
        }
    }
    mDevice->BeginPass(target, actions);
    mPassOpen   = true;
    mPassTarget = target;
    return true;
}

bool* FrameRenderer::FreshFlag(rhi::RenderTarget target) {
    if (target == mSceneTarget) {
        return &mSceneTargetFresh;
    }
    if (target == mFullFrameTarget) {
        return &mFullFrameTargetFresh;
    }
    if (target == mMirrorTarget) {
        return &mMirrorTargetFresh;
    }
    return nullptr;
}

bool FrameRenderer::IsFresh(rhi::RenderTarget target) {
    const bool* const fresh = target.IsValid() ? FreshFlag(target) : nullptr;
    return fresh && *fresh;
}

void FrameRenderer::ClosePass() {
    if (mPassOpen) {
        mDevice->EndPass();
        mPassOpen   = false;
        mPassTarget = {};
    }
}

void FrameRenderer::DestroyTarget(rhi::RenderTarget* target) {
    if (mPassOpen && mPassTarget == *target) {
        ClosePass();
    }
    // Цель стекла уничтожается вместе с текстурой поверхности: заявка на неё снимается
    if (mGlassCapturePending && target->IsValid() && mGlassCapture.mTarget == *target) {
        mGlassCapturePending = false;
    }
    mDevice->DestroyRenderTarget(*target);
    *target = {};
}

void FrameRenderer::PrepareMirrorTarget(uint32 width, uint32 height) {
    if (mMirrorTarget.IsValid() && mMirrorWidth == width && mMirrorHeight == height) {
        return;
    }
    ReleaseMirrorTarget();
    if (!mDevice || width == 0 || height == 0) {
        return;
    }
    rhi::TextureDesc desc;
    desc.mWidth   = width;
    desc.mHeight  = height;
    desc.mFormat  = rhi::Format::BGRA8;
    desc.mFlags   = rhi::kTextureSampled | rhi::kTextureRenderTarget;
    mMirrorColor  = mDevice->CreateTexture(desc);
    desc.mFormat  = rhi::Format::D24S8;
    desc.mFlags   = rhi::kTextureDepth;
    mMirrorDepth  = mDevice->CreateTexture(desc);
    mMirrorWidth  = width;
    mMirrorHeight = height;
    rhi::RenderTargetDesc target;
    target.mColor[0] = mMirrorColor;
    target.mDepth    = mMirrorDepth;
    mMirrorTarget    = mDevice->CreateRenderTarget(target);
}

void FrameRenderer::ReleaseMirrorTarget() {
    if (mDevice) {
        DestroyTarget(&mMirrorTarget);
        mDevice->DestroyTexture(mMirrorColor);
        mDevice->DestroyTexture(mMirrorDepth);
    }
    mMirrorTarget = {};
    mMirrorColor  = {};
    mMirrorDepth  = {};
    mMirrorWidth  = 0;
    mMirrorHeight = 0;
}

void FrameRenderer::StretchScene() {
    const rhi::Texture none;
    mDevice->SetTextures(0, 1, &none);
    if (!UsePass(mFullFrameTarget)) {
        return;
    }
    rhi::Viewport viewport;
    viewport.mWidth  = static_cast<float>(mWidth);
    viewport.mHeight = static_cast<float>(mHeight);
    mDevice->SetViewport(viewport);
    DrawFullscreen(mScene3D, mSamplerLinear);
    mDevice->SetTextures(0, 1, &none);
    ++rhi::gFrameCounters.mSceneStretches;
}

// Вершина из координат в пикселях кадра
CanvasVertex FrameRenderer::MakeVertex(float px, float py) const {
    CanvasVertex out;
    out.mX = px / static_cast<float>(mWidth) * 2.0f - 1.0f;
    out.mY = 1.0f - py / static_cast<float>(mHeight) * 2.0f;
    return out;
}

void FrameRenderer::MakeQuad(CanvasVertex* out, float left, float top, float right, float bottom) const {
    out[0] = MakeVertex(left, top);
    out[1] = MakeVertex(right, top);
    out[2] = MakeVertex(left, bottom);
    out[3] = MakeVertex(right, top);
    out[4] = MakeVertex(right, bottom);
    out[5] = MakeVertex(left, bottom);
}

bool FrameRenderer::Upload2D(const CanvasVertex* vertices, uint32 count, uint32* baseVertex) {
    if (!mSceneTexture.IsValid() || count == 0 || count > kMaxVertices2D) {
        return false;
    }
    if (mVertexOffset2D + count > mVertexCapacity2D) {
        mVertexOffset2D = 0;
    }
    void* const data = mDevice->MapBuffer(mVertexBuffer2D, mVertexOffset2D * sizeof(CanvasVertex), count * sizeof(CanvasVertex), mVertexOffset2D == 0 ? rhi::MapMode::Discard : rhi::MapMode::NoOverwrite);
    if (!data) {
        return false;
    }
    *baseVertex = mVertexOffset2D;
    memcpy(data, vertices, count * sizeof(CanvasVertex));
    mVertexOffset2D += count;
    mDevice->UnmapBuffer(mVertexBuffer2D);
    mDevice->SetVertexBuffer(mVertexBuffer2D, sizeof(CanvasVertex));
    return true;
}

// Глубина в прямоугольнике кадра: прямоугольник рисуется без записи цвета,
// значение глубины задаёт область вывода
void FrameRenderer::ClearDepthRect(const Rect& rect, float z, rhi::RenderTarget target) {
    const int32 left   = rect.left < 0 ? 0 : rect.left;
    const int32 top    = rect.top < 0 ? 0 : rect.top;
    const int32 right  = rect.right > static_cast<int32>(mWidth) ? static_cast<int32>(mWidth) : rect.right;
    const int32 bottom = rect.bottom > static_cast<int32>(mHeight) ? static_cast<int32>(mHeight) : rect.bottom;
    if (right <= left || bottom <= top) {
        return;
    }
    CanvasVertex quad[6];
    MakeQuad(quad, 0.0f, 0.0f, static_cast<float>(mWidth), static_cast<float>(mHeight));
    uint32 baseVertex = 0;
    if (!Upload2D(quad, 6, &baseVertex)) {
        return;
    }
    const rhi::Texture none;
    mDevice->SetTextures(0, 1, &none);
    if (!UsePass(target)) {
        return;
    }
    const float scaleX = IsSceneScaled() ? static_cast<float>(mScene3DWidth) / static_cast<float>(mWidth) : 1.0f;
    const float scaleY = IsSceneScaled() ? static_cast<float>(mScene3DHeight) / static_cast<float>(mHeight) : 1.0f;
    rhi::Viewport viewport;
    viewport.mX        = static_cast<float>(left) * scaleX;
    viewport.mY        = static_cast<float>(top) * scaleY;
    viewport.mWidth    = static_cast<float>(right - left) * scaleX;
    viewport.mHeight   = static_cast<float>(bottom - top) * scaleY;
    viewport.mMinDepth = z;
    viewport.mMaxDepth = z;
    mDevice->SetViewport(viewport);
    mDevice->SetPipeline(GetDepthClearPipeline());
    ++rhi::gFrameCounters.mDraws2D;
    mDevice->Draw(6, baseVertex);
}

void FrameRenderer::FillDepth(const rhi::Viewport& viewport) {
    CanvasVertex quad[6];
    MakeQuad(quad, 0.0f, 0.0f, static_cast<float>(mWidth), static_cast<float>(mHeight));
    uint32 baseVertex = 0;
    if (!Upload2D(quad, 6, &baseVertex)) {
        return;
    }
    const rhi::Texture none;
    mDevice->SetTextures(0, 1, &none);
    if (!UsePass(mOffscreenTarget)) {
        return;
    }
    mDevice->SetViewport(viewport);
    mDevice->SetPipeline(GetDepthClearPipeline());
    ++rhi::gFrameCounters.mDraws2D;
    mDevice->Draw(6, baseVertex);
}

void FrameRenderer::DrawFullscreen(rhi::Texture texture, rhi::Sampler sampler, bool sharp) {
    mDevice->SetPipeline(GetFramePipeline(sharp));
    mDevice->SetTextures(0, 1, &texture);
    mDevice->SetSamplers(0, 1, &sampler);
    ++rhi::gFrameCounters.mDraws2D;
    mDevice->Draw(3, 0);
}

// Глубина пишется без записи цвета; значение глубины задаёт вьюпорт
rhi::Pipeline FrameRenderer::GetDepthClearPipeline() {
    if (!mDepthClearPipeline.IsValid()) {
        rhi::PipelineDesc desc;
        desc.mProgram          = mColorProgram;
        desc.mLayout           = mLayout2D;
        desc.mBlend.mWriteMask = 0;
        desc.mDepth.mTest      = true;
        desc.mDepth.mWrite     = true;
        desc.mDepth.mFunc      = rhi::CompareFunc::Always;
        mDepthClearPipeline    = mDevice->CreatePipeline(desc);
    }
    return mDepthClearPipeline;
}

rhi::Pipeline FrameRenderer::GetCapturePipeline(bool fromLight) {
    rhi::Pipeline& pipeline = fromLight ? mCaptureLightPipeline : mCapturePipeline;
    if (!pipeline.IsValid()) {
        rhi::PipelineDesc desc;
        desc.mProgram          = fromLight ? mCaptureLightProgram : mCaptureProgram;
        desc.mLayout           = mLayout2D;
        desc.mBlend.mWriteMask = rhi::kWriteRgb;
        pipeline               = mDevice->CreatePipeline(desc);
    }
    return pipeline;
}

rhi::Pipeline FrameRenderer::GetFramePipeline(bool sharp) {
    rhi::Pipeline& pipeline = sharp ? mFrameSharpPipeline : mFramePipeline;
    if (!pipeline.IsValid()) {
        rhi::PipelineDesc desc;
        desc.mProgram = sharp ? mFrameSharpProgram : mFrameProgram;
        pipeline      = mDevice->CreatePipeline(desc);
    }
    return pipeline;
}
