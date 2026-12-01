#include "ui/GraphicsSettingsWindow.h"

#include "core/DisplaySettings.h"
#include "core/GameApp.h"
#include "core/LoadingState.h"
#include "core/Settings.h"
#include "core/UserSettings.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "graphics/DisplayState.h"
#include "graphics/GraphicsDevice.h"
#include "graphics/frame/FrameRenderer.h"
#include "platform/Window.h"
#include "third_party/imgui/imgui.h"
#include "ui/DisplayOptions.h"
#include "ui/hud/HudLayout.h"
#include "ui/hud/HudSettings.h"
#include "ui/menu/Menu.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuGraphics.h"
#include "ui/menu/ingame/MenuInGamePause.h"
#include "ui/menu/ingame/RaceFrameResize.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace {

enum class Place : uint8 {
    None,
    MainMenu,
    Pause,
};

// Ползунки grf и dtl оригинала: значение 0..100 (182 - длина их дорожки в пикселях)
constexpr int32 kPercentMax = 100;

int32 OriginalToPercent(int32 value) {
    return std::clamp(value, 0, kPercentMax);
}

int16 PercentToOriginal(int32 percent) {
    return static_cast<int16>(std::clamp(percent, 0, kPercentMax));
}
// Ширина колонки элементов в размерах шрифта: в главном меню колонка с запасом
// помещается в круг плашки радиусом около 235 px кадра 800x600
constexpr float kContentWidth = 21.0f;
// Центр круглой плашки главного меню между колонками кнопок, кадр 800x600
constexpr float kMenuCircleX = 400.0f;
constexpr float kMenuCircleY = 327.0f;

struct WindowState {
    Place mPlace = Place::None;
    // Кадр imgui, в котором окно рисовалось: окно, открытое заново, берёт текущие настройки
    int32 mLastFrame             = -1;
    const DisplayLabels* mLabels = &kDisplayLabelsRussian;
    std::vector<platform::MonitorInfo> mMonitors;
    std::vector<std::string> mMonitorItems;
    std::vector<std::string> mLevelItems;
    DisplayModeList mModes;
    int32 mMonitor         = 0;
    int32 mMode            = 0;
    bool mWindowed         = false;
    bool mVsync            = true;
    bool mDeferred         = false;
    bool mNoLod            = true;
    int32 mShadowLevel     = 3;
    int32 mReflectionLevel = 3;
    bool mSsr              = true;
    bool mPaint            = true;
    // Проценты от шкалы оригинала
    int32 mDetail  = 55;
    int32 mQuality = 55;
    GameplayValues mGameplay;
    InterfaceValues mInterface;
    // Ползунок двигают: значение уже действует, файл пишется по отпусканию
    bool mGameplayUnsaved  = false;
    bool mInterfaceUnsaved = false;
};

// Выбор игрока ждёт ApplyGraphicsSettingsChanges: окно рисуется посреди вывода кадра
struct PendingChanges {
    bool mDisplay       = false;
    bool mSaveDisplay   = false;
    bool mShadows       = false;
    bool mReflections   = false;
    bool mGameplay      = false;
    bool mSaveGameplay  = false;
    bool mInterface     = false;
    bool mSaveInterface = false;
    bool mBack          = false;

    bool Any() const { return mDisplay || mSaveDisplay || mShadows || mReflections || mGameplay || mSaveGameplay || mInterface || mSaveInterface || mBack; }
};

WindowState sState;
PendingChanges sPending;

// Точка кадра игры в координаты imgui: кадр вписан в окно с полями
ImVec2 FrameToUi(float x, float y) {
    float windowX = x;
    float windowY = y;
    if (gDWidth > 0 && gDHeight > 0) {
        windowX = static_cast<float>(gFrameViewX) + x * static_cast<float>(gFrameViewWidth) / static_cast<float>(gDWidth);
        windowY = static_cast<float>(gFrameViewY) + y * static_cast<float>(gFrameViewHeight) / static_cast<float>(gDHeight);
    }
    const ImVec2 scale = ImGui::GetIO().DisplayFramebufferScale;
    if (scale.x > 0.0f && scale.y > 0.0f) {
        return ImVec2(windowX / scale.x, windowY / scale.y);
    }
    return ImVec2(windowX, windowY);
}

