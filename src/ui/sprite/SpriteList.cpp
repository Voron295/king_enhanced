#include "SpriteList.h"

#include "platform/Events.h"
#include "ui/Font.h"
#include "ui/sprite/SpriteScroll.h"
#include "ui/sprite/SpriteTextNode.h"

#include <cstddef>
#include <cstring>

// 0x5C0520
SpriteList::SpriteList(const char* text, int flags, int height)
    : SpriteContainer(text, flags) {
    // Четыре int области строк лежат подряд в порядке Rect: Draw отдаёт их как Rect*
    mScroller              = new SpriteScroll("", flags, flags, 0);
    mScroller->mScrollStep = 1;
    AddChild(mScroller);

    int32 bottom   = mRect.bottom;
    mRowsHeight    = height;
    mRowsRect.left = 1;
    mRect.bottom   = height + 2 + bottom;

    if (mFont1) {
        mRowsRect.top = mFont1->mDefaultCharHeight + 2;
    } else {
        mRowsRect.top = 2;
    }

    mRowsRect.bottom = height + mRowsRect.top;
    mRowsRect.right  = mRect.right - mRect.left - 1;
}

SpriteList::~SpriteList() {
    Reset();
}

// 0x5BDC10
void SpriteList::UpdateRect() {
    RecalcBoundsFromContent();
}

// 0x5C08F0 - контейнер (скроллер), подложка области строк оформлением mSpriteData[1], затем
// видимые строки: активная - цветом mSpriteData[1] и mFont2. Смещение строки стартует с высоты символа,
// а не с нуля, и им же ограничен цикл (сравнение с mRowsHeight). Скроллер гасится, если всё влезло
int SpriteList::Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) {
    int rowOffset   = mFont1->mDefaultCharHeight;
    const int rowsY = mRect.top + rowOffset + y + 2;

    SpriteContainer::Draw(a2, x, y, ignoreDisabled);

    Rect rect;
    rect.left   = mRowsRect.left + mRect.left + x;
    rect.top    = mRowsRect.top + mRect.top + y;
    rect.right  = mRowsRect.right + mRect.left + x;
    rect.bottom = mRowsRect.bottom + mRect.top + y;
    DrawSpriteState(a2, &rect, mFlags, mSpriteData[StateHover]);

    for (SpriteTextNode* row = mFirstVisibleRow; row && rowOffset < mRowsHeight;
         row                 = static_cast<SpriteTextNode*>(row->mNext)) {
        const bool active = row == mActiveRow;
        DrawMenuTextClipped(a2, rect.left + 2, rowsY + rowOffset, mRowsRect.right - mRowsRect.left - 2, active ? mFont2 : mFont1, row->mText, active ? mSpriteData[StateHover].mTextColor : mSpriteData[StateDefault].mTextColor, 0);
        rowOffset += mRowSpacing + mFont1->mDefaultCharHeight;
    }

    return 0;
}

// Скроллер гасится, если все строки влезли
void SpriteList::UpdateState() {
    mScroller->mIsDisabled = mRowCount > GetMaxVisibleRows() ? 0 : 1;
    SpriteContainer::UpdateState();
}

// 0x5C0AD0 - клик по скроллеру уходит ему; иначе при попадании в область строк строка
// под курсором становится активной. Возвращает id списка с kEventHandled при попадании
int SpriteList::ProcessEvent(int eventId, int x, int y) {
    if (mScroller->AreCoordsOn(x - mRect.left, y - mRect.top)) {
        return mScroller->ProcessEvent(eventId, x - mRect.left, y - mRect.top);
    }

    int lx = x - (mRowsRect.left + mRect.left);
    int ly = y - (mRowsRect.top + mRect.top);
    if (lx < 0 || ly < 0 || lx > mRowsRect.right - mRowsRect.left || ly > mRowsRect.bottom - mRowsRect.top) {
        return eventId;
    }

    int idx              = ly / (mRowSpacing + mFont1->mDefaultCharHeight);
    SpriteTextNode* node = mFirstVisibleRow;
    if (node) {
        while (idx > 0) {
            node = static_cast<SpriteTextNode*>(node->mNext);
            idx--;
            if (!node) {
                break;
            }
        }
        if (node) {
            mActiveRow = node;
        }
    }
    return mSpriteId | kEventHandled;
}

