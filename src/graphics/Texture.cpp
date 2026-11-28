#include "Texture.h"

#include "core/Log.h" // LogError
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/DisplayState.h"
#include "graphics/ErrorName.h" // GetErrorName
#include "graphics/SurfaceStore.h"
#include "io/FileManager.h"
#include "io/GameFile.h"

#include <cmath> // fabs - ветка отрицательной яркости в AdjustBrightness
#include <cstdio>
#include <cstring>
#include <vector>

// 0x5EF380 - обёртка над реестром именованных ресурсов
Texture* Texture::GetTextureFromPool(const char* name) {
    return NamedResourceStorage::GetByName<Texture>(name);
}

// 0x5BA6A0
Texture::Texture(const char* name) {
    if (name) {
        mName = new char[strlen(name) + 1];
        strcpy(mName, name);
    }
}

// 0x5BA5F0
Texture::Texture(const char* name, FILE* f, int pos) {
    if (name) {
        mName = new char[strlen(name) + 1];
        strcpy(mName, name);
    }

    mFile   = f;
    mOffset = pos;
}

// 0x5BA420 - подменить буфер пиксельных данных и вернуть прежний указатель. Вызыватель
// (GfxSurface из текстуры) перед этим снимает TEXTURE_SOURCE_MASK и ставит
// TEXTURE_INITIALIZED, поэтому старый (mmap-овый) буфер деструктору уже не принадлежит.
char* Texture::SetImageData(char* data) {
    char* prev = mImageData;
    mImageData = data;
    return prev;
}

// 0x5BA430
Texture::Texture(int width, int height, int depth) {
    mWidth  = static_cast<uint16>(width);
    mHeight = static_cast<uint16>(height);
    mDepth  = static_cast<uint16>(depth);

    switch (depth) {
        case 1:
            mTextureFormat = TextureFormat::Texture8;
            break;

        case 2:
            mTextureFormat = TextureFormat::Texture555;
            break;

        case 3:
            mTextureFormat = TextureFormat::Texture888;
            break;

        case 4:
            mTextureFormat = TextureFormat::Texture8888;
            break;

        default:
            mTextureFormat = TextureFormat::TextureFormatInvalid;
            break;
    }

    mImageData = new char[depth * height * width];
    mPalette   = new GraphicsPalette;
    mFlags     = TEXTURE_LOADED;
}

// 0x5BBC30
Texture::~Texture() {
    if (mImageData && (mFlags & TEXTURE_INITIALIZED) == 0) {
        delete[] mImageData;
        mImageData = nullptr;
        if (mMapEndOfFileAddress) {
            // Указатель не зануляется
            delete[] mMapEndOfFileAddress;
        }
    }
    if (mPalette) {
        delete mPalette;
    }
    if (mName) {
        delete[] mName;
    }
    InternalDestroy();
}

// 0x5BACA0
void Texture::InternalDestroy() {
    if (--mRefCount > 0) {
        return;
    }
    if (mDepth == 1) {
        if (mImageData) {
            delete[] mImageData;
            mImageData = nullptr;
        }
        ReleaseSurface();
    } else if ((mFlags & TEXTURE_NO_SURFACE) == 0) {
        ReleaseSurface();
    }
    mFlags &= ~TEXTURE_LOADED;
}

// 0x5BA7A0
void Texture::Load() {
    int flags = mFlags;
    if ((flags & TEXTURE_INITIALIZED) != 0) {
        ++mRefCount;
        if ((flags & TEXTURE_LOADED) == 0) {
            if (mOffset || !mName) {
                if ((flags & TEXTURE_MMAPPED) == 0 && (mDepth == 1 || (flags & TEXTURE_STREAMED) == 0)) {
                    mImageData = new char[mDepth * mWidth * mHeight];
                    LoadTextureFromFile(this, mFile, mOffset);
                }
            } else {
                LoadTextureFromFile(this, mName);
            }
            mFlags |= TEXTURE_LOADED;
            if (mDepth > 1u && (mFlags & TEXTURE_NO_SURFACE) == 0) {
                AllocSurface((mFlags & TEXTURE_STREAMED) != 0);
            }
        }
    }
}

