#include "graphics/GraphicsDevice.h"

#include "core/DisplaySettings.h"
#include "core/Log.h"
#include "debug/DebugUi.h"
#include "graphics/DisplayState.h"
#include "graphics/FrameProfiler.h"
#include "graphics/GfxSurface.h"
#include "graphics/SurfaceStore.h"
#include "graphics/canvas/Canvas.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/HeadlightSettings.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/frame/ShadowMaps.h"
#include "graphics/frame/ViewRecorder.h"
#include "graphics/rhi/RhiSelfTest.h"
#include "graphics/scene3d/Scene3D.h"
#include "platform/Platform.h"
#include "platform/Window.h"

#include <cstdio>
#include <cstring>
#include <vector>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace {

// Кадр BGRX сверху вниз; false - кадра нет
bool ReadFrame(uint32 width, uint32 height, std::vector<uint8>& image) {
    if (width == 0 || height == 0) {
        return false;
    }
    image.resize(static_cast<size_t>(width) * height * 4);
    rhi::MappedData mapped;
    if (!gFrameRenderer.MapFrame(&mapped)) {
        return false;
    }
    for (uint32 y = 0; y < height; ++y) {
        memcpy(image.data() + static_cast<size_t>(y) * width * 4, static_cast<const uint8*>(mapped.mData) + static_cast<size_t>(y) * mapped.mPitch, static_cast<size_t>(width) * 4);
    }
    gFrameRenderer.UnmapFrame();
    return true;
}

} // namespace

GraphicsDevice gGraphicsDevice;

// --- кадр ---

void GraphicsDevice::PresentFrame() {
    gSceneResources.EndFrame();
    if (!gDisplayState || !mDevice) {
        return;
    }
    gFrameRenderer.FinishFrame();
    assert(!gScene3D.HasBatch());
    gSurfaces.ReleaseDeferred();
    gSceneResources.ReleaseDeferred();
    bool uiDrawn = false;
#ifdef KING_TEST_HARNESS
    if (harness::DrawsUiInFrame() && gFrameRenderer.BeginFrameOverlay()) {
        DebugUiRender();
        mDevice->InvalidateState();
        gFrameRenderer.ClosePass();
        uiDrawn = true;
    }
    harness::OnPresent();
#endif
    const uint64 start = rhi::gFrameTiming ? platform::PerfCounter() : 0;
    if (PrepareBackBuffer()) {
        // Палитровый кадр меню - пиксельная графика, увеличенный пиксель держит край
        gFrameRenderer.DrawToWindow(mFrame.mBytesPerPixel == 1);
    }
    // Слой отладки рисует в открытый проход окна
    if (!uiDrawn) {
        DebugUiRender();
    }
    mDevice->InvalidateState();
    gFrameRenderer.ClosePass();
    mDevice->Present(mPresentVsync && gDisplaySettings.vsync);
    gFrameRenderer.EndFrame();
    RevealWindow();
    gFrameProfiler.EndFrame(start != 0 ? platform::PerfCounter() - start : 0);
}

void GraphicsDevice::MarkFrameComplete() {
    gFrameRenderer.MarkComplete();
}

bool GraphicsDevice::LockFrame(SurfaceLock* lock, FrameAccess access) {
    rhi::DeviceTimeScope timeScope;
    if (!gDisplayState || mFrame.mPixels.empty()) {
        *lock = {};
        return false;
    }
    if (access == FrameAccess::Read) {
        ReadSceneToFrame();
    } else {
        mFrameWritePending = true;
    }
    lock->mData          = mFrame.mPixels.data();
    lock->mPitch         = static_cast<int32>(mFrame.mWidth * mFrame.mBytesPerPixel);
    lock->mWidth         = mFrame.mWidth;
    lock->mHeight        = mFrame.mHeight;
    lock->mBytesPerPixel = mFrame.mBytesPerPixel;
    return true;
}

void GraphicsDevice::UnlockFrame() {
    rhi::DeviceTimeScope timeScope;
    if (mFrameWritePending) {
        mFrameWritePending = false;
        DrawFrameToScene();
    }
}

void GraphicsDevice::SetPaletteColors(const RGB* colors, uint32 count) {
    for (uint32 i = 0; i < count && i < 256; ++i) {
        mPalette[i] = 0xFF000000u | (static_cast<uint32>(colors[i].r) << 16) | (static_cast<uint32>(colors[i].g) << 8) | colors[i].b;
    }
}

