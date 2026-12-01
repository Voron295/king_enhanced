#include "core/Log.h"
#include "core/Version.h"
#include "platform/Window.h"
#include "platform/sdl/SdlVideo.h"
#include "third_party/imgui/imgui.h"
#include "third_party/imgui/imgui_impl_opengl3.h"
#include "third_party/imgui/imgui_impl_sdl3.h"
#include "ui/DisplayOptions.h"
#include "ui/EmbeddedFonts.h"
#include "ui/hud/HudSettings.h"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <string>

namespace platform {

namespace {

const char kTitle[]           = "King of the Road: Enhanced";
const float kFontSize         = 15.0f;
const char kRepositoryLabel[] = "github.com/Voron295/king_enhanced";
const char kRepositoryUrl[]   = "https://github.com/Voron295/king_enhanced";

enum class Outcome : uint8 {
    Open,
    Accepted,
    Cancelled,
};

struct DialogState {
    const std::vector<MonitorInfo>* mMonitors = nullptr;
    const DisplayLabels* mLabels              = nullptr;
    // Настройки на входе: по ним выбираются начальные строки списков
    DisplayChoice mInitial;
    std::vector<std::string> mMonitorItems;
    DisplayModeList mModes;
    int32 mMonitor = 0;
    int32 mMode    = 0;
    bool mWindowed = false;
    bool mVsync    = true;
    bool mDeferred = false;
    std::vector<std::string> mLevelItems;
    int32 mShadowLevel     = 3;
    int32 mReflectionLevel = 3;
    bool mSsr              = true;
    bool mPaint            = true;
    bool mNoLod            = true;
    bool mTunnelLamps      = true;
    GameplayValues mGameplay;
    InterfaceValues mInterface;
    LightingValues mLighting;
    bool mHide       = false;
    bool mPopupOpen  = false;
    bool mEnterPress = false;
};

struct GlWindow {
    SDL_Window* mWindow    = nullptr;
    SDL_GLContext mContext = nullptr;
    const char* mGlsl      = nullptr;
    bool mVsync            = false;
};

struct GlVersion {
    int32 mMajor;
    int32 mMinor;
    const char* mGlsl;
};

// macOS даёт только core-профиль 3.2+ (фактически 4.1) с forward-compatible
#ifdef __APPLE__
const GlVersion kGlVersions[] = {{3, 2, "#version 150"}};
#else
const GlVersion kGlVersions[] = {{3, 3, "#version 330 core"}, {3, 2, "#version 150"}};
#endif

void FillModes(DialogState& state, int32 monitorIndex) {
    const MonitorInfo& monitor = (*state.mMonitors)[static_cast<size_t>(monitorIndex)];
    state.mMode                = FillDisplayModes(monitor, *state.mLabels, state.mInitial.frameSize, state.mInitial.width, state.mInitial.height, state.mModes);
}

void InitState(DialogState& state) {
    const std::vector<MonitorInfo>& monitors = *state.mMonitors;
    state.mMonitorItems                      = MakeMonitorItems(monitors, *state.mLabels);
    const bool valid                         = state.mInitial.monitor >= 0 && static_cast<size_t>(state.mInitial.monitor) < monitors.size();
    state.mMonitor                           = valid ? state.mInitial.monitor : 0;
    FillModes(state, state.mMonitor);
    state.mWindowed        = state.mInitial.windowed;
    state.mVsync           = state.mInitial.vsync;
    state.mDeferred        = state.mInitial.deferredLighting;
    state.mLevelItems      = MakeLevelItems(*state.mLabels);
    state.mShadowLevel     = std::clamp(state.mInitial.shadowLevel, 0, 4);
    state.mReflectionLevel = std::clamp(state.mInitial.reflectionLevel, 0, 4);
    state.mSsr             = state.mInitial.ssr;
    state.mPaint           = state.mInitial.paintReflections;
    state.mNoLod           = state.mInitial.noLod;
    state.mTunnelLamps     = state.mInitial.tunnelLamps;
    state.mHide            = !state.mInitial.showDialog;
    state.mGameplay        = state.mInitial.gameplay;
    state.mInterface       = {
              .topBarScale  = state.mInitial.topBarScale,
              .sideScale    = state.mInitial.sideScale,
              .bottomScale  = state.mInitial.bottomScale,
              .mapLineScale = state.mInitial.mapLineScale,
              .mapIconScale = state.mInitial.mapIconScale,
              .mapSize      = state.mInitial.mapSize,
              .minimapSize  = state.mInitial.minimapSize,
    };
}

void ReadState(const DialogState& state, DisplayChoice& choice) {
    choice.monitor          = state.mMonitor;
    choice.windowed         = state.mWindowed;
    choice.vsync            = state.mVsync;
    choice.deferredLighting = state.mInitial.lightingChoice && state.mDeferred;
    choice.shadowLevel      = state.mShadowLevel;
    choice.reflectionLevel  = state.mReflectionLevel;
    choice.ssr              = state.mSsr;
    choice.paintReflections = state.mPaint;
    choice.noLod            = state.mNoLod;
    choice.gameplay         = state.mGameplay;
    choice.tunnelLamps      = state.mTunnelLamps;
    choice.topBarScale      = state.mInterface.topBarScale;
    choice.sideScale        = state.mInterface.sideScale;
    choice.bottomScale      = state.mInterface.bottomScale;
    choice.mapLineScale     = state.mInterface.mapLineScale;
    choice.mapIconScale     = state.mInterface.mapIconScale;
    choice.mapSize          = state.mInterface.mapSize;
    choice.minimapSize      = state.mInterface.minimapSize;
    choice.showDialog       = !state.mHide;
    ReadDisplayMode(state.mModes, state.mMode, choice.frameSize, choice.width, choice.height);
}

// Пункт света: флажок в колонке полей, подсказка по наведению
void LightCheckbox(const char* label, const char* tip, float fieldX, bool* value) {
    ImGui::SetCursorPosX(fieldX);
    ImGui::Checkbox(label, value);
    ImGui::SetItemTooltip("%s", tip);
}

// Вкладка "Графика": монитор, разрешение, окно, улучшенная графика
void DrawGraphicsTab(DialogState& state, float fieldX, float comboWidth) {
    const DisplayLabels& labels = *state.mLabels;
    const ImGuiStyle& style     = ImGui::GetStyle();
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(labels.mMonitor);
    ImGui::SameLine(fieldX);
    ImGui::SetNextItemWidth(comboWidth);
    if (DisplayCombo("##monitor", state.mMonitorItems, state.mMonitor)) {
        FillModes(state, state.mMonitor);
    }

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(labels.mMode);
    ImGui::SameLine(fieldX);
    ImGui::SetNextItemWidth(comboWidth);
    DisplayCombo("##mode", state.mModes.mItems, state.mMode);

    ImGui::SetCursorPosX(fieldX);
    ImGui::Checkbox(labels.mWindowed, &state.mWindowed);
    ImGui::SetCursorPosX(fieldX);
    ImGui::Checkbox(labels.mVsync, &state.mVsync);
    if (state.mInitial.lightingChoice) {
        ImGui::SetCursorPosX(fieldX);
        ImGui::Checkbox(labels.mDeferred, &state.mDeferred);
        if (state.mDeferred) {
            const float levelX     = fieldX + ImGui::GetFrameHeight() + style.ItemInnerSpacing.x;
            const float levelCombo = std::fmax(ImGui::CalcTextSize(labels.mShadows).x, ImGui::CalcTextSize(labels.mReflections).x) + style.ItemSpacing.x * 2.0f;
            const float levelWidth = ImGui::GetFontSize() * 8.0f;
            ImGui::SetCursorPosX(levelX);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(labels.mShadows);
            ImGui::SameLine(levelX + levelCombo);
            ImGui::SetNextItemWidth(levelWidth);
            DisplayCombo("##shadows", state.mLevelItems, state.mShadowLevel);
            ImGui::SetCursorPosX(levelX);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(labels.mReflections);
            ImGui::SameLine(levelX + levelCombo);
            ImGui::SetNextItemWidth(levelWidth);
            DisplayCombo("##reflections", state.mLevelItems, state.mReflectionLevel);
            if (state.mReflectionLevel > 0) {
                ImGui::SetCursorPosX(levelX + levelCombo);
                ImGui::Checkbox(labels.mSsr, &state.mSsr);
                ImGui::SetCursorPosX(levelX + levelCombo);
                ImGui::Checkbox(labels.mPaint, &state.mPaint);
            }
        }
    }
    ImGui::SetCursorPosX(fieldX);
    ImGui::Checkbox(labels.mNoLod, &state.mNoLod);
    if (state.mInitial.lightingChoice && state.mDeferred) {
        LightCheckbox(labels.mTunnelLamps, labels.mTunnelLampsTip, fieldX, &state.mTunnelLamps);
    }
}

// Высота содержимого вкладки: оно раскладывается в окне за краем экрана, ввод туда не доходит
template <class Draw>
float MeasureTab(const Draw& draw) {
    constexpr float kOffscreen = -10000.0f;
    ImGui::SetNextWindowPos(ImVec2(kOffscreen, kOffscreen));
    ImGui::Begin("##measure", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBringToFrontOnFocus);
    const float top = ImGui::GetCursorPosY();
    draw();
    const float height = ImGui::GetCursorPosY() - top;
    ImGui::End();
    return height;
}

// Окно imgui на всю клиентскую область; contentSize - размер, под который
// подгоняется окно SDL
Outcome DrawDialog(DialogState& state, Size& contentSize) {
    const DisplayLabels& labels = *state.mLabels;
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;
    ImGui::Begin("display", nullptr, flags);

    const ImGuiStyle& style   = ImGui::GetStyle();
    const float labelsWidth   = std::fmax(ImGui::CalcTextSize(labels.mMonitor).x, ImGui::CalcTextSize(labels.mMode).x);
    const float fieldX        = style.WindowPadding.x + labelsWidth + style.ItemSpacing.x * 2.0f;
    const float comboWidth    = ImGui::GetFontSize() * 18.0f;
    const float hideWidth     = ImGui::GetFrameHeight() + style.ItemInnerSpacing.x + ImGui::CalcTextSize(labels.mHide).x;
    const float deferredWidth = state.mInitial.lightingChoice ? fieldX + ImGui::GetFrameHeight() + style.ItemInnerSpacing.x + ImGui::CalcTextSize(labels.mDeferred).x : 0.0f;
    const float noLodWidth    = fieldX + ImGui::GetFrameHeight() + style.ItemInnerSpacing.x + ImGui::CalcTextSize(labels.mNoLod).x;
    float lightWidth          = 0.0f;
    for (const char* label : {labels.mTunnelLamps}) {
        lightWidth = std::fmax(lightWidth, fieldX + ImGui::GetFrameHeight() + style.ItemInnerSpacing.x + ImGui::CalcTextSize(label).x);
    }
    const float gameplayWidth = style.WindowPadding.x + std::fmax(GameplayOptionsWidth(labels, ImGui::GetFontSize() * 10.0f), InterfaceOptionsWidth(labels, ImGui::GetFontSize() * 10.0f));
    const float right         = std::fmax(std::fmax(std::fmax(fieldX + comboWidth, style.WindowPadding.x + hideWidth), std::fmax(std::fmax(deferredWidth, noLodWidth), lightWidth)), std::fmax(gameplayWidth, style.WindowPadding.x + LightingOptionsWidth(labels)));

    const auto drawText      = [](const char* text) { ImGui::TextUnformatted(text); };
    const float tabWidth     = right - style.WindowPadding.x;
    const auto drawGraphics  = [&] { DrawGraphicsTab(state, fieldX, comboWidth); };
    const auto drawLighting  = [&] { DrawLightingOptions(labels, state.mLighting, state.mInitial.lightingChoice && state.mDeferred, tabWidth, drawText); };
    const auto drawGameplay  = [&] { DrawGameplayOptions(labels, state.mGameplay, tabWidth, drawText); };
    const auto drawInterface = [&] { DrawInterfaceOptions(labels, state.mInterface, HudSettings::kSideScaleMax, HudSettings::kBottomScaleMax, tabWidth, drawText); };
    // Высота окна - по высшей из вкладок: окно не прыгает при их смене
    const float tabHeight = std::fmax(std::fmax(MeasureTab(drawGraphics), MeasureTab(drawLighting)), std::fmax(MeasureTab(drawGameplay), MeasureTab(drawInterface)));
    float tabsBottom      = 0.0f;
    if (ImGui::BeginTabBar("##tabs")) {
        tabsBottom = ImGui::GetCursorPosY() + tabHeight;
        if (ImGui::BeginTabItem(labels.mGraphicsTab)) {
            drawGraphics();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem(labels.mLightingTab)) {
            drawLighting();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem(labels.mGameplayTab)) {
            drawGameplay();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem(labels.mInterfaceTab)) {
            drawInterface();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::SetCursorPosY(std::fmax(ImGui::GetCursorPosY(), tabsBottom));
    ImGui::Spacing();
    ImGui::Checkbox(labels.mHide, &state.mHide);
    ImGui::Spacing();
    ImGui::Spacing();

    const float buttonWidth = std::fmax(ImGui::CalcTextSize(labels.mPlay).x, ImGui::CalcTextSize(labels.mExit).x) + ImGui::GetFontSize() * 2.0f;
    ImGui::SetCursorPosX(right - buttonWidth * 2.0f - style.ItemSpacing.x);
    Outcome outcome = Outcome::Open;
    if (ImGui::Button(labels.mPlay, ImVec2(buttonWidth, 0.0f))) {
        outcome = Outcome::Accepted;
    }
    ImGui::SameLine();
    if (ImGui::Button(labels.mExit, ImVec2(buttonWidth, 0.0f))) {
        outcome = Outcome::Cancelled;
    }
    // Enter нажимает кнопку с фокусом, иначе кнопку по умолчанию "Играть"
    if (state.mEnterPress && outcome == Outcome::Open) {
        outcome = ImGui::IsItemFocused() ? Outcome::Cancelled : Outcome::Accepted;
    }
    state.mEnterPress = false;
    ImGui::Spacing();
    ImGui::TextDisabled("%s", labels.mRepository);
    ImGui::TextLinkOpenURL(kRepositoryLabel, kRepositoryUrl);
    ImGui::SameLine();
    ImGui::TextDisabled("v%s", kGameVersion);

    state.mPopupOpen   = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel);
    contentSize.width  = static_cast<int32>(std::ceil(right + style.WindowPadding.x));
    contentSize.height = static_cast<int32>(std::ceil(ImGui::GetCursorPosY() - style.ItemSpacing.y + style.WindowPadding.y));
    ImGui::End();
    return outcome;
}

// Enter и Esc при закрытых списках - кнопки диалога; в открытом списке они
// выбирают строку и закрывают список. Отпускание клавиш доходит до imgui
// всегда, иначе клавиша залипнет в нажатом состоянии
Outcome OnEvent(DialogState& state, const SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        case SDL_EVENT_QUIT:
            return Outcome::Cancelled;
        case SDL_EVENT_KEY_DOWN:
            if (event.key.key == SDLK_F4 && (event.key.mod & SDL_KMOD_ALT)) {
                return Outcome::Cancelled;
            }
            if (!state.mPopupOpen) {
                if (event.key.key == SDLK_ESCAPE) {
                    return Outcome::Cancelled;
                }
                if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER) {
                    state.mEnterPress = state.mEnterPress || !event.key.repeat;
                    return Outcome::Open;
                }
            }
            break;
        default:
            break;
    }
    ImGui_ImplSDL3_ProcessEvent(&event);
    return Outcome::Open;
}

// Шрифт imgui по умолчанию без кириллицы; вшитый шрифт одинаков на всех ОС
bool LoadCyrillicFont(float size) {
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    ImFontAtlas* const atlas    = ImGui::GetIO().Fonts;
    void* const data            = const_cast<uint8*>(kNotoSansRegular);
    return atlas->AddFontFromMemoryTTF(data, static_cast<int32>(kNotoSansRegularSize), size, &config, atlas->GetGlyphRangesCyrillic()) != nullptr;
}

void LogSdlError(const char* what) {
    DebugLog("Display dialog: %s failed - %s", what, SDL_GetError());
}

// Формат пикселей окна выбирается при его создании: атрибуты ставятся до окна
void SetGlAttributes() {
    SDL_GL_ResetAttributes();
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
#ifdef __APPLE__
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
#endif
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 0);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
}

