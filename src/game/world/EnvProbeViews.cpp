#include "game/world/EnvProbeViews.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/SceneElement.h"
#include "game/items/MovingBox.h"
#include "game/marine/MarineGlobals.h"
#include "game/marine/MarineNode.h"
#include "game/terrain/Terrain.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/CollisionQuery.h"
#include "game/world/EnvProbeLights.h"
#include "game/world/PlayerVehicleFocus.h"
#include "game/world/Room.h"
#include "game/world/SceneView.h"
#include "graphics/LightManager.h"
#include "graphics/Renderer.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/frame/ViewRecorder.h"
#include "graphics/rhi/FrameCounters.h"
#include "math/EngineAxes.h"
#include "platform/Platform.h"

#include <algorithm>

EnvProbeViews gEnvProbeViews;

static_assert(ReflectionSettings::kMaxFilterSamples == EnvProbe::kMaxFilterSamples);

namespace {

// Точка съёмки за кадр или от точки куба чтения дальше этого - куб с чужого места хуже
// нового: круг заново, все грани в этом кадре, м
constexpr float kResetDistance = 25.0f;
// Отставание точки куба чтения от точки съёмки, до которого на ходу хватает граней за
// кадр: дальше их больше. Отставание - до двух кругов, край бокса параллакса
// впереди камеры с ним приближается, м
constexpr float kMaxLag = 15.0f;
// После сброса куб снимается целиком столько кадров подряд: в первых кадрах заезда
// мир догружается и камера встаёт на место, и снятый тогда куб даёт тёмные отражения
constexpr uint32 kWarmupFrames = 8;
// Проба земли под точкой съёмки: от чуть выше точки до глубины, м; без земли пол
// посредника - на столько ниже точки
constexpr float kGroundProbeAbove   = 1.0f;
constexpr float kGroundProbeDepth   = 200.0f;
constexpr float kDefaultGroundDepth = 2.0f;
// Верх бокса - не ниже точки съёмки на столько, м
constexpr float kMinBoxAbove = 1.0f;
// Грань куба - 90 градусов: 2 tan(45)
constexpr float kFaceViewScale = 2.0f;
// Масштаб проекции грани для LOD (как у вида 90 градусов)
constexpr float kFaceLodProjScale = 1.0f;
constexpr int32 kFullDetail       = 100;

// Камеры граней в порядке и ориентации D3D (правая сторона, верх, направление в
// пространстве куба с осью Y вверх); мир - Z вверх, Y вперёд: куб (x, y, z) - мир (x, z, y)
struct FaceAxes {
    Vector3 mRight;
    Vector3 mFront;
    Vector3 mUp;
};

FaceAxes FaceCamera(uint32 face) {
    const Vector3& x = gWorldRight;
    const Vector3& y = gWorldFront;
    const Vector3& z = gWorldUp;
    switch (face) {
        case 0:
            return {-y, x, z};
        case 1:
            return {y, -x, z};
        case 2:
            return {x, z, -y};
        case 3:
            return {x, -z, y};
        case 4:
            return {x, y, z};
        default:
            return {-x, -y, z};
    }
}

} // namespace

void EnvProbeViews::BeginCycle(SceneElement* game, const Vector3& position) {
    const ReflectionSettings& s = gReflectionSettings;
    mPending                    = {};
    mPending.mPosition          = position;
    float ground                = position.z - kDefaultGroundDepth;
    BlockRoom* const room       = mProbeRoom;
    if (room) {
        const Vector3 top    = position + gWorldUp * kGroundProbeAbove;
        const Vector3 bottom = position - gWorldUp * kGroundProbeDepth;
        ColPoint hit;
        if (ProbeSceneSegment(room, &top, &bottom, &hit)) {
            ground = std::min(hit.mHitPoint.z, position.z);
        }
    }
    const float size = s.proxySize;
    switch (s.proxy) {
        case ReflectionSettings::Proxy::Box:
            mPending.mProxy = rhi::kEnvProxyBox;
            break;
        case ReflectionSettings::Proxy::Sphere:
            mPending.mProxy = rhi::kEnvProxySphere;
            break;
        case ReflectionSettings::Proxy::Depth:
            mPending.mProxy = rhi::kEnvProxyDepth;
            break;
        default:
            mPending.mProxy = rhi::kEnvProxyOff;
            break;
    }
    mPending.mBoxMin   = {position.x - size, position.y - size, ground};
    mPending.mBoxMax   = {position.x + size, position.y + size, std::max(ground + s.proxyHeight, position.z + kMinBoxAbove)};
    mPending.mRadius   = size;
    mPending.mFarStart = s.farStart;
}

