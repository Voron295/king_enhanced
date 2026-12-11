#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

// Назначение прохода. Логика игры, которую исполняет обход сцены (видимость машин,
// пробы фар, порядок детей, свет, двойники свечений, люди), идёт только в главном виде
// и в зеркалах; проходы без побочных эффектов (тени, грани кубов окружения) её не трогают
enum class RenderPass : uint8 {
    Main,
    Mirror,
    Shadow,
    EnvFace,
};

// Описание вида: задаётся до обхода и при обходе только читается. Система координат:
// матрицы row-vector (v' = v * M), ось глубины - Y (деление на y даёт NDC)
struct RenderView {
    // Мир -> камера и обратная ей (pos - камера в мире)
    Matrix mViewMatrix;
    Matrix mCameraToWorld;
    // Матрица пропорций вида без окон порталов
    Matrix mProjection;
    double mNearPlane {1.0};
    double mFarPlane {100000.0};
    // Ортографическая проекция: полуширина и полувысота вида в мире; 0 - перспектива
    float mOrthoHalfWidth {};
    float mOrthoHalfHeight {};

    RenderPass mPass {RenderPass::Main};
    // Терраин не рисуется (каскады теней без тени терраина). Его сетка построена под главную
    // камеру: вне её вида она грубая и тень даёт неточную
    bool mTerrainSkipped {};
    // Глаз LOD в мире: от него, а не от камеры вида считаются уровни LOD и дистанции
    // деревьев. Без глаза - камера. mLodProjScale - наибольший масштаб проекции вида
    // глаза (экранный размер LOD), 0 - своей проекции
    bool mLodEyeSet {};
    Vector3 mLodEye;
    float mLodProjScale {};

    // Детализация 0..100 (= 100 - ini.mDetailLevel) и она же долей 0..1
    int32 mDetailPercent {};
    double mDetailFactor {};
    // Масштаб экрана/mip (= ini.mScreenScale)
    double mScreenScale {1.0};
    // Маркер кадра (id прохода): BlockRoomDesc::PreRender сравнивает его с
    // room->mPortalFrameMarker (защита портальной рекурсии)
    int32 mFrameMarker {};
    // Время игры и его шаг за кадр; у видов, которые не двигают анимацию, шаг 0
    double mTimePassed {};
    double mGlobalRate {0.1};

    bool IsSideEffectFree() const { return mPass == RenderPass::Shadow || mPass == RenderPass::EnvFace; }
    bool IsOrtho() const { return mOrthoHalfWidth > 0.0f; }
    const Vector3& GetWorldCameraPos() const { return mCameraToWorld.pos; }

    void SetLodEye(const Vector3* eye, float projScale = 0.0f) {
        mLodEyeSet = eye != nullptr;
        if (eye) {
            mLodEye = *eye;
        }
        mLodProjScale = projScale;
    }
};
