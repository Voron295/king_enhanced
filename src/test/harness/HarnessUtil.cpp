#include "test/harness/HarnessUtil.h"

#include <SDL3/SDL.h>
#include <cstdio>

namespace harness {

namespace {

bool SavePng(const std::string& path, SDL_PixelFormat format, const void* pixels, uint32 width, uint32 height, uint32 pitch) {
    SDL_Surface* const surface = SDL_CreateSurfaceFrom(static_cast<int>(width), static_cast<int>(height), format, const_cast<void*>(pixels), static_cast<int>(pitch));
    if (!surface) {
        return false;
    }
    const bool ok = SDL_SavePNG(surface, path.c_str());
    SDL_DestroySurface(surface);
    return ok;
}

} // namespace

uint64 Fnv1a(const void* data, size_t size, uint64 hash) {
    const uint8* const bytes = static_cast<const uint8*>(data);
    for (size_t i = 0; i < size; ++i) {
        hash = (hash ^ bytes[i]) * 1099511628211ull;
    }
    return hash;
}

bool WriteFramePng(const std::string& path, const uint8* bgra, uint32 width, uint32 height, uint32 pitch) {
    return SavePng(path, SDL_PIXELFORMAT_BGRX32, bgra, width, height, pitch);
}

bool WriteRgb565Png(const std::string& path, const void* pixels, uint32 width, uint32 height) {
    return SavePng(path, SDL_PIXELFORMAT_RGB565, pixels, width, height, width * 2);
}

bool ReadFile(const std::string& path, std::string* bytes) {
    FILE* const file = fopen(path.c_str(), "rb");
    if (!file) {
        return false;
    }
    bytes->clear();
    char buffer[65536];
    size_t count;
    while ((count = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        bytes->append(buffer, count);
    }
    fclose(file);
    return true;
}

} // namespace harness
