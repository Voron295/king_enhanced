#pragma once
#include "core/common.h"

#include <cstddef>
#include <string>

namespace harness {

constexpr uint64 kFnvBasis = 1469598103934665603ull;

uint64 Fnv1a(const void* data, size_t size, uint64 hash = kFnvBasis);

// Кадр BGRA8 сверху вниз -> PNG (альфа не пишется)
bool WriteFramePng(const std::string& path, const uint8* bgra, uint32 width, uint32 height, uint32 pitch);
// 16-битный RGB565 -> PNG
bool WriteRgb565Png(const std::string& path, const void* pixels, uint32 width, uint32 height);
// BMP -> PNG рядом под именем pngPath; BMP удаляется

bool ReadFile(const std::string& path, std::string* bytes);

} // namespace harness
