#include "OvlBase.h"

// 0x5EDB10
OvlBase::OvlBase(int32 numChildren, GameModule* module) {
    mGameModule       = module;
    mTotalSizeCPU     = 0;
    mFlags            = 0;
    mParent           = nullptr;
    mName             = nullptr;
    mMaxChildrenCount = numChildren;
    if (numChildren) {
        mChildren = new OvlBase*[numChildren];
        for (int32 i = 0; i < numChildren; ++i) {
            mChildren[i] = nullptr;
        }
    } else {
        mChildren = nullptr;
    }
    mChildrenCount = 0;
}

// 0x5EDD90. Рекурсивно удаляет каждого добавленного ребёнка через его
// виртуальный деструктор (mChildren[i] полиморфны - Cluster/Overlay), затем
// освобождает массив-слот детей и строку имени. Обход по mChildrenCount (реально
// добавленные), не mMaxChildrenCount. Дерево строгое (у ребёнка ровно один
// mParent - ctor OverlayModule ловит повторное использование), поэтому каждый
// узел освобождается однократно. Массивы указателей без cookie -> delete[].
OvlBase::~OvlBase() {
    for (int32 i = 0; i < mChildrenCount; ++i) {
        delete mChildren[i];
    }
    delete[] mChildren;
    delete[] mName;
}

// 0x5EE290
bool OvlBase::AddChild(OvlBase* child) {
    if (mChildrenCount >= mMaxChildrenCount) {
        return false;
    }
    if (child->mParent) {
        return false;
    }
    child->mParent              = this;
    mChildren[mChildrenCount++] = child;
    return true;
}

// 0x5EDF20 - загрузка CPU-данных
bool OvlBase::Reinit() {
    if (!MarkLoaded()) {
        return false;
    }
    NotifyLoaded();
    return true;
}

bool OvlBase::MarkLoaded() {
    if ((mFlags & OVL_DATA_LOADED) != 0) {
        return false;
    }
    mFlags |= OVL_DATA_LOADED;
    for (int i = 0; i < mMaxChildrenCount; ++i) {
        mChildren[i]->Reinit();
    }
    return true;
}

void OvlBase::NotifyLoaded() {
    if (mParent) {
        mParent->OnChildReinit(this);
    }
}

// 0x5EDE10 - базовая переадресация: узел без собственной логики пробрасывает
// уведомление родителю. Без проверки mParent: на нетерминальных узлах он
// всегда есть (терминируют переопределённые Cluster/Overlay)
void OvlBase::OnChildReinit(OvlBase* child) {
    mParent->OnChildReinit(child);
}

// 0x5EDA90 - базовая переадресация сигнала аллокации родителю
void OvlBase::OnChildAllocSurfaces(OvlBase* child) {
    mParent->OnChildAllocSurfaces(child);
}

// 0x5EDEE0 - деинициализация CPU-данных: снимает OVL_DATA_LOADED, рекурсивно вниз
bool OvlBase::Deinit() {
    if (!(mFlags & OVL_DATA_LOADED)) {
        return false;
    }
    mFlags &= ~OVL_DATA_LOADED;
    for (int32 i = 0; i < mMaxChildrenCount; ++i) {
        mChildren[i]->Deinit();
    }
    return true;
}

// 0x5EDF70 - освобождение GPU-поверхностей: снимает OVL_SURFACES_ALLOCATED, вниз
bool OvlBase::ReleaseSurfaces() {
    if (!(mFlags & OVL_SURFACES_ALLOCATED)) {
        return false;
    }
    mFlags &= ~OVL_SURFACES_ALLOCATED;
    for (int32 i = 0; i < mMaxChildrenCount; ++i) {
        mChildren[i]->ReleaseSurfaces();
    }
    return true;
}

// 0x5EDFB0 - выделение GPU-поверхностей: рекурсивно вниз, затем сигнал родителю
// (OnChildAllocSurfaces освобождает поверхности соседей), затем ставит флаг.
// Порядок важен: OVL_SURFACES_ALLOCATED ставится после сигнала, иначе
// родительский обработчик освободил бы только что выделенные поверхности узла
bool OvlBase::AllocSurfaces() {
    if (mFlags & OVL_SURFACES_ALLOCATED) {
        return false;
    }
    for (int32 i = 0; i < mMaxChildrenCount; ++i) {
        mChildren[i]->AllocSurfaces();
    }
    if (mParent) {
        mParent->OnChildAllocSurfaces(this);
    }
    mFlags |= OVL_SURFACES_ALLOCATED;
    return true;
}
