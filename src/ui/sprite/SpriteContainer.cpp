#include "SpriteContainer.h"

#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "platform/Events.h"
#include "ui/Font.h"

// 0x702F68 - callback "сменился активный спрайт" (ставится меню-кодом); null, если не зарегистрирован
static void (*gSetActiveSpriteCb)(SpriteContainer*, Sprite*) = nullptr;

Sprite* gMenuHoverSprite     = nullptr; // 0x702F5C
MenuHoverCb gSetMenuActiveCb = nullptr; // 0x702F6C

// 0x67F3D8 - гейт авто-активации ребёнка под курсором в HitTest; писателя нет, всегда 0
static int gHoverAutoActivate = 1;

SpriteContainer::SpriteContainer(const char* name, int flags)
    : Sprite(name, flags) {
}

SpriteContainer::~SpriteContainer() {
    if (mChildren) {
        for (auto* i = static_cast<Sprite*>(mChildren->mNext); i; i = static_cast<Sprite*>(mChildren->mNext)) {
            i->Remove();
            delete i;
        }
        delete mChildren;
    }
}

Sprite* SpriteContainer::GetChildOnCoords(int x, int y) {
    if (IsDisabled()) {
        return nullptr;
    }

    Sprite* child;
    for (child = mChildren; child; child = static_cast<Sprite*>(child->mNext)) {
        if (!child->IsDisabled() && child->AreCoordsOn(x, y)) {
            break;
        }
    }
    return child;
}

// 0x5BDAE0
Sprite* SpriteContainer::GetChildById(int id) {
    for (Sprite* child = mChildren; child; child = static_cast<Sprite*>(child->mNext)) {
        if (child->IsContainer()) {
            Sprite* found = static_cast<SpriteContainer*>(child)->GetChildById(id);
            if (found) {
                return found;
            }
        } else if (child->GetSpriteId() == id) {
            return child;
        }
    }
    return nullptr;
}

// 0x5BDF10 - grid-раскладка детей по столбцам. columns >= 0 - число столбцов (строк на столбец
// ceil(N/columns)); columns < 0 - явное число строк на столбец. Ячейки выравниваются по наибольшей
// ширине и высоте ребёнка; xOffset/yOffset - зазоры (отрицательные - "прижать" через наибольший размер)
void SpriteContainer::SplitChildrenToCols(int columns, int xOffset, int yOffset) {
    if ((mFlags & kDrawFrameAny) != 0) {
        mFrameInset = 1;
    }

    int childrenCount = 0;
    for (Sprite* c = mChildren; c; c = static_cast<Sprite*>(c->mNext)) {
        childrenCount++;
    }

    int rowsPerCol;
    if (columns >= 0) {
        rowsPerCol = childrenCount / columns + (childrenCount % columns != 0 ? 1 : 0);
    } else {
        rowsPerCol = -columns;
    }

    int maxW = 0;
    int maxH = 0;
    for (Sprite* c = mChildren; c; c = static_cast<Sprite*>(c->mNext)) {
        int w = c->mRect.right - c->mRect.left;
        if (maxW < w) {
            maxW = w;
        }
        int h = c->mRect.bottom - c->mRect.top;
        if (maxH < h) {
            maxH = h;
        }
    }

    if (xOffset < 0) {
        xOffset = -(xOffset + maxW);
    }
    if (yOffset < 0) {
        yOffset = -(yOffset + maxH);
    }

    Sprite* node = mChildren;
    int colX     = mFrameInset; // X-база текущего столбца
    int index    = 0;
    if (node) {
        while (true) {
            int rowY = mFrameInset; // Y-позиция внутри столбца
            if (index < childrenCount) {
                while (true) {
                    node->mRect.left += colX;
                    node->mRect.right = maxW + colX;
                    node->mRect.top += rowY;
                    node->mRect.bottom = maxH + rowY;
                    ++index;
                    if (index % rowsPerCol == 0) {
                        break; // столбец заполнен
                    }
                    rowY += yOffset + maxH;
                    node = static_cast<Sprite*>(node->mNext);
                    if (index >= childrenCount) {
                        goto afterColumn;
                    }
                }
                rowY += yOffset + maxH;
            }
        afterColumn:
            if (!node || !node->mNext) {
                break;
            }
            colX += xOffset + maxW;
            node = static_cast<Sprite*>(node->mNext);
            if (!node) {
                break;
            }
        }
    }

    RecalcBoundsFromContent();
}

