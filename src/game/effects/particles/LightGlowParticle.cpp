#include "game/effects/particles/LightGlowParticle.h"

#include "game/blocks/collision/ColPoint.h"
#include "game/core/GameBase.h"
#include "game/core/SimulationTuning.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/glow/VehLightVolume.h"
#include "game/effects/particles/NodePool.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/dVector3.h"

#include <cmath>
#include <new>
#include <unordered_map>

NodePool* gLightGlowPool = nullptr; // 0x6F6ADC

namespace {

// NaN - ноль
double ClampUnit(double t) {
    if (t > 1.0) {
        return 1.0;
    }
    if (!(t >= 0.0)) {
        return 0.0;
    }
    return t;
}

// NaN считается нулём
bool IsZeroOrNaN(float v) {
    return !(v < 0.0 || v > 0.0);
}

// Самый поздний тик, в котором ореол огня поставлен в очередь: ключ - номер пространства кузова и огонь.
// У машины без пространства кузова (номер 0) ключа нет: её ореолы живут по возрасту
std::unordered_map<uint64, uint32> gLatestGlowTick;

uint64 GlowKey(const PoseInterpolation::Anchor& anchor, int32 lamp) {
    return (static_cast<uint64>(anchor.mSerial) << 32) | static_cast<uint32>(lamp);
}

} // namespace

LightGlowParticle::LightGlowParticle(const Vector3* pos, float size, int32 variant, Material** frames, int32 shiftLevel, const PoseInterpolation::Anchor& anchor, int32 lamp, uint32 tick)
    : ScaledParticle(gTheGamePtr, pos, 1.0f, 1.0f, frames, 1, 6.0f, 6.0f, 100) {

    mVariant      = variant;
    mEmitPos      = *pos;
    mAnchor       = anchor;
    mLamp         = lamp;
    mTick         = tick;
    mBasePosition = *pos;
    mSize         = size;
    mShiftLevel   = shiftLevel;
    if (variant == 0) {
        mYawPhase = 0.0f;
        mYawSpin  = 1.0f;
    } else {
        mYawPhase = 0.5f;
        mYawSpin  = 0.1f;
    }
    mUvRadiusV = 0.70710677f;
    mUvRadiusU = 0.70710677f;

    float shift;
    switch (shiftLevel) {
        case 0:
            shift = 0.1f;
            break;
        case 1:
            shift = 0.2f;
            break;
        case 2:
            shift = 0.3f;
            break;
        default:
            return;
    }
    const Vector3 toCam = (gTheGamePtr->mViewPos - dVector3(mEmitPos)).ToVector3();
    mPosition           = mEmitPos + toCam.Normalized() * shift;
    mBasePosition       = mPosition;
}

bool LightGlowParticle::IsStale() const {
    // Проходы кадра идут подряд, без отрисовки между ними: возраст считается от начала кадра,
    // иначе на долгих кадрах (много проходов) все ореолы гасли бы до отрисовки
    const int32 age = static_cast<int32>(static_cast<uint32>(gTheGamePtr->mTaskManager.mTickCount) - mTick) - gTheGamePtr->mFramePasses;
    return age > gSimulationTuning.glowGraceTicks;
}

void LightGlowParticle::MarkLatest(const PoseInterpolation::Anchor& anchor, int32 lamp, uint32 tick) {
    constexpr size_t kPruneSize = 4096;
    if (anchor.mSerial == 0) {
        return;
    }
    gLatestGlowTick[GlowKey(anchor, lamp)] = tick;
    if (gLatestGlowTick.size() > kPruneSize) {
        // Записи огней, которых давно не ставят: их ореолы уже погасли по возрасту
        const uint32 now = static_cast<uint32>(gTheGamePtr->mTaskManager.mTickCount);
        std::erase_if(gLatestGlowTick, [now](const auto& entry) {
            const int32 age = static_cast<int32>(now - entry.second);
            return age < 0 || age > gSimulationTuning.glowGraceTicks;
        });
    }
}

void LightGlowParticle::ClearLatest() {
    gLatestGlowTick.clear();
}

bool LightGlowParticle::IsSuperseded() const {
    if (mAnchor.mSerial == 0) {
        return false;
    }
    const auto it = gLatestGlowTick.find(GlowKey(mAnchor, mLamp));
    return it != gLatestGlowTick.end() && static_cast<int32>(it->second - mTick) > 0;
}

void LightGlowParticle::Update() {
    if (gTheGamePtr->IsFixedStepActive()) {
        if (IsStale() || IsSuperseded()) {
            Kill();
        }
        return;
    }
    if (mTickCounter) {
        Kill();
        return;
    }
    mTickCounter = 1;
}