// 0x5BB520 - подкрутить яркость пиксельного ряда 4444-текстуры. На brightness > 0.99
// (штатное 1.0) ничего не делает; счётчик пикселей беззнаковый; ветка A - при
// !(brightness >= 0.0). В ветке B результат маскируется 0xF000 без сдвига на 12: произведение
// nibble * brightness не превышает 14, поэтому старший ниббл пикселя всегда обнуляется.
void AdjustBrightness(uint16* pixels, int32 pixelCount, double brightness) {
    if (brightness > 0.99) {
        return;
    }
    if (pixelCount == 0) {
        return;
    }
    uint32 left = static_cast<uint32>(pixelCount);
    uint16* p   = pixels;
    do {
        const uint32 px = *p;
        const uint32 n0 = px & 0xF;
        const uint32 n1 = (px >> 4) & 0xF;
        const uint32 n2 = (px >> 8) & 0xF;
        const uint32 n3 = px >> 12; // ниббл 3

        uint32 out;
        if (!(brightness >= 0.0)) {
            // Ветка A: |brightness| * ниббл3, сдвиг на 12 без маски
            const int32 scaled = static_cast<int32>(fabs(brightness) * static_cast<double>(n3));
            out                = (((static_cast<uint32>(scaled) << 4 | n2) << 4 | n1) << 4) | n0;
        } else {
            // Ветка B: маска 0xF000 по несдвинутому результату
            const int32 scaled = static_cast<int32>(static_cast<double>(n3) * brightness);
            out                = (static_cast<uint32>(scaled) & 0xF000) | ((n2 << 4 | n1) << 4) | n0;
        }
        *p = static_cast<uint16>(out);

        ++p;
        --left;
    } while (left != 0);
}

// 0x5BB1F0. Два пути:
//  * bump-формат 8 - уровень не читается из источника, а генерируется: на пиксель два байта
//    (du, dv) - суммы синусов/косинусов восьми волн по координатам u = x/width + param,
//    v = y/height + param, умноженные на 10 и усечённые;
//  * иначе - копия строк источника (память либо StreamManager по смещению mOffset + src) с
//    правкой яркости AdjustBrightness. Плотный уровень (оба шага равны mDepth * width)
//    копируется одним блоком; форматы кроме 2/5/8 тоже идут копией.
// Константа пи в формулах - 3.1415926
void Texture::LoadLevelPixels(char* dst, int32 dstPitch, char* src, int32 srcPitch, int32 height, int32 width, double param, int32 streamFlag) {
    const double kPi = 3.1415926;
    if (mTextureFormat == TextureBump) {
        const float heightF = (float)height;
        for (int32 row = 0; row < height; ++row, dst += dstPitch) {
            const float v = (float)((double)row / heightF + param);
            if (width <= 0) {
                continue;
            }
            const float widthF = (float)width;
            const double waveA = (double)v * 28.0 * kPi;
            const double waveB = (double)v * 38.0 * kPi;
            const double sinA  = std::sin(waveA);
            const double sinB  = std::sin(waveB);
            const double cosA  = std::cos(waveA);
            const double cosB  = std::cos(waveB);
            char* out          = dst;
            for (int32 col = 0; col < width; ++col) {
                const double u = (double)col / widthF + param;
                // Углы трёх волн хранятся во float
                const double wave24 = (float)(u * 24.0 * kPi);
                const double sum    = u + v;
                const double wave12 = (float)(sum * 12.0 * kPi);
                const double diff   = (double)v - u;
                const double wave14 = (float)(diff * 14.0 * kPi);
                const double wave32 = u * 32.0 * kPi;
                // В эти две волны сумма и разность идут уже округлёнными до float
                const double wave18 = (double)(float)sum * 18.0 * kPi;
                const double wave20 = (double)(float)diff * 20.0 * kPi;
                // Суммы копятся слева направо в этом порядке слагаемых
                double du = std::cos(wave20);
                du += std::sin(wave18);
                du += std::cos(wave32);
                du += std::cos(wave14);
                du += std::sin(wave12);
                du += std::cos(wave24);
                du += sinA;
                du += sinB;
                double dv = std::sin(wave20);
                dv += std::cos(wave18);
                dv += std::sin(wave32);
                dv += std::sin(wave14);
                dv += std::cos(wave12);
                dv += std::sin(wave24);
                dv += cosA;
                dv += cosB;
                out[0] = (char)(int32)(du * 10.0);
                out[1] = (char)(int32)(dv * 10.0);
                out += 2;
            }
        }
        return;
    }
    if (mDepth == 4) {
        LoadTrueColorRows(dst, dstPitch, src, srcPitch, height, width, streamFlag);
        return;
    }

    if (dstPitch == srcPitch && dstPitch == mDepth * width) {
        if (streamFlag) {
            mStreamManager->Read(static_cast<int32>(reinterpret_cast<intptr_t>(src + mOffset)), dst, srcPitch * height);
        } else {
            memcpy(dst, src, dstPitch * height);
        }
        AdjustBrightness((uint16*)dst, height * width, param);
        return;
    }

    const int32 rowBytes = mDepth * width;
    for (int32 left = height; left > 0; --left) {
        if (streamFlag) {
            mStreamManager->Read(static_cast<int32>(reinterpret_cast<intptr_t>(src + mOffset)), dst, rowBytes);
        } else {
            memcpy(dst, src, rowBytes);
        }
        AdjustBrightness((uint16*)dst, width, param);
        dst += dstPitch;
        src += srcPitch;
    }
}

