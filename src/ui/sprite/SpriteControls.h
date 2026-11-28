#pragma once
#include "SpriteText.h"

// 0x64DBE8 - неинтерактивный текст-контрол (метка строки настроек): клик игнорируется
class SpriteControls : public SpriteText {
public:
    SpriteControls(const char* text, int flags)
        : SpriteText(text, flags, -1) {
    }

    int ProcessEvent(int eventId, int x, int y) override { return eventId; }
};
