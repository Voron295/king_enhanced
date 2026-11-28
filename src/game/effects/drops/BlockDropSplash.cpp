#include "game/effects/drops/BlockDropSplash.h"

#include "graphics/Material.h"
#include "graphics/Renderer.h"

// 0x4C2980 - буфер выделен скалярным new, поэтому и освобождается скалярно
BlockDropSplash::~BlockDropSplash() {
    delete[] mVertices;
    mVertices = nullptr;
}

// 0x4C2A30
int BlockDropSplash::Render(int renderFlags, Renderer* renderer) {
    if (renderFlags & (kDrawDepthOnly | kDrawNoEffects)) {
        return 0;
    }
    if (mVertexCount == 0) {
        return BlockParticleBatch::Render(renderFlags, renderer);
    }

    DrawParticles(renderer, kDrawKeyed);

    return BlockParticleBatch::Render(renderFlags, renderer);
}
