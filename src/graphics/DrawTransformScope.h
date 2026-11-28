#pragma once
#include "core/common.h"
#include "math/Rect.h"

class GfxSurface;

// Преобразование 2D-рисования на время жизни объекта: точка (x, y) кадра
// выводится в (originX + x * scale, originY + y * scale). Вложенные области
// не складываются: действует последняя.
class DrawTransformScope {
public:
    DrawTransformScope(float scale, int32 originX, int32 originY);
    ~DrawTransformScope();
    DrawTransformScope(const DrawTransformScope&)            = delete;
    DrawTransformScope& operator=(const DrawTransformScope&) = delete;

private:
    float mSavedScale;
    int32 mSavedOriginX;
    int32 mSavedOriginY;
};

// Прямоугольник и точка кадра через действующее преобразование. Картинки
// выводятся с дробными границами: масштаб у всех кусков одинаковый, и картинка
// не дрожит при смене размера куска. Заливка округляется до пикселей.
RectF TransformedDrawRect(const Rect& rect);
void TransformDrawRect(Rect& rect);
void TransformDrawPoint(float& x, float& y);
bool IsDrawTransformActive();

// Размеры поверхности в координатах области преобразования: при уменьшении
// рисуемое выходит за размеры самой поверхности и обрезаться по ним не должно
int32 DrawClipWidth(const GfxSurface* surface);
int32 DrawClipHeight(const GfxSurface* surface);
