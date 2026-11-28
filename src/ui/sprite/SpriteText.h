#pragma once
#include "Sprite.h"

// 0x651838
class SpriteText : public Sprite {
public:
    SpriteText(const char* text, int flags, int id);

    void UpdateRect() override;
    int Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) override;
    int ProcessEvent(int eventId, int x, int y) override;
    int HitTest(int x, int y) override;
    int KeyPressed(int keyId, int flags) override;
};
