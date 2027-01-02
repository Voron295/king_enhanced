#pragma once
#include "math/Rect.h"

// Матрица 4x4 по строкам, трансляция в четвёртой строке
struct RenderMatrix {
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};

namespace scene3d {

// Перспективная камера главного вида: по ней считаются свет, тени и LOD видов вне кадра
struct ViewBase {
    RenderMatrix mView {};
    RenderMatrix mProjection {};
    // Вьюпорт в координатах кадра
    Rect mViewport {};
    bool mValid {};
};

} // namespace scene3d
