#pragma once

#include "core/IntTypes.h"

// Ширина полей фиксирована int32: на 64-битных POSIX long занимает 8 байт.
struct Rect {
    int32 left   = 0;
    int32 top    = 0;
    int32 right  = 0;
    int32 bottom = 0;

    int32 Width() const { return right - left; }
    int32 Height() const { return bottom - top; }
};

struct RectF {
    float left   = 0.0f;
    float top    = 0.0f;
    float right  = 0.0f;
    float bottom = 0.0f;
};