bool GraphicsDevice::WritePhotoPng(FILE* file) {
    rhi::DeviceTimeScope timeScope;
    const uint32 width  = mFrame.mWidth;
    const uint32 height = mFrame.mHeight;
    std::vector<uint8> image;
    if (!file || !ReadFrame(width, height, image)) {
        return false;
    }
    std::vector<uint8> png;
    if (!platform::EncodePngBgrx(image.data(), width, height, width * 4, png)) {
        return false;
    }
    return fwrite(png.data(), 1, png.size(), file) == png.size();
}

// --- видеорежим ---

void GraphicsDevice::ActivateDisplay(int flags) {
    gFrameRenderer.FlushQueues();
    if (!CreateDevice()) {
        LogError("Render device was not created");
    }
    if (flags & GfxSurface::kFullScreen) {
        if (!mWindowModeChosen) {
            mWindowModeChosen = true;
            mWindowed         = gDisplaySettings.windowed;
        }
        ApplyWindowMode();
    }
    gSurfaceIs565 = 1;
    // Смены видеорежима нет, поэтому оконного состояния 1 с палитрой GDI тоже нет
    gDisplayState = kDisplayDevice;
    mActiveFlags  = flags;
    ResizeFrame();
}

void GraphicsDevice::ChangeDisplayMode(uint32 width, uint32 height, int depth, int flags) {
    const int newDepth = (depth == -1) ? gDisplayDepthMode : depth;
    gDepthMode         = newDepth;
    gDisplayDepthMode  = newDepth;
    gDHeight           = height;
    gDWidth            = width;
    if ((mActiveFlags ^ flags) & GfxSurface::kFullScreen) {
        ActivateDisplay(flags);
        return;
    }
    ResizeFrame();
}

bool GraphicsDevice::ToggleFullscreen() {
    if (!gDisplayState || !(mActiveFlags & GfxSurface::kFullScreen)) {
        return false;
    }
    mWindowed = !mWindowed;
    ApplyWindowMode();
    return true;
}

void GraphicsDevice::ApplyWindowSettings(bool windowed) {
    mWindowModeChosen = true;
    mWindowed         = windowed;
    if (gDisplayState && (mActiveFlags & GfxSurface::kFullScreen)) {
        ApplyWindowMode();
    }
}

void GraphicsDevice::Shutdown() {
    DebugUiShutdown();
    gDisplayState = kDisplayOff;
    if (!mDevice) {
        return;
    }
    gCanvas.Shutdown();
    gViewRecorder.Shutdown();
    gScene3D.Shutdown();
    gSceneResources.Shutdown();
    gFrameRenderer.ClosePass();
    gSurfaces.Shutdown();
    gFrameRenderer.Shutdown();
    mDevice->DestroyTexture(mFrameTexture);
    mFrameTexture = {};
    mDevice->Shutdown();
    delete mDevice;
    mDevice = nullptr;
}

// --- внутреннее ---

