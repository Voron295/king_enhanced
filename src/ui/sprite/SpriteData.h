#pragma once
#include "core/common.h"

class Texture;
class Mask;

// Оформление одного состояния спрайта для DrawSpriteState; ветку выбирает Sprite::mFlags.
// Цвета - индексы палитры поверхности
struct SpriteData {
    // Цвет заливки прямоугольника (ветки kDrawFill и kDrawFillTranslucent)
    int mFillColor {};
    // Цвет текста: DrawSpriteState его не читает, читают рисователи текста
    // (SpriteText, SpriteTextBox, SpriteList, SpriteScroll)
    int mTextColor {};
    // Цвет левого и верхнего рёбер рамки
    int mBorderColorLeftTop {};
    // Цвет правого и нижнего рёбер рамки
    int mBorderColorRightBottom {};
    // Сдвиг точки вывода текстуры и маски относительно rect->left
    int mOffsetX {};
    // Сдвиг относительно rect->top
    int mOffsetY {};
    // Прозрачность полупрозрачных веток (blend-режим 2)
    float mOpacity {0.5f};
    Texture* mTexture {};
    Mask* mMask {};

    // 0x5BD530 - поэлементная копия всех девяти полей; структура остаётся тривиально копируемой
    void Copy(const SpriteData& src);
};
