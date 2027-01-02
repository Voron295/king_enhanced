#include "graphics/RenderSettings.h"

#include "game/world/DebugSceneView.h"
#include "graphics/FrameProfiler.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/rhi/Device.h"
#include "graphics/rhi/RhiSelfTest.h"

void RenderSettings::Apply() const {
    rhi::gRenderThread             = thread;
    rhi::gAllowPersistentBuffers   = persistentBuffers != 0;
    rhi::gDesktopPersistentBuffers = persistentBuffers == 2;
    rhi::gCommandLogFrames         = commandLogFrames;
    rhi::gDumpShaderVariants       = dumpShaders;
    rhi::gRunSelfTest              = rhiTest;
    gRenderScale                   = scale;
    gPassDebugFill                 = debugDiscard;
    gFrameProfiler.SetEnabled(stats);
    gDebugSceneViewEnabled  = debugView;
    gDeferredGlobalLamps    = globalLamps;
    gDeferredOffscreenLamps = offscreenLamps;
    gDeferredExposure       = exposure;
    gTonemapStart           = tonemapStart;
    gTonemapDesaturation    = tonemapDesaturation;
    gDeferredGlowGain       = glowGain;
    gDeferredHeadlightCones = headlightCones;
}
