#include "game/effects/particles/WindLeafParticle.h"

#include "core/KingRand.h"
#include "game/blocks/BlockBase.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/NodePool.h"
#include "game/effects/particles/WindDustParticle.h"
#include "game/marine/MarineGlobals.h"
#include "game/marine/MarineNode.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/GameModule.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"

#include <cmath>
#include <new>
#include <stddef.h>

NodePool* gWindLeafPool = nullptr; // 0x6F6AC4

namespace {

// Покомпонентно (float)(v * s), s без округления до float
Vector3 ScaleD(const Vector3& v, double s) {
    return {static_cast<float>(v.x * s), static_cast<float>(v.y * s), static_cast<float>(v.z * s)};
}

// 0x4B87E0 / 0x4B8830 - имя модуля машины игрока начинается с одной из двух пар букв
int32 IsPlayerModulePrefix(char a0, char a1, char b0, char b1) {
    if (!gViewerInstance || !gViewerInstance->mAttachedVehicle) {
        return 0;
    }
    const GameModule* const module = gViewerInstance->mAttachedVehicle->GetEmbeddedBlock()->mModule;
    if (!module || !module->mModuleName) {
        return 0;
    }
    const char* const name = module->mModuleName;
    return (name[0] == a0 && name[1] == a1) || (name[0] == b0 && name[1] == b1);
}

} // namespace

// Яркость дня умножается на 255 без округления до float
uint8 DaylightGrayChannel() {
    return static_cast<uint8>(static_cast<int32>(static_cast<double>(gWeatherTask->mDayBrightness) * 0.75f * 255.0f));
}

WindLeafParticle::WindLeafParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float size, Material** frames, int32 frameCount)
    : ScaledParticle(game, pos, size, size, size, size, frames, frameCount, static_cast<float>(static_cast<uint32>(frameCount)) * 0.25f, 4.0f, 100) {

    mEmitPos = *pos;
    mFlags |= 1;
    mVelocity = *velocity;

    const float countF = static_cast<float>(static_cast<uint32>(frameCount));
    mFrameBias         = static_cast<int32>(std::floor(VisualRand() * static_cast<double>(countF) * kKingRandScale));
    if (mFrameBias > frameCount - 1) {
        mFrameBias = frameCount - 1;
    }

    mUvSpin = static_cast<float>((VisualRand() * static_cast<double>(kKingRandScale) + 1.0f) * kParticleSpinPi);
}

void WindLeafParticle::Update() {
    const float dt = static_cast<float>(mGame->mGlobalRate);
    // Ноль и NaN - без торможения
    if (mDrag < 0.0f || mDrag > 0.0f) {
        const Vector3 step = -mVelocity.Normalized() * mDrag * dt;
        mVelocity += step;
        // Остановка только при упорядоченном > 0
        if (mVelocity.DotD(step) > 0.0) {
            mDrag     = 0.0f;
            mVelocity = gZeroVector;
            mLifetime = 0.0f;
        }
    }

    const Vector3 axis  = mVelocity.Cross(gWorldUp).Normalized();
    const double radius = mVelocity.Length() * 0.025f;
    mFlutterPhase       = static_cast<float>(static_cast<double>(dt) * mFlutterSpin + mFlutterPhase);
    const Vector3 lift  = ScaleD(gWorldUp, radius) * static_cast<float>(std::sin(static_cast<double>(mFlutterPhase)));
    const Vector3 swing = ScaleD(ScaleD(axis, radius), std::cos(static_cast<double>(mFlutterPhase)));
    // Спираль прибавляется к позиции целиком каждый кадр, а не приращением
    mPosition           = ((mPosition + mVelocity * dt) + swing) + lift;
    const double floorZ = static_cast<double>(mEmitPos.z) + 0.25f;
    // NaN-высота остаётся
    if (floorZ > mPosition.z) {
        mPosition.z = static_cast<float>(floorZ);
    }
    mPos.center = mPosition;

    mUvAngle = static_cast<float>(mUvSpin * mGame->mGlobalRate + mUvAngle);
    RotateQuadUv(mUvAngle, mUvRadiusU, mUvRadiusV);
    AnimParticleNode::Update();
}

