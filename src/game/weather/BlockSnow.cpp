#include "BlockSnow.h"

#include "graphics/Material.h"
#include "graphics/Renderer.h"

// 0x4C0A00
BlockSnow::BlockSnow() {
    mVertices = nullptr;
}

// 0x4C0A80
BlockSnow::~BlockSnow() {
    delete[] mVertices;
    mVertices = nullptr;
}

// 0x4C0B40
int32 BlockSnow::Init(BlockBase* parent, Material* material, int32 particles, int32 listId) {
    mVertices = new WeatherVertex[3 * particles + 1];
    if (!mVertices) {
        return 0x80004005; // E_FAIL
    }
    return Attach(parent, material, particles, listId);
}

// 0x4C0DA0
int BlockSnow::Render(int renderFlags, Renderer* renderer) {
    if (renderFlags & (kDrawDepthOnly | kDrawNoEffects)) {
        return 0;
    }
    if (!mVertexCount) {
        return BlockParticleBatch::Render(renderFlags, renderer);
    }
    DrawParticles(renderer, kDrawKeyed);
    return BlockParticleBatch::Render(renderFlags, renderer);
}
