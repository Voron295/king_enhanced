#include "game/effects/particles/LightNoiseParticle.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/glow/TaskVehGlowManager.h"
#include "game/effects/particles/NodePool.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/GlowOutline.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/dVector3.h"

#include <cmath>
#include <new>

NodePool* gLightNoisePool = nullptr; // 0x6F6AD8

namespace {

// Жизнь (r2 - r1) * 1.5 + 2.0: оба rand до конструктора базы
float RandomLifetime() {
    const float r1 = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    return static_cast<float>((VisualRand() * static_cast<double>(kKingRandScale) - r1) * 1.5f + 2.0f);
}

// Ноль и NaN меняют знак
double AbsNoise(double v) {
    return v > 0.0 ? v : -v;
}

} // namespace

LightNoiseParticle::LightNoiseParticle(Vehicle* owner, int32 lightId, const Vector3* pos, const Vector3* velocity, float scatter, float size, Material** frames, int32 frameCount)
    : ScaledParticle(gTheGamePtr, pos, size, size, frames, frameCount, 6.6f, RandomLifetime(), 100) {

    mLightId   = lightId;
    mOwner     = owner;
    mUvAngle   = static_cast<float>(VisualRand() * static_cast<double>(0.00019175389f));
    mUvRadiusV = 0.70710677f;
    mUvRadiusU = 0.70710677f;

    // Первый rand идёт в y, второй в x
    const float randY = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    const float randX = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    const float randZ = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    const Vector3 jitter {randX, randY, randZ};
    mVelocity = *velocity + jitter * 0.1f * scatter;
    mSize     = size;
}

void LightNoiseParticle::Update() {
    Vector3 velocity = mVelocity;
    if (gWeatherTask) {
        velocity = gWorldFront * gWeatherTask->mWindStrength * 0.01f + mVelocity;
    }
    // Шаг от double mGlobalRate, без округления dt во float
    mPosition += (dVector3(velocity) * mGame->mGlobalRate).ToVector3();
    mPos.center = mPosition;
    ScaledParticle::Update();
    if (mDead) {
        return;
    }
    if (!ClipToVolume(true)) {
        Kill();
    }
}

bool LightNoiseParticle::ClipQuad(const VehLightVolume& volume, const Vector3& front, float* pointsX, float* pointsY) const {
    // Оси клипа без нормализации и без размера квада
    const Vector3 side = front.Cross(gWorldUp);
    const Vector3 up   = side.Cross(front);

    // Объём стоит на позе, при которой построен; квад, лежащий в мире, переносится на неё
    const PoseInterpolation::Anchor& anchor = volume.GetAnchor();
    const Vector3 center                    = gPoseInterpolation.UnfollowPoint(anchor, mPosition);
    Vector3 corners[4];
    corners[0] = (mPosition - side) - up;
    corners[1] = (mPosition + side) - up;
    corners[2] = (mPosition + side) + up;
    // Четвёртый угол повторяет третий: левый верхний угол квада масштабируется долей правого верхнего
    corners[3] = (mPosition + side) + up;
    float t[4];
    for (int32 i = 0; i < 4; ++i) {
        corners[i] = gPoseInterpolation.UnfollowPoint(anchor, corners[i]);
        if (!volume.ClipSegment(&center, &corners[i], &t[i])) {
            return false;
        }
    }
    pointsX[0] = t[0] * -mSize;
    pointsX[1] = t[1] * mSize;
    pointsX[2] = t[2] * mSize;
    pointsX[3] = t[3] * -mSize;
    pointsY[0] = t[0] * -mSize;
    pointsY[1] = t[1] * -mSize;
    pointsY[2] = t[2] * mSize;
    pointsY[3] = t[3] * mSize;
    return true;
}

bool LightNoiseParticle::ClipToVolume(bool countHit) {
    VehLightVolume* const volume = gTaskVehGlowManager->FindLive(mOwner, mLightId);
    if (!volume) {
        return false;
    }
    Vector3 front;
    if (!gTaskVehGlowManager->GetMainViewFront(mGame, &front)) {
        return false;
    }
    BlockGlowElement& quad = mElements[0];
    if (!ClipQuad(*volume, front, quad.mPointsX, quad.mPointsY)) {
        return false;
    }
    if (countHit) {
        volume->AddHit();
    }

    const Vector3 volumePos = gPoseInterpolation.UnfollowPoint(volume->GetAnchor(), mPosition);
    mDepthFade              = static_cast<float>(volume->DepthFactor(&volumePos));
    // Только упорядоченное > 1
    if (mDepthFade > 1.0f) {
        mDepthFade = 1.0f;
    }

    RotateQuadUv(mUvAngle, mUvRadiusU, mUvRadiusV);
    return true;
}

