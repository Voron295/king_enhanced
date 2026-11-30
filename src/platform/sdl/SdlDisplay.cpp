#include "platform/Window.h"
#include "platform/sdl/SdlVideo.h"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cstring>

#ifdef _WIN32
#define NOMINMAX
#include <Windows.h>
#endif

namespace platform {

namespace {

#ifdef _WIN32
BOOL CALLBACK CollectHandle(HMONITOR monitor, HDC, LPRECT, LPARAM param) {
    static_cast<std::vector<void*>*>(reinterpret_cast<void*>(param))->push_back(monitor);
    return TRUE;
}

// Номер монитора в настройках - в порядке EnumDisplayMonitors; SDL ставит основной
// монитор первым
void SortInSystemOrder(std::vector<SDL_DisplayID>& displays) {
    std::vector<void*> order;
    EnumDisplayMonitors(nullptr, nullptr, CollectHandle, reinterpret_cast<LPARAM>(&order));
    auto rank = [&](SDL_DisplayID display) {
        void* const handle = SDL_GetPointerProperty(SDL_GetDisplayProperties(display), SDL_PROP_DISPLAY_WINDOWS_HMONITOR_POINTER, nullptr);
        const auto found   = std::find(order.begin(), order.end(), handle);
        return found - order.begin();
    };
    std::stable_sort(displays.begin(), displays.end(), [&](SDL_DisplayID a, SDL_DisplayID b) { return rank(a) < rank(b); });
}
#endif

Rect DisplayRect(SDL_DisplayID display) {
    SDL_Rect bounds {};
    if (!SDL_GetDisplayBounds(display, &bounds)) {
        return Rect {};
    }
    return Rect {bounds.x, bounds.y, bounds.x + bounds.w, bounds.y + bounds.h};
}

} // namespace

std::vector<MonitorInfo> EnumerateMonitors() {
    std::vector<MonitorInfo> monitors;
    if (!EnsureSdlVideo()) {
        return monitors;
    }
    int32 count                = 0;
    SDL_DisplayID* const found = SDL_GetDisplays(&count);
    if (!found) {
        return monitors;
    }
    std::vector<SDL_DisplayID> displays(found, found + count);
    SDL_free(found);
#ifdef _WIN32
    SortInSystemOrder(displays);
#endif
    const SDL_DisplayID primary = SDL_GetPrimaryDisplay();
    for (const SDL_DisplayID display : displays) {
        MonitorInfo info;
        info.rect              = DisplayRect(display);
        info.primary           = display == primary;
        info.displayId         = display;
        const char* const name = SDL_GetDisplayName(display);
        if (name) {
            strncpy(info.device, name, sizeof(info.device) - 1);
        }
        monitors.push_back(info);
    }
    return monitors;
}

// Режимы в пикселях; повторы по частоте и плотности отбрасываются
std::vector<Size> EnumerateDisplayModes(const MonitorInfo& monitor) {
    std::vector<Size> modes;
    if (!monitor.displayId || !EnsureSdlVideo()) {
        return modes;
    }
    int32 count                  = 0;
    SDL_DisplayMode** const list = SDL_GetFullscreenDisplayModes(monitor.displayId, &count);
    if (!list) {
        return modes;
    }
    for (int32 i = 0; i < count; ++i) {
        const float density = list[i]->pixel_density > 0.0f ? list[i]->pixel_density : 1.0f;
        const int32 width   = static_cast<int32>(static_cast<float>(list[i]->w) * density);
        const int32 height  = static_cast<int32>(static_cast<float>(list[i]->h) * density);
        if (width < 640 || height < 480) {
            continue;
        }
        const bool known = std::any_of(modes.begin(), modes.end(), [&](const Size& m) { return m.width == width && m.height == height; });
        if (!known) {
            modes.push_back({width, height});
        }
    }
    SDL_free(list);
    std::sort(modes.begin(), modes.end(), [](const Size& a, const Size& b) { return a.width != b.width ? a.width > b.width : a.height > b.height; });
    return modes;
}

float DisplayPixelDensity(uint32 displayId) {
    const SDL_DisplayMode* const mode = EnsureSdlVideo() ? SDL_GetDesktopDisplayMode(displayId) : nullptr;
    return mode && mode->pixel_density > 0.0f ? mode->pixel_density : 1.0f;
}

Rect PrimaryScreenRect() {
    if (!EnsureSdlVideo()) {
        return Rect {};
    }
    return DisplayRect(SDL_GetPrimaryDisplay());
}

// Состояние клавиатуры SDL ведёт только по событиям окна в фокусе, а окна
// ещё нет: на Windows клавиша опрашивается у системы
bool IsShiftHeld() {
#ifdef _WIN32
    return GetAsyncKeyState(VK_SHIFT) < 0;
#else
    return (SDL_GetModState() & SDL_KMOD_SHIFT) != 0;
#endif
}

} // namespace platform
