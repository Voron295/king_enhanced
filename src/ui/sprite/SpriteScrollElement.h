#pragma once
#include "SpriteText.h"

// 0x6517D0 - дочерний элемент скроллера (стрелка или ползунок): при нажатии сбрасывает
// активность всех соседних элементов
class SpriteScrollElement : public SpriteText {
public:
    SpriteScrollElement(const char* text, int flags, int id)
        : SpriteText(text, flags, id) {
    }

    int ProcessEvent(int eventId, int x, int y) override;

    // 0x5BE800 - базовое поведение Sprite
    int KeyPressed(int keyId, int flags) override { return keyId; }
};
