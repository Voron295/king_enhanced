#pragma once
#include "game/blocks/BlockAnmObj.h"
#include "math/Matrix.h"

class Renderer;

// 0x64C790 - двойник модели: повторная отрисовка уже существующего блока с другой
// мировой матрицей и форсированным кадром анимации. Живут только в массиве TaskTwinsCollector
class TwinNode : public BlockAnmObj {
public:
    // Снимок вершины стека мировых матриц рендерера на момент вызова callback
    Matrix mTransform;
    // Блок-источник кадра анимации (тот же указатель, что mModel)
    BlockBase* mAnimSource {};

    TwinNode(); // 0x4C4BF0

    // 0x4C4CC0 - позиция центра сферы через mTransform; всегда возвращает 0
    bool GetPos(Vector3& pos) override;

    // 0x4C4C60
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override;
};
