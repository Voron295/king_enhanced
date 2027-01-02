#pragma once
#include "OvlBase.h"

// Управляет памятью, которая выделяется для хранения
// текстур, масок и звуков в оверлее
class Overlay : public OvlBase {
protected:
    // Активный (последний реинициализированный) ребёнок; при смене старый
    // деинициализируется через Deinit
    OvlBase* mActiveChild;
    // Общий блок памяти детей (std::malloc), владеет оверлей
    void* mDataPtr;

public:
    Overlay(int count, GameModule* module);
    // Освобождает блок данных оверлея, если он был выделен;
    // массив детей/имя освобождает база ~OvlBase.
    ~Overlay() override;

    bool AddChild(OvlBase* child) override;
    void InitAtMemory(void* ptr) override;
    void OnChildReinit(OvlBase* child) override;
    bool SharesChildMemory() const override { return mDataPtr != nullptr; }
    void OnChildAllocSurfaces(OvlBase* child) override;

    void* GetDataPtr() const { return mDataPtr; }
    void SetDataPtr(void* data) { mDataPtr = data; }
};