bool GraphicsDevice::CreateDevice() {
    if (mDevice) {
        return true;
    }
    rhi::WindowHandles window;
    window.mNative      = ghWnd;
    window.mSdl         = platform::MainWindowSdlWindow();
    rhi::Device* device = rhi::CreateDevice(gDisplaySettings.activeRenderApi);
    if (device && !device->Init(window)) {
        delete device;
        device = nullptr;
    }
#ifdef _WIN32
    if (!device && gDisplaySettings.activeRenderApi != rhi::Backend::D3D11) {
        DebugLog("OpenGL is unavailable, falling back to Direct3D 11");
        device = rhi::CreateDevice(rhi::Backend::D3D11);
        if (device && !device->Init(window)) {
            delete device;
            device = nullptr;
        }
    }
#endif
    if (!device) {
        return false;
    }
    mDevice = device;
    if (rhi::gRunSelfTest) {
        rhi::RunSelfTest(*mDevice);
    }
    const bool deferred = gDisplaySettings.activeLighting == DisplaySettings::Lighting::Deferred && mDevice->GetBackend() != rhi::Backend::OpenGLES;
    if (deferred) {
        DebugLog("Lighting: deferred, exposure %.2f, glow gain %.2f, lamps %s, offscreen lamps %s, headlights %s gain %.2f, game textures %s", gDeferredExposure, gDeferredGlowGain, gDeferredGlobalLamps ? "global" : "subtree", gDeferredOffscreenLamps ? "on" : "off", gDeferredHeadlightCones ? "cones" : "trick", gHeadlightSettings.gain, mDevice->SupportsSrgbViews() ? "with sRGB views" : "sampled without sRGB views");
        const ShadowSettings& s = gShadowSettings;
        const ShadowPreset& sp  = s.Active();
        DebugLog("Shadows: %s, player headlights %s, remote %s, atlas %u, spot shadows %u, bias %d slope %.2f normal %.2f, pcf %s x %.2f, disk %u, kernel normal bias %s, near %.2f, spot near %.2f", gShadowUserSettings.enabled ? "on" : "off", s.playerHeadlights ? "on" : "off", sp.remoteShadows ? "on" : "off", sp.atlasSize, sp.spotShadows, s.depthBias, s.slopeBias, s.normalBias, ShadowSettings::FilterName(sp.filter), sp.pcfRadius, sp.diskSamples, s.kernelNormalBias ? "on" : "off", s.nearPlane, s.spotNearPlane);
        DebugLog("Shadows: cascades %u x %u, distance %.0f m%s, lambda %.2f, %s, bias %d slope %.2f normal %.2f, pcf %s x %.2f%s, moon %s pcf %s x %.2f, terrain %s, update %s, center %s", sp.cascadeCount, sp.cascadeSize, sp.cascadeDistance, s.cascadeFogLimit ? " (fog limited)" : "", sp.cascadeLambda, sp.cascadeManualSplits ? "manual splits" : "auto splits", s.cascadeDepthBias, s.cascadeSlopeBias, s.cascadeNormalBias, ShadowSettings::FilterName(sp.cascadeFilter), sp.cascadePcfRadius, s.cascadeKernelMeters ? " (kernel in meters)" : "", s.moonShadows ? "on" : "off", ShadowSettings::FilterName(sp.moonFilter), sp.moonPcfRadius, s.terrainShadows ? "on" : "off", sp.cascadeStagger ? "staggered" : "every frame", s.cascadeCenter == ShadowSettings::CascadeCenter::Player ? "player" : "camera");
        DebugLog("Shadows: two-sided %s, trees of main view %s, blob shadows %s (vehicle alpha %.2f), water sky shadow %.2f", s.twoSided ? "on" : "off", s.treesMainView ? "on" : "off", ShadowSettings::BlobShadowsName(s.blobShadows), s.blobVehicleAlpha, s.waterSkyShadow);
        const ReflectionSettings& r = gReflectionSettings;
        const ReflectionPreset& rp  = r.Active();
        DebugLog("Reflections: %s, probe %u x %.2f face/frame, far %.0f m, detail %d%%, traverse %s, sea %s, grass %s, trees %s, own vehicle %s, proxy %s %.0f m (height %.0f m), far layer from %.0f m", gReflectionUserSettings.enabled ? "on" : "off", rp.probeSize, rp.probeFaces, rp.probeFar, rp.probeDetail, ReflectionSettings::TraverseName(r.traverse), r.probeSea ? "on" : "off", rp.probeGrass ? "on" : "off", rp.probeTrees ? "on" : "off", r.probeSelf ? "on" : "off", ReflectionSettings::ProxyName(r.proxy), r.proxySize, r.proxyHeight, r.farStart);
        DebugLog("Reflections: paint %s f0 %.3f roughness %.3f, wet road %s gain %.2f f0 %.3f power %.0f specular gain %.2f", gReflectionUserSettings.paint ? "on" : "off", r.paintF0, r.paintRoughness, r.wet ? "on" : "off", r.wetGain, r.wetF0, r.wetPower, r.wetSpecGain);
        DebugLog("Reflections: puddles %s amount %.2f scale %.1f m darken %.2f ripple %.2f dry %.0f s, wet roughness %.2f stretch %.1f", r.puddles ? "on" : "off", r.puddleAmount, r.puddleScale, r.puddleDarken, r.puddleRipple, r.puddleDry, r.wetRoughness, r.wetStretch);
        DebugLog("Reflections: prefilter %s (%u samples), water %s bump %.1f fresnel %.2f f0 %.3f power %.0f", rp.prefilter ? "on" : "off", rp.filterSamples, r.water ? "on" : "off", r.waterBump, r.waterFresnel, r.waterF0, r.waterPower);
        DebugLog("Reflections: ssr %s, %u steps, thickness %.2f m, distance %.0f m, roughness %.2f, edge %.2f, blur %.2f max %.0f px, %s trace, paint %s, water %s", gReflectionUserSettings.ssr ? "on" : "off", rp.ssrSteps, r.ssrThickness, rp.ssrMaxDistance, r.ssrRoughness, r.ssrEdge, r.ssrBlur, rp.ssrBlurMax, rp.ssrHalfRes ? "half-res" : "full-res", r.ssrPaint ? "on" : "off", rp.ssrWater ? "on" : "off");
        DebugLog("Reflections: probe lights %s, lamps %s, gain %.1f, size %.2f m, max %u per face", rp.probeLights ? "on" : "off", rp.probeLamps ? "on" : "off", r.probeLightGain, r.probeLightSize, rp.probeLightMax);
    }
    gSurfaces.Init(mDevice, mPalette);
    gSurfaces.SetSrgbViews(deferred && mDevice->SupportsSrgbViews());
    gFrameRenderer.SetDeferredLighting(deferred);
    rhi::gFrameCountersThread.store(platform::CurrentThreadId(), std::memory_order_relaxed);
    DebugUiInit(window.mSdl, *mDevice);
    // SDL собирает список режимов монитора при первом запросе (на Windows - сотни мс)
    // и кэширует до конца работы видеоподсистемы: первое открытие окна настроек
    // графики иначе подвисает
    for (const platform::MonitorInfo& monitor : platform::EnumerateMonitors()) {
        platform::EnumerateDisplayModes(monitor);
    }

    if (!mDevice->CreateProgram(rhi::ProgramId::Scene3DMesh).IsValid() || !gFrameRenderer.Init(mDevice)) {
        return false;
    }

    if (!gSceneResources.Init(mDevice, &gSurfaces) || !gScene3D.Init(mDevice, mDevice, &gFrameRenderer) || !gViewRecorder.Init(mDevice)) {
        return false;
    }
    return gCanvas.Init(mDevice, &gFrameRenderer, &gSurfaces);
}

