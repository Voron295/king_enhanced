#include "graphics/ImageFile.h"

#include "core/Log.h"
#include "io/FilePath.h"

#include <climits>
#include <cstdio>

#define STBI_NO_STDIO
#include "third_party/stb/stb_image.h"

namespace {

constexpr int32 kChannels = 4;

bool ReadFileBytes(const char* path, std::vector<uint8>& bytes) {
    FILE* const file = FilePath::OpenFile(path, "rb");
    if (!file) {
        return false;
    }
    uint8 buffer[16384];
    size_t read = 0;
    while ((read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        bytes.insert(bytes.end(), buffer, buffer + read);
    }
    const bool ok = ferror(file) == 0;
    fclose(file);
    return ok;
}

} // namespace

bool DecodeImage(const void* data, size_t size, ImageFile& image) {
    if (size > INT_MAX) {
        return false;
    }
    int width             = 0;
    int height            = 0;
    int channels          = 0;
    stbi_uc* const pixels = stbi_load_from_memory(static_cast<const stbi_uc*>(data), static_cast<int>(size), &width, &height, &channels, kChannels);
    if (!pixels) {
        return false;
    }
    image.width  = static_cast<uint32>(width);
    image.height = static_cast<uint32>(height);
    image.pixels.assign(pixels, pixels + static_cast<size_t>(width) * height * kChannels);
    stbi_image_free(pixels);
    return true;
}

bool LoadImageFile(const char* path, ImageFile& image) {
    std::vector<uint8> bytes;
    if (!ReadFileBytes(path, bytes)) {
        DebugLog("Image %s: cannot read the file", FilePath::GameToUtf8(path).c_str());
        return false;
    }
    if (!DecodeImage(bytes.data(), bytes.size(), image)) {
        DebugLog("Image %s: not a PNG, JPEG, TGA or BMP, or the file is damaged", FilePath::GameToUtf8(path).c_str());
        return false;
    }
    return true;
}