Place CurrentPlace() {
    if (IsGameLoading()) {
        return Place::None;
    }
    if (gTheGame && gTheGame->mMenuInGamePause && (gTheGame->mMenuInGamePause->bFlags & ScreenElement::kScreenVisible)) {
        return Place::Pause;
    }
    if (gMenuGraphics && (gMenuGraphics->bFlags & ScreenElement::kScreenVisible)) {
        return Place::MainMenu;
    }
    return Place::None;
}

// Разрешение при смене монитора: размер монитора и режим игры остаются, заданный
// размер - если он есть у нового монитора
// Режимы мониторов за запуск не меняются: перечисляются один раз на монитор
const std::vector<Size>& MonitorModes(const platform::MonitorInfo& monitor) {
    struct CachedModes {
        uint32 mDisplayId;
        std::vector<Size> mModes;
    };
    static std::vector<CachedModes> sCache;
    for (const CachedModes& cached : sCache) {
        if (cached.mDisplayId == monitor.displayId) {
            return cached.mModes;
        }
    }
    sCache.push_back({monitor.displayId, platform::EnumerateDisplayModes(monitor)});
    return sCache.back().mModes;
}

void FillModes(WindowState& state, platform::DisplayFrameSize frameSize, int32 width, int32 height) {
    const platform::MonitorInfo& monitor = state.mMonitors[static_cast<size_t>(state.mMonitor)];
    state.mMode                          = FillDisplayModes(MonitorModes(monitor), monitor, *state.mLabels, frameSize, width, height, state.mModes);
}

void InitState(WindowState& state, Place place, const DisplayLabels& labels) {
    state.mPlace        = place;
    state.mLabels       = &labels;
    state.mMonitors     = platform::EnumerateMonitors();
    state.mMonitorItems = MakeMonitorItems(state.mMonitors, labels);
    state.mLevelItems   = MakeLevelItems(labels);
    const bool valid    = static_cast<size_t>(gDisplaySettings.activeMonitor) < state.mMonitors.size();
    state.mMonitor      = valid ? gDisplaySettings.activeMonitor : 0;
    if (!state.mMonitors.empty()) {
        FillModes(state, gDisplaySettings.frameSize, gDisplaySettings.width, gDisplaySettings.height);
    }
    state.mWindowed        = gGraphicsDevice.IsWindowed();
    state.mVsync           = gDisplaySettings.vsync;
    state.mDeferred        = gGraphicsQuality.lighting == DisplaySettings::Lighting::Deferred;
    state.mNoLod           = gDisplaySettings.noLod;
    state.mShadowLevel     = GetShadowLevel();
    state.mReflectionLevel = GetReflectionLevel();
    state.mSsr             = gReflectionUserSettings.ssr;
    state.mPaint           = gReflectionUserSettings.paint;
    state.mGameplay        = {gCameraSettings.chaseSmoothing, gCameraSettings.chaseRotateSpeed, gCameraSettings.highCabinEye, gCameraSettings.cabZoom, gTrafficSettings.earlyDetail, gCameraSettings.trailerFraming, gTrafficSettings.density, gCareerSettings.licenceMovieOnce, gEffectsUserSettings.tyreSmoke};
    state.mInterface       = ReadInterfaceValues(gHudSettings);
    if (gMenuGraphics) {
        state.mDetail  = OriginalToPercent(gMenuGraphics->GetDetailLevel());
        state.mQuality = OriginalToPercent(gMenuGraphics->GetGraphicsQuality());
    }
}

// Подписи с тенью: в главном меню окно без фона стоит на подложке кадра
void ShadowText(const char* text, bool framed, ImU32 color) {
    ImVec2 pos = ImGui::GetCursorScreenPos();
    if (framed) {
        pos.y += ImGui::GetStyle().FramePadding.y;
    }
    ImGui::GetWindowDrawList()->AddText(ImVec2(pos.x + 1.0f, pos.y + 1.0f), IM_COL32(0, 0, 0, 230), text);
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    ImGui::TextUnformatted(text);
    ImGui::PopStyleColor();
}