// 0x5BDC10 - режим по mFlags: kDrawTexture - размер по текстуре, kDrawMask - по маске, иначе -
// по тексту; kDrawFrameAny - авто-выравнивание
void SpriteContainer::RecalcBoundsFromContent() {
    mRect.top  = 0;
    mRect.left = 0;
    int flags  = mFlags;
    if ((flags & kDrawTexture) != 0) {
        Texture* tex = mSpriteData[0].mTexture;
        if (tex) {
            mRect.right  = tex->mWidth - 1;
            mRect.bottom = tex->mHeight - 1;
        }
    } else if ((flags & kDrawMask) == 0) {
        mRect.right  = mFont1->GetProportionalTextLen(mText) + mRect.left + 4;
        mRect.bottom = mFont1->mDefaultCharHeight + mRect.top + 4;
    } else {
        Mask* mask = mSpriteData[0].mMask;
        if (mask) {
            mRect.right  = (uint16)mask->mWidth - 1;
            mRect.bottom = (uint16)mask->mHeight - 1;
        }
    }

    if (mRect.right < mRect.left) {
        mRect.right = mRect.left;
    }
    if (mRect.bottom < mRect.top) {
        mRect.bottom = mRect.top;
    }

    int maxRight  = 0;
    int maxBottom = 0;
    for (Sprite* c = mChildren; c; c = static_cast<Sprite*>(c->mNext)) {
        if (maxRight < c->mRect.right) {
            maxRight = c->mRect.right;
        }
        if (maxBottom < c->mRect.bottom) {
            maxBottom = c->mRect.bottom;
        }
    }
    if (maxRight > mRect.right) {
        mRect.right = maxRight;
    }
    if (maxBottom > mRect.bottom) {
        mRect.bottom = maxBottom;
    }
    if ((mFlags & kDrawFrameAny) != 0) {
        mFrameInset = 1;
    }
}

// 0x5BDD00 - выставить прямоугольник по содержимому (с фолбэком на SpriteData[1]) и сдвинуть
// детей в локальные координаты (относительно left/top контейнера)
void SpriteContainer::RecalculatePos() {
    int flags = mFlags;
    if ((flags & kDrawTexture) != 0) {
        Texture* tex = mSpriteData[0].mTexture;
        if (!tex) {
            tex = mSpriteData[1].mTexture;
        }
        if (tex) {
            mRect.right  = tex->mWidth + mRect.left - 1;
            mRect.bottom = tex->mHeight + mRect.top - 1;
        }
    } else if ((flags & kDrawMask) == 0) {
        mRect.right  = mFont1->GetProportionalTextLen(mText) + mRect.left + 4;
        mRect.bottom = mFont1->mDefaultCharHeight + mRect.top + 4;
    } else {
        Mask* mask = mSpriteData[0].mMask;
        if (!mask) {
            mask = mSpriteData[1].mMask;
        }
        if (mask) {
            mRect.right  = (uint16)mask->mWidth + mRect.left - 1;
            mRect.bottom = (uint16)mask->mHeight + mRect.top - 1;
        }
    }

    if (mRect.right < mRect.left) {
        mRect.right = mRect.left;
    }
    if (mRect.bottom < mRect.top) {
        mRect.bottom = mRect.top;
    }
    // Сдвиг детей в локальные координаты относительно (left, top)
    for (Sprite* c = mChildren; c; c = static_cast<Sprite*>(c->mNext)) {
        c->mRect.left -= mRect.left;
        c->mRect.right -= mRect.left;
        c->mRect.top -= mRect.top;
        c->mRect.bottom -= mRect.top;
    }
    if ((mFlags & kDrawFrameAny) != 0) {
        mFrameInset = 1;
    }
}

// 0x5BE0C0 - вертикальная раскладка детей в столбец: выровнять ширину всех по наибольшей,
// распределить по вертикали; offset - доп. вертикальный зазор
void SpriteContainer::ShiftX(int offset) {
    if ((mFlags & kDrawFrameAny) != 0) {
        mFrameInset = 1;
    }
    int maxW = 0;
    for (Sprite* c = mChildren; c; c = static_cast<Sprite*>(c->mNext)) {
        int w = c->mRect.right - c->mRect.left;
        if (maxW < w) {
            maxW = w;
        }
    }
    int y = mFrameInset;
    for (Sprite* c = mChildren; c; c = static_cast<Sprite*>(c->mNext)) {
        c->mRect.left += mFrameInset;
        int bottom = c->mRect.bottom;
        c->mRect.top += y;
        c->mRect.bottom = y + bottom;
        int newBottom   = c->mRect.bottom;
        c->mRect.right  = maxW + mFrameInset;
        y += offset + newBottom - c->mRect.top;
    }
    RecalcBoundsFromContent();
}