void DestroyGlWindow(GlWindow& gl) {
    if (gl.mContext) {
        SDL_GL_MakeCurrent(gl.mWindow, nullptr);
        SDL_GL_DestroyContext(gl.mContext);
    }
    if (gl.mWindow) {
        SDL_DestroyWindow(gl.mWindow);
    }
    gl = GlWindow {};
    // Атрибуты общие для процесса: окно игры их не наследует
    SDL_GL_ResetAttributes();
}

// Окно создаётся сразу на нужном мониторе, чтобы плотность пикселей была его
bool CreateGlWindow(SDL_DisplayID display, GlWindow& gl) {
    SetGlAttributes();
    const SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, kTitle);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, SDL_WINDOWPOS_CENTERED_DISPLAY(display));
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, SDL_WINDOWPOS_CENTERED_DISPLAY(display));
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, 320);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, 160);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER, SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_OPENGL);
    gl.mWindow = SDL_CreateWindowWithProperties(props);
    SDL_DestroyProperties(props);
    if (!gl.mWindow) {
        LogSdlError("SDL_CreateWindow");
        DestroyGlWindow(gl);
        return false;
    }
    for (const GlVersion& version : kGlVersions) {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, version.mMajor);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, version.mMinor);
        gl.mContext = SDL_GL_CreateContext(gl.mWindow);
        if (gl.mContext) {
            gl.mGlsl = version.mGlsl;
            break;
        }
        LogSdlError("SDL_GL_CreateContext");
    }
    if (!gl.mContext || !SDL_GL_MakeCurrent(gl.mWindow, gl.mContext)) {
        DestroyGlWindow(gl);
        return false;
    }
    gl.mVsync = SDL_GL_SetSwapInterval(1);
    return true;
}

