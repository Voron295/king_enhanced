#include "game/effects/particles/SmokeParticle.h"

#include "graphics/EffectMaterialOverride.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"

int SmokeParticle::Render(int renderFlags, Renderer* renderer) {
    EffectMaterialOverride effect;
    effect.mClearFlags = MATERIAL_USE_COL;
    return RenderScaled(renderFlags, renderer, effect);
}
