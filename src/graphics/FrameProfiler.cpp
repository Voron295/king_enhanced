#include "graphics/FrameProfiler.h"

#include "core/Log.h"
#include "graphics/rhi/Device.h"

#include <algorithm>
#include <cstdio>

FrameProfiler gFrameProfiler;

void FrameProfiler::SetEnabled(bool enabled) {
    if (enabled == mEnabled) {
        return;
    }
    mEnabled          = enabled;
    rhi::gFrameTiming = enabled;
    mWindowStart      = 0;
    for (char* line : mLines) {
        line[0] = '\0';
    }
}

void FrameProfiler::EndFrame(uint64 presentTicks) {
    rhi::FrameCounters& frame          = rhi::gFrameCounters;
    const rhi::BackendCounters backend = rhi::TakeBackendCounters();
    const uint64 now                   = platform::PerfCounter();
    ++rhi::gCounterFrame;
    if (!mEnabled || mWindowStart == 0) {
        frame         = {};
        mSum          = {};
        mBackendSum   = {};
        mFrames       = 0;
        mPresentTicks = 0;
        ResetPeaks();
        mWindowStart = mEnabled ? now : 0;
        return;
    }
    mSum.mDraws3D += frame.mDraws3D;
    mSum.mDraws2D += frame.mDraws2D;
    mSum.mVertices3D += frame.mVertices3D;
    mSum.mIndices3D += frame.mIndices3D;
    mSum.mConstantUploads += frame.mConstantUploads;
    mSum.mConstantSkips += frame.mConstantSkips;
    mSum.mConstantBytes += frame.mConstantBytes;
    mSum.mTransformCalls += frame.mTransformCalls;
    mSum.mListRoots += frame.mListRoots;
    mSum.mListCulled += frame.mListCulled;
    mSum.mListContexts += frame.mListContexts;
    mSum.mListOpaque += frame.mListOpaque;
    mSum.mListGroups += frame.mListGroups;
    mSum.mSceneStretches += frame.mSceneStretches;
    for (uint32 i = 0; i < rhi::kMeshPathCount; ++i) {
        mSum.mMesh.mDraws[i] += frame.mMesh.mDraws[i];
    }
    mSum.mMesh.mAnimated += frame.mMesh.mAnimated;
    mSum.mMesh.mFaded += frame.mMesh.mFaded;
    mSum.mMesh.mBump += frame.mMesh.mBump;
    mSum.mMesh.mCullCcw += frame.mMesh.mCullCcw;
    mSum.mMesh.mStatic += frame.mMesh.mStatic;
    for (uint32 i = 0; i < rhi::kEffectPathCount; ++i) {
        mSum.mEffects.mDraws[i] += frame.mEffects.mDraws[i];
        mSum.mEffects.mVertices[i] += frame.mEffects.mVertices[i];
    }
    mSum.mSceneRingWraps += frame.mSceneRingWraps;
    mPeakSceneVertexBytes            = std::max(mPeakSceneVertexBytes, frame.mSceneVertexBytes);
    mPeakSceneIndexBytes             = std::max(mPeakSceneIndexBytes, frame.mSceneIndexBytes);
    mPeakEffectBytes                 = std::max(mPeakEffectBytes, frame.mEffects.mRingBytes);
    const rhi::LightCounters& lights = frame.mLights;
    rhi::LightCounters& lightSum     = mSum.mLights;
    lightSum.mApplied += lights.mApplied;
    lightSum.mDirectional += lights.mDirectional;
    lightSum.mHeadlights += lights.mHeadlights;
    lightSum.mSubtree += lights.mSubtree;
    lightSum.mLit += lights.mLit;
    lightSum.mManagerDropped += lights.mManagerDropped;
    lightSum.mPeakSources                 = std::max(lightSum.mPeakSources, lights.mPeakSources);
    lightSum.mPeakEnabled                 = std::max(lightSum.mPeakEnabled, lights.mPeakEnabled);
    lightSum.mPeakStack                   = std::max(lightSum.mPeakStack, lights.mPeakStack);
    mPeakLightsApplied                    = std::max(mPeakLightsApplied, lights.mApplied);
    mPeakLightsCut                        = std::max(mPeakLightsCut, lights.mApplied - std::min(lights.mLit, lights.mApplied));
    const rhi::DeferredCounters& deferred = frame.mDeferred;
    rhi::DeferredCounters& deferredSum    = mSum.mDeferred;
    deferredSum.mGLit += deferred.mGLit;
    deferredSum.mGUnlit += deferred.mGUnlit;
    deferredSum.mLate += deferred.mLate;
    deferredSum.mBackground += deferred.mBackground;
    deferredSum.mLateBytes += deferred.mLateBytes;
    deferredSum.mLights += deferred.mLights;
    deferredSum.mSubtree += deferred.mSubtree;
    deferredSum.mLimited += deferred.mLimited;
    deferredSum.mLightSets += deferred.mLightSets;
    deferredSum.mLightSetOverflow += deferred.mLightSetOverflow;
    deferredSum.mDropped += deferred.mDropped;
    deferredSum.mCanvasLost += deferred.mCanvasLost;
    deferredSum.mLateLit += deferred.mLateLit;
    deferredSum.mLateEmissive += deferred.mLateEmissive;
    deferredSum.mLateAlpha += deferred.mLateAlpha;
    deferredSum.mLateLightsOver += deferred.mLateLightsOver;
    deferredSum.mVehicleLights += deferred.mVehicleLights;
    deferredSum.mOffscreenLamps += deferred.mOffscreenLamps;
    deferredSum.mLateLamps += deferred.mLateLamps;
    deferredSum.mClusterCells += deferred.mClusterCells;
    deferredSum.mClusterIndices += deferred.mClusterIndices;
    deferredSum.mClusterOverflow += deferred.mClusterOverflow;
    deferredSum.mClusterDropped += deferred.mClusterDropped;
    deferredSum.mClusterPeak = std::max(deferredSum.mClusterPeak, deferred.mClusterPeak);
    deferredSum.mFrames += deferred.mFrames;
    const rhi::ShadowCounters& shadows = frame.mShadows;
    rhi::ShadowCounters& shadowSum     = mSum.mShadows;
    shadowSum.mViews += shadows.mViews;
    shadowSum.mReused += shadows.mReused;
    shadowSum.mDraws += shadows.mDraws;
    shadowSum.mTicks += shadows.mTicks;
    shadowSum.mCascadeViews += shadows.mCascadeViews;
    shadowSum.mCascadeDraws += shadows.mCascadeDraws;
    shadowSum.mCascadeTicks += shadows.mCascadeTicks;
    shadowSum.mFrames += shadows.mFrames;
    shadowSum.mBlobFaded += shadows.mBlobFaded;
    shadowSum.mBlobHidden += shadows.mBlobHidden;
    shadowSum.mTreesHidden += shadows.mTreesHidden;
    shadowSum.mSlots            = std::max(shadowSum.mSlots, shadows.mSlots);
    const rhi::EnvCounters& env = frame.mEnv;
    rhi::EnvCounters& envSum    = mSum.mEnv;
    envSum.mFaces += env.mFaces;
    envSum.mDraws += env.mDraws;
    envSum.mRooms += env.mRooms;
    envSum.mTicks += env.mTicks;
    envSum.mSwaps += env.mSwaps;
    envSum.mFilterTicks += env.mFilterTicks;
    envSum.mFarFilters += env.mFarFilters;
    envSum.mFarFilterTicks += env.mFarFilterTicks;
    envSum.mResets += env.mResets;
    envSum.mPasses += env.mPasses;
    envSum.mWaterDraws += env.mWaterDraws;
    envSum.mSsrCopies += env.mSsrCopies;
    envSum.mSsrTraces += env.mSsrTraces;
    envSum.mReflectTicks += env.mReflectTicks;
    envSum.mSsrWaterDraws += env.mSsrWaterDraws;
    envSum.mPuddleDraws += env.mPuddleDraws;
    envSum.mLights += env.mLights;
    envSum.mLightSources += env.mLightSources;
    envSum.mLightTicks += env.mLightTicks;
    mPeakDeferredLights = std::max(mPeakDeferredLights, deferred.mLights);
    mPeakLate           = std::max(mPeakLate, deferred.mLate);
    mSum.mDeviceTicks += frame.mDeviceTicks;
    mSum.mDeviceReplayTicks += frame.mDeviceReplayTicks;
    mSum.mCommands += frame.mCommands;
    mSum.mCommandBytes += frame.mCommandBytes;
    mSum.mUploadBytes += frame.mUploadBytes;
    mSum.mFlushes += frame.mFlushes;
    mSum.mThrottleTicks += frame.mThrottleTicks;
    mSum.mDeviceThrottleTicks += frame.mDeviceThrottleTicks;
    mSum.mRingWaits += frame.mRingWaits;
    for (uint32 i = 0; i < rhi::kSectionCount; ++i) {
        mSum.mSectionTicks[i] += frame.mSectionTicks[i];
    }
    mBackendSum.Add(backend);
    mPresentTicks += presentTicks;
    ++mFrames;
    frame = {};

    const double seconds = static_cast<double>(now - mWindowStart) / static_cast<double>(platform::PerfFrequency());
    if (seconds >= 1.0) {
        Publish(seconds);
        mSum          = {};
        mBackendSum   = {};
        mFrames       = 0;
        mPresentTicks = 0;
        ResetPeaks();
        mWindowStart = now;
    }
}