void Texture::LoadTrueColorRows(char* dst, int32 dstPitch, char* src, int32 srcPitch, int32 height, int32 width, int32 streamFlag) {
    const int32 srcBytesPerPixel = mSourceBytesPerPixel ? mSourceBytesPerPixel : 4;
    const int32 rowBytes         = srcBytesPerPixel * width;
    if (srcBytesPerPixel == 4 && !mSourceBottomUp && dstPitch == srcPitch && dstPitch == rowBytes) {
        if (streamFlag) {
            mStreamManager->Read(static_cast<int32>(reinterpret_cast<intptr_t>(src + mOffset)), dst, srcPitch * height);
        } else {
            memcpy(dst, src, static_cast<size_t>(srcPitch) * height);
        }
        return;
    }
    // Строки источника читаются по порядку: окно потока после Skip отдаёт байты подряд
    std::vector<uint8> line(srcBytesPerPixel == 4 && !streamFlag ? 0 : static_cast<size_t>(rowBytes));
    for (int32 row = 0; row < height; ++row, src += srcPitch) {
        uint8* const out = reinterpret_cast<uint8*>(dst) + static_cast<size_t>(mSourceBottomUp ? height - 1 - row : row) * dstPitch;
        const uint8* in  = reinterpret_cast<const uint8*>(src);
        if (streamFlag) {
            mStreamManager->Read(static_cast<int32>(reinterpret_cast<intptr_t>(src + mOffset)), reinterpret_cast<char*>(line.data()), rowBytes);
            in = line.data();
        }
        if (srcBytesPerPixel == 4) {
            memcpy(out, in, static_cast<size_t>(rowBytes));
            continue;
        }
        for (int32 x = 0; x < width; ++x) {
            out[x * 4 + 0] = in[x * 3 + 0];
            out[x * 4 + 1] = in[x * 3 + 1];
            out[x * 4 + 2] = in[x * 3 + 2];
            out[x * 4 + 3] = 0xFF;
        }
    }
}