ImU32 TextColor() {
    return ImGui::GetColorU32(ImGuiCol_Text);
}

ImU32 DisabledColor() {
    return ImGui::GetColorU32(ImGuiCol_TextDisabled);
}

// Подпись слева, поле до правого края колонки
void RowLabel(const char* label, float fieldX) {
    ImGui::AlignTextToFramePadding();
    ShadowText(label, true, TextColor());
    ImGui::SameLine(fieldX);
}

// Подпись флажка рисуется отдельно: у текста флажка imgui тени нет
bool ShadowCheckbox(const char* label, const char* id, bool* value, const char* tooltip = nullptr) {
    const bool changed = ImGui::Checkbox(id, value);
    if (tooltip) {
        ItemTooltip(tooltip);
    }
    ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
    ShadowText(label, true, TextColor());
    if (tooltip) {
        ItemTooltip(tooltip);
    }
    return changed;
}

float LevelComboWidth(const DisplayLabels& labels) {
    float text = 0.0f;
    for (const char* level : labels.mLevels) {
        text = std::max(text, ImGui::CalcTextSize(level).x);
    }
    return text + ImGui::GetFrameHeight() + ImGui::GetStyle().FramePadding.x * 2.0f;
}

void DrawGraphicsTab(float width) {
    WindowState& state          = sState;
    const DisplayLabels& labels = *state.mLabels;
    const ImGuiStyle& style     = ImGui::GetStyle();
    const bool mainMenu         = state.mPlace == Place::MainMenu;
    float labelWidth            = std::max(ImGui::CalcTextSize(labels.mMonitor).x, ImGui::CalcTextSize(labels.mMode).x);
    if (mainMenu) {
        labelWidth = std::max(labelWidth, std::max(ImGui::CalcTextSize(labels.mDetail).x, ImGui::CalcTextSize(labels.mQuality).x));
    }
    const float startX     = ImGui::GetCursorPosX();
    const float fieldX     = startX + labelWidth + style.ItemSpacing.x * 2.0f;
    const float fieldWidth = startX + width - fieldX;
    const float halfX      = startX + width * 0.5f;

    if (!state.mMonitors.empty()) {
        RowLabel(labels.mMonitor, fieldX);
        ImGui::SetNextItemWidth(fieldWidth);
        if (DisplayCombo("##monitor", state.mMonitorItems, state.mMonitor)) {
            platform::DisplayFrameSize frameSize = platform::DisplayFrameSize::Monitor;
            int32 frameWidth                     = 0;
            int32 frameHeight                    = 0;
            ReadDisplayMode(state.mModes, state.mMode, frameSize, frameWidth, frameHeight);
            FillModes(state, frameSize, frameWidth, frameHeight);
            sPending.mDisplay = true;
        }
        RowLabel(labels.mMode, fieldX);
        ImGui::SetNextItemWidth(fieldWidth);
        if (DisplayCombo("##mode", state.mModes.mItems, state.mMode)) {
            sPending.mDisplay = true;
        }
    }
    if (ShadowCheckbox(labels.mWindowed, "##windowed", &state.mWindowed)) {
        sPending.mDisplay = true;
    }
    ImGui::SameLine(halfX);
    if (ShadowCheckbox(labels.mVsyncShort, "##vsync", &state.mVsync, labels.mVsync)) {
        sPending.mSaveDisplay = true;
    }
    if (ShadowCheckbox(labels.mNoLodShort, "##nolod", &state.mNoLod, labels.mNoLod)) {
        sPending.mSaveDisplay = true;
    }
    // Тени и отражения есть только у deferred, выбранного при запуске
    const bool deferredNow = gFrameRenderer.IsDeferredLighting();
    if (deferredNow && state.mReflectionLevel > 0) {
        ImGui::SameLine(halfX);
        if (ShadowCheckbox(labels.mSsrShort, "##ssr", &state.mSsr, labels.mSsr)) {
            sPending.mReflections = true;
        }
        if (ShadowCheckbox(labels.mPaint, "##paint", &state.mPaint)) {
            sPending.mReflections = true;
        }
    }
    if (gDisplaySettings.activeRenderApi != rhi::Backend::OpenGLES) {
        if (ShadowCheckbox(labels.mDeferred, "##deferred", &state.mDeferred)) {
            sPending.mSaveDisplay = true;
        }
        ImGui::SameLine();
        char note[96];
        snprintf(note, sizeof(note), "(%s)", labels.mAfterRestartShort);
        ShadowText(note, true, DisabledColor());
        ItemTooltip(labels.mAfterRestart);
    }
    if (deferredNow) {
        const float comboWidth = LevelComboWidth(labels);
        ImGui::AlignTextToFramePadding();
        ShadowText(labels.mShadows, true, TextColor());
        ImGui::SameLine();
        ImGui::SetNextItemWidth(comboWidth);
        if (DisplayCombo("##shadows", state.mLevelItems, state.mShadowLevel)) {
            sPending.mShadows = true;
        }
        ImGui::SameLine(halfX);
        ShadowText(labels.mReflections, true, TextColor());
        ImGui::SameLine();
        ImGui::SetNextItemWidth(comboWidth);
        if (DisplayCombo("##reflections", state.mLevelItems, state.mReflectionLevel)) {
            sPending.mReflections = true;
        }
    }

    // Детализация и качество графики оригинала действуют с загрузки заезда
    if (mainMenu) {
        RowLabel(labels.mDetail, fieldX);
        ImGui::SetNextItemWidth(fieldWidth);
        if (ImGui::SliderInt("##detail", &state.mDetail, 0, kPercentMax, "%d%%", ImGuiSliderFlags_AlwaysClamp) && gMenuGraphics) {
            gMenuGraphics->SetDetailLevel(PercentToOriginal(state.mDetail));
        }
        RowLabel(labels.mQuality, fieldX);
        ImGui::SetNextItemWidth(fieldWidth);
        if (ImGui::SliderInt("##quality", &state.mQuality, 0, kPercentMax, "%d%%", ImGuiSliderFlags_AlwaysClamp) && gMenuGraphics) {
            gMenuGraphics->SetGraphicsQuality(PercentToOriginal(state.mQuality));
        }
    }
}

