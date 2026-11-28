#include "Mask.h"

#include "core/GameApp.h"
#include "core/Log.h"
#include "game/world/GameModule.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/SurfaceStore.h"
#include "io/FileManager.h"
#include "io/GameFile.h"

#include <cstdlib>
#include <cstring>
#include <vector>

extern GameApp& g_WinApp;

// 0x5BBCF0
Mask::Mask(const char* name) {
    mName = new char[strlen(name) + 1];
    strcpy(mName, name);
}

// 0x5BBCB0
Mask::Mask(FILE* f, int startOffset, int size) {
    mBlockSize = size;
    mBlockPos  = startOffset;
    m_pFile    = f;
}

// 0x5BBD60
Mask::~Mask() {
    if (mDataOffset && (mFlags & MASK_EXTERNAL) == 0) {
        delete[] static_cast<char*>(mDataOffset);
    }
    delete[] mName;

    if (mSurface) {
        gSurfaces.ReleaseSurface(mSurface);
    }
}

// 0x5BBDA0
bool Mask::Load() {
    int flags = mFlags;
    if ((flags & MASK_EXTERNAL) != 0 && (flags & MASK_LOADED) == 0) {
        if (mName) {
            LoadFromFile(this, mName);
            mFlags |= MASK_LOADED;
            return 0;
        }
        if (mBlockPos) {
            if ((flags & MASK_MMAPPED) == 0) {
                mDataOffset = new char[mBlockSize];
                LoadFromFile(this, m_pFile, mBlockPos);
            }
        }
        mFlags |= MASK_LOADED;
    }
    return false;
}

// 0x5E9420 - открыть маску по имени и дочитать её пиксельные данные со смещения 0. При отказе
// открытия - код ошибки 1 и 0.
bool Mask::LoadFromFile(Mask* mask, const char* path) {
    FILE* f = FileManager::OpenFile(path, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return false;
    }
    bool result = LoadFromFile(mask, f, 0);
    fclose(f);
    return result;
}

// 0x5BBE10. Выгрузка внешней маски: снимаются LOADED|CONVERTED.
void Mask::Unload() {
    if ((mFlags & MASK_EXTERNAL) == 0) {
        return;
    }
    mFlags &= ~(MASK_LOADED | MASK_CONVERTED);
    if (mDepth != 1) {
        return;
    }
    if (mDataOffset) {
        delete[] (char*)mDataOffset;
        mDataOffset = nullptr;
    }
}

// 0x5BBE90. Перевод 8-битной маски в 16 бит по палитре. Данные маски - построчный RLE:
// управляющий байт копируется в выход как есть, младшие 7 бит - длина пробега; бит 7 взведён -
// пробег пропуска (пикселей в потоке нет), сброшен - дальше идёт count байт-индексов палитры,
// каждый разворачивается в 16-битный пиксель. У EXTERNAL-маски результат копируется поверх
// чужого буфера, иначе меняет свой. В EXTERNAL-ветке временный буфер не освобождается.
void Mask::UsePalette(GraphicsPalette* palette) {
    if (!mDataOffset) {
        return;
    }
    if ((mFlags & (MASK_CONVERTED | MASK_BIT8)) != 0 || mDepth != 1) {
        return;
    }
    if (GetCurrentDepthMode() == (uint16)mDepth) {
        return;
    }

    char* newData = new char[mBlockSize];
    if (!newData) {
        return;
    }

    const char* src = (const char*)mDataOffset;
    char* dst       = newData;
    for (int32 y = 0; y < (uint16)mHeight; ++y) {
        for (int32 x = 0; x < (uint16)mWidth;) {
            uint8 run   = (uint8)*src;
            *dst        = (char)run;
            int32 count = run & kMaskRleLengthMask;
            ++src;
            ++dst;
            if ((run & kMaskRleSkip) == 0) {
                for (int32 i = count; i > 0; --i) {
                    uint8 idx     = (uint8)*src++;
                    const RGB& c  = palette->mColors[idx];
                    *(uint16*)dst = ConvertRGB(c.r, c.g, c.b);
                    dst += 2;
                }
            }
            x += count;
        }
    }

    if ((mFlags & MASK_EXTERNAL) != 0) {
        memcpy(mDataOffset, newData, mBlockSize);
        delete[] newData;
    } else {
        delete[] (char*)mDataOffset;
        mDataOffset = newData;
    }
    mFlags |= MASK_CONVERTED;
    mDepth = 2;
}

// 0x5BBE40. Привязать данные маски к внешнему буферу (memory-mapped .rmp).
// Отказ (0), если данные уже привязаны к другому буферу. Ставит EXTERNAL,
// а при setLoaded - ещё LOADED.
int Mask::InitAtMemory(void* data, int setLoaded) {
    if (mDataOffset && mDataOffset != data) {
        return 0;
    }
    mDataOffset = data;
    mFlags |= MASK_EXTERNAL;
    if (setLoaded) {
        mFlags |= MASK_LOADED;
    }
    return 1;
}

// 0x5E9630. Дочитать пиксельные данные маски из уже открытого файла по абсолютному смещению:
// магия (MSKR/MSK8 доп. ставят BIT8), пропуск двух short (w/h не сохраняются), seek
// offset + 0x308, fread mBlockSize байт в mDataOffset, ставит LOADED. 0, если магия не
// распознана.
bool Mask::LoadFromFile(Mask* mask, FILE* f, int offset) {
    fseek(f, offset, SEEK_SET);
    char magic[8];
    fread(magic, 4, 1, f);
    magic[4] = 0;

    if (!strcmp(magic, "MASK") || !strcmp(magic, "MS16")) {
        // формат без доп. флага
    } else if (!strcmp(magic, "MSKR") || !strcmp(magic, "MSK8")) {
        mask->mFlags |= MASK_BIT8;
    } else {
        return false;
    }

    ReadShortFromFile(f); // ширина (не сохраняется)
    ReadShortFromFile(f); // высота (не сохраняется)
    fseek(f, offset + 0x308, SEEK_SET);
    fread(mask->mDataOffset, mask->mBlockSize, 1, f);
    mask->mFlags |= MASK_LOADED;
    return true;
}

// 0x5BBFF0
int Mask::InitSurface() {
    return gSurfaces.InitMaskSurface(this);
}

bool Mask::PreparePaletteSurface(const GraphicsPalette& palette) {
    if (mDepth != 1 || !mDataOffset || mWidth == 0 || mHeight == 0) {
        return false;
    }
    const uint32 width  = mWidth;
    const uint32 height = mHeight;
    std::vector<uint32> pixels(static_cast<size_t>(width) * height, 0);
    const uint8* src = static_cast<const uint8*>(mDataOffset);
    for (uint32 y = 0; y < height; ++y) {
        uint32* const row = pixels.data() + static_cast<size_t>(y) * width;
        for (uint32 x = 0; x < width;) {
            const uint8 code   = *src++;
            const uint32 count = code & kMaskRleLengthMask;
            if (count == 0 || x + count > width) {
                break;
            }
            if ((code & kMaskRleSkip) == 0) {
                for (uint32 i = 0; i < count; ++i) {
                    const RGB& c = palette.mColors[*src++];
                    row[x + i]   = 0xFF000000u | (static_cast<uint32>(c.r) << 16) | (static_cast<uint32>(c.g) << 8) | c.b;
                }
            }
            x += count;
        }
    }
    mSurface = gSurfaces.CreateArgbSurface(width, height, pixels.data());
    if (!mSurface) {
        return false;
    }
    mFlags |= MASK_SURFACE;
    return true;
}
