#include "TaskParticlesBlock.h"

#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/Vector3.h"

// Контейнер типа 5 с одним списком детей
TaskParticlesBlock::TaskParticlesBlock(const char* name)
    : BlockEffectGroup(name) {
}

// Интерполяция цвет-ключей частицы по фазе (phase = 1.0 - life, растёт 0->1 по мере старения). Две линейные
// секции со сшивкой на 0.8: phase < 0.8 - lerp(key0, key1, phase*1.25), иначе lerp(key1, key2, (phase-0.8)*5.0).
// Упаковка ARGB (каналы в памяти A,R,G,B), float->int усечением к нулю, без клампа каналов
static uint32 InterpParticleColor(float phase, const float* k0, const float* k1, const float* k2) {
    const float* a;
    const float* b;
    float t;
    if (phase < 0.8f) {
        t = phase * 1.25f;
        a = k0;
        b = k1;
    } else {
        t = (phase - 0.8f) * 5.0f;
        a = k1;
        b = k2;
    }
    uint32 color = 0;
    for (int32 i = 0; i < 4; ++i) {
        float c = (b[i] - a[i]) * t + a[i];
        color   = (color << 8) | (uint32)(int32)(c * 255.0f);
    }
    return color;
}

// 0x5945F0 - отрисовка частиц линиями-стриками (LINELIST): 2 вершины на частицу, от renderPos до
// renderPos + streak, streak = clamp(velocity * -0.04, длина <= 0.25). Цвет концов сдвинут по фазе на 0.0095.
// Сначала база рисует список 0; при отбраковке (возврат 0) - ранний выход. Буфер вмещает 8190 вершин
// (4095 частиц), лишние отбрасываются
int TaskParticlesBlock::Render(int renderFlags, Renderer* renderer) {
    if ((renderFlags & (kDrawDepthOnly | kDrawNoEffects)) || !BlockEffectGroup::Render(renderFlags, renderer)) {
        return 0;
    }

    ParticleNode* node          = mActiveList;
    scene3d::ColorVertex* verts = mVertices;
    int32 vertCount             = 0; // число записанных вершин (2 на частицу)

    while (node) {
        Vector3 streak = node->mVelocity * -0.04f;
        if (streak.Length() > 0.25) {
            streak = streak.Normalized() * 0.25f;
        }

        verts[vertCount].pos       = node->mRenderPos;
        verts[vertCount].color     = InterpParticleColor(1.0f - node->mLife,
            node->mColorKey0,
            node->mColorKey1,
            node->mColorKey2);
        verts[vertCount + 1].pos   = node->mRenderPos + streak;
        verts[vertCount + 1].color = InterpParticleColor(1.0f - (node->mLife - 0.0095f),
            node->mColorKey0,
            node->mColorKey1,
            node->mColorKey2);

        vertCount += 2;
        if (vertCount >= 8190) {
            break;
        }
        node = node->mNext;
    }

    scene3d::MaterialDesc material;
    if (vertCount && renderer->DescribeMaterial(mMaterial, 0, &material)) {
        material.mEmissive = true;
        scene3d::DynamicDraw draw;
        draw.mTopology    = rhi::Topology::Lines;
        draw.mVertices    = verts;
        draw.mVertexCount = static_cast<uint32>(vertCount);
        rhi::CountEffectDraw(rhi::kEffectSparks, draw.mVertexCount);
        renderer->GetScene().DrawDynamic(material, draw);
    }
    return 1;
}
