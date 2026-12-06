#pragma once
#include "SpriteContainer.h"

// Callback "значение прокрутки изменилось": получает mTarget, а не само значение
using SpriteScrollCallback = int (*)(Sprite*);

// 0x651804
class SpriteScroll : public SpriteContainer {
public:
    // id детей-элементов и значения mPressedElement
    enum : int {
        kElementNone     = -1,
        kElementIncArrow = 0,
        kElementSlider   = 1,
        kElementDecArrow = 2,
        kElementTrackInc = 3,
        kElementTrackDec = 4,
    };

protected:
    int16 mMaxValue {};
    int16* mValue {}; // внешняя ячейка значения прокрутки
    // Отрезок допустимых позиций ползунка вдоль оси: [mScrollMin, mScrollMax]; mScrollMax -
    // верхняя граница, а не длина дорожки
    int mScrollMin {};
    int mScrollMax {};
    // Сторона квадрата стрелки и ползунка; половина - mElementSize / 2
    int mElementSize {};
    // Число строк заголовка: 1 плюс по одной на каждый '\n' в mText
    int mCaptionLineCount {};
    int mCrossOffset {}; // смещение элементов поперек оси прокрутки
    // Нажатый элемент kElement*: id ребёнка или направление клика по дорожке
    int mPressedElement {kElementNone};
    // Повтор шага зажатой стрелки или дорожки по часам: время следующего шага (мс GameTimeMs)
    // и был ли уже первый шаг этого нажатия
    double mRepeatDueMs {};
    bool mRepeatStarted {};
    int mIsHorizontal;  // ориентация: 1 - горизонтальный, иначе вертикальный
    SpriteScrollCallback mScrollCallback {};
    Sprite* mTarget {}; // спрайт, передаваемый в колбэк прокрутки

public:
    // Шаг прокрутки: одна стрелка - mScrollStep, клик по дорожке - 2 * mScrollStep
    int mScrollStep {1};

    SpriteScroll(const char* text, int flags, int a4, int a5);

    // Скроллер - не контейнер для навигации, хотя наследует SpriteContainer
    int IsContainer() override { return 0; }

    int16 GetMaxValue() const { return mMaxValue; }
    void SetMaxValue(int16 v) { mMaxValue = v; }

    void UpdateRect() override;
    void UpdateState() override;
    int Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) override;
    int ProcessEvent(int eventId, int x, int y) override;
    int HitTest(int x, int y) override;
    int KeyPressed(int keyId, int flags) override;

    // Пересчитывает геометрию дорожки и трех дочерних элементов
    // (стрелка, ползунок, стрелка), запоминает колбэк и целевой спрайт
    void RebuildLayout(
        int16 maxValue,
        int16* value,
        SpriteScrollCallback callback,
        Sprite* target,
        int length,
        int offset,
        int startOffset,
        int crossOffset);

    // Задает SpriteData всех состояний дочернему элементу childIndex
    void SetElementData(
        const SpriteData* hover,
        const SpriteData* pressed,
        const SpriteData* normal,
        const SpriteData* active,
        int childIndex);

    // Устанавливает длину скроллера вдоль его ориентации и
    // передвигает замыкающую стрелку в конец дорожки
    Sprite* SetTrackLength(int length);

    // Назначает элементам маски стрелок "atop"/"abot" и нормализует
    // позицию скроллера под список высотой height
    void SetupArrows(int height);

    static SpriteScroll* Create(
        const char* leftBtnTex,
        const char* rightBtnTex,
        int16* value,
        int width,
        int height,
        SpriteScrollCallback cb,
        int a7);
};
