#pragma once
#include "SpriteContainer.h"

class SpriteTextNode;
class SpriteScroll;

// 0x6518B0
class SpriteList : public SpriteContainer {
protected:
    SpriteTextNode* mRows {}; // голова списка строк
    // Выделенная строка: Draw рисует её mSpriteData[1] и шрифтом mFont2 (подсветка)
    SpriteTextNode* mActiveRow {};
    int mRowsHeight; // высота видимой области строк в пикселях
    // Область строк в локальных координатах списка
    Rect mRowsRect;
    int mRowCount {};
    int16 mFirstVisibleRowIdx {}; // индекс первой видимой строки (ячейка значения скроллера)
    SpriteTextNode* mFirstVisibleRow {};
    SpriteScroll* mScroller;
    // Зазор между строками: шаг строки = mRowSpacing + Font::mDefaultCharHeight
    int mRowSpacing {5};

public:
    // Отступ области строк слева: UpdateScroller сдвигает на него mRowsRect.left
    // и (за вычетом padding) mRowsRect.right
    int mRowsIndentX {};

    SpriteList(const char* text, int flags, int height);
    SpriteList(const SpriteList&)            = delete;
    SpriteList& operator=(const SpriteList&) = delete;
    ~SpriteList() override;

    // Список - не контейнер для навигации, хотя наследует SpriteContainer
    int IsContainer() override { return 0; }

    void UpdateRect() override;
    void UpdateState() override;
    int Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) override;
    int ProcessEvent(int eventId, int x, int y) override;
    int HitTest(int x, int y) override { return SpriteContainer::HitTest(x, y); } // 0x5C0680
    int KeyPressed(int keyId, int flags) override;

    void AddRow(const char* text);
    // 0x5C0ED0 - вставка строки в порядке сортировки по тексту
    void AddRowSorted(const char* text);
    void RemoveRow(const char* text);
    void SetActiveRow(int id);
    // 0x5C0CC0 - очистить список (удалить все строки, сбросить окно и скроллер)
    void Reset();
    // 0x5C0E60 - индекс первой строки с текстом text (от головы), или -1
    int GetRowId(const char* text);
    // 0x5C0BD0 - индекс активной строки от головы списка mRows
    int GetActiveRowIndex();
    // 0x5C08C0 - индекс первой видимой строки от головы mRows
    int GetFirstVisibleRowIndex();
    void UpdateScroller(int padding);
    SpriteScroll* GetScroller() const { return mScroller; }
    void SetRowSpacing(int v) { mRowSpacing = v; }

    // Текст выделенной (активной) строки списка, либо nullptr, если строка не выбрана
    const char* GetActiveRowText() const;

    // Число строк, помещающихся в видимую область списка
    int GetMaxVisibleRows();

private:
    // Callback скроллера: пересчитывает видимое окно списка после прокрутки
    static int UpdateVisibleRows(Sprite* sprite);
};
