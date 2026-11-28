#include "ui/menu/SaveThumbnailCache.h"

#include "graphics/Texture.h"

SaveThumbnailCache::~SaveThumbnailCache() {
    Reset();
}

Texture* SaveThumbnailCache::Get(const char* name, Loader loader) {
    if (!name) {
        Reset();
        return nullptr;
    }
    if (mValid && mName == name) {
        return mTexture;
    }
    Reset();
    mTexture = loader(name, mHeader);
    mName    = name;
    mValid   = true;
    return mTexture;
}

void SaveThumbnailCache::Reset() {
    delete mTexture;
    mTexture = nullptr;
    mName.clear();
    mValid = false;
}