// 0x5C0A70 - Enter - вернуть id (клик), Up/Down - сдвинуть активную строку на 1
int SpriteList::KeyPressed(int keyId, int flags) {
    if (flags) {
        return keyId;
    }
    switch (keyId) {
        case 13: // Enter
            return mSpriteId | kEventHandled;
        case 38: // Up
            SetActiveRow(GetActiveRowIndex() - 1);
            return kEventHandled | platform::kKeyUp;
        case 40: // Down
            SetActiveRow(GetActiveRowIndex() + 1);
            return kEventHandled | platform::kKeyDown;
        default:
            return keyId;
    }
}

// 0x5C1110 - добавляет строку в конец списка и делает её активной, наращивает max скроллера,
// если строк больше видимых, и сбрасывает активную на 0
void SpriteList::AddRow(const char* text) {
    SpriteTextNode* node = new SpriteTextNode();
    node->mText          = new char[strlen(text) + 1];
    strcpy(node->mText, text);

    if (mRows) {
        SpriteTextNode* tail = mRows;
        for (SpriteTextNode* i = static_cast<SpriteTextNode*>(mRows->mNext); i;
             i                 = static_cast<SpriteTextNode*>(i->mNext)) {
            tail = i;
        }
        node->InsertAfter(tail);
        mActiveRow = node;
    } else {
        mFirstVisibleRow = node;
        mActiveRow       = node;
        mRows            = node;
    }

    ++mRowCount;
    if (mRowCount > GetMaxVisibleRows()) {
        mScroller->SetMaxValue(mScroller->GetMaxValue() + 1);
    }
    SetActiveRow(0);
}

// 0x5C0D30 - удаляет первую строку с текстом text: чинит активную и начало окна, отцепляет
// и удаляет узел, уменьшает счётчик и max скроллера, клампит окно
void SpriteList::RemoveRow(const char* text) {
    SpriteTextNode* node = mRows;
    if (!node) {
        return;
    }

    bool found = true;
    while (strcmp(node->mText, text) != 0) {
        if (!node->mNext) {
            found = false;
            break;
        }
        node = static_cast<SpriteTextNode*>(node->mNext);
    }

    if (found) {
        // Удаляемый узел был активным или началом окна - сдвинуть на next (иначе prev)
        if (node == mActiveRow) {
            mActiveRow = node->mNext ? static_cast<SpriteTextNode*>(node->mNext)
                                     : static_cast<SpriteTextNode*>(node->mPrev);
        }
        if (node == mFirstVisibleRow) {
            mFirstVisibleRow = node->mNext ? static_cast<SpriteTextNode*>(node->mNext)
                                           : static_cast<SpriteTextNode*>(node->mPrev);
        }

        if (node == mRows) {
            mRows = static_cast<SpriteTextNode*>(node->mNext);
            if (mRows) {
                mRows->mPrev = nullptr;
            }
        } else {
            node->Remove();
        }
        delete node;

        --mRowCount;
        int newMax = mScroller->GetMaxValue() - 1;
        if (newMax < 0) {
            newMax = 0;
        }
        mScroller->SetMaxValue(static_cast<int16>(newMax));
    }

    // Смещение окна прокрутки клампится к max скроллера
    int16 curMax = mScroller->GetMaxValue();
    if (curMax < mFirstVisibleRowIdx) {
        mFirstVisibleRowIdx = curMax;
    }
}

const char* SpriteList::GetActiveRowText() const {
    if (!mActiveRow) {
        return nullptr;
    }
    return mActiveRow->mText;
}

