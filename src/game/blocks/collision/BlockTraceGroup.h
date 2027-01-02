#pragma once
#include "game/blocks/BlockEffectGroup.h"
#include "game/blocks/model/EffectVertex.h"

class Material;

// BlockTraceGroup - агрегатор следов шин на земле ("_TDTN", тип 5, один список детей, vtable 0x64C358).
// Создаётся и привязывается к контейнеру "afterthis" методом TraceManager::AttachToContainer. Геометрию не хранит:
// вершины лежат в буферах TraceNode, а сюда каждый кадр публикуются ссылки на них (указатель буфера и число
// вершин). Render рисует накопленные батчи и обнуляет счётчики. Два слоя следа ("trace0"/"trace1"), у каждого
// свой материал
class BlockTraceGroup : public BlockEffectGroup {
public:
    // Слоёв (и материалов) два
    static const int32 kLayerCount = 2;
    // Ёмкость массивов батчей на слой. Заполняется не больше одного: публикатор гейтит по `> 9`, а узел в кольце
    // менеджера всегда один
    static const int32 kMaxBatches = 11;

    // Материал слоя; копируется из менеджера при создании блока
    Material* mMaterials[kLayerCount] {};
    // Буфер вершин батча (указывает внутрь буфера TraceNode)
    EffectVertex* mBatchVertices[kLayerCount][kMaxBatches] {};
    // Сколько вершин рисовать из этого батча
    int32 mBatchVertexCounts[kLayerCount][kMaxBatches] {};
    // Сколько батчей опубликовано за кадр; Render обнуляет
    int32 mBatchCount[kLayerCount] {};

    BlockTraceGroup();

    // 0x4BCC00 - слот 12. TRIANGLELIST, culling выключен на время прохода, CLIPPING включается принудительно
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override { CollectAsRoot(collector); }
};
