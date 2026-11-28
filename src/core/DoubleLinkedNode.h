#pragma once
#include "core/common.h"

#include <iostream>

// Базовый двусвязный узел, vtable 0x64D81C. Виртуалы - сериализация цепочки
class DoubleLinkedNode {
public:
    DoubleLinkedNode* mPrev {};
    DoubleLinkedNode* mNext {};

    DoubleLinkedNode()          = default;
    virtual ~DoubleLinkedNode() = default;
    // Создаёт новый узел и вычитывает его из файла; this не используется
    virtual DoubleLinkedNode* CreateFromFile(FILE* f);
    // Маркер 0xFFFE + флаги наличия mNext/mPrev
    virtual int WriteChainToFile(FILE* f);
    // Парный читатель; несовпадение маркера = exit(0)
    virtual int ReadChainFromFile(FILE* f);
    // Виртуальный вызов WriteChainToFile
    virtual int Write(FILE* f);

    DoubleLinkedNode* InsertAfter(DoubleLinkedNode* after);
    void Remove();
};
