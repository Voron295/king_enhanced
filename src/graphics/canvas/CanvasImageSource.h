#pragma once

struct CpuSurface;

// Хранитель картинок, которые рисует очередь 2D
class CanvasImageSource {
public:
    virtual ~CanvasImageSource() = default;
    // Текстура картинки создана и совпадает с её пикселями; false - рисовать нечего
    virtual bool PrepareCanvasImage(CpuSurface& surface) = 0;
};
