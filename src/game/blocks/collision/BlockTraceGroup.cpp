#include "game/blocks/collision/BlockTraceGroup.h"

#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"

// Сброс бита Hidden, зануление bounding-сферы и раздачу материалов делает вызыватель
// (TraceManager::AttachToContainer)
BlockTraceGroup::BlockTraceGroup()
    : BlockEffectGroup("_TDTN") {
}

// 0x4BCC00 - слот 12. Результат базового Render не читается: блок рисует свои батчи в любом случае и возвращает 1
int BlockTraceGroup::Render(int renderFlags, Renderer* renderer) {
    if (renderFlags & (kDrawDepthOnly | kDrawNoEffects)) {
        return 1;
    }
    BlockEffectGroup::Render(renderFlags, renderer);

    for (int32 layer = 0; layer < kLayerCount; ++layer) {
        if (mBatchCount[layer] <= 0) {
            continue;
        }

        scene3d::MaterialDesc material;
        if (renderer->DescribeMaterial(mMaterials[layer], 1, &material)) {
            for (int32 batch = 0; batch < mBatchCount[layer]; ++batch) {
                // Пустой батч пропускается, но слот всё равно израсходован
                if (mBatchVertexCounts[layer][batch] <= 0) {
                    continue;
                }
                scene3d::DynamicDraw draw;
                draw.mFormat      = scene3d::VertexFormat::Lit1;
                draw.mVertices    = mBatchVertices[layer][batch];
                draw.mVertexCount = static_cast<uint32>(mBatchVertexCounts[layer][batch]);
                draw.mCull        = scene3d::CullOverride::None;
                rhi::CountEffectDraw(rhi::kEffectTrace, draw.mVertexCount);
                renderer->GetScene().DrawDynamic(material, draw);
            }
        }

        // Обнуляется внутри ветки: у слоя, который в этом кадре ничего не опубликовал, счётчик и так ноль
        mBatchCount[layer] = 0;
    }
    return 1;
}
