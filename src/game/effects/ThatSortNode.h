#pragma once
#include "game/blocks/BlockContainer.h"
#include "graphics/RenderCollector.h"

#include <vector>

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

    // Блок только для вида с маркером кадра viewMarker: в список не вешается, рисуется и
    // сортируется вместе с детьми в этом виде, пока блоки не поставит другой вид
    void AddViewBlock(BlockBase* block, int32 viewMarker);
    // Владелец блоков вида освобождает или переиспользует их
    void ClearViewBlocks() { mViewBlocks.clear(); }

private:
    // Дети и блоки вида viewMarker по глубине вида с полной матрицей full; false - сортировать нечего
    template <class Visit>
    bool VisitSorted(RenderCollector::SortBuffer& buffer, int renderFlags, const Matrix& full, int32 viewMarker, Visit visit);

    std::vector<BlockBase*> mViewBlocks;
    int32 mViewMarker {};
};