int LightNoiseParticle::Render(int renderFlags, Renderer* renderer) {
    EffectMaterialOverride effect;
    effect.mSetFlags = MATERIAL_IS_TRANSPARENT;
    effect.mEmissive = true;
    if (renderer == mGame->mRenderer) {
        // Объём едет с нарисованным кузовом: квад обрезается им заново
        const VehLightVolume* const volume = gTaskVehGlowManager->FindLive(mOwner, mLightId);
        if (volume && gPoseInterpolation.IsFollowing(volume->GetAnchor()) && !ClipToVolume(false)) {
            return 0;
        }
        effect.SetTransparency(mDepthFade);
        return RenderParticle(renderFlags, renderer, &effect);
    }

    effect.SetTransparency(mDepthFade);
    // Другой вид (зеркало): квад обрезается объёмом по оси взгляда этого вида
    VehLightVolume* const volume = gTaskVehGlowManager->FindLive(mOwner, mLightId);
    const Vector3 front          = renderer->mProjMatrixStack[0].TransformDir(gWorldFront).Normalized();
    float pointsX[4];
    float pointsY[4];
    if (!volume || !ClipQuad(*volume, front, pointsX, pointsY)) {
        return 0;
    }
    BoundSphere bounds;
    bounds.center = mPosition;
    BlockGlowElement::ComputeOutlineSphere(pointsX, pointsY, 4, bounds);
    if (!renderer->IsPointVisible(&bounds) || !BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    const BlockGlowElement& quad = mElements[0];
    GlowOutline outline;
    outline.mPointsX      = pointsX;
    outline.mPointsY      = pointsY;
    outline.mPointOffsets = quad.mPointOffsets;
    outline.mRingU        = quad.mRingU;
    outline.mRingV        = quad.mRingV;
    outline.mPointCount   = quad.mPointCount;
    outline.mFlags        = quad.mFlags;
    outline.mMaterial     = quad.mMaterialOverride ? quad.mMaterialOverride : &renderer->mMaterials[static_cast<int16>(quad.mMaterialId)];
    renderer->RenderGlowOutline(outline, mPosition, rhi::kEffectParticle, &effect);
    return 1;
}

void EmitLightNoise(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind, const PoseInterpolation::Anchor& anchor) {
    if (owner == gViewerInstance->mAttachedVehicle && gViewerInstance->mCameraMode == Viewer::kCameraCab) {
        return;
    }

    const int32 prevHits = gTaskVehGlowManager->GetHitCount(owner, lightId);
    gTaskVehGlowManager->Register(owner, pos, dir, lightId, kind, anchor);

    const double noiseA = AbsNoise(std::sin(std::sin(static_cast<double>(pos->y) * 0.05f) + static_cast<double>(pos->x) * 0.1f));
    const double noiseB = AbsNoise(std::sin(std::sin(static_cast<double>(pos->x) * 0.05f) + static_cast<double>(pos->y) * 0.1f));
    int32 target;
    switch (kind) {
        case kLampStop:
        case kLampReverse:
            target = static_cast<int32>(noiseA + noiseA) - static_cast<int32>(noiseB * -2.0f) + 5;
            break;
        case kLampHead:
            target = static_cast<int32>(noiseA * 10.0f) - static_cast<int32>(noiseB * -10.0f) + 30;
            break;
        default:
            return;
    }
    if (target < 0 || static_cast<uint32>(prevHits) >= static_cast<uint32>(target)) {
        return;
    }
    const uint32 count = static_cast<uint32>(target - prevHits);

    const Vector3 carVelocity = owner->GetTask()->mVelocity;
    const double speedFactor  = carVelocity.Length() * 0.1f;
    float damping             = static_cast<float>(speedFactor);
    // NaN остаётся
    if (speedFactor > 0.95f) {
        damping = 0.95f;
    }

    const float nearOffset = 0.05f;
    const float depthSpan  = kind == kLampHead ? 3.0f : 1.5f;

    for (uint32 i = 0; i < count; ++i) {
        // Доля глубины: [0, 0.14] с вероятностью 1/2, [0.14, 0.57] - 0.45, [0.57, 1] - 0.05
        double depth;
        if (!(VisualRand() * static_cast<double>(kKingRandScale) >= 0.5f)) {
            depth = VisualRand() * static_cast<double>(4.2725915e-06f);
        } else if (!(VisualRand() * static_cast<double>(kKingRandScale) >= 0.9)) {
            depth = VisualRand() * static_cast<double>(1.3122959e-05f) + 0.14f;
        } else {
            depth = VisualRand() * static_cast<double>(1.3122959e-05f) + 0.57f;
        }
        const float dist = static_cast<float>(depth * depthSpan + nearOffset);

        Material** frames;
        switch (kind) {
            case kLampStop:
                frames = &gMatLNoiseStop;
                break;
            case kLampHead:
                frames = &gMatLNoiseHead;
                break;
            default:
                frames = &gMatLNoiseRvrs;
                break;
        }
        PoolNode* const node = PoolAlloc(0xBC, gLightNoisePool);
        if (!node) {
            continue;
        }
        const Vector3 velocity = carVelocity * 0.95f;
        const Vector3 emitPos  = *pos + *dir * dist;
        new (node) LightNoiseParticle(owner, lightId, &emitPos, &velocity, 1.0f - damping, 1.0f, frames, 1);
    }
}