void EnvProbeViews::BeginFrame() {
    gEnvProbeLights.BeginFrame();
    const ReflectionSettings& s = gReflectionSettings;
    const uint32 size           = gEnvProbe.GetSize();
    if (size == 0) {
        return;
    }
    // Замороженный готовый куб Render не пересоздаёт и при другой стороне
    const bool keep = gReflectionUserSettings.enabled && (size == s.Active().probeSize || (s.frozen && gEnvProbe.IsReady()));
    if (!keep) {
        gEnvProbe.Release();
        mSize     = 0;
        mNextFace = 0;
    }
}

void EnvProbeViews::Prepare(SceneElement* game) {
    mDrawPending                   = false;
    mFaceCount                     = 0;
    ReflectionSettings& s          = gReflectionSettings;
    const ReflectionPreset& preset = s.Active();
    const bool usable              = game && game->mIniParams && game->mGameModules && game->mCurrentRoom && game->mCurrentRoom->GetRoom() && gFrameRenderer.WillLightScene();
    if (!usable || !gReflectionUserSettings.enabled || !gEnvProbe.IsAvailable()) {
        return;
    }
    ++mAge;
    mDrawPending = true;
    if (s.frozen && gEnvProbe.IsReady()) {
        gEnvProbe.MarkFresh(false);
        return;
    }
    if (!gEnvProbe.Prepare(preset.probeSize) || !game->pGraphicsData) {
        return;
    }
    // Точка съёмки: центр машины игрока, пока камера рядом с ней, иначе камера
    Vector3 camera = game->mView.GetWorldCameraPos();
    mProbeRoom     = game->mCurrentRoom->GetRoom();
    if (s.probeOnPlayer) {
        Vehicle* const vehicle = FocusedPlayerVehicle();
        BlockRoom* const room  = vehicle ? static_cast<BlockRoom*>(vehicle->GetTask()->mRootBlock) : nullptr;
        if (room) {
            const Vector3 center = VehicleBoxCenter(vehicle);
            if ((center - camera).LengthSq() <= s.probePlayerRange * s.probePlayerRange) {
                // Комнату машины ведёт её начало координат, а центр габарита длинной машины
                // бывает уже за порталом: обход от комнаты начала терял бы комнаты за ним
                const Vector3 origin = vehicle->GetTask()->mPosMatrixA.pos;
                camera               = center;
                mProbeRoom           = ResolveRoomForBoxSegment(room, &origin, &center);
            }
        }
    }
    const float step   = mHasLastCamera ? static_cast<float>((camera - mLastCamera).Length()) : 0.0f;
    mLastCamera        = camera;
    mHasLastCamera     = true;
    const bool resized = mSize != gEnvProbe.GetSize();
    const bool stale   = gEnvProbe.IsReady() && (camera - gEnvProbe.GetCapture().mPosition).LengthSq() > kResetDistance * kResetDistance;
    uint32 faces       = 0;
    const bool reset   = resized || step > kResetDistance || stale || !gEnvProbe.IsReady();
    gEnvProbe.MarkFresh(reset);
    if (reset) {
        ++mResets;
        ++rhi::gFrameCounters.mEnv.mResets;
        mSize         = gEnvProbe.GetSize();
        mNextFace     = 0;
        mFaceBudget   = 0.0f;
        mWarmupFrames = kWarmupFrames;
        faces         = EnvProbe::kFaces;
    } else if (mWarmupFrames > 0) {
        --mWarmupFrames;
        mNextFace = 0;
        faces     = EnvProbe::kFaces;
    } else {
        const float lagFaces = 2.0f * EnvProbe::kFaces * step / kMaxLag;
        mFaceBudget          = std::min(mFaceBudget + std::max(preset.probeFaces, lagFaces), static_cast<float>(EnvProbe::kFaces));
        faces                = static_cast<uint32>(mFaceBudget);
        mFaceBudget -= static_cast<float>(faces);
    }
    if (faces == 0) {
        return;
    }
    mParams       = *game->mIniParams;
    mParams.mPrev = nullptr;
    mParams.mNext = nullptr;
    // Детализация - доля детализации главного вида
    const int32 mainDetail = std::clamp(kFullDetail - game->mIniParams->mDetailLevel, 0, kFullDetail);
    mParams.mDetailLevel   = kFullDetail - mainDetail * preset.probeDetail / kFullDetail;
    mBackgroundParams      = game->WithSkyEnvironment(mParams);
    // Сетка рельефа главного вида уточнена только в клине его камеры: у граней своя,
    // у точки съёмки первой грани кадра
    const Vector3 terrainPoint = mNextFace == 0 ? camera : mPending.mPosition;
    if (gTerrain && gTerrain->IsInRange(terrainPoint, FaceFarPlane())) {
        gTerrain->StepProbe(terrainPoint);
    }

    const uint64 start     = platform::PerfCounter();
    rhi::EnvCounters& env  = rhi::gFrameCounters.mEnv;
    const uint64 vehicles0 = platform::PerfCounter();
    gEnvProbeLights.CollectVehicles(s.probeSelf);
    env.mLightTicks += platform::PerfCounter() - vehicles0;
    for (uint32 i = 0; i < faces; ++i) {
        if (mNextFace == 0) {
            BeginCycle(game, camera);
        }
        FaceSlot& slot = mSlots[i];
        slot.mFace     = mNextFace;
        slot.mProbe    = mPending;
        AddFaceView(game, slot);
        mNextFace = (mNextFace + 1) % EnvProbe::kFaces;
    }
    mFaceCount    = faces;
    mPrepareTicks = platform::PerfCounter() - start;
}

