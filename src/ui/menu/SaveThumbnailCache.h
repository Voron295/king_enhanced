#pragma once
#include "core/IntTypes.h"

#include <string>

class Texture;

// Превью выбранной строки меню (сохранёнки или реплея). Загрузка открывает
// файл профиля или .mvp целиком, поэтому выполняется только при смене имени,
// а не в каждом кадре.
class SaveThumbnailCache {
public:
    typedef Texture* (*Loader)(const char* name, uint8* header);

    SaveThumbnailCache() = default;
    ~SaveThumbnailCache();
    SaveThumbnailCache(const SaveThumbnailCache&)            = delete;
    SaveThumbnailCache& operator=(const SaveThumbnailCache&) = delete;

    // nullptr - у строки нет превью (или строки нет)
    Texture* Get(const char* name, Loader loader);
    const uint8* GetHeader() const { return mHeader; }
    void Reset();

private:
    std::string mName;
    bool mValid       = false;
    Texture* mTexture = nullptr;
    uint8 mHeader[100] {};
};
