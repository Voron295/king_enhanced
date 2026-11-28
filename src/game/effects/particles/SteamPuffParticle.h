#pragma once
#include "game/effects/particles/SmokePuffParticle.h"

class NodePool;

// Клуб пара пожара: как клуб дыма, но ветер сносит его чуть слабее
class SteamPuffParticle : public SmokePuffParticle {
public:
    using SmokePuffParticle::SmokePuffParticle;

    // 0x59BF90
    void Update() override;
};

// 0x6F6A9C - пул клубов пара (создаёт InitUnManager)
extern NodePool* gSteamPuffPool;
