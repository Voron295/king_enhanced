#include "game/effects/particles/WheelSprayParticle.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/NodePool.h"
#include "game/effects/particles/WheelSplashParticle.h"
#include "game/weather/WeatherGlobals.h"
#include "math/EngineAxes.h"

#include <new>

NodePool* gWheelSprayPool = nullptr; // 0x6F6AB4

WheelSprayParticle::WheelSprayParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, const Vector3* normal, float size, Material** frames, int32 frameCount)
    : WetSprayParticle(game, pos, size * 0.5f, size + size, frames, frameCount, static_cast<float>(0.8f / static_cast<double>(static_cast<uint32>(frameCount))), 0.8f) {
    mVelocity      = *velocity - *normal;
    mDrag          = 15.0f;
    const float r1 = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    mUvSpin        = static_cast<float>((r1 - VisualRand() * static_cast<double>(kKingRandScale)) * kParticleSpinPi * 2.0);
}

int WheelSprayParticle::Render(int renderFlags, Renderer* renderer) {
    return RenderWater(renderFlags, renderer, 0.76f);
}

void EmitWheelSpray(Vector3 pos, Vector3 velocity, Vector3 normal, int32 flags, float size) {
    // NaN-настройка и NaN-дождь брызг не дают
    if (!(gWheelSprayEnabled > 0.5f) || !(gWeatherTask->mRainIntensity > 0.2)) {
        return;
    }
    if (gEffectsFrozen || !(flags & 2)) {
        return;
    }
    // Медленнее 5 и NaN - выход
    if (!(velocity.Length() >= 5.0f)) {
        return;
    }

    const float lift        = size * 0.86206901f;
    const float spraySize   = size * 2.5862069f;
    const float splashSize  = size * 4.3103452f;
    const Vector3 raisedPos = pos + gWorldUp * lift;
    // Кадр - последний материал mvapor; при пустой таблице - чтение перед началом таблицы
    Material** const frame = &gMvaporMaterials[gMvaporMaterialsCount - 1];

    if (PoolNode* const node = PoolAlloc(0xC0, gWheelSprayPool)) {
        new (node) WheelSprayParticle(gTheGamePtr, &raisedPos, &velocity, &normal, spraySize, frame, 1);
    }

    PoolNode* const node = PoolAlloc(0xC0, gWheelSplashPool);
    if (!node) {
        return;
    }
    const Vector3 splashPos = raisedPos + normal * 0.15f;
    new (node) WheelSplashParticle(gTheGamePtr, &splashPos, &velocity, &normal, splashSize, frame, 1);
}
