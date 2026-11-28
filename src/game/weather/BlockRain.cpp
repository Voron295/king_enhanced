#include "BlockRain.h"

#include "graphics/Material.h"
#include "graphics/Renderer.h"

// 0x4C0A40
BlockRain::BlockRain() {
    mVertices = nullptr;
}

// 0x4C0AB0
BlockRain::~BlockRain() {
    delete[] mVertices;
    mVertices = nullptr;
}

// 0x4C0BA0 - в отличие от BlockSnow::Init сперва запоминает родителя в mGateBlock. Буфер - на
// одну вершину больше ёмкости батча
int32 BlockRain::Init(BlockBase* parent, Material* material, int32 particles, int32 listId) {
    mGateBlock = parent;
    mVertices  = new WeatherVertex[3 * particles + 1];
    if (!mVertices) {
        return 0x80004005; // E_FAIL
    }
    return Attach(parent, material, particles, listId);
}

// 0x4C0CB0. Пустой кадр уходит сразу в базовый Render
int BlockRain::Render(int renderFlags, Renderer* renderer) {
    if (renderFlags & (kDrawDepthOnly | kDrawNoEffects)) {
        return 0;
    }
    if (!mVertexCount) {
        return BlockParticleBatch::Render(renderFlags, renderer);
    }
    DrawParticles(renderer, kDrawKeyed);
    return BlockParticleBatch::Render(renderFlags, renderer);
}