// 0x5E7EC0 - разбор одного LEVL-блока mip-цепочки: поток чанков DIMS/DATA внутри блока
// размером levelSize. DIMS задаёт (mipLevel, width, height) и, если mipLevel > 1, сдвигает
// dstBuf на суммарный размер более крупных уровней. DATA грузит пиксели уровня в dstBuf:
// depth 1 (srcBpp 1) и depth 2 (srcBpp 2) - прямым fread; depth 4 (srcBpp 1) - разворотом
// палитрового индекса в BGRA (alpha = 0). Прочие сочетания пропускаются. Возврат 0 - при DATA
// до DIMS.
static int ReadTextureLevelData(char* dstBuf, FILE* f, int depth, uint32 levelSize, RGB* palette, int srcBytesPerPixel) {
    int width        = -1;
    int height       = -1;
    int mipLevelSeen = -1;                   // -1, пока не встречен DIMS
    int endPos       = ftell(f) + levelSize; // конец блока
    if (endPos <= ftell(f)) {
        return 1;
    }
    while (true) {
        char tag[4];
        tag[0]           = (char)getc(f);
        tag[1]           = (char)getc(f);
        tag[2]           = (char)getc(f);
        tag[3]           = (char)getc(f);
        uint32 chunkSize = (ReadIntFromFile(f) + 3) & 0xFFFFFFFC; // выровненный размер чанка
        int chunkStart   = ftell(f);
        if (!strncmp(tag, "DIMS", 4)) {
            mipLevelSeen   = ReadIntFromFile(f); // индекс mip-уровня
            width          = ReadIntFromFile(f);
            height         = ReadIntFromFile(f);
            int levelBytes = 4 * depth * width * height;
            if (mipLevelSeen > 1) {
                int n = mipLevelSeen - 1;
                do {
                    dstBuf += levelBytes;
                    levelBytes *= 4; // предыдущий (более крупный) уровень вчетверо больше
                    --n;
                } while (n);
                mipLevelSeen = 1;
            }
        } else if (!strncmp(tag, "DATA", 4)) {
            if (mipLevelSeen == -1) {
                return 0; // DATA до DIMS
            }
            int planeBytes = height * width * depth;
            if (depth == 1) {
                if (srcBytesPerPixel == 1) {
                    fread(dstBuf, planeBytes, 1, f);
                }
            } else if (depth == 2) {
                if (srcBytesPerPixel == 2) {
                    fread(dstBuf, planeBytes, 1, f);
                }
            } else if (depth == 4) {
                if (srcBytesPerPixel == 1) {
                    char* out = dstBuf;
                    for (int col = 0; col < width; ++col) {
                        for (int row = 0; row < height; ++row) {
                            int idx = getc(f) & 0xFF;
                            RGB& c  = palette[idx];
                            out[0]  = c.b;
                            out[1]  = c.g;
                            out[2]  = c.r;
                            out[3]  = 0;
                            out += 4;
                        }
                    }
                }
            }
        }
        fseek(f, chunkStart + chunkSize, 0);
        if (endPos <= ftell(f)) {
            return 1;
        }
    }
}

