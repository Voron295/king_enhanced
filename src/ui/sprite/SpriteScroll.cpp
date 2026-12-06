#include "SpriteScroll.h"

#include "core/GameClock.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "platform/Events.h"
#include "ui/Font.h"
#include "ui/sprite/SpriteScrollElement.h"

#include <cstdio>
#include <cstring>

namespace {

// Повтор шага зажатой стрелки: задержка до второго шага и период дальше, мс
constexpr double kScrollRepeatDelayMs  = 200.0;
constexpr double kScrollRepeatPeriodMs = 50.0;

} // namespace

// 0x5BE690
SpriteScroll::SpriteScroll(const char* text, int flags, int a4, int a5)
    : SpriteContainer(text, flags) {
    mIsHorizontal = a5;

    AddChild(new SpriteScrollElement("", a4, kElementIncArrow));
    AddChild(new SpriteScrollElement("", a4, kElementSlider));
    AddChild(new SpriteScrollElement("", a4, kElementDecArrow));

    mDrawWhenDisabled = true;
}

// 0x5BED70 - пересчёт геометрии: раздвигает дорожку на размеры элементов, обновляет
// прямоугольники трёх детей (стрелка, ползунок, стрелка) и прижимает замыкающую стрелку к концу дорожки
void SpriteScroll::UpdateRect() {
    mScrollMax += 2 * mElementSize;
    mScrollMin -= mElementSize;

    // Ведущая стрелка
    Sprite* arrowStart = mChildren;
    arrowStart->UpdateRect();
    if (mIsHorizontal == 1) {
        mScrollMin += arrowStart->mRect.right;
    } else {
        mScrollMin += arrowStart->mRect.bottom;
    }

    // Ползунок: его размер вдоль оси уходит в сдвиг замыкающей стрелки
    Sprite* slider = static_cast<Sprite*>(arrowStart->mNext);
    slider->UpdateRect();
    int sliderSize;
    if (mIsHorizontal == 1) {
        mScrollMax += slider->mRect.left - slider->mRect.right;
        sliderSize = slider->mRect.right;
    } else {
        mScrollMax += slider->mRect.left - slider->mRect.bottom;
        sliderSize = slider->mRect.bottom;
    }
    sliderSize -= slider->mRect.left;

    // Замыкающая стрелка
    Sprite* arrowEnd = static_cast<Sprite*>(slider->mNext);
    arrowEnd->UpdateRect();
    if (mIsHorizontal == 1) {
        mScrollMax += arrowEnd->mRect.left - arrowEnd->mRect.right;
    } else {
        mScrollMax += arrowEnd->mRect.left - arrowEnd->mRect.bottom;
    }

    int shift = mScrollMax - mFrameInset + sliderSize;
    if (mIsHorizontal == 1) {
        arrowEnd->mRect.left += shift;
        arrowEnd->mRect.right += shift;
        arrowEnd->mRect.top += mCrossOffset;
        arrowEnd->mRect.bottom += mCrossOffset;
    } else {
        arrowEnd->mRect.left += mCrossOffset;
        arrowEnd->mRect.right += mCrossOffset;
        arrowEnd->mRect.top += shift;
        arrowEnd->mRect.bottom += shift;
    }
}

