#pragma once
#include "core/DoubleLinkedNode.h"
#include "game/core/Pool.h"

class GameModule;

// Элемент пула gResourcePool - 24 байта
class NamedResource : public DoubleLinkedNode {
private:
    char* mName;
    void* mData {};
    GameModule* mModule {};

    friend class NamedResourceStorage;

public:
    void* operator new(size_t);
    void operator delete(void* ptr);

    NamedResource(const char* name);
    ~NamedResource();
};

extern Pool<NamedResource> gResourcePool;
