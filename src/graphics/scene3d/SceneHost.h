#pragma once
#include "graphics/rhi/RhiTypes.h"
#include "math/Rect.h"

// Кадр или вид вне кадра, в который рисует контекст записи Scene3D: проход цели, вьюпорт и
// порядок с очередью 2D
class SceneHost {
public:
    // Рисовать есть куда
    virtual bool HasScene() const = 0;
    // Проход трёхмерного рисования открыт; вьюпорт игры в координатах кадра,
    // nullptr - вся цель
    virtual bool Bind3D(const Rect* viewport) = 0;
    // Отрисовка с проверкой глубины
    virtual void NoteDepthDraw() = 0;
    // Копия нарисованного для стадий с подложкой; пусто - копии нет
    virtual rhi::Texture UpdateSceneBackdrop() = 0;
    // Накопленная очередь 2D рисуется до следующей отрисовки. false - очередь пуста
    virtual bool FlushCanvas() = 0;
    // Рисование идёт в главный вид кадра
    virtual bool InPrimaryView() const = 0;

protected:
    ~SceneHost() = default;
};