// Часть 0x5BF300 - протянуть disabled детям, догнать курсор при клике по дорожке, применить шаг
// зажатого элемента и дёрнуть callback
void SpriteScroll::UpdateState() {
    mChildren->mIsDisabled                                     = mIsDisabled;
    static_cast<Sprite*>(mChildren->mNext)->mIsDisabled        = mIsDisabled;
    static_cast<Sprite*>(mChildren->mNext->mNext)->mIsDisabled = mIsDisabled;

    if (mPressedElement == kElementTrackInc || mPressedElement == kElementTrackDec) {
        // Ось X независимо от ориентации
        const int sliderLeft = static_cast<Sprite*>(mChildren->mNext)->mRect.left;
        const int pos        = gCursorX - mRect.left - gCaptureOffsetX;
        if (pos < sliderLeft) {
            mPressedElement = kElementTrackDec;
        } else if (pos > sliderLeft + 4) {
            mPressedElement = kElementTrackInc;
        } else {
            mPressedElement = kElementNone;
            ClearCapturedSprite();
        }
    }

    // Шаг идёт при нажатии, затем, пока зажато, повторяется с задержкой и периодом в миллисекундах:
    // число шагов определяется временем удержания, частота кадров на него не влияет
    const bool stepping = mPressedElement == kElementIncArrow || mPressedElement == kElementTrackInc ||
                          mPressedElement == kElementDecArrow || mPressedElement == kElementTrackDec;
    bool due = false;
    if (stepping) {
        const double now = GameTimeMs();
        if (!(now < mRepeatDueMs)) {
            due            = true;
            mRepeatDueMs   = now + (mRepeatStarted ? kScrollRepeatPeriodMs : kScrollRepeatDelayMs);
            mRepeatStarted = true;
        }
    }

    bool changed = true;
    if (!due) {
        changed = false;
    } else if (mPressedElement == kElementIncArrow) {
        *mValue += static_cast<int16>(mScrollStep);
        if (*mValue > mMaxValue) {
            *mValue = mMaxValue;
        }
    } else if (mPressedElement == kElementTrackInc) {
        *mValue += static_cast<int16>(static_cast<int16>(mScrollStep) << 1);
        if (*mValue > mMaxValue) {
            *mValue = mMaxValue;
        }
    } else if (mPressedElement == kElementDecArrow) {
        *mValue -= static_cast<int16>(mScrollStep);
        if (*mValue < 0) {
            *mValue = 0;
        }
    } else if (mPressedElement == kElementTrackDec) {
        *mValue += static_cast<int16>(static_cast<int16>(mScrollStep) * -2);
        if (*mValue < 0) {
            *mValue = 0;
        }
    } else {
        changed = false;
    }
    if (changed && mScrollCallback) {
        mScrollCallback(mTarget);
    }
}

// Часть 0x5BF300 - поставить ползунок по значению, нарисовать контейнер, у горизонтального -
// подпись по строкам и подчёркивание
int SpriteScroll::Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) {
    Sprite* slider = static_cast<Sprite*>(mChildren->mNext);
    int newX;
    int newY;
    if (mMaxValue != 0) {
        // Целочисленные операнды, усечение к нулю
        const int pos = static_cast<int>(static_cast<double>(mScrollMax - mScrollMin) * *mValue / mMaxValue + mScrollMin);
        if (mIsHorizontal == 1) {
            newX = pos;
            newY = slider->mRect.top;
        } else {
            newX = slider->mRect.left;
            newY = pos;
        }
    } else if (mIsHorizontal == 1) {
        newX = mScrollMin;
        newY = slider->mRect.top;
    } else {
        newX = slider->mRect.left;
        newY = mScrollMin;
    }
    slider->mRect.right += newX - slider->mRect.left;
    slider->mRect.left = newX;
    slider->mRect.bottom += newY - slider->mRect.top;
    slider->mRect.top = newY;

    SpriteContainer::Draw(a2, x, y, ignoreDisabled);

    if (mIsHorizontal != 1 || !mText || !*mText) {
        return 0;
    }

    char caption[64];
    snprintf(caption, sizeof(caption), "%s", mText);
    int lineY  = mRect.top + y + mFrameInset + 1;
    char* line = caption;
    int i      = 0;
    do {
        char* end = line;
        while (*end && *end != '\n') {
            ++end;
        }
        *end = '\0';

        const int textLen = mFont1->GetProportionalTextLen(line);
        const int textX   = (mRect.right - 2 * mFrameInset - mRect.left) / 2 - textLen / 2 + mFrameInset + mRect.left + x;
        lineY += mFont1->mDefaultCharHeight;
        const int state = ignoreDisabled ? (mStateFlags & kStateIndexMask) : (mStateFlags & kStateActive);
        DrawMenuText(a2, textX, lineY - 2, mFont1, line, mSpriteData[state].mTextColor, 0);
        line = end + 1;
    } while (++i < mCaptionLineCount);

    if ((mFlags & kDrawMask) == 0) {
        DrawHLine(a2, lineY, mRect.left + mFrameInset + x, mRect.right - mFrameInset + x, SurfaceColor::Index(static_cast<uint8>(mSpriteData[StateDefault].mTextColor)));
    }
    return 0;
}