int LightGlowParticle::Render(int renderFlags, Renderer* renderer) {
    if (gTheGamePtr->IsFixedStepActive() && (mDead || IsStale() || IsSuperseded())) {
        return 0;
    }
    mPosition                   = gPoseInterpolation.FollowPoint(mAnchor, mBasePosition);
    const EffectViewCamera view = GetEffectViewCamera(renderer);
    const Vector3 cam           = view.mPos;

    const Matrix rot     = Matrix::RotationZ(static_cast<float>(view.mYaw));
    const Vector3 camDir = rot.TransformPoint(gWorldFront);
    // acos без клампа, аргумент в double
    const float angle = static_cast<float>(std::acos((cam - mPosition).Normalized().DotD(camDir)));
    const float yaw   = static_cast<float>(view.mYaw * mYawSpin + mYawPhase);

    BlockGlowElement& quad = mElements[0];
    if (mVariant == 0) {
        quad.mPointsX[0] = -mSize;
        quad.mPointsX[1] = mSize;
        quad.mPointsX[2] = mSize;
        quad.mPointsX[3] = -mSize;
        quad.mPointsY[0] = -mSize;
        quad.mPointsY[1] = -mSize;
        quad.mPointsY[2] = mSize;
        quad.mPointsY[3] = mSize;
        RotateQuadUv(yaw, mUvRadiusU, mUvRadiusV);
    } else if (mVariant == 1) {
        // Правый нижний угол берёт сумму курса и угла до округления во float, левый - после
        const double tilt  = static_cast<double>(yaw) + angle;
        const float tiltF  = static_cast<float>(tilt);
        const float lower0 = static_cast<float>(static_cast<double>(tiltF) * mSize - static_cast<double>(mSize) * 0.031f);
        const float lower1 = static_cast<float>((tilt + 0.031f) * mSize);
        quad.mPointsX[0]   = lower0;
        quad.mPointsX[1]   = lower1;
        quad.mPointsX[2]   = -lower0;
        quad.mPointsX[3]   = -lower1;
        const float bottom = mSize * -2.0f;
        const float top    = mSize + mSize;
        quad.mPointsY[0]   = bottom;
        quad.mPointsY[1]   = bottom;
        quad.mPointsY[2]   = top;
        quad.mPointsY[3]   = top;
        quad.mRingU[0]     = 0.45f;
        quad.mRingU[1]     = 0.55f;
        quad.mRingU[2]     = 0.55f;
        quad.mRingU[3]     = 0.45f;
        quad.mRingV[0]     = 1.0f;
        quad.mRingV[1]     = 1.0f;
        quad.mRingV[2]     = 0.0f;
        quad.mRingV[3]     = 0.0f;
    }
    // Прочие variant квад не заполняют; эмиттер даёт только 0 и 1

    const double dist     = (cam - mEmitPos).Length();
    const double fogStart = renderer->mFogStartNorm * 0.5f;
    EffectMaterialOverride effect;
    effect.SetTransparency(static_cast<float>(ClampUnit((dist - fogStart) / (renderer->mFogEndNorm - fogStart))));
    effect.mEmissive = true;

    return RenderParticle(renderFlags, renderer, &effect);
}

void EmitLightGlow(const Vector3* pos, const Vector3* dir, float size, const ColPoint* contact, int32 kind, const PoseInterpolation::Anchor& anchor, int32 lamp, uint32 tick) {
    const Vector3 toCam = (gTheGamePtr->mViewPos - dVector3(*pos)).ToVector3();
    const double dist   = toCam.Length();

    double ground;
    if (contact && !(IsZeroOrNaN(contact->mHitPoint.x) && IsZeroOrNaN(contact->mHitPoint.y) && IsZeroOrNaN(contact->mHitPoint.z))) {
        ground            = std::fabs(static_cast<double>(pos->z) - contact->mHitPoint.z);
        const float limit = size * 4.0f;
        // NaN-высота остаётся
        if (ground > limit) {
            ground = limit;
        }
    } else {
        ground = size * 4.0;
    }

    const double t   = ClampUnit((dist - 10.0f) / (100.0f - 10.0f));
    const float sz   = static_cast<float>((1.0 - t) * (static_cast<double>(size) + size) + t * ground);
    const float cosA = static_cast<float>(dir->DotD(toCam) / dist);
    // NaN - выход
    if (!(cosA >= 0.001f)) {
        return;
    }
    const double facing = !(cosA >= 0.17f) ? cosA * 5.8823528f : 1.0;
    const float scale   = static_cast<float>(facing * sz * 0.85f);

    auto emit = [pos, &anchor, lamp, tick](float spriteSize, int32 variant, Material** frames, int32 shiftLevel) {
        if (PoolNode* const node = PoolAlloc(0xBC, gLightGlowPool)) {
            new (node) LightGlowParticle(pos, spriteSize, variant, frames, shiftLevel, anchor, lamp, tick);
        }
    };

    switch (kind) {
        case kLampStop:
            emit(scale * 1.5f, 0, &gMatLgStop, 1);
            emit(scale * 1.5f, 1, &gMatLgStop, 0);
            break;
        case kLampHead:
            emit(scale, 0, &gMatLgHead, 1);
            emit(scale, 1, &gMatLgHead, 0);
            break;
        case kLampReverse:
            emit(scale * 1.5f, 0, &gMatLgRvrs, 2);
            emit(scale * 1.5f, 1, &gMatLgRvrs, 0);
            break;
        default:
            break;
    }
}