// 0x5C0CC0 - удаляет все строки, обнуляет указатели, счётчик и max скроллера
void SpriteList::Reset() {
    if (!mRows) {
        return;
    }
    // Удаляем все узлы после головы, затем саму голову
    for (SpriteTextNode* i = static_cast<SpriteTextNode*>(mRows->mNext); i;
         i                 = static_cast<SpriteTextNode*>(mRows->mNext)) {
        i->Remove();
        delete i;
    }
    delete mRows;

    mFirstVisibleRow = nullptr;
    mActiveRow       = nullptr;
    mRows            = nullptr;
    mRowCount        = 0;
    mScroller->SetMaxValue(0);
    mFirstVisibleRowIdx = 0;
}

// 0x5C0E60 - индекс первой строки с текстом text (от головы mRows), или -1
int SpriteList::GetRowId(const char* text) {
    SpriteTextNode* row = mRows;
    int idx             = 0;
    if (!row) {
        return -1;
    }
    while (strcmp(text, row->mText) != 0) {
        row = static_cast<SpriteTextNode*>(row->mNext);
        ++idx;
        if (!row) {
            return -1;
        }
    }
    return idx;
}

// 0x5C0ED0 - вставляет строку в порядке сортировки по тексту, делает её активной, наращивает
// max скроллера при переполнении видимой области
void SpriteList::AddRowSorted(const char* text) {
    SpriteTextNode* node = new SpriteTextNode();
    node->mText          = new char[strlen(text) + 1];
    strcpy(node->mText, text);

    if (!mRows) {
        mFirstVisibleRow = node;
        mActiveRow       = node;
        mRows            = node;
    } else {
        SpriteTextNode* cur  = mRows;
        SpriteTextNode* next = static_cast<SpriteTextNode*>(mRows->mNext);
        if (next) {
            do {
                if (strcmp(text, cur->mText) <= 0) {
                    break;
                }
                cur  = next;
                next = static_cast<SpriteTextNode*>(next->mNext);
            } while (next);
        }

        if (strcmp(text, cur->mText) > 0) {
            node->InsertAfter(cur);        // строка больше cur - после него
        } else if (cur->mPrev) {
            node->InsertAfter(cur->mPrev); // перед cur
        } else {
            // cur - голова, новая строка идёт в начало списка
            mFirstVisibleRow = node;
            mActiveRow       = node;
            mRows            = node;
            node->mNext      = cur;
            cur->mPrev       = node;
        }
        mActiveRow = node;
    }

    ++mRowCount;
    if (mRowCount > GetMaxVisibleRows()) {
        mScroller->SetMaxValue(mScroller->GetMaxValue() + 1);
    }
    SetActiveRow(0);
}

// 0x5C0BF0 - делает активной строку id и подгоняет видимое окно (mFirstVisibleRow,
// mFirstVisibleRowIdx), чтобы она попадала в видимую область
void SpriteList::SetActiveRow(int id) {
    if (id < 0 || id >= mRowCount) {
        return;
    }

    // Строка id (не дальше конца списка) становится активной
    SpriteTextNode* active = mRows;
    int steps              = id;
    if (mRows) {
        while (active->mNext && steps > 0) {
            active = static_cast<SpriteTextNode*>(active->mNext);
            --steps;
        }
    }
    mActiveRow = active;

    // Индекс начала видимого окна от головы списка
    int windowIdx     = 0;
    SpriteTextNode* p = mRows;
    if (mRows) {
        while (p->mNext && p != mFirstVisibleRow) {
            p = static_cast<SpriteTextNode*>(p->mNext);
            ++windowIdx;
        }
    }

    // Активная выше окна - подтянуть начало окна к ней
    if (id < windowIdx) {
        windowIdx        = id;
        mFirstVisibleRow = mActiveRow;
    }
    // Активная ниже окна - прокрутить окно вниз до её появления
    while (id >= windowIdx + GetMaxVisibleRows()) {
        ++windowIdx;
        mFirstVisibleRow = static_cast<SpriteTextNode*>(mFirstVisibleRow->mNext);
    }

    if (mRowCount - GetMaxVisibleRows() > 0) {
        mFirstVisibleRowIdx = static_cast<int16>(windowIdx);
    } else {
        mFirstVisibleRowIdx = 0;
    }
}

