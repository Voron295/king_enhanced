#pragma once
#include "BlockContainer.h"

class ModelInstanceState;

// Блок-ссылка (файловый тип 21, внутренний 18): контейнер, у которого
// рендерится/коллизится только ОДИН список детей - с номером mActiveList.
// Если имя блока начинается с "refer", номер берется из другого блока
// (mRefTarget, отложенная ссылка по имени из mName+6, разрешается
// NamedResourceStorage::ProcessLink после загрузки) - так группа блоков
// синхронно переключает вариант содержимого.
// Число списков в конструкторе 0 - массив создаёт LoadChildren
class BlockRef : public BlockContainer {
public:
    // Номер активного списка детей
    int32 mActiveList;
    // Блок-источник номера активного списка (только для "refer*")
    BlockRef* mRefTarget;

    BlockRef(const char* name);

    // 0x5E1980 - выставить номер активного списка блоку-ссылке. Статический: принимает любой блок и сам
    // проверяет тип. Молча ничего не делает при null, чужом типе или номере вне [0, GetSubBlocksCount).
    // Вызыватели: скайдом (SceneElement), стекло дворников
    static void SetActiveList(BlockBase* block, int32 list);

    // 0x5E19B0 - номер активного списка блока-ссылки, для null и чужого типа -1. Статический, принимает
    // любой блок
    static int32 GetActiveList(BlockBase* block) {
        if (!block) {
            return -1;
        }
        if (block->mType == BlockType::Ref) {
            return static_cast<BlockRef*>(block)->mActiveList;
        }
        return -1;
    }

    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5F9510
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5F95C0
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F9670
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5F9610

    // Эффективный номер списка: из mRefTarget, если ссылка разрешена. Кламп - до числа списков, а не до
    // последнего индекса: результат может выйти за массив
    int GetEffectiveList();
    // Номер списка у экземпляра модели: запись состояния для источника номера, без неё - эффективный
    int GetInstanceList(const ModelInstanceState* state);
    // Номер списка для отрисовки: подмена рендерера (Renderer::ForceRefList) для источника номера,
    // иначе список экземпляра, чья модель обходится
    int GetRenderList(const RenderCollector& collector);
};
