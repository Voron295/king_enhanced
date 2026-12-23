#pragma once
#include "BlockBase.h"

class BlockContainer : public BlockBase {
    friend class BlockBase; // BlockBase::Remove обращается к mChildren/mChildrenCount напрямую

private:
    BlockBase** mChildren;
    int mChildrenCount;

protected:
    BlockBase* GetChildListHead(int id) const { return mChildren[id]; }

public:
    // Дети списка id в порядке обхода (при kDrawReverse - от хвоста к голове)
    template <class Visit>
    void VisitChildren(int id, int renderFlags, Visit visit);

    BlockContainer(const char* name, BlockType type, int childCount);
    ~BlockContainer() override;

    int AddBlock(int id, BlockBase* block) override;
    BlockBase* InsertBlock(int id, BlockBase* block, BlockBase* insertAfter) override;
    int TraverseTree(BlockVisitCallback callback, void* data) override;
    int GetSubBlocksCount() override;
    BlockBase* GetSubBlockAt(int id) override;
    void UpdateBoundingSphere() override;

    // Читает детей контейнера из .b3d (маркеры GameModule::kB3d*). expectedCount - "бюджет" детей из файла,
    // realCount - фактическое число слотов (если != mChildrenCount, массив пересоздается)
    int LoadChildren(FILE* f, int32 expectedCount, int32 realCount, void* data1, void* data2); // 0x5F1D70

    // Рисует список детей id (при kDrawReverse - от хвоста к голове)
    void RenderChildList(int id, int renderFlags, Renderer* data); // 0x5F2040
    // Собирает список детей id в том же порядке
    void CollectChildList(int id, int renderFlags, RenderCollector& collector);
    // Коллизия по списку детей id; при colFlags & 8 из всех попаданий выбирается
    // ближайшее (плюс статистика времени в ColPoint/глобалах)
    int ProcessColPointChildList(int id, int colFlags, ColPoint& point); // 0x5F21A0
    // Обход списка детей id виртуальным PreRender
    // (при kDrawReverse - от хвоста к голове)
    void PreRenderChildList(int id, int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer); // 0x5F20C0

    static BlockBase* FindBlockByName(BlockContainer* container, const char* name);

    template <typename T>
    static T* FindBlockByName(BlockContainer* container, const char* name) {
        return static_cast<T*>(FindBlockByName(container, name));
    }
};

template <class Visit>
void BlockContainer::VisitChildren(int id, int renderFlags, Visit visit) {
    if (id >= mChildrenCount || id < 0) {
        return;
    }

    BlockBase* child = mChildren[id];
    if (!child) {
        return;
    }
    if (renderFlags & kDrawReverse) {
        // Обратный порядок: от хвоста к голове
        while (child->mNext) {
            child = static_cast<BlockBase*>(child->mNext);
        }
        for (; child; child = static_cast<BlockBase*>(child->mPrev)) {
            visit(child);
        }
    } else {
        for (; child; child = static_cast<BlockBase*>(child->mNext)) {
            visit(child);
        }
    }
}

// Контекст визитора поиска блока по имени: живёт между FindBlockByName и её колбэком
struct BlockSearchData {
    const char* name;
    int len; // -1 = полное сравнение strcmp, > 0 = strncmp по len
    BlockBase* found;
};

// 0x5EF2C0 - визитор поиска; вызывателей два: BlockContainer::FindBlockByName (дерево контейнера)
// и GameModule::FindBlockByName (дерево модуля)
int FindBlockByNameCallback(BlockBase* block, void* data);