void DrawShadowText(const char* text) {
    ShadowText(text, true, TextColor());
}

void DrawContents(float width) {
    WindowState& state          = sState;
    const DisplayLabels& labels = *state.mLabels;
    const float startX          = ImGui::GetCursorPosX();
    if (ImGui::BeginTabBar("##tabs")) {
        if (ImGui::BeginTabItem(labels.mGraphicsTab)) {
            DrawGraphicsTab(width);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem(labels.mGameplayTab)) {
            if (DrawGameplayOptions(labels, state.mGameplay, width, DrawShadowText)) {
                sPending.mGameplay     = true;
                state.mGameplayUnsaved = true;
            }
            if (state.mGameplayUnsaved && !ImGui::IsAnyItemActive()) {
                sPending.mSaveGameplay = true;
                state.mGameplayUnsaved = false;
            }
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem(labels.mInterfaceTab)) {
            // Предел по кадру известен только в заезде
            const bool inPause          = state.mPlace == Place::Pause;
            const double sideScaleMax   = inPause ? GetSideScaleLimit() : HudSettings::kSideScaleMax;
            const double bottomScaleMax = inPause ? GetBottomScaleLimit() : HudSettings::kBottomScaleMax;
            // Ползунок показывает действующее значение, а сохранённое больше предела кадра
            // остаётся, пока игрок не тронет именно его
            InterfaceValues shown      = state.mInterface;
            shown.sideScale            = std::min(shown.sideScale, sideScaleMax);
            shown.bottomScale          = std::min(shown.bottomScale, bottomScaleMax);
            const InterfaceValues prev = shown;
            if (DrawInterfaceOptions(labels, shown, sideScaleMax, bottomScaleMax, width, DrawShadowText)) {
                const InterfaceValues saved = state.mInterface;
                state.mInterface            = shown;
                if (shown.sideScale == prev.sideScale) {
                    state.mInterface.sideScale = saved.sideScale;
                }
                if (shown.bottomScale == prev.bottomScale) {
                    state.mInterface.bottomScale = saved.bottomScale;
                }
                sPending.mInterface     = true;
                state.mInterfaceUnsaved = true;
            }
            if (state.mInterfaceUnsaved && !ImGui::IsAnyItemActive()) {
                sPending.mSaveInterface = true;
                state.mInterfaceUnsaved = false;
            }
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    if (state.mPlace == Place::MainMenu) {
        ImGui::Spacing();
        const float buttonWidth = ImGui::CalcTextSize(labels.mBack).x + ImGui::GetFontSize() * 2.0f;
        ImGui::SetCursorPosX(startX + (width - buttonWidth) * 0.5f);
        if (ImGui::Button(labels.mBack, ImVec2(buttonWidth, 0.0f))) {
            sPending.mBack = true;
        }
    }
}

// Монитор, разрешение и окно. В заезде кадр сразу встаёт в новый размер, в
// главном меню (кадр меню свой) размер кадра заезда действует со следующего заезда
void ApplyDisplay() {
    const WindowState& state = sState;
    if (state.mMonitors.empty()) {
        gGraphicsDevice.ApplyWindowSettings(state.mWindowed);
        gDisplaySettings.windowed = state.mWindowed;
        return;
    }
    const bool inRace       = state.mPlace == Place::Pause && gTheGame && gTheGame->mMenuInGamePause;
    const RaceLayout before = inRace ? CaptureRaceLayout() : RaceLayout {};

    if (state.mMonitor != gDisplaySettings.activeMonitor) {
        gDisplaySettings.monitor       = state.mMonitor;
        gDisplaySettings.activeMonitor = state.mMonitor;
    }
    gDisplaySettings.monitorRect = state.mMonitors[static_cast<size_t>(state.mMonitor)].rect;
    gDisplaySettings.windowed    = state.mWindowed;
    ReadDisplayMode(state.mModes, state.mMode, gDisplaySettings.frameSize, gDisplaySettings.width, gDisplaySettings.height);

    if (inRace) {
        // Без смены режима кадр заезда остаётся кадром меню
        int32 width       = gGameApp.mWidth;
        int32 height      = gGameApp.mHeight;
        int32 frameWidth  = 0;
        int32 frameHeight = 0;
        if ((gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoChangeMode) && gMenuGraphics->GetGameFrameSize(frameWidth, frameHeight)) {
            width  = frameWidth;
            height = frameHeight;
        }
        ResizeRaceFrame(before, width, height);
    }
    gGraphicsDevice.ApplyWindowSettings(state.mWindowed);
}

// Раскладка заезда и снимок под паузой зависят от масштабов, поэтому пересобираются; от
// настроек карты - только снимок, на котором она открыта
void ApplyInterface() {
    const WindowState& state = sState;
    const bool inRace        = state.mPlace == Place::Pause && gTheGame && gTheGame->mMenuInGamePause;
    const RaceLayout before  = inRace ? CaptureRaceLayout() : RaceLayout {};
    const bool layout        = gHudSettings.topBarScale != state.mInterface.topBarScale || gHudSettings.sideScale != state.mInterface.sideScale || gHudSettings.bottomScale != state.mInterface.bottomScale;
    WriteInterfaceValues(state.mInterface, gHudSettings);
    if (inRace && (layout || gMenuControls->GetMapShowState() != 0)) {
        ResizeRaceFrame(before, gGameApp.mWidth, gGameApp.mHeight);
    }
}

} // namespace

bool GraphicsSettingsWindowVisible() {
    return CurrentPlace() != Place::None;
}

void DrawGraphicsSettingsWindow(ImFont* font) {
    const Place place = CurrentPlace();
    if (place == Place::None) {
        sState.mPlace = Place::None;
        return;
    }
    const int32 frame = ImGui::GetFrameCount();
    if (place != sState.mPlace || frame != sState.mLastFrame + 1) {
        InitState(sState, place, font ? kDisplayLabelsRussian : kDisplayLabelsEnglish);
    }
    sState.mLastFrame = frame;
    const ImGuiIO& io = ImGui::GetIO();
    if (font) {
        ImGui::PushFont(font);
    }
    const float fontSize   = ImGui::GetFontSize();
    const float width      = fontSize * kContentWidth;
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings |
                             ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize;
    if (place == Place::Pause) {
        // Справа: меню паузы прижато к левому краю. Подложка - фон окна
        ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x - fontSize, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(1.0f, 0.5f));
    } else {
        // Подложка - заливка кадра под меню (MenuGraphics), окно без фона
        flags |= ImGuiWindowFlags_NoBackground;
        ImGui::SetNextWindowPos(FrameToUi(kMenuCircleX, kMenuCircleY), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    }
    const ImGuiStyle& style = ImGui::GetStyle();
    const float outer       = width + style.WindowPadding.x * 2.0f;
    ImGui::SetNextWindowSizeConstraints(ImVec2(outer, 0.0f), ImVec2(outer, FLT_MAX));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, fontSize * 0.5f);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(style.ItemSpacing.x, style.ItemSpacing.y * 0.75f));
    ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, fontSize);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(kSettingsBackColor[0] / 255.0f, kSettingsBackColor[1] / 255.0f, kSettingsBackColor[2] / 255.0f, 0.85f));
    if (ImGui::Begin("##GraphicsSettings", nullptr, flags)) {
        DrawContents(width);
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(4);
    if (font) {
        ImGui::PopFont();
    }
}

