#include "game/effects/particles/WheelSplashParticle.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"

NodePool* gWheelSplashPool = nullptr; // 0x6F6AB0

WheelSplashParticle::WheelSplashParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, const Vector3* normal, float size, Material** frames, int32 frameCount)
    : WetSprayParticle(game, pos, size, size, frames, frameCount, static_cast<float>(0.75f / static_cast<double>(static_cast<uint32>(frameCount))), 0.3f) {
    (void)normal;
    mVelocity      = *velocity;
    const float r1 = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    mUvAngle       = static_cast<float>((r1 - VisualRand() * static_cast<double>(kKingRandScale)) * kParticleSpinPi * 2.0);
    const float r3 = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    mUvSpin        = static_cast<float>((r3 - VisualRand() * static_cast<double>(kKingRandScale)) * kParticleSpinPi * 2.0);
}

int WheelSplashParticle::Render(int renderFlags, Renderer* renderer) {
    return RenderWater(renderFlags, renderer, 0.81f);
}
