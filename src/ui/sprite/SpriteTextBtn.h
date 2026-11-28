#pragma once
#include "SpriteText.h"

// 0x64DC1C - кнопка радио-группы: выбор снимает kStateActive и kStateMouseDown с соседних кнопок
// и выставляет их себе
class SpriteTextBtn : public SpriteText {
public:
    SpriteTextBtn(const char* text, int flags, int id)
        : SpriteText(text, flags, id) {
    }

    int ProcessEvent(int eventId, int x, int y) override;
    int KeyPressed(int keyId, int flags) override;
};
