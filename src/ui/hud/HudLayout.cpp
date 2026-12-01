#include "ui/hud/HudLayout.h"

#include "core/GameApp.h"
#include "game/tasks/viewer/Viewer.h"
#include "graphics/DisplayState.h"
#include "ui/hud/HudSettings.h"
#include "ui/menu/MenuGraphics.h"

#include <algorithm>
#include <cmath>

// Ширина полосы приборов и строки сообщений в пикселях их графики
static const int32 kBarWidth = 1600;

// Высота кадра, выше которой полоса приборов, линии и иконки карты растут вместе с кадром
static const int32 kBaseFrameHeight = 1200;

// Толщина линий карты на кадрах до 1200 в пикселях: сглаженная линия тоньше бледнеет
static const float kMapLineWidth = 1.5f;

// Ширина кадра, под которую свёрстана самая узкая раскладка полосы приборов
static const int32 kCompactBarWidth = 640;

// Высота кадра оригинала по набору графики интерфейса
static const int32 kHudModeHeights[4] = {480, 600, 768, 1200};

// Наименьший кадр оригинала. На нём видна лишь часть фонов высотой 1200, и всё значимое
// панелей и меню в неё входит
static const int32 kSmallFrameWidth  = 640;
static const int32 kSmallFrameHeight = 480;

static HudSpace FrameSpace() {
    return HudSpace {1.0f, 0, 0, gGameApp.mWidth, gGameApp.mHeight};
}

// Кадр заезда совпадает с экраном; в меню и роликах кадр свой
static bool IsNativeGameFrame() {
    int32 width  = 0;
    int32 height = 0;
    return gMenuGraphics && gMenuGraphics->HasDisplayFrameSize() && gMenuGraphics->GetGameFrameSize(width, height) &&
           width == gGameApp.mWidth && height == gGameApp.mHeight;
}

// Высота кадра оригинала для набора графики заезда, 0 - вне заезда
static int32 SideBaseHeight() {
    if (!IsNativeGameFrame()) {
        return 0;
    }
    const int32 mode = gMenuGraphics->GetHudMode();
    if (mode < MenuGraphics::kVideoResSmall || mode > MenuGraphics::kVideoResHuge) {
        return 0;
    }
    return kHudModeHeights[mode / MenuGraphics::kVideoResStep - 1];
}

// Масштаб, при котором часть кадра оригинала под полосой занимает высоту кадра под полосой приборов
static float SideFitScale(int32 baseHeight) {
    return static_cast<float>(gGameApp.mHeight - GetTopBarBottom()) / static_cast<float>(baseHeight - kTopBarHeight);
}

// По высоте видимая часть не меньше, чем на наименьшем кадре оригинала; по ширине в
// пространство входит весь наименьший кадр (подложка сервиса шириной 640)
static double SideScaleLimit(int32 baseHeight) {
    const double byHeight = static_cast<double>(baseHeight - kTopBarHeight) / static_cast<double>(kSmallFrameHeight - kTopBarHeight);
    const double byWidth  = static_cast<double>(gGameApp.mWidth) / (static_cast<double>(kSmallFrameWidth) * SideFitScale(baseHeight));
    return std::max(1.0, std::min(byHeight, byWidth));
}

static double SideScaleFactor(int32 baseHeight) {
    return std::clamp(gHudSettings.sideScale, HudSettings::kSideScaleMin, SideScaleLimit(baseHeight));
}

double GetSideScaleLimit() {
    const int32 baseHeight = SideBaseHeight();
    return baseHeight != 0 ? SideScaleLimit(baseHeight) : 1.0;
}

HudSpace GetSideHudSpace() {
    HudSpace space         = FrameSpace();
    const int32 baseHeight = SideBaseHeight();
    if (baseHeight == 0) {
        return space;
    }
    const int32 barBottom = GetTopBarBottom();
    space.mScale          = SideFitScale(baseHeight) * static_cast<float>(SideScaleFactor(baseHeight));
    // Середина части под полосой высотой kTopBarHeight - на середине кадра под полосой приборов
    const float overflow = static_cast<float>(baseHeight - kTopBarHeight) * space.mScale - static_cast<float>(gGameApp.mHeight - barBottom);
    space.mOriginY       = barBottom - static_cast<int32>(std::lround(static_cast<float>(kTopBarHeight) * space.mScale)) - static_cast<int32>(std::lround(overflow * 0.5f));
    space.mHeight        = baseHeight;
    space.mWidth         = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mWidth) / space.mScale));
    // Без поправки верх части под полосой и так на нижнем крае полосы
    if (overflow > 0.0f) {
        space.mClipTop = barBottom;
    }
    return space;
}

// Половина видимой высоты от середины части под полосой: при поправке 1 точно её края
static double SideVisibleHalf(int32 baseHeight) {
    return static_cast<double>(baseHeight - kTopBarHeight) * 0.5 / SideScaleFactor(baseHeight);
}

int32 GetSideHudVisibleTop() {
    const int32 baseHeight = SideBaseHeight();
    if (baseHeight == 0) {
        return kTopBarHeight;
    }
    const double middle = static_cast<double>(baseHeight + kTopBarHeight) * 0.5;
    return static_cast<int32>(std::ceil(middle - SideVisibleHalf(baseHeight)));
}

