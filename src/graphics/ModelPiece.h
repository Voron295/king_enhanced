#pragma once
#include "core/common.h"
#include "graphics/rhi/FrameCounters.h"

class Material;
class BoundSphere;
struct StaticMeshRange;

// Кусок модели - одна отрисовка из буферов модуля. Указатели - на данные модуля, живут вместе с ним
struct ModelPiece {
    const StaticMeshRange* mRange {};
    // Материал из файла: его слои анимируют координаты текстур. nullptr - сплошной кусок карты
    // теней: рисуется только глубина
    Material* mMaterial {};
    // Материал отрисовки: mMaterial с раскраской экземпляра
    Material* mPainted {};
    // Сфера элемента в пространстве модели
    const BoundSphere* mBounds {};
    // Индексы куска; 0 - вершины подряд, без индексов
    uint32 mFirstIndex {};
    uint32 mIndexCount {};
    // Renderer::kShowFace*
    int32 mShowFace {};
    uint8 mUvCount {};
    // Блик берётся из цвета вершины
    bool mVertexSpecular {};
    // Материал анимирует координаты текстур, mFaceAnimation - вариант граней
    bool mAnimated {};
    bool mFaceAnimation {};
    // Отсечение, обратное отсечению вида
    bool mReverseCull {};

    bool IsDepthOnly() const { return !mMaterial; }
    // Тот же кусок без материала: в очереди одинаковы все куски с общей раскладкой вершин
    ModelPiece WithoutMaterial() const {
        ModelPiece piece;
        piece.mRange       = mRange;
        piece.mBounds      = mBounds;
        piece.mFirstIndex  = mFirstIndex;
        piece.mIndexCount  = mIndexCount;
        piece.mReverseCull = mReverseCull;
        return piece;
    }
};

// Статистика отрисовки моделей
struct ModelStats {
    // Треугольники элементов по видам: есть текстура (бит 0) + 0 с запечённым цветом, 2 с нормалями,
    // 4 индексный с цветом вершин, 6 индексный с нормалями
    int32 mElementFaces[8] {};
    int32 mElements {};
    // Грани элементов, которые рисуются прогонами
    int32 mRunFaces {};
    // Треугольники полос упрощённого и детального пути и число полос
    int32 mStripTriangles[2] {};
    int32 mStrips {};
    rhi::MeshDrawCounters mDraws;
};
