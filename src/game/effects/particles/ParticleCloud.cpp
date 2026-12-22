#include "game/effects/particles/ParticleCloud.h"

#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"

ParticleCloud::ParticleCloud(double life, Vector3 origin, int32 count, const uint32* colors, const float* xs, const float* ys, const float* zs, double scale)
    : ParticleSystemElement(life), mOrigin(origin), mCount(count) {
    mScale  = scale;
    mPoints = new scene3d::ColorVertex[mCount];
    for (int32 i = 0; i < mCount; ++i) {
        mPoints[i].pos.x = (float)(xs[i] * mScale + mOrigin.x);
        mPoints[i].pos.y = (float)(ys[i] * mScale + mOrigin.y);
        mPoints[i].pos.z = (float)(zs[i] * mScale + mOrigin.z);
        mPoints[i].color = colors[i];
    }
}

ParticleCloud::~ParticleCloud() {
    delete[] mPoints;
}

void ParticleCloud::Update(double dt) {
    mLife -= dt;
}

void ParticleCloud::Render(ParticleRenderContext* ctx) {
    scene3d::DynamicDraw draw;
    draw.mTopology    = rhi::Topology::Points;
    draw.mVertices    = mPoints;
    draw.mVertexCount = static_cast<uint32>(mCount);
    rhi::CountEffectDraw(rhi::kEffectClods, draw.mVertexCount);
    ctx->mScene->DrawDynamic(ctx->mMaterial, draw);
}

void ParticleCloud::ApplyPalette(int32 paletteCount, const uint32* palette, double brightness) {
    for (int32 i = 0; i < mCount; ++i) {
        const uint32 c = palette[i % paletteCount];
        // Без клампа: при brightness > 1 канал переливается в соседний
        const uint32 r   = (uint32)(int32)(((c >> 16) & 0xFF) * brightness);
        const uint32 g   = (uint32)(int32)(((c >> 8) & 0xFF) * brightness);
        const uint32 b   = (uint32)(int32)((c & 0xFF) * brightness);
        mPoints[i].color = (((r << 8) | g) << 8 | b) | (c & 0xFF000000);
    }
}
