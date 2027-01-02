#pragma once
#include "game/blocks/BlockEffectGroup.h"
#include "game/effects/particles/ParticleSystemElement.h"
#include "game/tasks/Task.h"
#include "math/Vector3.h"

class Material;
class ParticleSpray;
class Renderer;
class TheGame;

// Задача системы частиц ("particlesystemtask"): тикает один залп комьев грязи и рисует его
// из дерева сцены; когда залп выгорел, удаляет его и себя
class TaskParticleSystem : public Task, public BlockEffectGroup {
public:
    // 0x5CF0F0 - блок вешается в parent, а без него - на передний план сцены
    TaskParticleSystem(TheGame* game, const char* materialName, BlockContainer* parent);
    // 0x5CF2E0
    ~TaskParticleSystem() override;

    // 0x5CF380
    void OnEffects() override;
    // 0x5CF280
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override { CollectAsRoot(collector); }

    // 0x56EF50 - комья грязи из-под колеса; variant 0 - серые, иначе оливковые
    static void Create(Vector3 pos, Vector3 dir, double speed, int32 variant);

private:
    // 0x5CF360
    void RenderParticles();

    ParticleSpray* mSpray;
    TheGame* mTheGame;
    ParticleRenderContext mRenderContext;
    Material* mMaterial;
};
