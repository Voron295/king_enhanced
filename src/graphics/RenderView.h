#pragma once
#include "core/common.h"
#include "graphics/GfxSurface.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <algorithm>

// Назначение прохода: что и в какую цель рисует вид
enum class RenderPass : uint8 {
    Main,
    Mirror,
    Shadow,
    EnvFace,
};

// Возможности вида: что обход делает кроме отрисовки геометрии
enum ViewCaps : uint32 {
    // Отрисовка пишет состояние сцены: накопитель людей, двойники свечений, отметка обхода
    // света машины
    kViewWritesState = 1u << 0,
    // 2D поверх кадра: маски, отладочные метки
    kViewScreenOverlay  = 1u << 1,
    kViewContactShadows = 1u << 2,
    // Отладочный noLod поднимает до детали и узлы LOD без дальнего варианта
    kViewLodForcedDetail = 1u << 3,
    // Машина игрока с прицепом не рисуется: камера вида в её кабине
    kViewHidesOwnVehicle = 1u << 4,
    // Главный вид игры: горизонт моря, накопители свечений и искр, камера эффектов - его
    kViewPrimary = 1u << 5,
    // Блик солнца на стекле камеры главного вида (BlockFlag::SunGlare)
    kViewSunGlare = 1u << 6,

    kViewMainCaps = kViewWritesState | kViewScreenOverlay | kViewContactShadows | kViewLodForcedDetail | kViewSunGlare,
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
    // Цель: окно вида в кадре и размер базового вьюпорта
    Rect mArea {};
    uint32 mViewportWidth {};
    uint32 mViewportHeight {};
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
    // Биты ViewCaps
    uint32 mCaps {kViewMainCaps};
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

    // Базовый вьюпорт в fixed-point 12.20: ((w-1)/2) << 20
    int32 GetBaseHalfW() const { return static_cast<int32>((mViewportWidth << 19) - 0x80000); }
    int32 GetBaseHalfH() const { return static_cast<int32>((mViewportHeight << 19) - 0x80000); }
    void SetTarget(GfxSurface* surface) {
        mArea           = surface->GetWindowRect();
        mViewportWidth  = surface->mWidth;
        mViewportHeight = surface->mHeight;
    }
    bool Has(uint32 caps) const { return (mCaps & caps) == caps; }
    void SetCaps(uint32 caps, bool on) { mCaps = on ? mCaps | caps : mCaps & ~caps; }
    bool IsOrtho() const { return mOrthoHalfWidth > 0.0f; }
    const Vector3& GetWorldCameraPos() const { return mCameraToWorld.pos; }

    // Камера: мир -> камера и матрица пропорций
    void SetCamera(const Matrix& view, const Matrix& proj) {
        mViewMatrix    = view;
        mCameraToWorld = view.Inverse();
        mProjection    = proj;
        mDetailFactor  = std::clamp(mDetailPercent * 0.01, 0.0, 1.0);
    }
    // 0x5ADC10 - туман: границы в мире и нормированные на ближнюю плоскость, цвет из палитры
    void SetFog(double fogStart, double fogEnd, int colorIdx) {
        mFogColorIndex = colorIdx;
        mFogStart      = fogStart;
        mFogEnd        = fogEnd;
        mFogEndNorm    = (float)(fogEnd / mNearPlane);
        mFogStartNorm  = (float)(fogStart / mNearPlane);
    }
    // 0x5ADD80 - фоновый свет, g/b < 0 означает "как r"
    void SetAmbient(double r, double g, double b) {
        mAmbientR = r;
        mAmbientG = g < 0.0 ? r : g;
        mAmbientB = b < 0.0 ? r : b;
    }

    void SetLodEye(const Vector3* eye, float projScale = 0.0f) {
        mLodEyeSet = eye != nullptr;
        if (eye) {
            mLodEye = *eye;
        }
        mLodProjScale = projScale;
    }
};
