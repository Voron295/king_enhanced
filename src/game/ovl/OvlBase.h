#pragma once
#include "core/DoubleLinkedNode.h"

class GameModule;

// Биты состояния узла overlay (mFlags). Управляются симметричными парами
// операций: OVL_DATA_LOADED - Reinit/Deinit, OVL_SURFACES_ALLOCATED -
// AllocSurfaces/ReleaseSurfaces
enum OvlBaseFlags {
    OVL_DATA_LOADED        = 0x1, // CPU-данные (текстуры/маски/звуки) загружены в RAM
    OVL_SURFACES_ALLOCATED = 0x2, // GPU-поверхности выделены
};

class OvlBase : public DoubleLinkedNode {
public:
    GameModule* mGameModule;
    int mTotalSizeCPU;
    int mFlags;
    int mMaxChildrenCount;
    int mChildrenCount;
    OvlBase** mChildren;
    char* mName;
    OvlBase* mParent;

public:
    OvlBase(int32 childrenCount, GameModule* module);
    // Рекурсивно удаляет детей (их виртуальным dtor'ом), затем освобождает
    // массив детей и строку имени.
    ~OvlBase() override;

    virtual bool AddChild(OvlBase* child);
    virtual void InitAtMemory(void* ptr) {}
    // Уведомление "дочерний узел (ре)инициализирован" - всплывает вверх по
    // дереву. Базовый узел просто пробрасывает родителю (Cluster/Overlay
    // переопределяют).
    virtual void OnChildReinit(OvlBase* child);
    // Всплывающий сигнал "ребёнок выделил GPU-поверхности" (арбитраж общей
    // видеопамяти: соседи освобождаются).
    virtual void OnChildAllocSurfaces(OvlBase* child);
    // Деинициализация CPU-данных: снимает OVL_DATA_LOADED и рекурсивно вниз
    // (обратна Reinit). Возвращает false, если узел уже деинициализирован.
    virtual bool Deinit();
    // Загрузка CPU-данных: ставит OVL_DATA_LOADED, рекурсивно вниз, затем
    // уведомляет родителя (OnChildReinit).
    virtual bool Reinit();
    // Дети узла лежат в одном блоке памяти: загруженный затирает прежнего
    virtual bool SharesChildMemory() const { return false; }

protected:
    // Две половины Reinit: пометить загруженным себя и детей (false - уже загружен) и
    // сообщить родителю
    bool MarkLoaded();
    void NotifyLoaded();

public:
    // Освобождение GPU-поверхностей: снимает OVL_SURFACES_ALLOCATED и вниз.
    virtual bool ReleaseSurfaces();
    // Выделение GPU-поверхностей: рекурсивно вниз, затем сигнал родителю
    // (OnChildAllocSurfaces), затем ставит OVL_SURFACES_ALLOCATED.
    virtual bool AllocSurfaces();

    int GetCpuSize() const { return mTotalSizeCPU; }
};
