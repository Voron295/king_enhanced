#pragma once
#include "core/common.h"
#include "graphics/ModelPiece.h"

#include <vector>

class GameModule;

// Непрозрачные куски моделей вида: проверяют и пишут глубину и не смешиваются, поэтому внутри блока
// их можно переставлять. Одинаковые по состоянию куски блока рисуются одним вызовом: их индексы
// склеиваются в общий список. Заполняет и собирает сборщик вида, рисует Renderer
class OpaqueQueue {
public:
    static constexpr uint32 kNoBlock = ~0u;

    struct Item {
        ModelPiece mPiece;
        uint32 mContext {};
        uint32 mBlock {};
        // Модуль материалов куска; у куска без материала - nullptr
        GameModule* mModule {};
    };
    // Куски mOrder[mBegin .. mBegin + mCount) с одним состоянием, по порядку в буфере вершин. У
    // группы из нескольких кусков - общие индексы от вершины mBaseVertex
    struct Group {
        uint32 mBegin {};
        uint32 mCount {};
        // Самый ранний в обходе кусок группы
        uint32 mFirstItem {};
        uint32 mFirstIndex {};
        uint32 mIndexCount {};
        // Участок буфера от первой вершины группы до последней
        uint32 mBaseVertex {};
        uint32 mVertexSpan {};
    };

    void Clear();
    uint32 AddBlock() { return mBlockCount++; }
    void Add(const Item& item) { mItems.push_back(item); }
    const std::vector<Item>& GetItems() const { return mItems; }

    // Группы и общие индексы. sameContext - по номеру контекста: номер первого контекста, который даёт
    // отрисовке то же состояние
    void Build(const std::vector<uint32>& sameContext);

    const Item& GetItem(const Group& group, uint32 index) const { return mItems[mOrder[group.mBegin + index]]; }
    const std::vector<uint32>& GetIndices() const { return mIndices; }
    uint32 GetGroupCount() const { return static_cast<uint32>(mGroups.size()); }
    // Группы блока: вместе с одинаковыми матрицами, затем по Material::mDrawRank
    template <class Visit>
    void VisitBlock(uint32 block, Visit visit) const {
        for (uint32 i = mBlockBegin[block]; i < mBlockBegin[block + 1]; ++i) {
            visit(mGroups[i]);
        }
    }

private:
    void AppendIndices(const ModelPiece& piece, Group& group);

    std::vector<Item> mItems;
    uint32 mBlockCount {};
    std::vector<uint32> mOrder;
    std::vector<Group> mGroups;
    // Первая группа каждого блока и конец последней
    std::vector<uint32> mBlockBegin;
    std::vector<uint32> mIndices;
};
