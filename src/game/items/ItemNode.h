#pragma once
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/ModelInstanceState.h"
#include "game/items/ItemBase.h"

class TheGame;

// Предмет со своим блоком сцены (0x178): Task-сторона на +0, подобъект
// BlockAnmObj на +0x100 с собственным BlockSpace. ItemBase конструируется первой.
// Две vtable: Task-сторона 0x651358 (12 слотов) и блочная 0x65130C (19 слотов).
class ItemNode : public ItemBase, public BlockAnmObj {
public:
    // 0x158 - индекс объекта в ModuleRegistry сетевой/vr-синхронизации. ctor ставит -1;
    // NetItem::RegisterOnNet потребляет в него gCreatingVehicleVrId, и по полю потом
    // выбирается "серверный" netId. AttachToContainer при индексе >= 0 достаёт VrStateObj.
    int32 mVrIndex;

    // 0x5A4440 - база ItemBase, база BlockAnmObj("", model) на +0x100, собственный
    // BlockSpace, вписывание блока в дерево сцены и Init.
    // mode - режим привязки: 1 = "по объекту" (поза берётся у BlockSpace узла,
    // контейнером становится корень его дерева), иначе прямая привязка к контейнеру.
    ItemNode(TheGame* game, BlockBase* container, BlockBase* anmObj, uint32 phases, float nodeRadius, int32 a7, Matrix pose, int32 mode);

    // Слот 10, 0x5A4680. По mVrIndex (>= 0) достаёт запись из ModuleRegistry игры и
    // связывает её с объектом a1 по имени модуля, затем уходит в Task::DestroyNow.
    virtual void AttachToContainer(void* a1, const char* moduleName);

    // Слот 11, 0x5C0670 - заглушка "вернуть 0"; наследники его не переопределяют.
    virtual int Ret0Stub11();

    // Предмет настраивает своё поддерево в Render и рисует его целиком
    bool CollectsChildren() const override { return false; }
    bool IsOutOfView(Renderer* renderer) override { return IsModelOutOfView(renderer); }
    const ModelInstanceState* GetModelState() const override { return &mModelState; }

    // 0x5A4770 - Remove() у привязанного блока, снос собственного BlockSpace и снятие
    // задачи из планировщика.
    ~ItemNode() override;

protected:
    // Списки блоков-ключей и матрицы узлов модели у этого предмета
    ModelInstanceState mModelState;
};
