#pragma once
#include "core/common.h"
#include "graphics/SurfaceColor.h"

class GfxSurface;
struct GraphicsPalette;

// Рисование в память поверхности: заливка и отрезки (капли на стекле).
// Отсечение заливки делает вызыватель, отрезок отсекается сам
class MemoryCanvas {
public:
    static void FillRect(GfxSurface* surface, int32 left, int32 top, int32 right, int32 bottom, SurfaceColor color, GraphicsPalette* palette);
    static void Line(GfxSurface* surface, int x1, int y1, int x2, int y2, SurfaceColor color, GraphicsPalette* palette);
};