void EnvProbeViews::Draw() {
    if (!mDrawPending) {
        return;
    }
    mDrawPending = false;
    // Префильтр дальнего куба прошлого обмена - до граней этого кадра
    const uint64 farStart = platform::PerfCounter();
    if (gEnvProbe.FilterPendingFar()) {
        ++rhi::gFrameCounters.mEnv.mFarFilters;
        rhi::gFrameCounters.mEnv.mFarFilterTicks += platform::PerfCounter() - farStart;
    }
    const uint32 faces = mFaceCount;
    if (faces == 0) {
        return;
    }
    const ReflectionPreset& preset = gReflectionSettings.Active();
    rhi::EnvCounters& env          = rhi::gFrameCounters.mEnv;
    const uint64 start             = platform::PerfCounter();
    // Свет главного вида снимается после граней; его пятна фар в deferred заменены лучами
    // и освещать поверхности в гранях не должны
    const bool hideHeadlights = gLightManager && gFrameRenderer.IsDeferredLighting() && gDeferredHeadlightCones;
    if (hideHeadlights) {
        gLightManager->SetHideHeadlights(true);
    }
    for (uint32 i = 0; i < faces; ++i) {
        FaceSlot& slot = mSlots[i];
        gEnvProbeLights.BeginFace();
        DrawFace(slot);
        const uint64 lights0 = platform::PerfCounter();
        // Огни гаснут в тумане грани
        const RenderView& faceView     = slot.mView.GetView();
        const float nearPlane          = static_cast<float>(faceView.mNearPlane);
        const EnvProbeCapture& probe   = slot.mProbe;
        const SceneViewCapture& camera = slot.mCapture;
        const EnvFaceLights list       = gEnvProbeLights.Gather(probe.mPosition, probe.mBoxMin.z, FaceFarPlane(), faceView.mFogStartNorm * nearPlane, faceView.mFogEndNorm * nearPlane);
        env.mLightTicks += platform::PerfCounter() - lights0;
        env.mLightSources += list.mCount;
        env.mLights += gEnvProbe.StoreFace(slot.mFace, camera.mProjection._33, camera.mProjection._43, list);
        if (slot.mFace == EnvProbe::kFaces - 1) {
            const uint64 filterStart = platform::PerfCounter();
            gEnvProbe.Complete(probe, preset.prefilter ? preset.filterSamples : 0);
            rhi::gFrameCounters.mEnv.mFilterTicks += platform::PerfCounter() - filterStart;
            mAge = 0;
            ++rhi::gFrameCounters.mEnv.mSwaps;
        }
    }
    if (hideHeadlights) {
        gLightManager->SetHideHeadlights(false);
    }
    env.mTicks += mPrepareTicks + platform::PerfCounter() - start;
}

