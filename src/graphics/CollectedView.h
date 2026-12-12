#pragma once
#include "core/common.h"
#include "graphics/RenderCollector.h"
#include "graphics/RenderView.h"
#include "math/Matrix.h"

// Вид со своим обходом: описание, сборщик и его список. Собирается без рендерера, рисует
// его любой рендерер (Renderer::DrawView); между сбором и рисованием не меняется
class CollectedView {
public:
    CollectedView()                                = default;
    CollectedView(const CollectedView&)            = delete;
    CollectedView& operator=(const CollectedView&) = delete;

    const RenderView& GetView() const { return mView; }
    RenderView& EditView() { return mView; }
    RenderCollector& GetCollector() { return mCollector; }
    const RenderCollector& GetCollector() const { return mCollector; }

    // Вьюпорт вида - цель размером рендерера, который его рисует
    void SetBaseViewport(uint32 width, uint32 height) { mCollector.SetBaseViewport(width, height); }
    // Камера вида: описание и базовый уровень стеков сборщика
    void SetCamera(const Matrix& view, const Matrix& proj) {
        mView.SetCamera(view, proj);
        mCollector.SetCamera(view, proj);
    }

private:
    RenderView mView;
    RenderCollector mCollector {mView};
};
