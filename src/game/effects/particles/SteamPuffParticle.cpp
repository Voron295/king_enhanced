#include "game/effects/particles/SteamPuffParticle.h"

NodePool* gSteamPuffPool = nullptr; // 0x6F6A9C

void SteamPuffParticle::Update() {
    Drift(0.2f);
}