// 0x5C0BD0
int SpriteList::GetActiveRowIndex() {
    SpriteTextNode* node = mRows;
    if (!node) {
        return 0;
    }
    int idx = 0;
    while (node != mActiveRow) {
        node = static_cast<SpriteTextNode*>(node->mNext);
        idx++;
        if (!node) {
            break;
        }
    }
    return idx;
}

// 0x5C08C0
int SpriteList::GetFirstVisibleRowIndex() {
    SpriteTextNode* node = mRows;
    if (!node) {
        return 0;
    }
    int idx = 0;
    while (node != mFirstVisibleRow) {
        node = static_cast<SpriteTextNode*>(node->mNext);
        idx++;
        if (!node) {
            break;
        }
    }
    return idx;
}

// 0x5C06A0
int SpriteList::GetMaxVisibleRows() {
    if (!mFont1) {
        return 0;
    }

    int rows = mRowsHeight / (mRowSpacing + mFont1->mDefaultCharHeight);
    if (rows < 0) {
        return 0;
    }
    return rows;
}

// 0x5C06D0
int SpriteList::UpdateVisibleRows(Sprite* sprite) {
    SpriteList* const list = static_cast<SpriteList*>(sprite);
    if (!list->mRowCount) {
        return 0;
    }

    // Сместить начало видимого окна на mFirstVisibleRowIdx строк от головы списка
    SpriteTextNode* head = list->mRows;
    int skip             = list->mFirstVisibleRowIdx;
    if (skip > 0) {
        SpriteTextNode* windowStart = head;
        if (head) {
            while (windowStart->mNext && skip > 0) {
                windowStart = static_cast<SpriteTextNode*>(windowStart->mNext);
                skip--;
            }
        }
        list->mFirstVisibleRow = windowStart;
    } else {
        list->mFirstVisibleRow = head;
    }

    // Активная строка осталась выше окна - подтянуть её к началу окна
    SpriteTextNode* node = head;
    bool wasAboveWindow  = false;
    while (node && node != list->mFirstVisibleRow) {
        if (node == list->mActiveRow) {
            wasAboveWindow = true;
        }
        node = static_cast<SpriteTextNode*>(node->mNext);
    }
    if (wasAboveWindow) {
        list->mActiveRow = list->mFirstVisibleRow;
    }

    // Активная строка ушла ниже окна - подтянуть её к последней видимой
    if (node) {
        bool isVisible = false;
        int row        = 0;
        while (node && row < list->GetMaxVisibleRows()) {
            if (node == list->mActiveRow) {
                isVisible = true;
            }
            node = static_cast<SpriteTextNode*>(node->mNext);
            row++;
        }
        if (!isVisible && node) {
            list->mActiveRow = static_cast<SpriteTextNode*>(node->mPrev);
        }
    }

    return list->GetMaxVisibleRows();
}

// 0x5C0790
void SpriteList::UpdateScroller(int padding) {
    SpriteScroll* scroller = mScroller;

    scroller->mSpriteData[0] = mSpriteData[0];
    scroller->mSpriteData[1] = mSpriteData[1];
    scroller->mSpriteData[2] = mSpriteData[2];
    scroller->mSpriteData[3] = mSpriteData[3];

    scroller->RebuildLayout(
        0,
        &mFirstVisibleRowIdx,
        &SpriteList::UpdateVisibleRows,
        this,
        mRowsHeight + mRowSpacing + 2 * padding,
        padding,
        0,
        0);

    // Прижать скроллер к правому краю списка
    int shift = mRect.right - mRect.left - padding;
    scroller->mRect.left += shift;
    scroller->mRect.right += shift;

    if (mFont1 && mText && *mText) {
        int offset = mFont1->mDefaultCharHeight + 2;
        scroller->mRect.top += offset;
        scroller->mRect.bottom += offset;
    } else {
        scroller->mRect.top += 2;
        scroller->mRect.bottom += 2;
    }

    // Сдвиг области строк накапливается: повторный вызов уводит mRowsRect дальше вправо
    mRowsRect.left += mRowsIndentX;
    mRowsRect.right += mRowsIndentX - padding;
}