void GraphicsDevice::RevealWindow() {
    if (mWindowRevealed) {
        return;
    }
    // Окно открывается уже с чёрным кадром: до первого кадра оно показывает незакрашенную поверхность
    bool presented = false;
    if (mDevice && PrepareBackBuffer() && gFrameRenderer.ClearWindow()) {
        mDevice->Present(false);
        // Ожидание композитора при показе - уже после вывода в потоке рендера
        mDevice->RunNative([](void*) {}, nullptr, true);
        presented = true;
    }
    platform::RevealMainWindow(presented);
    mWindowRevealed = true;
}

// Окно под полноэкранный режим игры: во весь экран либо обычное окно размером с кадр
void GraphicsDevice::ApplyWindowMode() {
    mWindowFrameWidth  = gDWidth;
    mWindowFrameHeight = gDHeight;
    // Оболочка убирает панель задач только под окном, которое растянулось на экран уже видимым
    RevealWindow();
    const Rect& monitor    = gDisplaySettings.monitorRect;
    const int screenWidth  = monitor.Width();
    const int screenHeight = monitor.Height();
    if (!mWindowed) {
        platform::SetMainWindowFrame(platform::WindowFrame::Borderless, true);
        platform::PlaceMainWindow(monitor.left, monitor.top, screenWidth, screenHeight, platform::kPlaceShow | platform::kPlaceFrameChanged);
        return;
    }
    platform::SetMainWindowFrame(platform::WindowFrame::Framed, true);
    Size frame;
    platform::GetFrameExtraSize(frame);
    const int width  = gDWidth + frame.width;
    const int height = gDHeight + frame.height;
    platform::PlaceMainWindow(monitor.left + (screenWidth - width) / 2, monitor.top + (screenHeight - height) / 2, width, height, platform::kPlaceShow | platform::kPlaceFrameChanged);
}

// Память кадра и текстуры под текущий размер и глубину кадра игры
void GraphicsDevice::ResizeFrame() {
    gFrameRenderer.FlushQueues();
    const uint32 width  = static_cast<uint32>(gDWidth);
    const uint32 height = static_cast<uint32>(gDHeight);
    const uint32 bpp    = static_cast<uint32>(gDepthMode);
    if (width == 0 || height == 0 || bpp == 0) {
        return;
    }
    if (mFrame.mWidth != width || mFrame.mHeight != height || mFrame.mBytesPerPixel != bpp) {
        mFrame.mWidth         = width;
        mFrame.mHeight        = height;
        mFrame.mBytesPerPixel = bpp;
        mFrame.mPixels.assign(static_cast<size_t>(width) * height * bpp, 0);
        mDevice->DestroyTexture(mFrameTexture);
        mFrameTexture = {};
        gFrameRenderer.ReleaseTargets();
    }
    if (!mFrameTexture.IsValid()) {
        rhi::TextureDesc desc;
        desc.mWidth   = width;
        desc.mHeight  = height;
        desc.mFormat  = rhi::Format::BGRA8;
        desc.mFlags   = rhi::kTextureStream;
        mFrameTexture = mDevice->CreateTexture(desc);
    }
    gFrameRenderer.Resize(width, height, bpp);
    UpdateFrameView();
}

