#include "debug/DebugUi.h"

#include "core/Log.h"
#include "debug/DebugPanel.h"
#include "debug/DebugTools.h"
#include "graphics/DisplayState.h"
#include "graphics/FrameProfiler.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/rhi/Device.h"
#include "input/TouchControls.h"
#include "third_party/imgui/imgui.h"
#include "third_party/imgui/imgui_impl_opengl3.h"
#include "third_party/imgui/imgui_impl_sdl3.h"
#include "ui/EmbeddedFonts.h"
#include "ui/GraphicsSettingsWindow.h"
#include "ui/hud/HudLayout.h"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_video.h>
#include <cmath>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

#ifdef _WIN32
#include "third_party/imgui/imgui_impl_dx11.h"

#include <d3d11.h>
#endif

namespace {

bool sReady           = false;
bool sMenuVisible     = false;
rhi::Backend sBackend = rhi::Backend::D3D11;

Matrix sCameraViewProj;
int32 sCameraX          = 0;
int32 sCameraY          = 0;
int32 sCameraHalfWidth  = 0;
int32 sCameraHalfHeight = 0;
ImFont* sStatsFontSmall = nullptr;
ImFont* sTouchFont      = nullptr;
ImFont* sPanelFont      = nullptr;
rhi::Device* sDevice    = nullptr;

// Данные отрисовки слоя, отданные устройству: исполняются там, где идут команды
// рендера, и живут до вывода следующего кадра, поэтому снимков два
struct DrawSnapshot {
    ImDrawData mData;
    ImVector<ImDrawList*> mLists;
};
DrawSnapshot sSnapshots[2];
uint32 sSnapshotIndex = 0;

struct RendererInit {
    rhi::Backend mBackend {};
    rhi::NativeHandles mNative {};
    bool mReady {};
};

// Объекты imgui в родном API создаются при инициализации, там, где исполняются
// команды рендера
void InitRenderer(void* context) {
    RendererInit& init = *static_cast<RendererInit*>(context);
    switch (init.mBackend) {
        case rhi::Backend::D3D11:
#ifdef _WIN32
            init.mReady = ImGui_ImplDX11_Init(static_cast<ID3D11Device*>(init.mNative.mDevice), static_cast<ID3D11DeviceContext*>(init.mNative.mContext));
            if (init.mReady && !ImGui_ImplDX11_CreateDeviceObjects()) {
                ImGui_ImplDX11_Shutdown();
                init.mReady = false;
            }
#endif
            break;
        case rhi::Backend::OpenGL:
        case rhi::Backend::OpenGLES:
            init.mReady = ImGui_ImplOpenGL3_Init(init.mBackend == rhi::Backend::OpenGLES ? "#version 300 es" : "#version 330 core");
            if (init.mReady && !ImGui_ImplOpenGL3_CreateDeviceObjects()) {
                ImGui_ImplOpenGL3_Shutdown();
                init.mReady = false;
            }
            break;
    }
}

void ShutdownRenderer(void*) {
    if (sBackend == rhi::Backend::D3D11) {
#ifdef _WIN32
        ImGui_ImplDX11_Shutdown();
#endif
    } else {
        ImGui_ImplOpenGL3_Shutdown();
    }
}

void RenderSnapshot(void* context) {
    ImDrawData* const data = &static_cast<DrawSnapshot*>(context)->mData;
    if (sBackend == rhi::Backend::D3D11) {
#ifdef _WIN32
        ImGui_ImplDX11_RenderDrawData(data);
#endif
    } else {
        ImGui_ImplOpenGL3_RenderDrawData(data);
    }
}

void FreeSnapshot(DrawSnapshot& snapshot) {
    for (ImDrawList* list : snapshot.mLists) {
        IM_DELETE(list);
    }
    snapshot.mLists.clear();
    snapshot.mData.Clear();
}

DrawSnapshot& TakeSnapshot(const ImDrawData& source) {
    DrawSnapshot& snapshot = sSnapshots[sSnapshotIndex];
    sSnapshotIndex ^= 1;
    FreeSnapshot(snapshot);
    ImDrawData& data = snapshot.mData;
    for (ImDrawList* const list : source.CmdLists) {
        ImDrawList* const clone = list->CloneOutput();
        snapshot.mLists.push_back(clone);
        data.CmdLists.push_back(clone);
    }
    data.Valid            = source.Valid;
    data.CmdListsCount    = source.CmdListsCount;
    data.TotalIdxCount    = source.TotalIdxCount;
    data.TotalVtxCount    = source.TotalVtxCount;
    data.DisplayPos       = source.DisplayPos;
    data.DisplaySize      = source.DisplaySize;
    data.FramebufferScale = source.FramebufferScale;
    return snapshot;
}

// Наибольшая доля ширины экрана под статистикой рендера
constexpr float kStatsMaxWidthShare = 0.6f;

// Статистика рендера в углу под полосой приборов: одним пакетом imgui, без
// пошаговой отрисовки глифов игрой, которая сама попала бы в счётчики
void DrawRenderStats() {
    if (gFrameProfiler.GetLine(0)[0] == '\0') {
        return;
    }
    const ImGuiIO& io            = ImGui::GetIO();
    ImFont* const font           = sStatsFontSmall;
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
    float top            = io.DisplaySize.y * 0.09f;
    const int32 barShift = GetTopOverlayTop() - kTopBarHeight;
    if (barShift != 0 && gDHeight > 0 && io.DisplayFramebufferScale.y > 0.0f) {
        top += static_cast<float>(barShift) * static_cast<float>(gFrameViewHeight) / static_cast<float>(gDHeight) / io.DisplayFramebufferScale.y;
    }
    ImGui::SetNextWindowPos(ImVec2(8.0f, top));
    ImGui::SetNextWindowBgAlpha(0.45f);
    if (font) {
        ImGui::PushFont(font);
    }
    if (ImGui::Begin("##RenderStats", nullptr, flags)) {
        // Строки статистики длинные: без переноса окно в высоком разрешении уходит за экран
        ImGui::PushTextWrapPos(io.DisplaySize.x * kStatsMaxWidthShare);
        for (uint32 i = 0; i < FrameProfiler::kLineCount; ++i) {
            if (gFrameProfiler.GetLine(i)[0] != '\0') {
                ImGui::TextUnformatted(gFrameProfiler.GetLine(i));
            }
        }
        ImGui::PopTextWrapPos();
    }
    ImGui::End();
    if (font) {
        ImGui::PopFont();
    }
}

} // namespace