void FrameProfiler::ResetPeaks() {
    mPeakSceneVertexBytes = 0;
    mPeakSceneIndexBytes  = 0;
    mPeakEffectBytes      = 0;
    mPeakLightsApplied    = 0;
    mPeakLightsCut        = 0;
    mPeakDeferredLights   = 0;
    mPeakLate             = 0;
}

// Средние за кадр
void FrameProfiler::Publish(double seconds) {
    if (mFrames == 0) {
        return;
    }
    const double frames  = static_cast<double>(mFrames);
    const double tickMs  = 1000.0 / static_cast<double>(platform::PerfFrequency());
    const auto perFrame  = [frames](uint64 value) { return static_cast<uint32>(static_cast<double>(value) / frames + 0.5); };
    const double frameMs = seconds * 1000.0 / frames;
    const double devMs   = static_cast<double>(mSum.mDeviceTicks) * tickMs / frames;
    const double presMs  = static_cast<double>(mPresentTicks) * tickMs / frames;
    const double waitMs  = static_cast<double>(mBackendSum.mWaitTicks) * tickMs / frames;
    const double gameMs  = frameMs - devMs - presMs;

    double sectionMs[rhi::kSectionCount];
    double otherMs = devMs;
    for (uint32 i = 0; i < rhi::kSectionCount; ++i) {
        sectionMs[i] = static_cast<double>(mSum.mSectionTicks[i]) * tickMs / frames;
        otherMs -= sectionMs[i];
    }

    const bool renderThread = rhi::gRenderThread == 1;
    if (renderThread) {
        // Ожидание потока рендера отдельно от записи внутри устройства и от отдачи кадра
        const double throttleMs       = static_cast<double>(mSum.mThrottleTicks) * tickMs / frames;
        const double deviceThrottleMs = static_cast<double>(mSum.mDeviceThrottleTicks) * tickMs / frames;
        snprintf(mLines[0], kLineSize, "%.1f fps %.1f ms: game %.1f dev %.1f submit %.1f throttle wait %.1f", 1000.0 / frameMs, frameMs, gameMs, devMs - deviceThrottleMs, presMs - (throttleMs - deviceThrottleMs), throttleMs);
    } else {
        snprintf(mLines[0], kLineSize, "%.1f fps %.1f ms: game %.1f dev %.1f pres %.1f wait %.1f", 1000.0 / frameMs, frameMs, gameMs, devMs, presMs, waitMs);
    }
    snprintf(mLines[1], kLineSize, "dev: prep %.1f upl %.1f bind %.1f draw %.1f other %.1f", sectionMs[rhi::kSectionPrepare], sectionMs[rhi::kSectionUpload], sectionMs[rhi::kSectionBind], sectionMs[rhi::kSectionDraw], otherMs);
    snprintf(mLines[2], kLineSize, "draws %u 3D %u 2D %u pso %u tex %u rt %u pass %u maps %u cb %u skip %u", perFrame(mSum.mDraws3D + mSum.mDraws2D), perFrame(mSum.mDraws3D), perFrame(mSum.mDraws2D), perFrame(mBackendSum.mPipelineChanges), perFrame(mBackendSum.mTextureBinds), perFrame(mBackendSum.mTargetSwitches), perFrame(mBackendSum.mPasses), perFrame(mBackendSum.mBufferMaps), perFrame(mSum.mConstantUploads), perFrame(mSum.mConstantSkips));
    snprintf(mLines[3], kLineSize, "vtx %u idx %u texup %u %uKB xf %u stretch %u | list roots %u ctx %u culled %u opaque %u/%u", perFrame(mSum.mVertices3D), perFrame(mSum.mIndices3D), perFrame(mBackendSum.mTextureUploads), perFrame(mBackendSum.mTextureUploadBytes) / 1024, perFrame(mSum.mTransformCalls), perFrame(mSum.mSceneStretches), perFrame(mSum.mListRoots), perFrame(mSum.mListContexts), perFrame(mSum.mListCulled), perFrame(mSum.mListOpaque), perFrame(mSum.mListGroups));
    // main - время устройства на главном потоке без проигрывания и ожидания потока рендера
    const double mainMs   = devMs - static_cast<double>(mSum.mDeviceReplayTicks) * tickMs / frames;
    const double replayMs = static_cast<double>(mBackendSum.mReplayTicks) * tickMs / frames;
    snprintf(mLines[4], kLineSize, "thread %u: main %.2f play %.2f cmd %u %uKB upl %uKB flush %.1f rwait %.1f", rhi::gRenderThread, mainMs, replayMs, perFrame(mSum.mCommands), perFrame(mSum.mCommandBytes) / 1024, perFrame(mSum.mUploadBytes) / 1024, static_cast<double>(mSum.mFlushes) / frames, static_cast<double>(mSum.mRingWaits) / frames);
    mLines[5][0] = '\0';
    if (renderThread) {
        const double idleMs = static_cast<double>(mBackendSum.mIdleTicks) * tickMs / frames;
        snprintf(mLines[5], kLineSize, "render: exec %.2f swap %.2f idle %.2f", replayMs, waitMs, idleMs);
    }
    const rhi::MeshDrawCounters& mesh = mSum.mMesh;
    const auto average                = [frames](uint32 value) { return static_cast<double>(value) / frames; };
    snprintf(mLines[6], kLineSize, "b3d: idx %.1f elem %.1f face %.1f flat %.1f anim %.1f fade %.1f bump %.1f ccw %.1f static %.1f", average(mesh.mDraws[rhi::kMeshPathIndexed]), average(mesh.mDraws[rhi::kMeshPathElement]), average(mesh.mDraws[rhi::kMeshPathFace]), average(mesh.mDraws[rhi::kMeshPathFaceFlat]), average(mesh.mAnimated), average(mesh.mFaded), average(mesh.mBump), average(mesh.mCullCcw), average(mesh.mStatic));
    const rhi::EffectDrawCounters& fx = mSum.mEffects;
    const auto path                   = [&](rhi::EffectPath p) { return average(fx.mDraws[p]); };
    const auto verts                  = [&](rhi::EffectPath p) { return perFrame(fx.mVertices[p]); };
    snprintf(mLines[7], kLineSize, "fx: glow %.2f/%u dglow %.2f/%u part %.2f/%u twin %.2f shad %.2f/%u refl %.2f/%u trace %.2f/%u people %.2f/%u spark %.2f/%u clod %.2f/%u tshad %.2f/%u wthr %.2f/%u", path(rhi::kEffectGlow), verts(rhi::kEffectGlow), path(rhi::kEffectDynamicGlow), verts(rhi::kEffectDynamicGlow), path(rhi::kEffectParticle), verts(rhi::kEffectParticle), path(rhi::kEffectTwin), path(rhi::kEffectShadow), verts(rhi::kEffectShadow), path(rhi::kEffectReflection), verts(rhi::kEffectReflection), path(rhi::kEffectTrace), verts(rhi::kEffectTrace), path(rhi::kEffectPeople), verts(rhi::kEffectPeople), path(rhi::kEffectSparks), verts(rhi::kEffectSparks), path(rhi::kEffectClods), verts(rhi::kEffectClods), path(rhi::kEffectTreeShadow), verts(rhi::kEffectTreeShadow), path(rhi::kEffectWeather), verts(rhi::kEffectWeather));
    snprintf(mLines[9], kLineSize, "fx world: terr %.2f/%u veg %.2f/%u tree %.2f/%u water %.2f/%u hor %.2f foam %.2f/%u", path(rhi::kEffectTerrain), verts(rhi::kEffectTerrain), path(rhi::kEffectVegetation), verts(rhi::kEffectVegetation), path(rhi::kEffectTree), verts(rhi::kEffectTree), path(rhi::kEffectWater), verts(rhi::kEffectWater), path(rhi::kEffectHorizon), path(rhi::kEffectFoam), verts(rhi::kEffectFoam));
    // Пики - наибольшее за кадр в окне (все виды кадра вместе)
    snprintf(mLines[8], kLineSize, "ring peak: vtx %uKB idx %uKB fx %uKB wraps %u", (mPeakSceneVertexBytes + 1023) / 1024, (mPeakSceneIndexBytes + 1023) / 1024, (mPeakEffectBytes + 1023) / 1024, mSum.mSceneRingWraps);
    // Свет: источников за кадр и сколько из них ни разу не попало в 8 слотов шейдера
    const rhi::LightCounters& lights = mSum.mLights;
    const uint32 lit                 = std::min(lights.mLit, lights.mApplied);
    snprintf(mLines[10], kLineSize, "light: src %.1f (dir %.1f head %.1f sub %.1f) lit %.1f cut8 %.1f mgr255 %.1f | max src %u cut8 %u mgr %u slots %u stack %u", average(lights.mApplied), average(lights.mDirectional), average(lights.mHeadlights), average(lights.mSubtree), average(lit), average(lights.mApplied - lit), average(lights.mManagerDropped), mPeakLightsApplied, mPeakLightsCut, lights.mPeakSources, lights.mPeakEnabled, lights.mPeakStack);
    // Отложенное освещение: отрисовки по классам и источники вида
    const rhi::DeferredCounters& deferred = mSum.mDeferred;
    mLines[11][0]                         = '\0';
    mLines[12][0]                         = '\0';
    mLines[13][0]                         = '\0';
    mLines[kShadowLine][0]                = '\0';
    mLines[kEnvLine][0]                   = '\0';
    if (deferred.mFrames != 0) {
        snprintf(mLines[11], kLineSize, "deferred: g lit %.1f unlit %.1f late %.1f %uKB bg %.1f | lights %.1f (sub %.1f limited %.1f) drop %.1f sets %.1f (over %.1f) 2d lost %.1f | max lights %u late %u", average(deferred.mGLit), average(deferred.mGUnlit), average(deferred.mLate), perFrame(deferred.mLateBytes) / 1024, average(deferred.mBackground), average(deferred.mLights), average(deferred.mSubtree), average(deferred.mLimited), average(deferred.mDropped), average(deferred.mLightSets), average(deferred.mLightSetOverflow), average(deferred.mCanvasLost), mPeakDeferredLights, mPeakLate);
        // Отложенное прозрачное по классам; over - освещаемым не хватило предела ламп объекта
        snprintf(mLines[12], kLineSize, "late: lit %.1f glow %.1f alpha %.1f | lights over %.1f", average(deferred.mLateLit), average(deferred.mLateEmissive), average(deferred.mLateAlpha), average(deferred.mLateLightsOver));
        // Кластеры прохода света; full - кластеры, упёршиеся в предел списка, drop - потерянные попадания
        snprintf(mLines[13], kLineSize, "clusters: cells %.1f idx %.1f max %u full %.1f drop %.1f | vehicle lights %.1f offscreen lamps %.1f late lamps %.1f", average(deferred.mClusterCells), average(deferred.mClusterIndices), deferred.mClusterPeak, average(deferred.mClusterOverflow), average(deferred.mClusterDropped), average(deferred.mVehicleLights), average(deferred.mOffscreenLamps), average(deferred.mLateLamps));
    }
    // Тени: обходы видов, карты прошлых кадров, отрисовки и время главного потока на кадр; slots - наибольшее
    // число видов атласа; cascades - обходы каскадов солнца и луны, их отрисовки и время; blobs - пятна-тени
    // оригинала, изменённые режимом blobshadows (бледнее и не нарисованные); trees off - деревья, не
    // попавшие в теневые виды (в пирамиде главной камеры, но главным видом не нарисованы)
    const rhi::ShadowCounters& shadows = mSum.mShadows;
    if (shadows.mFrames != 0 || shadows.mBlobFaded != 0 || shadows.mBlobHidden != 0 || shadows.mTreesHidden != 0) {
        snprintf(mLines[kShadowLine], kLineSize, "shadows: views %.1f reused %.1f draws %.1f cpu %.2f ms | slots %u/%u | cascades %.1f draws %.1f cpu %.2f ms | blobs faint %.1f off %.1f | trees off %.1f", average(shadows.mViews), average(shadows.mReused), average(shadows.mDraws), static_cast<double>(shadows.mTicks) * tickMs / frames, shadows.mSlots, rhi::kShadowMaxViews, average(shadows.mCascadeViews), average(shadows.mCascadeDraws), static_cast<double>(shadows.mCascadeTicks) * tickMs / frames, average(shadows.mBlobFaded), average(shadows.mBlobHidden), average(shadows.mTreesHidden));
    }
    // Отражения: грани куба (обходы) на кадр, их отрисовки, комнаты и время главного потока (с префильтром); swaps
    // и resets - обмены кубов и сбросы пробы за окно, filter - время главного потока на префильтр за обмен;
    // passes - кадры с проходом отражений, его время главного потока (с копией для SSR, резким проходом и их
    // мипами), water - отрисовки воды с кубом на кадр; ssr - кадры с копией цели света, trace - с резким
    // проходом для размытия, отрисовки воды с SSR на кадр; lights - пятна огней на гранях и источники-кандидаты
    // граней на кадр, время их сбора и отбора
    const rhi::EnvCounters& env = mSum.mEnv;
    if (env.mFaces != 0 || env.mPasses != 0) {
        const double filterMs = env.mSwaps != 0 ? static_cast<double>(env.mFilterTicks) * tickMs / env.mSwaps : 0.0;
        const double farMs    = env.mFarFilters != 0 ? static_cast<double>(env.mFarFilterTicks) * tickMs / env.mFarFilters : 0.0;
        snprintf(mLines[kEnvLine], kLineSize, "env: faces %.2f draws %.1f rooms %.1f cpu %.2f ms | swaps %u filter %.3f far %.3f ms resets %u | passes %.2f %.3f ms water %.1f | ssr %.2f trace %.2f water %.1f | puddles %.1f | lights %.1f of %.1f %.3f ms", average(env.mFaces), average(env.mDraws), average(env.mRooms), static_cast<double>(env.mTicks) * tickMs / frames, env.mSwaps, filterMs, farMs, env.mResets, average(env.mPasses), static_cast<double>(env.mReflectTicks) * tickMs / frames, average(env.mWaterDraws), average(env.mSsrCopies), average(env.mSsrTraces), average(env.mSsrWaterDraws), average(env.mPuddleDraws), average(env.mLights), average(env.mLightSources), static_cast<double>(env.mLightTicks) * tickMs / frames);
    }
    DebugLog("stats: %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s", mLines[0], mLines[1], mLines[2], mLines[3], mLines[4], mLines[5], mLines[6], mLines[7], mLines[8], mLines[9], mLines[10], mLines[11], mLines[12], mLines[13], mLines[14], mLines[15]);
}