// Окно подгоняется под содержимое и встаёт в центр монитора; показывается,
// когда размер устоялся. Размеры imgui - в единицах окна SDL
void FitWindow(SDL_Window* window, SDL_DisplayID display, const Size& contentSize) {
    int32 width  = 0;
    int32 height = 0;
    SDL_GetWindowSize(window, &width, &height);
    if (contentSize.width <= 0 || contentSize.height <= 0 || (width == contentSize.width && height == contentSize.height)) {
        return;
    }
    SDL_SetWindowSize(window, contentSize.width, contentSize.height);
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED_DISPLAY(display), SDL_WINDOWPOS_CENTERED_DISPLAY(display));
}

Outcome RunLoop(DialogState& state, const GlWindow& gl, SDL_DisplayID display) {
    int32 frame = 0;
    for (;;) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            const Outcome outcome = OnEvent(state, event);
            if (outcome != Outcome::Open) {
                return outcome;
            }
        }
        if (SDL_GetWindowFlags(gl.mWindow) & SDL_WINDOW_MINIMIZED) {
            SDL_WaitEventTimeout(nullptr, 100);
            continue;
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
        // Непрозрачная подложка на весь кадр заменяет очистку буфера
        ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0.0f, 0.0f), ImGui::GetIO().DisplaySize, IM_COL32(0, 0, 0, 255));
        Size contentSize;
        const Outcome outcome = DrawDialog(state, contentSize);
        ImGui::Render();
        if (outcome != Outcome::Open) {
            return outcome;
        }
        FitWindow(gl.mWindow, display, contentSize);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        SDL_GL_SwapWindow(gl.mWindow);
        if (!gl.mVsync) {
            SDL_Delay(15);
        }
        // Первый кадр рисуется в буфер начального размера
        if (++frame == 2) {
            SDL_ShowWindow(gl.mWindow);
            SDL_RaiseWindow(gl.mWindow);
        }
    }
}

} // namespace

