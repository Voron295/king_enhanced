#include "platform/Platform.h"

#include <SDL3/SDL.h>
#include <thread>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace platform {

#ifndef _WIN32
void ShowErrorBox(const char* title, const char* text) {
    if (SDL_IsMainThread()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, text, nullptr);
    }
}

bool WriteCrashDump(const char*) {
    return false;
}
#endif

uint64 PerfCounter() {
#ifdef KING_TEST_HARNESS
    if (harness::IsActive()) {
        return harness::PerfCounter();
    }
#endif
    return SDL_GetPerformanceCounter();
}

uint64 PerfFrequency() {
#ifdef KING_TEST_HARNESS
    if (harness::IsActive()) {
        return harness::PerfFrequency();
    }
#endif
    return SDL_GetPerformanceFrequency();
}

#if !defined(_WIN32) && !defined(__ANDROID__) && !defined(SDL_PLATFORM_IOS)
void PrepareProcess() {}
#endif

#ifndef SDL_PLATFORM_IOS
// Данные игры - в текущем каталоге запуска; Android входит в свой каталог до
// статических конструкторов
void EnterDataDirectory() {}
#endif

// Начало отсчёта от настенных часов: значение идёт в зёрна генераторов случайных чисел
uint32 CoarseTicksMs() {
#ifdef KING_TEST_HARNESS
    if (harness::IsActive()) {
        return harness::CoarseTicksMs();
    }
#endif
    static const uint64 epochMs = [] {
        SDL_Time now = 0;
        SDL_GetCurrentTime(&now);
        return static_cast<uint64>(now / SDL_NS_PER_MS);
    }();
    return static_cast<uint32>(epochMs + SDL_GetTicks());
}

ClockTrack SetClockTrack([[maybe_unused]] ClockTrack track) {
#ifdef KING_TEST_HARNESS
    if (harness::IsActive()) {
        return harness::SetClockTrack(track);
    }
#endif
    return ClockTrack::Logic;
}

ClockTrack CurrentClockTrack() {
#ifdef KING_TEST_HARNESS
    if (harness::IsActive()) {
        return harness::CurrentClockTrack();
    }
#endif
    return ClockTrack::Logic;
}

void SleepMs(uint32 ms) {
    if (ms == 0) {
        std::this_thread::yield();
        return;
    }
    SDL_Delay(ms);
}

void* LoadDynamicLibrary(const char* name) {
    return SDL_LoadObject(name);
}

void* FindLibrarySymbol(void* library, const char* name) {
    if (!library) {
        return nullptr;
    }
    return reinterpret_cast<void*>(SDL_LoadFunction(static_cast<SDL_SharedObject*>(library), name));
}

void FreeDynamicLibrary(void* library) {
    if (library) {
        SDL_UnloadObject(static_cast<SDL_SharedObject*>(library));
    }
}

bool EncodePngBgrx(const void* pixels, uint32 width, uint32 height, uint32 pitch, std::vector<uint8>& out) {
    SDL_Surface* const surface = SDL_CreateSurfaceFrom(static_cast<int>(width), static_cast<int>(height), SDL_PIXELFORMAT_BGRX32, const_cast<void*>(pixels), static_cast<int>(pitch));
    if (!surface) {
        return false;
    }
    SDL_IOStream* const io = SDL_IOFromDynamicMem();
    bool ok                = io && SDL_SavePNG_IO(surface, io, false);
    SDL_DestroySurface(surface);
    if (ok) {
        const Sint64 size = SDL_GetIOSize(io);
        const auto* data  = static_cast<const uint8*>(SDL_GetPointerProperty(SDL_GetIOProperties(io), SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER, nullptr));
        ok                = data && size > 0;
        if (ok) {
            out.assign(data, data + size);
        }
    }
    if (io) {
        SDL_CloseIO(io);
    }
    return ok;
}

bool DecodePng(const void* data, size_t size, std::vector<uint8>& pixels, uint32& width, uint32& height) {
    SDL_IOStream* const io    = SDL_IOFromConstMem(data, size);
    SDL_Surface* const source = io ? SDL_LoadPNG_IO(io, true) : nullptr;
    SDL_Surface* const rgba   = source ? SDL_ConvertSurface(source, SDL_PIXELFORMAT_RGBA32) : nullptr;
    SDL_DestroySurface(source);
    if (!rgba) {
        return false;
    }
    width            = static_cast<uint32>(rgba->w);
    height           = static_cast<uint32>(rgba->h);
    const size_t row = static_cast<size_t>(width) * 4;
    pixels.resize(row * height);
    for (uint32 y = 0; y < height; ++y) {
        const uint8* const from = static_cast<const uint8*>(rgba->pixels) + static_cast<size_t>(y) * rgba->pitch;
        std::copy(from, from + row, pixels.data() + y * row);
    }
    SDL_DestroySurface(rgba);
    return true;
}

} // namespace platform
