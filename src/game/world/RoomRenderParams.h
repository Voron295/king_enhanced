#pragma once
#include "core/DoubleLinkedNode.h"
#include "graphics/RenderView.h"

// Параметры рендера комнаты или вида: GameBase::mIniParamsData и у каждого вида (в т.ч. Mirrors).
// Раскладывает поля в Renderer ApplyIniParams, копирует по значению GameBase::RenderBackground
class RoomRenderParams : public DoubleLinkedNode {
public:
    double mFogFar {900.0};        // SetFog arg2
    double mFogNear {300.0};       // SetFog arg1
    double mFarPlane {100000.0};   // RenderView::mFarPlane
    double mNearPlane {1.0};       // RenderView::mNearPlane
    double mAmbientR {0.3};        // SetAmbient r
    double mAmbientG {-1.0};       // SetAmbient g
    double mAmbientB {-1.0};       // SetAmbient b
    int mFogMode {8};              // SetFog arg3 (режим, плотность)
    FogOverride mFogOverride {FogOverride::None};
    int mBackFile {};              // индекс back-file (перебивается mBackFile комнаты; Mirrors ставит 1)
    int mBackOffsetY {};           // вертикальный сдвиг back-слоя на экране
    int mBackFillColorTop {-1};    // цвет заливки полосы над back-текстурой (-1 - нет, 0 - пиксель края)
    int mBackFillColorBottom {-1}; // цвет заливки полосы под back-текстурой (-1 - нет, 0 - пиксель края)
    // Высота скайдома сжимается к плоскости отсчёта: z = (z - mSkyDomeBaseZ) * mSkyDomeZScale + mSkyDomeBaseZ
    double mSkyDomeBaseZ {};
    double mSkyDomeZScale {1.0};
    int mDetailLevel {100};    // mDetailPercent = clamp(100 - mDetailLevel)
    double mScreenScale {1.0}; // Renderer::mScreenScale
};
