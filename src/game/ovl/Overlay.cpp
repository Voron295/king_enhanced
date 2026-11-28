#include "Overlay.h"

#include <cstdlib>

// 0x5EE160
Overlay::Overlay(int count, GameModule* module)
    : OvlBase(count, module) {
    mActiveChild = nullptr;
    mDataPtr     = 0;
}

// 0x5EE1B0. Освобождает блок данных оверлея, если он выделен. Строку имени,
// массив и рекурсию по детям делает база ~OvlBase.
Overlay::~Overlay() {
    if (mDataPtr) {
        std::free(mDataPtr);
        mDataPtr = nullptr;
    }
}

// 0x5EE2D0
bool Overlay::AddChild(OvlBase* child) {
    auto result = OvlBase::AddChild(child);
    if (result && child->GetCpuSize() > mTotalSizeCPU) {
        mTotalSizeCPU = child->GetCpuSize();
    }
    return true;
}

// 0x5EE330
void Overlay::InitAtMemory(void* ptr) {
    for (int i = 0; i < mChildrenCount; i++) {
        mChildren[i]->InitAtMemory(ptr);
    }
}

// 0x5EE1F0 - активный ребёнок сменился: старого деинициализировать (Deinit),
// запомнить нового, выставить flag1, всплыть выше. Проверка mParent обрывает
// всплытие на корне-оверлее: базовый OvlBase::OnChildReinit форвардит без неё.
void Overlay::OnChildReinit(OvlBase* child) {
    if (!child) {
        return;
    }
    if (mActiveChild != child) {
        if (mActiveChild) {
            mActiveChild->Deinit();
        }
        mActiveChild = child;
    }
    mFlags |= OVL_DATA_LOADED;
    if (mParent) {
        mParent->OnChildReinit(this);
    }
}

// 0x5EE230 - ребёнок выделил поверхности: освободить поверхности всех детей
// оверлея (у активного flag2 ещё не выставлен - это no-op), пометить flag2,
// всплыть выше
void Overlay::OnChildAllocSurfaces(OvlBase* child) {
    if (!child) {
        return;
    }
    for (int32 i = 0; i < mMaxChildrenCount; ++i) {
        mChildren[i]->ReleaseSurfaces();
    }
    mFlags |= OVL_SURFACES_ALLOCATED;
    if (mParent) {
        mParent->OnChildAllocSurfaces(this);
    }
}
