#include "DrawTransformScope.h"

#include "graphics/GfxSurface.h"

#include <cmath>

static float sDrawScale   = 1.0f;
static int32 sDrawOriginX = 0;
static int32 sDrawOriginY = 0;
static int32 sDrawClipTop = 0;

DrawTransformScope::DrawTransformScope(float scale, int32 originX, int32 originY, int32 clipTop)
    : mSavedScale(sDrawScale), mSavedOriginX(sDrawOriginX), mSavedOriginY(sDrawOriginY), mSavedClipTop(sDrawClipTop) {
    sDrawScale   = scale;
    sDrawOriginX = originX;
    sDrawOriginY = originY;
    sDrawClipTop = clipTop;
}

DrawTransformScope::~DrawTransformScope() {
    sDrawScale   = mSavedScale;
    sDrawOriginX = mSavedOriginX;
    sDrawOriginY = mSavedOriginY;
    sDrawClipTop = mSavedClipTop;
}

int32 DrawClipTop() {
    return sDrawClipTop;
}

bool IsDrawTransformActive() {
    return sDrawScale != 1.0f || sDrawOriginX != 0 || sDrawOriginY != 0;
}

void TransformDrawPoint(float& x, float& y) {
    x = static_cast<float>(sDrawOriginX) + x * sDrawScale;
    y = static_cast<float>(sDrawOriginY) + y * sDrawScale;
}

RectF TransformedDrawRect(const Rect& rect) {
    RectF out;
    out.left   = static_cast<float>(sDrawOriginX) + static_cast<float>(rect.left) * sDrawScale;
    out.top    = static_cast<float>(sDrawOriginY) + static_cast<float>(rect.top) * sDrawScale;
    out.right  = static_cast<float>(sDrawOriginX) + static_cast<float>(rect.right) * sDrawScale;
    out.bottom = static_cast<float>(sDrawOriginY) + static_cast<float>(rect.bottom) * sDrawScale;
    return out;
}

int32 DrawClipWidth(const GfxSurface* surface) {
    return static_cast<int32>(std::ceil(static_cast<float>(surface->mWidth - sDrawOriginX) / sDrawScale));
}

int32 DrawClipHeight(const GfxSurface* surface) {
    return static_cast<int32>(std::ceil(static_cast<float>(surface->mHeight - sDrawOriginY) / sDrawScale));
}

// Соседние прямоугольники с общей границей остаются стык в стык: каждая
// граница округляется сама по себе
void TransformDrawRect(Rect& rect) {
    rect.left   = sDrawOriginX + static_cast<int32>(std::lround(static_cast<float>(rect.left) * sDrawScale));
    rect.right  = sDrawOriginX + static_cast<int32>(std::lround(static_cast<float>(rect.right) * sDrawScale));
    rect.top    = sDrawOriginY + static_cast<int32>(std::lround(static_cast<float>(rect.top) * sDrawScale));
    rect.bottom = sDrawOriginY + static_cast<int32>(std::lround(static_cast<float>(rect.bottom) * sDrawScale));
}
