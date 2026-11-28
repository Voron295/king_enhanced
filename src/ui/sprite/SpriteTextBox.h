#pragma once
#include "Sprite.h"

// 0x64E160
class SpriteTextBox : public Sprite {
protected:
    char* mStoreString;
    // Лимит ввода: вставка символа разрешена, пока mCursorPos < mMaxLen - 2
    int mMaxLen;
    // Позиция каретки: ++ при вставке/kKeyRight, -- при kKeyBack/kKeyLeft
    int mCursorPos {};

public:
    SpriteTextBox(char* inputTextPtr, int maxLen);

    void UpdateRect() override;
    int Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) override;
    int HitTest(int x, int y) override { return 1; } // 0x5C02A0
    int KeyPressed(int keyId, int flags) override;
};