// 0x5E8100 - читает пиксельные данные текстуры из открытого файла со смещения offset в
// mImageData (и mMapEndOfFileAddress для mip-цепочки). Заголовок: [0] extFlag (есть
// LOFF-секция), [1] hasPalette, [2] imageType (1 - палитровый источник, 2 - цветной), word
// firstColorIndex, word colorsCount, [7] oneColorSize, 2 пропущенных word, word width, word
// height, [16] bitMode (бит/пиксель источника), [17] flipFlag (kTgaTopOrigin - строки сверху
// вниз). Опциональная LOFF-секция указывает на LVLS (mip-цепочку через ReadTextureLevelData)
// либо LVMP (memory-mapped уровни). Затем декодирует основной образ в зависимости от
// imageType/depth/формата. Возврат 0 - при неподдерживаемой конфигурации.
bool Texture::LoadTextureFromFile(Texture* tex, FILE* f, int offset) {
    uint32 baseOffset = offset;                 // для абсолютного seek к LOFF-цели
    fseek(f, offset, 0);
    int extFlag         = getc(f);              // [0] > 0 - есть LOFF-секция
    int hasPalette      = getc(f);              // [1]
    int imageType       = getc(f);              // [2]
    int firstColorIndex = ReadShortFromFile(f); // word@3
    int colorsCount     = ReadShortFromFile(f); // word@5
    int oneColorSize    = getc(f);              // [7]
    ReadShortFromFile(f);                       // word@8 - пропуск
    ReadShortFromFile(f);                       // word@10 - пропуск
    uint32 width    = ReadShortFromFile(f);     // word@12
    uint32 height   = ReadShortFromFile(f);     // word@14
    int bitMode     = getc(f);                  // [16] бит/пиксель источника
    int flipFlag    = getc(f);                  // [17]
    int endOfHeader = ftell(f);

    // Мипы 24- и 32-битных текстур строит видеокарта, цепочка из файла не нужна
    const bool trueColor = imageType == kTgaTrueColor && (bitMode == 24 || bitMode == 32);
    if (extFlag > 0 && !trueColor) {
        tex->mFlags &= ~TEXTURE_LV_MAPPED; // сброс перед разбором LOFF
        char tag[4];
        tag[0] = (char)getc(f);
        tag[1] = (char)getc(f);
        tag[2] = (char)getc(f);
        tag[3] = (char)getc(f);
        if (!strncmp(tag, "LOFF", 4)) {
            if (ReadIntFromFile(f) != 4) {
                return false;
            }
            int loffTarget = ReadIntFromFile(f);
            fseek(f, baseOffset + loffTarget, 0);
            tag[0] = (char)getc(f);
            tag[1] = (char)getc(f);
            tag[2] = (char)getc(f);
            tag[3] = (char)getc(f);
            if (!strncmp(tag, "LVLS", 4)) {
                int lvlsSize   = ReadIntFromFile(f);
                int lvlsEnd    = ftell(f) + lvlsSize;
                int lvlhLevels = -1;
                while (lvlsEnd > ftell(f)) {
                    char t2[4];
                    t2[0]          = (char)getc(f);
                    t2[1]          = (char)getc(f);
                    t2[2]          = (char)getc(f);
                    t2[3]          = (char)getc(f);
                    int chunkSize  = ReadIntFromFile(f);
                    int chunkStart = ftell(f);
                    if (!strncmp(t2, "LVLH", 4)) {
                        ReadIntFromFile(f); // пропуск
                        lvlhLevels = ReadIntFromFile(f);
                    } else if (!strncmp(t2, "LEVL", 4) && (lvlhLevels == -1 || !ReadTextureLevelData(tex->mMapEndOfFileAddress, f, (uint16)tex->mDepth, chunkSize, tex->mPalette->mColors, bitMode / 8))) {
                        return false;
                    }
                    fseek(f, chunkStart + ((chunkSize + 3) & 0xFFFFFFFC), 0);
                }
                tex->mFlags |= TEXTURE_LV_MAPPED;
            } else if (!strncmp(tag, "LVMP", 4)) {
                tex->mFlags |= TEXTURE_LV_MAPPED;
                int lvmpDataSize = ReadIntFromFile(f); // общий размер данных
                ReadIntFromFile(f);                    // пропуск
                int lvmpDim = ReadIntFromFile(f);      // размер верхнего уровня
                ReadIntFromFile(f);                    // пропуск
                int lvmpDepth = ReadIntFromFile(f);    // глубина источника
                if ((uint16)tex->mDepth == lvmpDepth) {
                    fread(tex->mMapEndOfFileAddress, lvmpDataSize - 16, 1, f);
                } else {
                    // суммарное число пикселей всех уровней: dim^2 + (dim/2)^2 + ...
                    int total = 0;
                    for (int d = lvmpDim; d > 0; d >>= 1) {
                        total += d * d;
                    }
                    for (int i = 0; i < total; ++i) {
                        if ((uint16)tex->mDepth == 2) {
                            if (lvmpDepth != 1) {
                                return false;
                            }
                            int idx = getc(f);
                            if (idx < firstColorIndex || idx > colorsCount + firstColorIndex - 1) {
                                return false;
                            }
                            RGB& c = tex->mPalette->mColors[idx];
                            // пакует в 555
                            uint16 px                                   = (uint16)((((c.r & 0xF8) << 5 | (c.g & 0xF8)) << 2) | (c.b >> 3));
                            *(uint16*)&tex->mMapEndOfFileAddress[2 * i] = px;
                        } else if ((uint16)tex->mDepth == 4) {
                            if (lvmpDepth != 1) {
                                return false;
                            }
                            int idx   = getc(f);
                            RGB& c    = tex->mPalette->mColors[idx];
                            char* out = &tex->mMapEndOfFileAddress[4 * i];
                            out[0]    = c.b;
                            out[1]    = c.g;
                            out[2]    = c.r;
                            out[3]    = 0;
                        }
                    }
                }
            }
        }
    }

    fseek(f, extFlag + endOfHeader, 0);
    if (hasPalette) {
        if (oneColorSize == 16) {
            return false;
        }
        if (oneColorSize != 24) {
            return false;
        }
        fseek(f, 3 * colorsCount, 1); // пропуск палитры (читается в другой функции)
    }

    if (imageType == kTgaColorMapped) {
        // палитровый источник (1 байт-индекс на пиксель)
        switch ((uint16)tex->mDepth) {
            case 1: {
                // прямое копирование 8-бит построчно
                for (uint32 row = 0; row < height; ++row) {
                    uint32 dstRow = (flipFlag & kTgaTopOrigin) ? row : (height - row - 1);
                    fread(&tex->mImageData[width * dstRow], width, 1, f);
                }
                break;
            }
            case 2: {
                // палитра -> 16 бит
                tex->mTextureFormat = Texture555;
                for (uint32 row = 0; row < height; ++row) {
                    for (uint32 col = 0; col < width; ++col) {
                        int idx = getc(f);
                        if (idx < firstColorIndex || idx > colorsCount + firstColorIndex - 1) {
                            return false;
                        }
                        uint32 dstRow = (flipFlag & kTgaTopOrigin) ? row : (height - row - 1);
                        uint32 lin    = width * dstRow + col;
                        RGB& c        = tex->mPalette->mColors[idx];
                        uint16 px;
                        if (tex->mTextureFormat == Texture565) {
                            px = (uint16)((((c.r & 0xF8) << 5 | (c.g & 0xFC)) << 3) | (c.b >> 3));
                        } else {
                            px = (uint16)((((c.r & 0xF8) << 5 | (c.g & 0xF8)) << 2) | (c.b >> 3));
                        }
                        *(uint16*)&tex->mImageData[2 * lin] = px;
                    }
                }
                break;
            }
            case 3:
            case 4: {
                // палитра -> 24/32-бит (BGR, alpha=0xFF для depth 4)
                for (uint32 row = 0; row < height; ++row) {
                    for (uint32 col = 0; col < width; ++col) {
                        int idx = getc(f);
                        if (idx < firstColorIndex || idx > colorsCount + firstColorIndex - 1) {
                            return false;
                        }
                        uint32 dstRow                    = (flipFlag & kTgaTopOrigin) ? row : (height - row - 1);
                        uint32 lin                       = width * dstRow + col;
                        RGB& c                           = tex->mPalette->mColors[idx];
                        int depth                        = (uint16)tex->mDepth;
                        tex->mImageData[lin * depth + 0] = c.b;
                        tex->mImageData[lin * depth + 1] = c.g;
                        tex->mImageData[lin * depth + 2] = c.r;
                        if ((uint16)tex->mDepth == 4) {
                            tex->mImageData[lin * 4 + 3] = (char)0xFF;
                        }
                    }
                }
                break;
            }
            default:
                return false;
        }
    } else {
        if (imageType != kTgaTrueColor) {
            return false;
        }
        // цветной источник; bitMode = бит/пиксель источника
        int depth = (uint16)tex->mDepth;
        if (bitMode == 32) {
            if (depth != 4) {
                gModuleLoadingError = kLoadErrorFormat;
                return false;
            }
            for (uint32 row = 0; row < height; ++row) {
                for (uint32 col = 0; col < width; ++col) {
                    uint32 dstRow                = (flipFlag & kTgaTopOrigin) ? row : (height - row - 1);
                    uint32 lin                   = width * dstRow + col;
                    tex->mImageData[lin * 4 + 0] = (char)getc(f);
                    tex->mImageData[lin * 4 + 1] = (char)getc(f);
                    tex->mImageData[lin * 4 + 2] = (char)getc(f);
                    tex->mImageData[lin * 4 + 3] = (char)getc(f);
                }
            }
        } else if (bitMode == 24) {
            if (depth != 3 && depth != 4) {
                gModuleLoadingError = kLoadErrorFormat;
                return false;
            }
            for (uint32 row = 0; row < height; ++row) {
                for (uint32 col = 0; col < width; ++col) {
                    uint32 dstRow                    = (flipFlag & kTgaTopOrigin) ? row : (height - row - 1);
                    uint32 lin                       = width * dstRow + col;
                    tex->mImageData[lin * depth + 0] = (char)getc(f);
                    tex->mImageData[lin * depth + 1] = (char)getc(f);
                    tex->mImageData[lin * depth + 2] = (char)getc(f);
                    if (depth == 4) {
                        tex->mImageData[lin * 4 + 3] = (char)0xFF;
                    }
                }
            }
        } else if (bitMode == 16) {
            if (depth == 2) {
                // прямое копирование 16-бит
                for (uint32 row = 0; row < height; ++row) {
                    for (uint32 col = 0; col < width; ++col) {
                        uint16 px                           = (uint16)ReadShortFromFile(f);
                        uint32 dstRow                       = (flipFlag & kTgaTopOrigin) ? row : (height - row - 1);
                        uint32 lin                          = width * dstRow + col;
                        *(uint16*)&tex->mImageData[2 * lin] = px;
                    }
                }
            } else if (depth == 3 || depth == 4) {
                // 16-бит -> 24/32-бит распаковкой по mTextureFormat
                for (uint32 row = 0; row < height; ++row) {
                    for (uint32 col = 0; col < width; ++col) {
                        uint32 dstRow = (flipFlag & kTgaTopOrigin) ? row : (height - row - 1);
                        uint32 lin    = width * dstRow + col;
                        uint16 px     = (uint16)ReadShortFromFile(f);
                        int r, g, b, a = 0;
                        switch (tex->mTextureFormat) {
                            case Texture565:
                                r = 8 * (px & 0x1F);
                                g = (px >> 3) & 0xFC;
                                b = (px >> 8) & 0xF8;
                                break;
                            case Texture555:
                                r = 8 * (px & 0x1F);
                                g = (px >> 2) & 0xF8;
                                b = (px >> 7) & 0xF8;
                                break;
                            case Texture4444:
                                r = 16 * (px & 0xF);
                                g = px & 0xF0;
                                b = (px >> 4) & 0xF0;
                                a = (px >> 8) & 0xF0;
                                break;
                            default:
                                r = 0;
                                g = 0;
                                b = 0;
                                break;
                        }
                        tex->mImageData[lin * depth + 2] = (char)r;
                        tex->mImageData[lin * depth + 1] = (char)g;
                        tex->mImageData[lin * depth + 0] = (char)b;
                        if (depth == 4) {
                            tex->mImageData[lin * 4 + 3] = (char)a;
                        }
                    }
                }
                // Формат меняет только распаковка 16 -> 24/32
                tex->mTextureFormat = (depth == 4) ? Texture8888 : Texture888;
            } else {
                return false;
            }
        } else {
            return false;
        }
    }

    tex->mFlags |= TEXTURE_LOADED;
    tex->mSourceBytesPerPixel = 0;
    tex->mSourceBottomUp      = false;
    return true;
}