// 0x5BDE70 - горизонтальная раскладка детей в ряд: выровнять высоту всех по наибольшей,
// распределить по горизонтали; offset - доп. горизонтальный зазор
void SpriteContainer::ShiftY(int offset) {
    if ((mFlags & kDrawFrameAny) != 0) {
        mFrameInset = 1;
    }
    int maxH = 0;
    for (Sprite* c = mChildren; c; c = static_cast<Sprite*>(c->mNext)) {
        int h = c->mRect.bottom - c->mRect.top;
        if (maxH < h) {
            maxH = h;
        }
    }
    int x = mFrameInset;
    for (Sprite* c = mChildren; c; c = static_cast<Sprite*>(c->mNext)) {
        c->mRect.left += x;
        c->mRect.right += x;
        c->mRect.top += mFrameInset;
        int right       = c->mRect.right;
        c->mRect.bottom = maxH + mFrameInset;
        x += offset + right - c->mRect.left;
    }
    RecalcBoundsFromContent();
}

// 0x5BF700
void SpriteContainer::UpdateRect() {
    ShiftX(4);
}

// 0x5BE580
int SpriteContainer::AreCoordsOn(int x, int y) {
    if (GetChildOnCoords(x - mRect.left, y - mRect.top)) {
        return 1;
    }
    return Sprite::AreCoordsOn(x, y);
}

// Погашенный контейнер детей не обновляет
void SpriteContainer::UpdateState() {
    if (mIsDisabled && !mDrawWhenDisabled) {
        return;
    }
    for (Sprite* i = mChildren; i; i = static_cast<Sprite*>(i->mNext)) {
        i->UpdateState();
    }
}

// 0x5BE160
int SpriteContainer::Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) {
    if (mIsDisabled && !mDrawWhenDisabled) {
        return 0;
    }

    if (mChildren) {
        Sprite* child = mChildren;
        while (!child->mCapturedMouse) {
            child = static_cast<Sprite*>(child->mNext);
            if (!child) {
                break;
            }
        }
        if (child) {
            child->Draw(a2, x + mRect.left, y + mRect.top, ignoreDisabled);
            return 1;
        }
    }

    Sprite::Draw(a2, x, y, ignoreDisabled);
    for (Sprite* i = mChildren; i; i = static_cast<Sprite*>(i->mNext)) {
        bool isActive = ignoreDisabled && i == mActive;
        i->Draw(a2, mRect.left + x, mRect.top + y, isActive);
    }
    return 0;
}

// 0x5BE440 - событие уходит ребёнку, захватившему мышь, или ребёнку под курсором;
// kEvLButtonDown делает ребёнка активным
int SpriteContainer::ProcessEvent(int eventId, int x, int y) {
    if (mIsDisabled) {
        return eventId;
    }

    // Есть ребёнок, захвативший мышь, - событие уходит только ему
    Sprite* captured = mChildren;
    if (captured) {
        while (!captured->mCapturedMouse) {
            captured = static_cast<Sprite*>(captured->mNext);
            if (!captured) {
                break;
            }
        }
    }
    if (captured) {
        int lx = x - mRect.left;
        int ly = y - mRect.top;
        if (captured->AreCoordsOn(lx, ly)) {
            return captured->ProcessEvent(eventId, lx, ly);
        }
        return kEventHandled;
    }

    Sprite* child = GetChildOnCoords(x - mRect.left, y - mRect.top);
    int result    = eventId;
    if (child) {
        if (eventId == platform::kEvLButtonDown) {
            SetChildActive(child);
            result = platform::kEvLButtonDown;
        }
        if (child == mActive) {
            return mActive->ProcessEvent(result, x - mRect.left, y - mRect.top);
        }
    }
    return result;
}

// 0x5BE5C0 - проверка попадания курсора: делегирует захватившему мышь ребёнку или ребёнку
// под координатами, попутно обновляет hover-подсветку меню
int SpriteContainer::HitTest(int x, int y) {
    if (mIsDisabled) {
        return 0;
    }

    int lx = x - mRect.left;
    int ly = y - mRect.top;

    Sprite* captured = mChildren;
    if (captured) {
        while (!captured->mCapturedMouse) {
            captured = static_cast<Sprite*>(captured->mNext);
            if (!captured) {
                break;
            }
        }
    }
    if (captured) {
        return captured->HitTest(lx, ly);
    }

    Sprite* child = GetChildOnCoords(lx, ly);
    if (!child) {
        return 0;
    }

    if (gHoverAutoActivate && !gCapturedSprite && (child->GetFlags() & kNoHoverActivate) == 0) {
        SetChildActive(child);
    }
    if (gMenuHoverSprite != child && !gCapturedSprite && !child->IsContainer()) {
        gMenuHoverSprite = child;
        if (gSetMenuActiveCb) {
            gSetMenuActiveCb(this, child);
        }
    }
    return child->HitTest(lx, ly);
}

