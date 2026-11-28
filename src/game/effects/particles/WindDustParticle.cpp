#include "game/effects/particles/WindDustParticle.h"

#include "core/KingRand.h"
#include "game/effects/TaskDustColor.h"
#include "game/effects/particles/NodePool.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"

#include <stddef.h>

NodePool* gWindDustPool = nullptr; // 0x6F6AD0

WindDustParticle::WindDustParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float size, Material** frames, int32 frameCount, int32 kind)
    : WindLeafParticle(game, pos, velocity, size, frames, frameCount) {

    mKind          = kind;
    const double r = VisualRand() * static_cast<double>(kKingRandScale);
    // NaN - первый слот
    if (!(r >= 0.33f)) {
        mColorSlot = kDustColorSlot0;
    } else if (!(r >= 0.66f)) {
        mColorSlot = kDustColorSlot1;
    } else {
        mColorSlot = kDustColorSlot2;
    }
}

int WindDustParticle::Render(int renderFlags, Renderer* renderer) {
    EffectMaterialOverride effect;
    effect.mSetFlags = MATERIAL_USE_COL;
    effect.mColorId  = mColorSlot;
    effect.SetTransparency(0.86f);
    return RenderParticle(renderFlags, renderer, &effect);
}