int WindLeafParticle::Render(int renderFlags, Renderer* renderer) {
    const uint8 gray = DaylightGrayChannel();
    EffectMaterialOverride effect;
    effect.mSetFlags = MATERIAL_USE_COL;
    effect.SetTransparency(0.0f);
    effect.SetColor(RGB {gray, gray, gray});
    return RenderParticle(renderFlags, renderer, &effect);
}

void EmitWindDebris(const Vector3* pos, const Vector3* normal, const Vector3* velocity, float speed, uint32 count, float size, float flutterSpin, int32 leaves, int32 dry) {
    // NaN уходит к gWorldRight
    Vector3 tangent;
    if (normal->x > 0.01f || normal->y > 0.01f) {
        tangent = normal->Cross(gWorldUp);
    } else {
        tangent = normal->Cross(gWorldRight);
    }
    tangent                = tangent.Normalized();
    const Vector3 binormal = normal->Cross(tangent).Normalized();

    for (uint32 i = 0; i < count; ++i) {
        const float r1        = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        const float pieceSize = static_cast<float>(((VisualRand() * static_cast<double>(kKingRandScale) - r1) * 0.1f + 1.0f) * size);
        const float r3        = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        const float r4        = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        Vector3 dir           = binormal * r3 + tangent * r4;
        const float r5        = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        dir *= static_cast<float>(((VisualRand() * static_cast<double>(kKingRandScale) - r5) * 1.5f + 1.0f) * speed);
        const float r7      = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        const float inherit = static_cast<float>((VisualRand() * static_cast<double>(kKingRandScale) - r7) * 1.5f + 1.0f);
        dir += *velocity * inherit;

        if (dry) {
            if (!leaves) {
                continue;
            }
            // NaN-настройка листьев не даёт
            if (gWindLeavesEnabled > 0.5f && !gMarineNode->GetMasterMode() && !IsPlayerModulePrefix('a', 'a', 't', 'r') && !IsPlayerModulePrefix('d', 'b', 'a', 'c')) {
                PoolNode* const node = PoolAlloc(0xCC, gWindLeafPool);
                if (!node) {
                    return;
                }
                WindLeafParticle* const leaf = new (node) WindLeafParticle(gTheGamePtr, pos, &dir, pieceSize, gLeaveMaterials, gLeaveMaterialsCount);
                leaf->SetFlutterSpin(flutterSpin);
            }
            if (gWindDustEnabled > 0.5f && VisualRand() * static_cast<double>(kKingRandScale) > 0.75f) {
                PoolNode* const node = PoolAlloc(0xD4, gWindDustPool);
                if (!node) {
                    return;
                }
                const Vector3 dustVelocity = gViewerInstance->mAttachedVehicle->GetTask()->mVelocity + dir;
                // Кадр - предпоследний материал пыли; при меньше чем двух материалах - чтение перед началом таблицы
                WindDustParticle* const dust = new (node) WindDustParticle(gTheGamePtr, pos, &dustVelocity, pieceSize * 75.0f, &gDustMaterials[gDustMaterialsCount - 2], 1, 1);
                dust->SetFlutterSpin(flutterSpin);
            }
        }

        if (leaves && !dry && gWindLeavesEnabled > 0.5f && VisualRand() * static_cast<double>(kKingRandScale) > 0.75f) {
            PoolNode* const node = PoolAlloc(0xD4, gWindDustPool);
            if (!node) {
                return;
            }
            const Vector3 wetVelocity   = gViewerInstance->mAttachedVehicle->GetTask()->mVelocity + dir;
            Material** const frame      = &gDustMaterials[gDustMaterialsCount - 2];
            WindDustParticle* const wet = new (node) WindDustParticle(gTheGamePtr, pos, &wetVelocity, pieceSize * 75.0f, frame, 1, 0);
            wet->SetFlutterSpin(flutterSpin);
        }
    }
}