// 0x5BEF90 - нажатие и отпускание ЛКМ. При нажатии захватывает мышь и запоминает нажатый
// элемент в mPressedElement (или направление при клике по дорожке), при отпускании снимает захват
int SpriteScroll::ProcessEvent(int eventId, int x, int y) {
    Sprite* child = GetChildOnCoords(x - mRect.left, y - mRect.top);

    if (eventId == platform::kEvLButtonDown) {
        if (child) {
            SetChildActive(child);
            int r           = child->ProcessEvent(platform::kEvLButtonDown, x - mRect.left, y - mRect.top);
            mPressedElement = r & ~kEventHandled;
        } else {
            // Клик по дорожке: вперёд, если за началом ползунка (второй ребёнок)
            Sprite* slider = static_cast<Sprite*>(mChildren->mNext);
            if (x - mRect.left >= slider->mRect.left) {
                mPressedElement = kElementTrackInc;
            } else {
                mPressedElement = kElementTrackDec;
            }
        }
        mRepeatDueMs   = 0.0;
        mRepeatStarted = false;
        SetCapturedSprite(this, x, y);
        return kEventHandled;
    }

    if (eventId != platform::kEvLButtonUp) {
        return eventId;
    }
    if (mPressedElement == kElementNone) {
        return platform::kEvLButtonUp;
    }
    if (child) {
        child->mStateFlags &= ~(kStateActive | kStateMouseDown);
    }
    mPressedElement = kElementNone;
    if (this == gCapturedSprite) {
        ClearCapturedSprite();
    }
    return kEventHandled;
}

// 0x5BF090 - курсор ушёл со скроллера: снять нажатый элемент и захват мыши. Если тащим ползунок,
// значение пересчитывается по позиции курсора вдоль дорожки и дёргается callback; дальше - hover детей
int SpriteScroll::HitTest(int x, int y) {
    if (!AreCoordsOn(x, y)) {
        int pressed = mPressedElement;
        if (pressed == kElementIncArrow || pressed == kElementDecArrow || pressed == kElementSlider) {
            Sprite* active  = mActive;
            mPressedElement = kElementNone;
            if (active) {
                active->mStateFlags = 0;
            }
            if (this == gCapturedSprite) {
                ClearCapturedSprite();
            }
        }
    }

    int lx = x - mRect.left;
    int ly = y - mRect.top;

    if (mPressedElement == kElementSlider) {
        int half = mElementSize / 2;
        int pos  = (mIsHorizontal == 1) ? lx : ly;
        if (pos < mScrollMin + half) {
            *mValue = 0;
        } else if (pos > mScrollMax + half) {
            *mValue = mMaxValue;
        } else {
            // Все три операнда целые, деление до умножения
            double v = static_cast<double>(pos - mScrollMin - half) / static_cast<double>(mScrollMax - mScrollMin) * static_cast<double>(mMaxValue);
            *mValue  = static_cast<int16>(static_cast<int>(v));
        }
        if (mScrollCallback) {
            mScrollCallback(mTarget);
        }
    }

    if (mPressedElement == kElementNone) {
        Sprite* child = GetChildOnCoords(lx, ly);
        SetChildActive(child);
        if (child) {
            return child->HitTest(lx, ly);
        }
    }
    return 1;
}