void EnvProbeViews::AddFaceView(SceneElement* game, FaceSlot& slot) {
    const ReflectionSettings& s = gReflectionSettings;
    const RenderView& main      = game->mView;
    const FaceAxes axes         = FaceCamera(slot.mFace);
    slot.mCapture               = {};
    slot.mDesc                  = {};
    SceneViewDesc& desc         = slot.mDesc;
    if (s.traverse == ReflectionSettings::Traverse::Rooms) {
        desc.mModules = game->mGameModules;
    } else {
        desc.mRoom = mProbeRoom;
    }
    desc.mCollected           = &slot.mView;
    desc.mParams              = &mParams;
    desc.mBackground          = game->mBackgroundObject;
    desc.mBackgroundCollected = &slot.mBackground;
    desc.mBackgroundParams    = &mBackgroundParams;
    // Порядок детей - как у главного вида: прозрачное и слои неба без глубины
    // смешиваются в том же порядке
    desc.mBackgroundFlags = BlockBase::kDrawReverse | BlockBase::kDrawSkipShapes | BlockBase::kDrawSkipSound;
    desc.mPass            = RenderPass::EnvFace;
    desc.mCaps            = main.mCaps & kViewHidesOwnVehicle;
    desc.mFlags           = BlockBase::kDrawReverse | BlockBase::kDrawSkipShapes | BlockBase::kDrawSkipSound | BlockBase::kDrawNoEffects;
    // Море висит в переднем плане главного вида, а не в комнатах
    slot.mSea             = gMarineNode;
    desc.mExtraBlocks     = &slot.mSea;
    desc.mExtraBlockCount = slot.mSea ? 1 : 0;
    desc.mCamera.right    = axes.mRight;
    desc.mCamera.front    = axes.mFront;
    desc.mCamera.up       = axes.mUp;
    desc.mCamera.pos      = slot.mProbe.mPosition;
    desc.mViewScaleX      = kFaceViewScale;
    desc.mViewScaleY      = kFaceViewScale;
    desc.mFarPlane        = FaceFarPlane();
    desc.mLodEye          = &slot.mProbe.mPosition;
    desc.mLodProjScale    = kFaceLodProjScale;
    desc.mTimePassed      = main.mTimePassed;
    desc.mCapture         = &slot.mCapture;

    // Купол неба стоит у камеры главного вида; грань снимает его от точки съёмки, иначе
    // при далёкой камере горизонт и солнце в кубе смещены
    if (BlockSpace* const sky = game->mSkyDomeSpace) {
        const Vector3& eye = slot.mProbe.mPosition;
        const double base  = mParams.mSkyDomeBaseZ;
        slot.mSky.SetMatrix(sky, Matrix::Translation(eye.x, eye.y, static_cast<float>((eye.z - base) * mParams.mSkyDomeZScale + base)));
        desc.mBackgroundState = &slot.mSky;
    }
    slot.mView.EditView().SetTarget(game->pGraphicsData);
    gSceneViewCollection.Add(desc);
}

void EnvProbeViews::DrawFace(FaceSlot& slot) {
    const uint32 size   = gEnvProbe.GetSize();
    const uint32 draws0 = rhi::gFrameCounters.mDraws3D;
    DrawSceneView(slot.mDesc, &gViewRecorder.Begin(OffscreenView::Whole(gEnvProbe.GetFaceTarget(), size, size)));
    gViewRecorder.End();
    mLastDraws                 = rhi::gFrameCounters.mDraws3D - draws0;
    mLastRooms                 = slot.mCapture.mRooms;
    rhi::EnvCounters& counters = rhi::gFrameCounters.mEnv;
    ++counters.mFaces;
    counters.mDraws += mLastDraws;
    counters.mRooms += slot.mCapture.mRooms;
}

float EnvProbeViews::FaceFarPlane() const {
    return std::min(gReflectionSettings.Active().probeFar, static_cast<float>(mParams.mFarPlane));
}

void EnvProbeViews::Shutdown() {
    gEnvProbeLights.Shutdown();
    mDrawPending   = false;
    mFaceCount     = 0;
    mNextFace      = 0;
    mFaceBudget    = 0.0f;
    mWarmupFrames  = kWarmupFrames;
    mSize          = 0;
    mPending       = {};
    mHasLastCamera = false;
}