// 0x5E7E70 - открыть .txr по имени и вычитать пиксельные данные в уже созданную текстуру
// (файл содержит только её). При отказе открытия ставит код ошибки 1 и возвращает 0.
bool Texture::LoadTextureFromFile(Texture* tex, const char* path) {
    FILE* f = FileManager::OpenFile(path, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return false;
    }
    bool result = LoadTextureFromFile(tex, f, 0);
    fclose(f);
    return result;
}

// 0x5BAD20. Привязать пиксельные данные к внешнему буферу (memory-mapped .rmp). Если уже
// INITIALIZED - просто переустановить mImageData. Иначе: отказ (0), если mImageData уже
// указывает на другой буфер; иначе mImageData = mainBlock, при LV_MAPPED -
// mMapEndOfFileAddress (lvmpBlock либо конец пиксельных данных = mainBlock + w * d * h),
// выставить INITIALIZED (+ TEXTURE_LOADED при setLoaded).
int Texture::InitAtMemory(char* mainBlock, char* lvmpBlock, int setLoaded) {
    if (mFlags & TEXTURE_INITIALIZED) {
        mImageData = mainBlock;
        return 1;
    }
    if (mImageData && mImageData != mainBlock) {
        return 0;
    }
    mImageData = mainBlock;
    if (mFlags & TEXTURE_LV_MAPPED) {
        char* lvmp = lvmpBlock;
        if (!lvmp) {
            lvmp = &mainBlock[mWidth * mDepth * mHeight];
        }
        mMapEndOfFileAddress = lvmp;
    }
    mFlags |= TEXTURE_INITIALIZED;
    if (setLoaded) {
        mFlags |= TEXTURE_LOADED;
    }
    return 1;
}