// 0x5BE240 - клавиша сперва уходит активному ребёнку; если тот не поглотил (kEventHandled)
// и flags == 0 - навигация фокусом (Tab, стрелки)
int SpriteContainer::KeyPressed(int keyId, int flags) {
    Sprite* active = mActive;
    if (!active) {
        return keyId;
    }
    if (mIsDisabled) {
        return keyId;
    }

    int result = active->KeyPressed(keyId, flags);
    if (result & kEventHandled) {
        return result;
    }
    if (flags) {
        return keyId;
    }

    switch (keyId) {
        case 9: { // Tab - следующий фокусируемый; активируем лишь при контейнерах
            Sprite* next = static_cast<Sprite*>(mActive->mNext);
            if (!next) {
                next = mChildren;
            }
            int i;
            for (i = 0; i < 1000; i++) {
                if ((next->GetFlags() & kNotFocusable) == 0 && !next->mIsDisabled) {
                    break;
                }
                next = static_cast<Sprite*>(next->mNext);
                if (!next) {
                    next = mChildren;
                }
            }
            if (i == 1000) {
                return kEventHandled;
            }
            if (mActive->IsContainer() || next->IsContainer()) {
                SetChildActive(next);
            }
            return keyId;
        }
        case 37:   // Left
        case 38: { // Up - предыдущий фокусируемый
            Sprite* prev = mActive;
            if (prev->mPrev) {
                prev = static_cast<Sprite*>(prev->mPrev);
            } else {
                while (prev->mNext) {
                    prev = static_cast<Sprite*>(prev->mNext);
                }
            }
            int j;
            for (j = 0; j < 1000; j++) {
                if ((prev->GetFlags() & kNotFocusable) == 0 && !prev->mIsDisabled) {
                    break;
                }
                prev = static_cast<Sprite*>(prev->mPrev);
                if (!prev) {
                    prev = mActive;
                    while (prev->mNext) {
                        prev = static_cast<Sprite*>(prev->mNext);
                    }
                }
            }
            if (j != 1000) {
                SetChildActive(prev);
            }
            return kEventHandled;
        }
        case 39:   // Right
        case 40: { // Down - следующий фокусируемый
            Sprite* next = static_cast<Sprite*>(mActive->mNext);
            if (!next) {
                next = mChildren;
            }
            int k;
            for (k = 0; k < 1000; k++) {
                if ((next->GetFlags() & kNotFocusable) == 0 && !next->mIsDisabled) {
                    break;
                }
                next = static_cast<Sprite*>(next->mNext);
                if (!next) {
                    next = mChildren;
                }
            }
            if (k == 1000) {
                return kEventHandled;
            }
            SetChildActive(next);
            return kEventHandled;
        }
        default:
            return keyId;
    }
}

// 0x5BDB80 - вставить child: без after - в голову, с after - после найденного узла.
// Если after - последний узел, вставка разыменовывает null (в меню after никогда не хвост).
// После вставки авто-активируемый (Unknown5) child становится активным
void SpriteContainer::AddChild(Sprite* child, Sprite* after) {
    if (mChildren) {
        if (after) {
            Sprite* p = mChildren;
            for (; p->mNext; p = static_cast<Sprite*>(p->mNext)) {
                if (p == after) {
                    break;
                }
            }
            child->mNext    = p->mNext;
            p->mNext->mPrev = child;
            p->mNext        = child;
            child->mPrev    = p;
        } else {
            child->mNext     = mChildren;
            mChildren->mPrev = child;
            mChildren        = child;
        }
    } else {
        mChildren = child;
    }
    if (child->Unknown5()) {
        SetChildActive(child);
    }
}

// 0x5BDB30 - сменить активного ребёнка: callback (если задан и активный меняется),
// снять kStateFocused с прежнего, взвести новому
void SpriteContainer::SetChildActive(Sprite* child) {
    if (gSetActiveSpriteCb && child != mActive) {
        gSetActiveSpriteCb(this, child);
    }
    if (mActive) {
        mActive->mStateFlags &= ~kStateFocused;
    }
    mActive = child;
    if (child) {
        child->mStateFlags |= kStateFocused;
    }
}

// 0x5BEF50
void SpriteContainer::SetChildDisabledData(const SpriteData* data, int childIndex) {
    Sprite* child = mChildren;
    for (int i = childIndex; i > 0 && child; i--) {
        child = static_cast<Sprite*>(child->mNext);
    }

    if (child) {
        child->mSpriteData[Sprite::StateDisabled] = *data;
    }
}