void ApplyGraphicsSettingsChanges() {
    if (!sPending.Any()) {
        return;
    }
    const PendingChanges pending = sPending;
    sPending                     = {};
    const WindowState& state     = sState;

    if (pending.mDisplay) {
        ApplyDisplay();
    }
    if (pending.mDisplay || pending.mSaveDisplay) {
        gDisplaySettings.vsync    = state.mVsync;
        gDisplaySettings.noLod    = state.mNoLod;
        gGraphicsQuality.lighting = state.mDeferred ? DisplaySettings::Lighting::Deferred : DisplaySettings::Lighting::Forward;
    }
    if (pending.mShadows) {
        ApplyShadowLevel(state.mShadowLevel);
    }
    if (pending.mReflections) {
        ApplyReflectionLevel(state.mReflectionLevel);
        if (state.mReflectionLevel > 0) {
            gReflectionUserSettings.ssr   = state.mSsr;
            gReflectionUserSettings.paint = state.mPaint;
        }
    }
    if (pending.mGameplay) {
        gCameraSettings.chaseSmoothing   = state.mGameplay.chaseSmoothing;
        gCameraSettings.chaseRotateSpeed = state.mGameplay.chaseRotateSpeed;
        gCameraSettings.highCabinEye     = state.mGameplay.highCabinEye;
        gCameraSettings.cabZoom          = state.mGameplay.cabZoom;
        gTrafficSettings.earlyDetail     = state.mGameplay.earlyTraffic;
        gCameraSettings.trailerFraming   = state.mGameplay.trailerFraming;
        gTrafficSettings.density         = state.mGameplay.trafficDensity;
        gCareerSettings.licenceMovieOnce = state.mGameplay.licenceMovieOnce;
        gEffectsUserSettings.tyreSmoke   = state.mGameplay.tyreSmoke;
    }
    if (pending.mInterface) {
        ApplyInterface();
    }
    if (pending.mDisplay || pending.mSaveDisplay || pending.mShadows || pending.mReflections || pending.mSaveGameplay || pending.mSaveInterface) {
        SaveSettings();
    }
    // Выход тем же путём, что и переход к другому пункту главного меню: он же пишет grf и dtl в ini
    if (pending.mBack && gMenuGraphics && CurrentPlace() == Place::MainMenu) {
        gMenuGraphics->SpriteClicked(Menu::kBtnOk);
    }
}