// Задний буфер под текущий размер клиентской области окна
bool GraphicsDevice::PrepareBackBuffer() {
    gFrameRenderer.ClosePass();
    if ((mActiveFlags & GfxSurface::kFullScreen) && !mWindowed) {
        // Полноэкранный режим - окно во весь выбранный монитор, кадр растягивается
        const Rect& monitor = gDisplaySettings.monitorRect;
        const Rect window   = platform::GetMainWindowRect();
        if (window.left != monitor.left || window.top != monitor.top || window.right != monitor.right || window.bottom != monitor.bottom) {
            platform::PlaceMainWindow(monitor.left, monitor.top, monitor.Width(), monitor.Height(), platform::kPlaceNoActivate);
        }
    } else if ((mActiveFlags & GfxSurface::kFullScreen) && (mWindowFrameWidth != gDWidth || mWindowFrameHeight != gDHeight)) {
        // Окно идёт за размером кадра: меню и заезд работают в разных
        ApplyWindowMode();
    }
    const Size client   = platform::GetMainWindowClientSize();
    const uint32 width  = static_cast<uint32>(client.width);
    const uint32 height = static_cast<uint32>(client.height);
    if (width == 0 || height == 0) {
        return false;
    }
    if (!mDevice->ResizeBackBuffer(width, height)) {
        return false;
    }
    mWindowWidth  = width;
    mWindowHeight = height;
    UpdateFrameView();
    return true;
}

// Прямоугольник кадра в окне: по центру, с сохранением пропорций
void GraphicsDevice::UpdateFrameView() {
    if (mWindowWidth == 0 || mWindowHeight == 0 || mFrame.mWidth == 0 || mFrame.mHeight == 0) {
        return;
    }
    uint32 viewWidth  = mWindowWidth;
    uint32 viewHeight = mWindowWidth * mFrame.mHeight / mFrame.mWidth;
    if (viewHeight > mWindowHeight) {
        viewHeight = mWindowHeight;
        viewWidth  = mWindowHeight * mFrame.mWidth / mFrame.mHeight;
    }
    gFrameViewX      = static_cast<int32>((mWindowWidth - viewWidth) / 2);
    gFrameViewY      = static_cast<int32>((mWindowHeight - viewHeight) / 2);
    gFrameViewWidth  = static_cast<int32>(viewWidth);
    gFrameViewHeight = static_cast<int32>(viewHeight);
}

// Память кадра -> текстура кадра
void GraphicsDevice::UploadFrame() {
    rhi::MappedData mapped;
    if (!mFrameTexture.IsValid() || !mDevice->MapTexture(mFrameTexture, &mapped)) {
        return;
    }
    ConvertPixels(mFrame, static_cast<uint8*>(mapped.mData), mapped.mPitch, mPalette);
    mDevice->UnmapTexture(mFrameTexture);
}

// Память кадра поверх кадра сцены
void GraphicsDevice::DrawFrameToScene() {
    gFrameRenderer.FlushQueues();
    if (!gFrameRenderer.HasScene() || !mFrameTexture.IsValid()) {
        return;
    }
    UploadFrame();
    gFrameRenderer.DrawFrameImage(mFrameTexture);
}

// Кадр сцены -> память кадра
void GraphicsDevice::ReadSceneToFrame() {
    rhi::MappedData mapped;
    if (!gFrameRenderer.MapFrame(&mapped)) {
        return;
    }
    uint8* dst = mFrame.mPixels.data();
    for (uint32 y = 0; y < mFrame.mHeight; ++y) {
        const uint32* const row = reinterpret_cast<const uint32*>(static_cast<const uint8*>(mapped.mData) + static_cast<size_t>(y) * mapped.mPitch);
        if (mFrame.mBytesPerPixel == 2) {
            uint16* const out = reinterpret_cast<uint16*>(dst);
            for (uint32 x = 0; x < mFrame.mWidth; ++x) {
                out[x] = Pack565(row[x]);
            }
        } else if (mFrame.mBytesPerPixel == 4) {
            memcpy(dst, row, static_cast<size_t>(mFrame.mWidth) * 4);
        }
        dst += static_cast<size_t>(mFrame.mWidth) * mFrame.mBytesPerPixel;
    }
    gFrameRenderer.UnmapFrame();
}