int32 GetSideHudVisibleBottom() {
    const int32 baseHeight = SideBaseHeight();
    if (baseHeight == 0) {
        return gGameApp.mHeight;
    }
    const double middle = static_cast<double>(baseHeight + kTopBarHeight) * 0.5;
    return static_cast<int32>(std::floor(middle + SideVisibleHalf(baseHeight)));
}

HudSpace GetSideHudSpaceForSurface(int32 surfaceTop) {
    HudSpace space = GetSideHudSpace();
    space.mOriginY -= static_cast<int32>(std::lround(static_cast<float>(surfaceTop - kTopBarHeight) * space.mScale));
    return space;
}

// Масштаб строки сообщений без поправки: на кадре шире строки - во всю ширину кадра
static float BottomBaseScale() {
    return std::max(1.0f, static_cast<float>(gGameApp.mWidth) / static_cast<float>(kBarWidth));
}

// По ширине видно не меньше, чем на наименьшем кадре оригинала
static double BottomScaleLimit() {
    const double byWidth = static_cast<double>(gGameApp.mWidth) / (static_cast<double>(kSmallFrameWidth) * BottomBaseScale());
    return std::max(1.0, std::min(byWidth, HudSettings::kBottomScaleMax));
}

double GetBottomScaleLimit() {
    return IsNativeGameFrame() ? BottomScaleLimit() : 1.0;
}

HudSpace GetBottomHudSpace() {
    HudSpace space = FrameSpace();
    if (!IsNativeGameFrame()) {
        return space;
    }
    const double factor = std::clamp(gHudSettings.bottomScale, HudSettings::kBottomScaleMin, BottomScaleLimit());
    if (factor == 1.0) {
        if (gGameApp.mWidth <= kBarWidth) {
            return space;
        }
        space.mScale = BottomBaseScale();
        space.mWidth = kBarWidth;
    } else {
        // Строка у нижнего края по центру, края фона на узком для неё кадре за кадром
        space.mScale   = BottomBaseScale() * static_cast<float>(factor);
        space.mWidth   = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mWidth) / space.mScale));
        space.mHeight  = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mHeight) / space.mScale));
        space.mOriginY = gGameApp.mHeight - static_cast<int32>(std::lround(static_cast<float>(space.mHeight) * space.mScale));
        return space;
    }
    space.mHeight = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mHeight) / space.mScale));
    return space;
}

static float FrameHeightScale() {
    return std::max(1.0f, static_cast<float>(gGameApp.mHeight) / static_cast<float>(kBaseFrameHeight));
}

// Не крупнее, чем входит в ширину кадра самая узкая раскладка полосы
static float TopBarScale() {
    const float width     = static_cast<float>(gGameApp.mWidth);
    const float autoScale = FrameHeightScale();
    const float fitWidth  = width / static_cast<float>(kCompactBarWidth);
    return std::min(autoScale * static_cast<float>(gHudSettings.topBarScale), fitWidth);
}

HudSpace GetTopHudSpace() {
    HudSpace space = FrameSpace();
    if (!IsNativeGameFrame()) {
        return space;
    }
    space.mScale         = TopBarScale();
    space.mHeight        = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mHeight) / space.mScale));
    const int32 barWidth = static_cast<int32>(std::lround(static_cast<float>(kBarWidth) * space.mScale));
    if (gGameApp.mWidth >= barWidth) {
        space.mOriginX = (gGameApp.mWidth - barWidth) / 2;
        space.mWidth   = kBarWidth;
    } else {
        space.mWidth = static_cast<int32>(static_cast<float>(gGameApp.mWidth) / space.mScale);
    }
    return space;
}

int32 GetTopBarBottom() {
    const HudSpace space = GetTopHudSpace();
    return space.mOriginY + static_cast<int32>(std::lround(static_cast<float>(kTopBarHeight) * space.mScale));
}

int32 GetTopOverlayTop() {
    return gViewerInstance ? GetTopBarBottom() : kTopBarHeight;
}

float GetRaceViewWideScreenFactor() {
    const float factor = GetWideScreenFactor();
    const int32 height = gGameApp.mHeight;
    const int32 extra  = GetTopBarBottom() - kTopBarHeight;
    if (extra == 0 || height - extra <= 0) {
        return factor;
    }
    return factor * static_cast<float>(height) / static_cast<float>(height - extra);
}

float GetMapLineWidth() {
    return kMapLineWidth * FrameHeightScale() * static_cast<float>(gHudSettings.mapLineScale);
}

float GetMapIconScale() {
    return FrameHeightScale() * static_cast<float>(gHudSettings.mapIconScale);
}

HudSpace GetLoadingScreenSpace(int32 imageWidth, int32 imageHeight) {
    HudSpace space = FrameSpace();
    if (!IsNativeGameFrame() || imageWidth <= 0 || imageHeight <= 0) {
        return space;
    }
    const float scaleX = static_cast<float>(gGameApp.mWidth) / static_cast<float>(imageWidth);
    const float scaleY = static_cast<float>(gGameApp.mHeight) / static_cast<float>(imageHeight);
    space.mScale       = scaleX > scaleY ? scaleX : scaleY;
    space.mWidth       = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mWidth) / space.mScale));
    space.mHeight      = static_cast<int32>(std::lround(static_cast<float>(gGameApp.mHeight) / space.mScale));
    return space;
}
