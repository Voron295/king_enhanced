#include "SpriteText.h"

#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "platform/Events.h"
#include "ui/Font.h"

SpriteText::SpriteText(const char* text, int flags, int id)
    : Sprite(text, flags) {
    if ((flags & kDrawFill) != 0) {
        mFlags |= kDrawFrame;
    } else if ((flags & kDrawFillTranslucent) != 0) {
        mFlags |= kDrawFrameTranslucent;
    }
    mSpriteId = id;
}

// 0x5BF840 - размер по содержимому первого SpriteData: kDrawTexture - по текстуре,
// kDrawMask - по маске, иначе - по ширине текста; kDrawFrameAny - авто-выравнивание.
// Без текстуры или маски rect не трогается вовсе (left/top обнуляются внутри ветки)
void SpriteText::UpdateRect() {
    int flags = mFlags;
    if ((flags & kDrawTexture) != 0) {
        Texture* tex = mSpriteData[0].mTexture;
        if (!tex) {
            return;
        }
        mRect.top    = 0;
        mRect.left   = 0;
        mRect.right  = tex->mWidth - 1;
        mRect.bottom = tex->mHeight - 1;
    } else if ((flags & kDrawMask) != 0) {
        Mask* mask = mSpriteData[0].mMask;
        if (!mask) {
            return;
        }
        mRect.top    = 0;
        mRect.left   = 0;
        mRect.right  = static_cast<uint16>(mask->mWidth) - 1;
        mRect.bottom = static_cast<uint16>(mask->mHeight) - 1;
    } else {
        mRect.top    = 0;
        mRect.left   = 0;
        mRect.right  = mFont1->GetProportionalTextLen(mText) + mRect.left + 4;
        mRect.bottom = mFont1->mDefaultCharHeight + mRect.top + 4;
    }

    if ((mFlags & kDrawFrameAny) != 0) {
        mFrameInset = 1;
    }
    if (mRect.right < mRect.left) {
        mRect.right = mRect.left;
    }
    if (mRect.bottom < mRect.top) {
        mRect.bottom = mRect.top;
    }
}

// 0x5BF900 - сначала базовая отрисовка спрайта (результат отбрасывается), затем текст.
// Без шрифта работы нет. kTextAlignLeft - прижать влево (left + mFrameInset + 3), kTextAlignRight -
// вправо (right - mFrameInset - длина - 3), иначе по центру рамки. По вертикали - по центру, но половина
// высоты строки прибавляется: DrawMenuText принимает нижнюю границу строки. SpriteData - текущего
// состояния: при ignoreDisabled mStateFlags & kStateIndexMask, иначе только kStateActive. Возврат 0
int SpriteText::Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) {
    // Смещения полей базы, на которые опирается тело

    Sprite::Draw(a2, x, y, ignoreDisabled);
    if (!mFont1) {
        return 0;
    }

    const int textLen = mFont1->GetProportionalTextLen(mText);
    if ((mFlags & kTextAlignLeft) != 0) {
        x += mRect.left + mFrameInset + 3;
    } else if ((mFlags & kTextAlignRight) != 0) {
        x += mRect.right - mFrameInset - textLen - 3;
    } else {
        x += (mRect.right - 2 * mFrameInset - mRect.left) / 2 - textLen / 2 + mRect.left + mFrameInset;
    }
    y += (mRect.bottom - 2 * mFrameInset - mRect.top) / 2 + mFont1->mDefaultCharHeight / 2 + mRect.top + mFrameInset;

    const int state = ignoreDisabled ? (mStateFlags & kStateIndexMask) : (mStateFlags & kStateActive);
    DrawMenuText(a2, x, y, mFont1, mText, mSpriteData[state].mTextColor, 0);
    return 0;
}

// 0x5BFA40
int SpriteText::ProcessEvent(int eventId, int x, int y) {
    if (eventId == platform::kEvLButtonDown) {
        if (mIsDisabled) {
            return platform::kEvLButtonDown;
        }
        mStateFlags |= kStateActive;
        SetCapturedSprite(this, x, y);
        return mSpriteId | kEventHandled | kEventPressed;
    }

    if (eventId == platform::kEvLButtonUp) {
        if (mIsDisabled) {
            return platform::kEvLButtonUp;
        }
        ClearCapturedSprite();
        if (AreCoordsOn(x, y)) {
            mStateFlags &= ~kStateActive;
            return mSpriteId | kEventHandled;
        }
        return mSpriteId | kEventHandled | kEventReleasedOutside;
    }

    return eventId;
}

// 0x5BFAF0
int SpriteText::HitTest(int x, int y) {
    if (this != gCapturedSprite) {
        return AreCoordsOn(x, y) != 0;
    }

    // Захваченный спрайт всегда под курсором, но подсветка зависит от попадания
    if (AreCoordsOn(x, y)) {
        mStateFlags |= kStateActive;
    } else {
        mStateFlags &= ~kStateActive;
    }
    return 1;
}

// 0x5BFA10
int SpriteText::KeyPressed(int keyId, int flags) {
    if (!flags && keyId == platform::kKeyReturn) {
        if (mIsDisabled) {
            return platform::kKeyReturn;
        }
        return mSpriteId | kEventHandled;
    }

    return keyId;
}
