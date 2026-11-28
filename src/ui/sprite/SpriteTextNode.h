#pragma once
#include "core/DoubleLinkedNode.h"

// 0x6518E4 - узел строки списка; деструктор освобождает текст
class SpriteTextNode : public DoubleLinkedNode {
public:
    char* mText {};

    // 0x5C10E0
    ~SpriteTextNode() override { delete[] mText; }
};
