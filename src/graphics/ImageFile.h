#pragma once
#include "core/common.h"

#include <vector>

// Картинка в памяти: RGBA8, строки сверху вниз без пропусков
struct ImageFile {
    uint32 width {};
    uint32 height {};
    std::vector<uint8> pixels;
};

// PNG, JPEG, TGA и BMP; формат определяется по содержимому. Можно вызывать из любого
// потока. false - файл не открылся или не разобран, image не меняется
bool DecodeImage(const void* data, size_t size, ImageFile& image);
// Путь - как у FilePath::OpenFile; причина отказа пишется в журнал
bool LoadImageFile(const char* path, ImageFile& image);
