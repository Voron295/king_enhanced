#include "SpriteTextBox.h"

#include "core/GameClock.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "ui/Font.h"

#include <cstring>

SpriteTextBox::SpriteTextBox(char* inputTextPtr, int maxLen)
    : Sprite("", 0) {
    mStoreString = inputTextPtr;
    mMaxLen      = maxLen;
}

// 0x5C02B0 - размер поля ввода: kDrawTexture - по текстуре, kDrawMask - по маске; текст
// не измеряется. left/top обнуляются до ветвления, поэтому без текстуры и маски right/bottom
// доживают с прошлого пересчёта и клампятся ниже
void SpriteTextBox::UpdateRect() {
    int flags  = mFlags;
    mRect.top  = 0;
    mRect.left = 0;

    if ((flags & kDrawTexture) != 0) {
        Texture* tex = mSpriteData[0].mTexture;
        if (!tex) {
            return;
        }
        mRect.right  = tex->mWidth - 1;
        mRect.bottom = tex->mHeight - 1;
    } else if ((flags & kDrawMask) != 0) {
        Mask* mask = mSpriteData[0].mMask;
        if (!mask) {
            return;
        }
        mRect.right  = static_cast<uint16>(mask->mWidth) - 1;
        mRect.bottom = static_cast<uint16>(mask->mHeight) - 1;
    }

    if (mRect.right < 0) {
        mRect.right = 0;
    }
    if (mRect.bottom < 0) {
        mRect.bottom = 0;
    }
}

// Период мигания каретки 300 мс
static const float kCaretBlinkScale = 1.0f / 300.0f;

// 0x5C0320 - рамка, текст с прокруткой так, чтобы каретка влезала в поле, и мигающая каретка
// из трёх горизонталей - только у поля в фокусе (kStateFocused) и при ignoreDisabled
int SpriteTextBox::Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) {
    Sprite::Draw(a2, x, y, ignoreDisabled);
    if (!mFont1) {
        return 0;
    }

    const int limitX = mRect.right - mFrameInset + x - 4;
    int textX        = mRect.left + mFrameInset + x + 4;
    const int textY  = y + mRect.top + (mRect.bottom - 2 * mFrameInset - mRect.top) / 2 + mFont1->mDefaultCharHeight / 2 + mFrameInset;

    char* text    = mStoreString;
    const int len = static_cast<int>(strlen(text));
    if (len < mCursorPos) {
        mCursorPos = len;
    }

    int caretOffset = mFont1->GetTextLenN(text, mCursorPos);
    int caretWidth;
    if (text[mCursorPos] == '\0') {
        caretWidth = mFont1->mDefaultCharWidth;
    } else {
        caretWidth = mFont1->GetGlyphWidth(static_cast<uint8>(text[mCursorPos]));
    }

    int skip = 0;
    if (caretWidth + caretOffset + textX > limitX) {
        int overflow = caretWidth - limitX + caretOffset + textX;
        while (overflow > 0) {
            overflow -= mFont1->GetGlyphWidth(static_cast<uint8>(text[skip]));
            ++skip;
        }
        caretOffset = mFont1->GetTextLenN(text + skip, mCursorPos - skip);
    }

    DrawMenuTextClipped(a2, textX, textY, limitX - textX, mFont1, text + skip, mSpriteData[mStateFlags & kStateIndexMask].mTextColor, 0);

    const int blink = static_cast<int>(GameTimeMs() * kCaretBlinkScale) % 2;
    if (blink && (mStateFlags & kStateFocused) != 0 && ignoreDisabled) {
        const int x2    = caretWidth + caretOffset + textX;
        const int x1    = textX + caretOffset;
        const int color = mSpriteData[StateHover].mTextColor;
        DrawHLine(a2, textY, x1, x2, SurfaceColor::Index(static_cast<uint8>(color)));
        DrawHLine(a2, textY - 1, x1, x2, SurfaceColor::Index(static_cast<uint8>(color)));
        DrawHLine(a2, textY - 2, x1, x2, SurfaceColor::Index(static_cast<uint8>(color)));
    }
    return 0;
}

// 0x5C0000 - редактор строки ввода: flags != 0 - ввод символа (kEvChar), flags == 0 -
// управляющие клавиши (kEvKeyDown). kClearOnFirstInput - поле только что получило фокус,
// очистить при первом вводе
int SpriteTextBox::KeyPressed(int keyId, int flags) {
    if (!mStoreString) {
        return keyId;
    }

    if (flags) {
        // Ввод печатного символа
        if (mFlags & kClearOnFirstInput) {
            mFlags &= ~kClearOnFirstInput;
            mCursorPos    = 0;
            *mStoreString = 0;
        }
        if (keyId >= 32 && keyId <= 255) {
            if (mCursorPos < mMaxLen - 2) {
                if (mStoreString[mCursorPos] == 0) {
                    mStoreString[mCursorPos + 1] = 0;
                }
                mStoreString[mCursorPos] = static_cast<char>(keyId);
                mCursorPos++;
            }
        }
        return keyId;
    }

    // Управляющие клавиши
    switch (keyId) {
        case 8: // Backspace - удалить символ перед кареткой со сдвигом хвоста влево
            mFlags &= ~kClearOnFirstInput;
            if (mCursorPos <= 0) {
                return keyId | kEventHandled;
            }
            mCursorPos--;
            if (mStoreString[mCursorPos] == 0) {
                return keyId | kEventHandled;
            }
            {
                int i   = mCursorPos;
                char* p = &mStoreString[i];
                do {
                    *p = p[1];
                    i++;
                    p = &mStoreString[i];
                } while (*p);
            }
            return keyId | kEventHandled;

        case 13: // Enter - подтвердить ввод, вернуть id спрайта
            mFlags &= ~kClearOnFirstInput;
            return mSpriteId | kEventHandled;

        case 37: // Left - каретка влево
            mFlags &= ~kClearOnFirstInput;
            if (mCursorPos > 0) {
                mCursorPos--;
            }
            return keyId | kEventHandled;

        case 39: // Right - каретка вправо (не дальше конца строки)
            mFlags &= ~kClearOnFirstInput;
            if (mStoreString[mCursorPos] != 0) {
                mCursorPos++;
            }
            return keyId | kEventHandled;

        case 46: // Delete - удалить символ под кареткой со сдвигом хвоста влево
            mFlags &= ~kClearOnFirstInput;
            if (mStoreString[mCursorPos] == 0) {
                return keyId | kEventHandled;
            }
            {
                int i   = mCursorPos;
                char* p = &mStoreString[i];
                do {
                    *p = p[1];
                    i++;
                    p = &mStoreString[i];
                } while (*p);
            }
            return keyId | kEventHandled;

        case 190: // поглотить без действия
            return keyId | kEventHandled;

        default:
            return keyId;
    }
}
