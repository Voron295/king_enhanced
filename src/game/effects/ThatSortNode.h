#pragma once
#include "game/blocks/BlockContainer.h"

#include <vector>

// Элемент буфера сортировки: блок и его глубина в пространстве вида
struct ThatSortEntry {
    BlockBase* mBlock;
    float mDepth; // y позиции блока после матрицы вида
};

// Контейнер-сортировщик "__ThatSortNode" (glow/фары, частицы): рисует свой
// единственный список детей и блоки текущего вида по глубине этого вида;
// список при этом не меняется.
// Читают TheGame::UpdateForegroundStage и TractorVehicle::UpdateLightsAndState_
class ThatSortNode : public BlockContainer {
public:
    // 0x592FE0
    explicit ThatSortNode(const char* name);

    // 0x593210 - номер списка игнорируется, всё идёт в список 0
    int AddBlock(int id, BlockBase* block) override;
    // 0x5930A0
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override;

    // Блок только для текущего вида: в список не вешается, рисуется и сортируется
    // вместе с детьми, пока не сменится вид
    void AddViewBlock(BlockBase* block);
    // Владелец блоков вида освобождает или переиспользует их
    void ClearViewBlocks() { mViewBlocks.clear(); }

private:
    // Сбросить блоки вида, если они поставлены за другой вид
    void SyncViewBlocks();
    // Дети и блоки вида по глубине вида с полной матрицей full; false - сортировать нечего
    template <class Visit>
    bool VisitSorted(int renderFlags, const Matrix& full, Visit visit);

    std::vector<ThatSortEntry> mSortBuffer;
    std::vector<BlockBase*> mViewBlocks;
    uint32 mViewSerial {};
};
