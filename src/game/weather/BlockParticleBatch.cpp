#include "BlockParticleBatch.h"

#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/scene3d/Scene3D.h"

// 0x4C09B0
BlockParticleBatch::BlockParticleBatch()
    : BlockEffectGroup("CRenderer") {
    mVertexCount = 0;
    mMaxVertices = 0;
}

// 0x4C0AE0
BlockParticleBatch::~BlockParticleBatch() {
    mVertexCount = 0;
    mMaxVertices = 0;
    BlockBase::Remove();
}

// 0x4C0C00 - хвост инициализации, общий для BlockRain::Init и BlockSnow::Init. Прицепление идёт
// через виртуальный AddBlock родителя.
int32 BlockParticleBatch::Attach(BlockBase* parent, Material* material, int32 particles, int32 listId) {
    mMaterial    = material;
    mMaxVertices = 3 * particles;
    for (Material& variant : mDrawMaterials) {
        variant               = *material;
        variant.mTransparency = 1.0f;
    }
    mDrawMaterials[kDrawKeyed].mFlags |= MATERIAL_NOZWRITE | MATERIAL_HAS_TTX;
    mDrawMaterials[kDrawBlended].mFlags = (mDrawMaterials[kDrawBlended].mFlags | MATERIAL_NOZWRITE | MATERIAL_IS_TRANSPARENT) & ~MATERIAL_HAS_TTX;
    return parent->AddBlock(listId, this);
}

// 0x4C29D0 - прицепление обоих блоков кластера TaskDrops. Буфер - на одну вершину больше
// ёмкости батча; список всегда 0 (оба блока цепляются к контейнеру "afterThis").
int32 BlockParticleBatch::InitDropBatch(BlockBase* parent, Material* material, int32 particles) {
    mVertices = new WeatherVertex[3 * particles + 1];
    if (!mVertices) {
        return 0x80004005; // E_FAIL
    }
    return Attach(parent, material, particles, 0);
}

// 0x4C0C40
void BlockParticleBatch::PushVertex(const Vector3* pos, const uint32* color, float u, float v) {
    if (mVertexCount == mMaxVertices) {
        return;
    }
    WeatherVertex& dst = mVertices[mVertexCount];
    dst.pos            = *pos;
    dst.color          = *color;
    dst.u              = u;
    dst.v              = v;
    ++mVertexCount;
}

void BlockParticleBatch::DrawParticles(Renderer* renderer, DrawVariant variant) {
    // Батч кадра рисует только главный вид: кабина и зеркала его не видят
    if (gFrameRenderer.GetView() != FrameView::Main) {
        return;
    }
    scene3d::MaterialDesc material;
    if (!renderer->DescribeMaterial(&mDrawMaterials[variant], 0, &material)) {
        return;
    }
    scene3d::DynamicDraw draw;
    draw.mFormat      = scene3d::VertexFormat::PositionColorUv;
    draw.mTopology    = rhi::Topology::Triangles;
    draw.mVertices    = mVertices;
    draw.mVertexCount = static_cast<uint32>(mVertexCount);
    if (draw.mVertexCount != 0) {
        rhi::CountEffectDraw(rhi::kEffectWeather, draw.mVertexCount);
    }
    gScene3D.DrawDynamic(material, draw);
}

// 0x4C0E90
int BlockParticleBatch::Render(int renderFlags, Renderer* renderer) {
    return BlockEffectGroup::Render(renderFlags, renderer);
}
