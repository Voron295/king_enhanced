#include "game/effects/drops/BlockDropStreak.h"

#include "graphics/Material.h"
#include "graphics/Renderer.h"

// 0x4C2980
BlockDropStreak::~BlockDropStreak() {
    delete[] mVertices;
    mVertices = nullptr;
}

// 0x4C2840
int BlockDropStreak::Render(int renderFlags, Renderer* renderer) {
    if (renderFlags & (kDrawDepthOnly | kDrawNoEffects)) {
        return 0;
    }
    if (mVertexCount == 0) {
        return BlockParticleBatch::Render(renderFlags, renderer);
    }

    // Альфа не из текстуры, смешивание всегда
    DrawParticles(renderer, kDrawBlended);

    return BlockParticleBatch::Render(renderFlags, renderer);
}
