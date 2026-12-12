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

// Туман вида независимо от общего флага kRenderFog: небо со своим туманом включает его всегда
enum class FogOverride : uint8 {
    None,
    On,
    Off,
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
    // Глубина в виде главной камеры кадра: dot(мир, mLodDepthAxis) + mLodDepthOffset; ею
    // LOD с глазом меряет уровень, как в главном виде
    bool mLodDepthSet {};
    Vector3 mLodDepthAxis;
    float mLodDepthOffset {};

    // Детализация 0..100 (= 100 - ini.mDetailLevel) и она же долей 0..1
    int32 mDetailPercent {};
    double mDetailFactor {};
    // Масштаб экрана/mip (= ini.mScreenScale)
    double mScreenScale {1.0};
    // Маркер кадра (id прохода): BlockRoomDesc::PreRender сравнивает его с
    // room->mPortalFrameMarker (защита портальной рекурсии)
    int32 mFrameMarker {};
    // Туман: индекс цвета в палитре (-1 - выключен), границы и они же, нормированные на
    // ближнюю плоскость вида
    int32 mFogColorIndex {-1};
    double mFogStart {};
    double mFogEnd {};
    float mFogStartNorm {1000.0f};
    float mFogEndNorm {1000.0f};
    FogOverride mFogOverride {FogOverride::None};
    // Фоновый свет
    double mAmbientR {0.3};
    double mAmbientG {};
    double mAmbientB {};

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