// Шов под родной API: imgui рисует сам, мимо rhi, в текущую цель вывода в окно
void DebugUiInit(void* window, rhi::Device& device) {
    if (sReady || !window) {
        return;
    }
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
#ifdef KING_TEST_HARNESS
    static const std::string sIniPath = harness::MapOutputFile("debug_ui.ini");
    ImGui::GetIO().IniFilename        = sIniPath.c_str();
#else
    ImGui::GetIO().IniFilename = "debug_ui.ini";
#endif
    ImGui::StyleColorsDark();
    ImGuiIO& io                 = ImGui::GetIO();
    SDL_Window* const sdlWindow = static_cast<SDL_Window*>(window);
#ifdef SDL_PLATFORM_IOS
    // imgui считает в точках UIKit, а экран втрое плотнее: шрифты растрируются
    // под пиксели, статистика - мелким шрифтом, иначе закрывает треть экрана
    const float density = SDL_GetWindowPixelDensity(sdlWindow);
#else
    const float density = 1.0f;
#endif
    ImFontConfig defaultFont;
    defaultFont.RasterizerDensity = density;
    io.Fonts->AddFontDefault(&defaultFont);
    ImFontConfig touchFont;
    touchFont.SizePixels        = 40.0f;
    touchFont.RasterizerDensity = density;
    sTouchFont                  = io.Fonts->AddFontDefault(&touchFont);
    ImFontConfig panelFont;
    panelFont.FontDataOwnedByAtlas = false;
    panelFont.RasterizerDensity    = density;
    sPanelFont                     = io.Fonts->AddFontFromMemoryTTF(const_cast<uint8*>(kNotoSansRegular), static_cast<int32>(kNotoSansRegularSize), 16.0f, &panelFont, io.Fonts->GetGlyphRangesCyrillic());
#ifdef SDL_PLATFORM_IOS
    ImFontConfig smallFont;
    smallFont.FontDataOwnedByAtlas = false;
    smallFont.RasterizerDensity    = density;
    sStatsFontSmall                = io.Fonts->AddFontFromMemoryTTF(const_cast<uint8*>(kNotoSansRegular), static_cast<int32>(kNotoSansRegularSize), 8.0f, &smallFont);
#endif
    RendererInit init {device.GetBackend(), device.GetNativeHandles(), false};
    sBackend           = init.mBackend;
    bool platformReady = false;
    switch (sBackend) {
        case rhi::Backend::D3D11:
#ifdef _WIN32
            platformReady = ImGui_ImplSDL3_InitForD3D(sdlWindow);
#endif
            break;
        case rhi::Backend::OpenGL:
        case rhi::Backend::OpenGLES:
            platformReady = ImGui_ImplSDL3_InitForOpenGL(sdlWindow, init.mNative.mContext);
            break;
    }
    if (platformReady) {
        device.RunNative(&InitRenderer, &init, true);
    }
    if (!init.mReady) {
        DebugLog("Debug UI is unavailable with this render device");
        if (platformReady) {
            ImGui_ImplSDL3_Shutdown();
        }
        ImGui::DestroyContext();
        return;
    }
    sDevice = &device;
    sReady  = true;
}