// 0x5BF240 - клавиши уменьшения и увеличения зависят от ориентации (Left/Right или Up/Down);
// шаг mScrollStep, кламп в [0, max]
int SpriteScroll::KeyPressed(int keyId, int flags) {
    if (flags) {
        return keyId;
    }

    int decKey;
    int incKey;
    if (mIsHorizontal == 1) { // горизонтальный
        decKey = 37;          // Left
        incKey = 39;          // Right
    } else {                  // вертикальный
        decKey = 38;          // Up
        incKey = 40;          // Down
    }

    if (keyId == decKey) {
        *mValue = static_cast<int16>(*mValue - mScrollStep);
        if (*mValue < 0) {
            *mValue = 0;
        }
        return kEventHandled;
    }
    if (keyId == incKey) {
        *mValue = static_cast<int16>(*mValue + mScrollStep);
        if (*mValue > mMaxValue) {
            *mValue = mMaxValue;
        }
        return kEventHandled;
    }
    return keyId;
}

// 0x5BE880
void SpriteScroll::RebuildLayout(
    int16 maxValue,
    int16* value,
    SpriteScrollCallback callback,
    Sprite* target,
    int length,
    int offset,
    int startOffset,
    int crossOffset) {
    mScrollCallback = callback;
    mTarget         = target;
    mMaxValue       = maxValue;
    mValue          = value;
    mCrossOffset    = crossOffset;

    if (*value > maxValue) {
        *value = maxValue;
    }

    mRect.left        = 0;
    mRect.top         = 0;
    mCaptionLineCount = 0;

    // contentAxis - размер поперёк оси прокрутки (толщина стрелок и ползунка),
    // trackAxis - размер вдоль оси (длина дорожки)
    int contentAxis;
    int trackAxis;
    if (mIsHorizontal != 1) {
        // Вертикальный скроллер
        contentAxis  = offset;
        trackAxis    = length;
        mRect.right  = offset;
        mRect.bottom = length;
    } else {
        // Горизонтальный скроллер: многострочный заголовок увеличивает высоту
        contentAxis = offset;
        if (mText && *mText) {
            Font* font        = mFont1;
            mCaptionLineCount = 1;
            // Отступ накапливается: повторный вызов на том же скроллере раздувает его
            mContentTopOffset = font->mDefaultCharHeight + 1 + mContentTopOffset;
            contentAxis       = offset + font->mDefaultCharHeight + 1;
            for (char* p = mText; *p; p++) {
                if (*p == '\n') {
                    mCaptionLineCount++;
                    mContentTopOffset += font->mDefaultCharHeight;
                    contentAxis += font->mDefaultCharHeight;
                }
            }
        }
        trackAxis    = length;
        mRect.bottom = contentAxis;
        mRect.right  = length;
    }

    mElementSize = contentAxis - (2 * mFrameInset + 2) - mContentTopOffset;
    mScrollMin   = mElementSize + mFrameInset + startOffset + 2;
    mScrollMax   = trackAxis - (2 * mElementSize + 2) - mFrameInset;

    // Ведущая стрелка (элемент 0)
    Sprite* arrowStart = mChildren;
    for (int i = 0; i < 4; i++) {
        arrowStart->mSpriteData[i] = mSpriteData[i];
    }
    arrowStart->mRect.left   = mFrameInset + 1;
    arrowStart->mRect.top    = mContentTopOffset + mFrameInset + 1;
    arrowStart->mRect.right  = mElementSize + arrowStart->mRect.left;
    arrowStart->mRect.bottom = mElementSize + arrowStart->mRect.top;
    if (mIsHorizontal == 1) {
        arrowStart->mRect.left += startOffset;
        arrowStart->mRect.right += startOffset;
        arrowStart->mRect.top += mCrossOffset;
        arrowStart->mRect.bottom += mCrossOffset;
    } else {
        arrowStart->mRect.left += mCrossOffset;
        arrowStart->mRect.right += mCrossOffset;
        arrowStart->mRect.top += startOffset;
        arrowStart->mRect.bottom += startOffset;
    }

    // Ползунок (элемент 1)
    Sprite* slider = static_cast<Sprite*>(arrowStart->mNext);
    for (int i = 0; i < 4; i++) {
        slider->mSpriteData[i] = mSpriteData[i];
    }
    slider->mRect.left   = mFrameInset + 1;
    slider->mRect.top    = mContentTopOffset + mFrameInset + 1;
    slider->mRect.bottom = mElementSize + slider->mRect.top;
    slider->mRect.right  = mElementSize + slider->mRect.left;
    if (mMaxValue) {
        int pos = static_cast<int>(
            static_cast<double>(mScrollMax - mScrollMin) * static_cast<double>(*mValue) / static_cast<double>(mMaxValue) + static_cast<double>(mScrollMin));
        if (mIsHorizontal == 1) {
            slider->mRect.left += pos;
            slider->mRect.right += pos;
            slider->mRect.top += mCrossOffset;
            slider->mRect.bottom += mCrossOffset;
        } else {
            slider->mRect.left += mCrossOffset;
            slider->mRect.right += mCrossOffset;
            slider->mRect.top += pos;
            slider->mRect.bottom += pos;
        }
    }

    // Замыкающая стрелка (элемент 2)
    Sprite* arrowEnd = static_cast<Sprite*>(slider->mNext);
    for (int i = 0; i < 4; i++) {
        arrowEnd->mSpriteData[i] = mSpriteData[i];
    }
    arrowEnd->mRect.left   = mFrameInset + 1;
    arrowEnd->mRect.top    = mContentTopOffset + mFrameInset + 1;
    arrowEnd->mRect.bottom = mElementSize + arrowEnd->mRect.top;
    arrowEnd->mRect.right  = mElementSize + arrowEnd->mRect.left;
    int endShift           = mScrollMax + mElementSize - mFrameInset;
    if (mIsHorizontal == 1) {
        arrowEnd->mRect.left += endShift;
        arrowEnd->mRect.right += endShift;
        arrowEnd->mRect.top += mCrossOffset;
        arrowEnd->mRect.bottom += mCrossOffset;
    } else {
        arrowEnd->mRect.left += mCrossOffset;
        arrowEnd->mRect.right += mCrossOffset;
        arrowEnd->mRect.top += endShift;
        arrowEnd->mRect.bottom += endShift;
    }
}