DisplayDialogResult RunDisplayDialog(const std::vector<MonitorInfo>& monitors, DisplayChoice& choice) {
    if (monitors.empty() || !EnsureSdlVideo()) {
        return DisplayDialogResult::Unavailable;
    }
    const bool valid            = choice.monitor >= 0 && static_cast<size_t>(choice.monitor) < monitors.size();
    const SDL_DisplayID display = monitors[valid ? static_cast<size_t>(choice.monitor) : 0].displayId;

    GlWindow gl;
    if (!CreateGlWindow(display, gl)) {
        DebugLog("Display dialog: OpenGL unavailable, starting with saved settings");
        return DisplayDialogResult::Unavailable;
    }
    // Единицы imgui - единицы окна SDL: на Windows это пиксели, и масштаб
    // интерфейса даёт content scale; на Retina единицы - точки, а пикселей в
    // точке density. Шрифт растрируется в пикселях экрана и ужимается обратно
    // в единицы окна, чтобы глифы ложились на пиксели один к одному
    const float contentScale  = SDL_GetDisplayContentScale(display);
    const float scale         = contentScale > 0.0f ? contentScale : 1.0f;
    const float windowDensity = SDL_GetWindowPixelDensity(gl.mWindow);
    const float density       = windowDensity > 0.0f ? windowDensity : 1.0f;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io    = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.LogFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.FontGlobalScale = 1.0f / density;
    DialogState state;
    state.mLabels = &kDisplayLabelsRussian;
    if (!LoadCyrillicFont(std::round(kFontSize * scale * density))) {
        state.mLabels = &kDisplayLabelsEnglish;
        ImFontConfig config;
        config.SizePixels = std::round(13.0f * scale * density);
        io.Fonts->AddFontDefault(&config);
    }
    ImGui::StyleColorsDark();
    ImGui::GetStyle().ScaleAllSizes(scale);
    ImGui::GetPlatformIO().Platform_OpenInShellFn = [](ImGuiContext*, const char* url) { return SDL_OpenURL(url); };
    const bool platformReady                      = ImGui_ImplSDL3_InitForOpenGL(gl.mWindow, gl.mContext);
    const bool rendererReady                      = platformReady && ImGui_ImplOpenGL3_Init(gl.mGlsl);
    if (!rendererReady) {
        DebugLog("Display dialog: imgui backend init failed, starting with saved settings");
        if (platformReady) {
            ImGui_ImplSDL3_Shutdown();
        }
        ImGui::DestroyContext();
        DestroyGlWindow(gl);
        return DisplayDialogResult::Unavailable;
    }

    state.mMonitors = &monitors;
    state.mInitial  = choice;
    InitState(state);
    const Outcome outcome = RunLoop(state, gl, display);
    if (outcome == Outcome::Accepted) {
        ReadState(state, choice);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    DestroyGlWindow(gl);
    // События окна выбора не должны дойти до окна игры
    SDL_PumpEvents();
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
    return outcome == Outcome::Accepted ? DisplayDialogResult::Accepted : DisplayDialogResult::Cancelled;
}

} // namespace platform