void DebugUiShutdown() {
    if (!sReady) {
        return;
    }
    sReady = false;
    sDevice->RunNative(&ShutdownRenderer, nullptr, true);
    sDevice = nullptr;
    for (DrawSnapshot& snapshot : sSnapshots) {
        FreeSnapshot(snapshot);
    }
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    sStatsFontSmall = nullptr;
    sTouchFont      = nullptr;
    sPanelFont      = nullptr;
}

void DebugUiRender() {
    if (!sReady) {
        return;
    }
    bool anyTool = false;
    for (const DebugTool& tool : GetDebugTools()) {
        anyTool = anyTool || tool.mEnabled;
    }
    const bool stats    = gFrameProfiler.IsEnabled();
    const bool touch    = gTouchControls.IsVisible();
    const bool gbuffer  = gFrameRenderer.GetGBufferViewDrawn() != 0;
    const bool settings = GraphicsSettingsWindowVisible();
    if (!sMenuVisible && !anyTool && !stats && !touch && !gbuffer && !settings) {
        sCameraHalfWidth = 0;
        return;
    }

    ImGuiIO& io = ImGui::GetIO();
    // Курсор системы при скрытом меню остаётся за игрой; в заезде игра свой указатель прячет
    if (sMenuVisible) {
        io.ConfigFlags &= ~ImGuiConfigFlags_NoMouseCursorChange;
    } else {
        io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
    }
    ImGui_ImplSDL3_NewFrame();
    io.MouseDrawCursor = sMenuVisible;
    ImGui::NewFrame();
    if (touch) {
        gTouchControls.Draw(sTouchFont);
    }
    if (gbuffer) {
        DrawGBufferViewLabels(sPanelFont);
    }
    if (settings) {
        DrawGraphicsSettingsWindow(sPanelFont);
    }
    if (sMenuVisible) {
        DrawDebugPanel(&sMenuVisible, sPanelFont);
    }
    if (stats) {
        DrawRenderStats();
    }
    for (DebugTool& tool : GetDebugTools()) {
        if (tool.mEnabled) {
            tool.mDraw();
        }
    }
    ImGui::Render();
    sDevice->RunNative(&RenderSnapshot, &TakeSnapshot(*ImGui::GetDrawData()), false);
    sCameraHalfWidth = 0;
}

void DebugUiRunRequests() {
    RunPlayerVehicleRequest();
}

bool DebugUiDrawsCursor() {
    return sReady && sMenuVisible;
}

bool DebugUiHandleEvent(const void* event) {
    if (!sReady) {
        return false;
    }
    const SDL_Event& sdlEvent = *static_cast<const SDL_Event*>(event);
    // Клавиша слева от 1 по положению, при любой раскладке
    if (sdlEvent.type == SDL_EVENT_KEY_DOWN && sdlEvent.key.scancode == SDL_SCANCODE_GRAVE) {
        if (!sdlEvent.key.repeat) {
            sMenuVisible = !sMenuVisible;
        }
        return true;
    }
    // Окно настроек графики делит ввод с меню игры: событие уходит туда, где курсор
    if (!sMenuVisible && !GraphicsSettingsWindowVisible()) {
        return false;
    }
    ImGui_ImplSDL3_ProcessEvent(&sdlEvent);
    const ImGuiIO& io = ImGui::GetIO();
    switch (sdlEvent.type) {
        case SDL_EVENT_MOUSE_MOTION:
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
        case SDL_EVENT_MOUSE_WHEEL:
            return io.WantCaptureMouse;
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
        case SDL_EVENT_TEXT_INPUT:
            return io.WantCaptureKeyboard;
        default:
            return false;
    }
}

void DebugCaptureCamera(const Matrix& viewProj, int32 x, int32 y, int32 halfWidth, int32 halfHeight) {
    if (halfWidth < sCameraHalfWidth) {
        return;
    }
    sCameraViewProj   = viewProj;
    sCameraX          = x;
    sCameraY          = y;
    sCameraHalfWidth  = halfWidth;
    sCameraHalfHeight = halfHeight;
}

bool DebugGetCamera(Matrix& viewProj) {
    if (sCameraHalfWidth <= 0) {
        return false;
    }
    viewProj = sCameraViewProj;
    return true;
}