// 0x5BEEF0
void SpriteScroll::SetElementData(
    const SpriteData* hover,
    const SpriteData* pressed,
    const SpriteData* normal,
    const SpriteData* active,
    int childIndex) {
    Sprite* child = mChildren;
    for (int i = childIndex; i > 0 && child; i--) {
        child = static_cast<Sprite*>(child->mNext);
    }

    if (child) {
        child->mSpriteData[StateDefault] = *normal;
        child->mSpriteData[StateHover]   = *hover;
        child->mSpriteData[StateActive]  = *active;
        child->mSpriteData[StatePressed] = *pressed;
    }
}

// 0x5BEC90
Sprite* SpriteScroll::SetTrackLength(int length) {
    if (mIsHorizontal == 1) {
        mScrollMax += length + mRect.left - mRect.right;
        mRect.right = mRect.left + length;
    } else {
        mScrollMax += length + mRect.top - mRect.bottom;
        mRect.bottom = mRect.top + length;
    }

    // Замыкающая стрелка - третий дочерний элемент; её дальний край прижимается к length
    Sprite* endArrow = static_cast<Sprite*>(mChildren->mNext->mNext);
    if (mIsHorizontal == 1) {
        endArrow->mRect.left += length - endArrow->mRect.right;
        endArrow->mRect.right = length;
    } else {
        endArrow->mRect.top += length - endArrow->mRect.bottom;
        endArrow->mRect.bottom = length;
    }
    return endArrow;
}

