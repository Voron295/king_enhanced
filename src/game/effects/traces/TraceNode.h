#pragma once
#include "game/blocks/BlockGenerator.h"
#include "game/blocks/model/EffectVertex.h"

// 0x64C3A4 - узел-хранилище геометрии следов шин ("TraceNode"): блок в дереве, ребёнок
// BlockTraceGroup ("_TDTN"). BlockTraceGroup::Render зовёт базу, та обходит детей, и TraceNode::Render
// публикует буферы в батчи группы; затем группа рисует батчи и обнуляет счётчики. Поэтому вызов
// базы первой строкой в BlockTraceGroup::Render обязателен
class TraceNode : public BlockGenerator {
public:
    // Слоёв следа два (лёгкий/тяжёлый занос), у каждого свой буфер и счётчик
    static const int32 kLayerCount = 2;
    // Ёмкость буфера слоя в вершинах; пишется не больше kVertRing, последняя вершина не используется
    static const int32 kVertCapacity = 1201;
    // Кольцо записи: 1200 кратно 6 (6 вершин на квад), и только это спасает от вылета за буфер
    static const int32 kVertRing = 1200;

    // Буфер вершин слоя (kVertCapacity штук)
    EffectVertex* mVerts[kLayerCount] {};
    // Монотонный счётчик записанных вершин: позиция в кольце - mVertCount % kVertRing,
    // публикуется min(count, kVertRing)
    uint32 mVertCount[kLayerCount] {};

    TraceNode();
    ~TraceNode() override;

    // 0x4BD870 - публикует в блок-родитель указатели на буферы и числа вершин, затем зовёт базу;
    // базовый Render ничего не рисует (mRenderCallback нулевой)
    int Render(int renderFlags, Renderer* renderer) override;
};
