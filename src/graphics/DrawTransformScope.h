#pragma once
#include "core/common.h"
#include "math/Rect.h"

class GfxSurface;

// Преобразование 2D-рисования на время жизни объекта: точка (x, y) кадра
// выводится в (originX + x * scale, originY + y * scale). clipTop > 0 - выше этой
// строки кадра ничего не выводится: поверхности отсекают рисуемое по своим
// координатам до преобразования. Вложенные области не складываются: действует последняя.
class DrawTransformScope {
public:
    DrawTransformScope(float scale, int32 originX, int32 originY, int32 clipTop = 0);
    ~DrawTransformScope();
    DrawTransformScope(const DrawTransformScope&)            = delete;
    DrawTransformScope& operator=(const DrawTransformScope&) = delete;

private:
    float mSavedScale;
    int32 mSavedOriginX;
    int32 mSavedOriginY;
    int32 mSavedClipTop;
};

// Прямоугольник и точка кадра через действующее преобразование. Картинки
// выводятся с дробными границами: масштаб у всех кусков одинаковый, и картинка
// не дрожит при смене размера куска. Заливка округляется до пикселей.
RectF TransformedDrawRect(const Rect& rect);
void TransformDrawRect(Rect& rect);
void TransformDrawPoint(float& x, float& y);
bool IsDrawTransformActive();
// Верхняя граница вывода в кадре, 0 - без границы
int32 DrawClipTop();

// Размеры поверхности в координатах области преобразования: при уменьшении
// рисуемое выходит за размеры самой поверхности и обрезаться по ним не должно
int32 DrawClipWidth(const GfxSurface* surface);
int32 DrawClipHeight(const GfxSurface* surface);