// 0x50F270
void SpriteScroll::SetupArrows(int height) {
    SpriteData hover;
    SpriteData normal;
    SpriteData pressed;

    // Верхняя стрелка (элемент 0)
    hover         = gDefaultStateDataTmp3;
    hover.mMask   = NamedResourceStorage::GetByName<Mask>("atop_a.msk");
    normal        = gDefaultStateDataTmp2;
    normal.mMask  = NamedResourceStorage::GetByName<Mask>("atop_p.msk");
    pressed       = gDefaultStateDataTmp3;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>("atop_ap.msk");
    SetElementData(&hover, &pressed, &normal, &normal, 0);

    pressed       = gDefaultStateDataTmp3;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>("atop_f.msk");
    SetChildDisabledData(&pressed, 0);

    // Ползунок (элемент 1) - без масок
    hover         = gDefaultStateDataTmp3;
    hover.mMask   = nullptr;
    normal        = gDefaultStateDataTmp2;
    normal.mMask  = nullptr;
    pressed       = gDefaultStateDataTmp3;
    pressed.mMask = nullptr;
    SetElementData(&hover, &pressed, &normal, &normal, 1);

    // Нижняя стрелка (элемент 2)
    hover         = gDefaultStateDataTmp3;
    hover.mMask   = NamedResourceStorage::GetByName<Mask>("abot_a.msk");
    normal        = gDefaultStateDataTmp2;
    normal.mMask  = NamedResourceStorage::GetByName<Mask>("abot_p.msk");
    pressed       = gDefaultStateDataTmp3;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>("abot_ap.msk");
    SetElementData(&hover, &pressed, &normal, &normal, 2);

    pressed       = gDefaultStateDataTmp3;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>("abot_f.msk");
    SetChildDisabledData(&pressed, 2);

    UpdateRect();
    mRect.right -= mRect.left;
    mRect.left = 0;
    mRect.bottom += 2 - mRect.top;
    mRect.top = 2;

    SetTrackLength(height);
}

// 0x50EF20 - горизонтальный скроллер: левая стрелка (маски leftBtnTex_*), ползунок (runner_*),
// правая стрелка (rightBtnTex_*); задаёт callback прокрутки и размещает в (width, height)
SpriteScroll* SpriteScroll::Create(
    const char* leftBtnTex,
    const char* rightBtnTex,
    int16* value,
    int width,
    int height,
    SpriteScrollCallback cb,
    int a7) {
    char name[32];
    SpriteData hover;
    SpriteData pressed;
    SpriteData normal;

    SpriteScroll* scroll = new SpriteScroll("", 0, kDrawMask, 1);
    scroll->RebuildLayout(100, value, cb, nullptr, a7, 12, 0, 0);

    // Левая стрелка (элемент 0)
    sprintf(name, "%s_a.msk", leftBtnTex);
    hover       = gDefaultStateDataTmp3;
    hover.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%s_p.msk", leftBtnTex);
    normal       = gDefaultStateDataTmp2;
    normal.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%s_ap.msk", leftBtnTex);
    pressed       = gDefaultStateDataTmp3;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>(name);
    scroll->SetElementData(&hover, &pressed, &normal, &normal, 0);

    // Ползунок (элемент 1) - маски runner_*
    hover         = gDefaultStateDataTmp3;
    hover.mMask   = NamedResourceStorage::GetByName<Mask>("runner_a.msk");
    normal        = gDefaultStateDataTmp2;
    normal.mMask  = NamedResourceStorage::GetByName<Mask>("runner_p.msk");
    pressed       = gDefaultStateDataTmp3;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>("runner_ap.msk");
    scroll->SetElementData(&hover, &pressed, &normal, &normal, 1);

    // Правая стрелка (элемент 2)
    sprintf(name, "%s_a.msk", rightBtnTex);
    hover       = gDefaultStateDataTmp3;
    hover.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%s_p.msk", rightBtnTex);
    normal       = gDefaultStateDataTmp2;
    normal.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%s_ap.msk", rightBtnTex);
    pressed       = gDefaultStateDataTmp3;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>(name);
    scroll->SetElementData(&hover, &pressed, &normal, &normal, 2);

    scroll->UpdateRect();

    scroll->mRect.bottom += 10;
    int32 left           = scroll->mRect.left;
    int32 right          = scroll->mRect.right;
    int32 top            = scroll->mRect.top;
    scroll->mRect.left   = width;
    int32 bottom         = scroll->mRect.bottom;
    scroll->mRect.top    = height;
    scroll->mRect.bottom = height - top + bottom;
    scroll->mRect.right  = width - left + right;
    return scroll;
}
