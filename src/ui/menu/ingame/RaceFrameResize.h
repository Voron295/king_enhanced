#pragma once
#include "core/common.h"
#include "ui/hud/HudLayout.h"

// Раскладка заезда, зависящая от размера кадра и настроек вывода
struct RaceLayout {
    HudSpace mSpace;
    int32 mBackX {};
    int32 mBackY {};
    int32 mSideX {};
    int32 mSideY {};
    int32 mFrameWidth {};
    int32 mFrameHeight {};
    float mWideScreen {};
};

// Снимается до смены gDisplaySettings и gHudSettings: пространства HUD зависят от них
RaceLayout CaptureRaceLayout();

// Смена кадра посреди заезда: видеорежим width x height (если размер другой),
// экраны и меню заезда, боковые панели, зеркала, обзор кабины - под новый кадр
// и настройки вывода
void ResizeRaceFrame(const RaceLayout& before, int32 width, int32 height);

// Кадр после смены размера готов: снимок паузы, снятый в старом кадре, снимается
// заново, без шага мира. Зовётся после MarkFrameComplete, там же, где меню паузы снимает фон
void CompleteRaceFrameResize();