// 0x5BA740
uint32 Texture::GetPixel(int32 x, int32 y) {
    const int32 index = (y % mHeight) * mWidth + x % mWidth;
    if (mDepth == 1) {
        return reinterpret_cast<uint8*>(mImageData)[index];
    }
    if (mDepth == 2) {
        return reinterpret_cast<uint16*>(mImageData)[index];
    }
    if (mDepth == 4) {
        return reinterpret_cast<uint32*>(mImageData)[index];
    }
    return static_cast<uint32>(y);
}

// 0x5BACF0
int Texture::GetSize() {
    int result = mWidth * mHeight * mDepth;
    if ((mFlags & TEXTURE_LV_MAPPED) != 0) {
        return result / 2 + mWidth * mHeight * mDepth;
    }
    return result;
}

// 0x5BAC20
void Texture::ReleaseSurface() {
    gSurfaces.ReleaseTextureSurface(this);
}

// 0x5BB5F0
void Texture::CreateSurface(int32 streamFlag, const TextureSubImage* region, double param) {
    gSurfaces.FillTextureSurface(this, streamFlag, region, param);
}

// 0x5BADC0
int Texture::AllocSurface(int flags) {
    return gSurfaces.AllocTextureSurface(this, flags);
}

bool Texture::PreparePaletteSurface(const GraphicsPalette& palette) {
    if (mDepth != 1 || !mImageData || mWidth == 0 || mHeight == 0) {
        return false;
    }
    const uint32 count = static_cast<uint32>(mWidth) * mHeight;
    std::vector<uint32> pixels(count);
    const uint8* const src = reinterpret_cast<const uint8*>(mImageData);
    for (uint32 i = 0; i < count; ++i) {
        const RGB& c = palette.mColors[src[i]];
        pixels[i]    = 0xFF000000u | (static_cast<uint32>(c.r) << 16) | (static_cast<uint32>(c.g) << 8) | c.b;
    }
    mDDSurface = gSurfaces.CreateArgbSurface(mWidth, mHeight, pixels.data());
    if (!mDDSurface) {
        return false;
    }
    mSurface = mDDSurface;
    mFlags |= TEXTURE_HAS_SURFACE;
    return true;
}

void Texture::SetSourceColorKey(uint32 key) {
    gSurfaces.SetTextureColorKey(this, key);
}
