#pragma once
#include "core/common.h"
#include "graphics/rhi/RhiTypes.h"
#include "math/Rect.h"

// Владелец кадра, в который рисует очередь 2D
class CanvasHost {
public:
    virtual ~CanvasHost() = default;
    // Открыть проход по текущей цели 2D с вьюпортом на всю цель; false - цели нет
    virtual bool BindCanvas() = 0;
    // Прямоугольник кадра, который покрывает текущая цель 2D
    virtual Rect GetCanvasArea() const = 0;
    // Цель меньше покрываемого прямоугольника кадра: картинки сглаживаются
    virtual bool IsCanvasScaled() const = 0;
    // Текущая цель 2D хранит линейный цвет
    virtual bool IsCanvasLinear() const = 0;
    // Перед выводом очереди: рисование, отложенное раньше неё
    virtual void BeforeCanvasFlush() {}
    // Перед изменением или уничтожением текстуры: отложенное рисование с ней
    virtual void BeforeImageChange(rhi::Texture /*texture*/) {}
};