namespace {

// Ближе этой глубины вида точки не проецируются
constexpr float kNearDepth = 0.01f;

// Точка вида (x - вправо, y - вглубь, z - вверх) в пиксели окна
void ViewToWindow(const Vector3& view, float& x, float& y) {
    const float frameX = (view.x / view.y + 1.0f) * static_cast<float>(sCameraHalfWidth) + static_cast<float>(sCameraX);
    const float frameY = (1.0f - view.z / view.y) * static_cast<float>(sCameraHalfHeight) + static_cast<float>(sCameraY);
    x                  = static_cast<float>(gFrameViewX) + frameX * static_cast<float>(gFrameViewWidth) / static_cast<float>(gDWidth);
    y                  = static_cast<float>(gFrameViewY) + frameY * static_cast<float>(gFrameViewHeight) / static_cast<float>(gDHeight);
}

bool HasCamera() {
    return sCameraHalfWidth > 0 && gDWidth > 0 && gDHeight > 0;
}

// Пиксели окна -> координаты imgui: при плотности пикселей больше 1 они различаются
ImVec2 WindowToUi(float x, float y) {
    const ImVec2 scale = ImGui::GetIO().DisplayFramebufferScale;
    if (scale.x > 0.0f && scale.y > 0.0f) {
        return ImVec2(x / scale.x, y / scale.y);
    }
    return ImVec2(x, y);
}

bool ProjectToUi(const Vector3& world, ImVec2& out) {
    float x;
    float y;
    if (!DebugProject(world, x, y)) {
        return false;
    }
    out = WindowToUi(x, y);
    return true;
}

} // namespace

bool DebugProject(const Vector3& world, float& x, float& y) {
    if (!HasCamera()) {
        return false;
    }
    const Vector3 view = sCameraViewProj.TransformPoint(world);
    if (view.y < kNearDepth) {
        return false;
    }
    ViewToWindow(view, x, y);
    return true;
}

void DebugDrawLine(const Vector3& from, const Vector3& to, uint32 abgr) {
    if (!HasCamera()) {
        return;
    }
    // Вид - аффинный образ мира, отрезок режется ближней плоскостью линейно
    Vector3 a = sCameraViewProj.TransformPoint(from);
    Vector3 b = sCameraViewProj.TransformPoint(to);
    if (a.y < kNearDepth && b.y < kNearDepth) {
        return;
    }
    if (a.y < kNearDepth) {
        a = a + (b - a) * ((kNearDepth - a.y) / (b.y - a.y));
    } else if (b.y < kNearDepth) {
        b = b + (a - b) * ((kNearDepth - b.y) / (a.y - b.y));
    }
    float ax;
    float ay;
    float bx;
    float by;
    ViewToWindow(a, ax, ay);
    ViewToWindow(b, bx, by);
    ImGui::GetBackgroundDrawList()->AddLine(WindowToUi(ax, ay), WindowToUi(bx, by), abgr);
}

void DebugDrawCircle(const Vector3& center, const Vector3& u, const Vector3& v, float radius, uint32 abgr) {
    constexpr int32 kSegments = 32;
    constexpr float kTwoPi    = 6.2831853f;
    Vector3 previous          = center + u * radius;
    for (int32 i = 1; i <= kSegments; ++i) {
        const float angle   = kTwoPi * static_cast<float>(i) / static_cast<float>(kSegments);
        const Vector3 point = center + u * (radius * std::cos(angle)) + v * (radius * std::sin(angle));
        DebugDrawLine(previous, point, abgr);
        previous = point;
    }
}

void DebugDrawSphere(const Vector3& center, float radius, uint32 abgr) {
    const Vector3 x {1.0f, 0.0f, 0.0f};
    const Vector3 y {0.0f, 1.0f, 0.0f};
    const Vector3 z {0.0f, 0.0f, 1.0f};
    DebugDrawCircle(center, x, y, radius, abgr);
    DebugDrawCircle(center, x, z, radius, abgr);
    DebugDrawCircle(center, y, z, radius, abgr);
}

void DebugDrawText(const Vector3& at, uint32 abgr, const char* text) {
    ImVec2 pos;
    if (!ProjectToUi(at, pos)) {
        return;
    }
    const ImVec2 size      = ImGui::CalcTextSize(text);
    const ImVec2 corner    = ImVec2(pos.x - size.x * 0.5f, pos.y - size.y);
    ImDrawList* const list = ImGui::GetBackgroundDrawList();
    list->AddRectFilled(ImVec2(corner.x - 3.0f, corner.y - 2.0f), ImVec2(corner.x + size.x + 3.0f, corner.y + size.y + 2.0f), 0xA0000000);
    list->AddText(corner, abgr, text);
}
