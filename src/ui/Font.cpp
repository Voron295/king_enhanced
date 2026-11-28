#include "Font.h"

#include "core/Log.h"
#include "game/world/GameModule.h"
#include "graphics/GfxSurface.h"
#include "graphics/SurfaceStore.h"
#include "graphics/canvas/Canvas.h"
#include "io/FilePath.h"
#include "io/GameFile.h" // FILE* должен быть игровым: его читает LoadTextureFromFile2

#include <string.h>
#include <vector>

Font* gMatrix1Font = nullptr; // 0x6CED44
Font* gLargeFont   = nullptr; // 0x6CED48

// 0x5EA110. Предел ширины - вся строка плюс пиксель
void DrawMenuText(GfxSurface* surface, int x, int y, Font* font, const char* text, uint32 color, int rawColor) {
    if (font && text) {
        DrawMenuTextClipped(surface, x, y, font->GetProportionalTextLen(text) + 1, font, text, color, rawColor);
    }
}

// Глиф на палитровом кадре: строки y - h + 1 .. y, как у развёртки в память
static bool DrawPaletteGlyph(GfxSurface* surface, Font* font, int32 ch, int32 x, int32 y, int32 advance, uint32 color) {
    RenderSurface* const coverage        = font->GetCoverage();
    const GraphicsPalette* const palette = surface->GetPalette();
    if (!coverage || !palette) {
        return false;
    }
    const int32 width = advance < Font::kCoverageCell ? advance : Font::kCoverageCell;
    if (width <= 0) {
        return true;
    }
    const RGB& c      = palette->mColors[color & 0xFF];
    const uint32 argb = 0xFF000000u | (static_cast<uint32>(c.r) << 16) | (static_cast<uint32>(c.g) << 8) | c.b;
    const int32 h     = font->mDefaultCharHeight;
    const Rect window = surface->GetWindowRect();
    const Rect dst    = {window.left + x, window.top + y - h + 1, window.left + x + width, window.top + y + 1};
    const int32 cellX = (ch % 16) * Font::kCoverageCell;
    const int32 cellY = (ch / 16) * h;
    const Rect src    = {cellX, cellY, cellX + width, cellY + h};
    gCanvas.DrawImage(coverage, TransformedDrawRect(dst), src, true, argb);
    return true;
}

// 0x5EA150. y - нижняя строка глифа. Символ, не влезающий в остаток width,
// обрывает строку; вылезающий за поверхность пропускается. '\n' действует, только
// если сам прошёл клиппинг. Палитровый кадр - атлас покрытия цветом color,
// другой аппаратный - глиф из атласа шрифта (сетка 16x16); в память текст не рисуется.
void DrawMenuTextClipped(GfxSurface* surface, int x, int y, int width, Font* font, const char* text, uint32 color, int /*rawColor*/) {
    if (!font || !text) {
        return;
    }
    const int32 startX     = x;
    const int32 startWidth = width;

    int32 runX = x;
    for (const char* p = text; *p; ++p) {
        const int32 ch  = static_cast<uint8>(*p);
        int32 advance   = font->mDefaultCharWidth;
        int32 bearing   = 0;
        const bool have = ch >= font->mStartChar && ch <= font->mNumChars;
        if ((font->mFlags & Font::kProportional) && have) {
            advance = font->mCharWidths[ch - font->mStartChar];
            bearing = font->mCharOffsets[ch - font->mStartChar];
        }

        if (have) {
            runX -= bearing;
            const int32 right = advance + runX - 1;
            const int32 h     = font->mDefaultCharHeight;
            if (runX >= 0 && right < surface->mWidth && y - h + 1 >= 0 && y < surface->mHeight) {
                if (ch == '\n') {
                    runX = startX;
                    y += h;
                    advance = 0;
                    width   = startWidth;
                } else {
                    if (advance >= width) {
                        return;
                    }
                    if (surface->IsPaletteFrame()) {
                        if (!DrawPaletteGlyph(surface, font, ch, runX, y, advance, color)) {
                            return;
                        }
                    } else if (surface->mIsD3D) {
                        RenderSurface* glyphs = font->mSurface;
                        if (!glyphs) {
                            return;
                        }
                        int32 left = runX;
                        int32 top  = y;
                        if (surface->mParent) {
                            left = surface->mClipRect.left + runX;
                            top  = surface->mClipRect.top + y;
                        }
                        Rect dst;
                        dst.left   = left;
                        dst.top    = top - h;
                        dst.bottom = top;
                        dst.right  = left + advance - 1;
                        if (dst.left >= dst.right) {
                            dst.right = dst.left + 1;
                        }
                        Rect src;
                        src.left   = (ch % 16) * font->mDefaultCharWidth;
                        src.top    = (ch >> 4) * (h + 1) + 1;
                        src.right  = src.left + advance - 1;
                        src.bottom = h + src.top;
                        if (src.left >= src.right) {
                            src.right = src.left + 1;
                        }
                        gCanvas.DrawImage(glyphs, TransformedDrawRect(dst), src, true);
                    }
                }
            }
        }
        runX += advance;
        width += bearing - advance;
    }
}

Font* gMatrix2Font = nullptr; // 0x6CED4C
Font* gMenublkFont = nullptr; // 0x6CED50

// 0x5E8CB0 - парсер .sft-шрифта
static Font* LoadFontSft(FILE* file) {
    Font* font         = new Font;
    font->mNumChars    = 0;
    font->mStartChar   = 0;
    font->mBits        = 0;
    font->mCharWidths  = 0;
    font->mFlags       = 0;
    font->mCharOffsets = 0;
    font->mSurface     = 0;

    fseek(file, 0x10, SEEK_SET);
    int num          = getc(file);
    int startChar    = getc(file) + 32;
    font->mStartChar = startChar;
    font->mNumChars  = startChar + num - 1;
    getc(file);
    font->mDefaultCharWidth  = getc(file);
    font->mDefaultCharHeight = getc(file);

    fseek(file, 250, SEEK_SET);
    font->mCharWidths  = new uint8[num];
    font->mCharOffsets = new uint8[num];
    memset(font->mCharOffsets, 0, num);
    fread(font->mCharWidths, num, 1, file);
    if (*font->mCharWidths) {
        font->mFlags |= Font::kProportional;
    }

    int bytesPerChar = font->mDefaultCharHeight * ((font->mDefaultCharWidth - 1) / 8 + 1);
    fseek(file, 0x158, SEEK_SET);
    int bitsSize = num * bytesPerChar;
    font->mBits  = new uint8[bitsSize];
    fread(font->mBits, bitsSize, 1, file);
    return font;
}

// 0x5E8DC0 - парсер .fon-шрифта: атлас глифов 16x16 распаковывается в 1bpp-битмап
// и маску-поверхность с копией пикселей текстуры
static Font* LoadFontFon(FILE* file) {
    Font* font         = new Font;
    font->mNumChars    = 0;
    font->mStartChar   = 0;
    font->mBits        = 0;
    font->mCharWidths  = 0;
    font->mFlags       = 0;
    font->mCharOffsets = 0;
    font->mSurface     = 0;
    font->mStartChar   = 0;
    font->mNumChars    = 255;

    // Атлас глифов из открытого файла
    Texture* tex       = GameModule::LoadTextureFromFile(file, nullptr, 0);
    const int texWidth = tex->mWidth;
    const int depth    = tex->mDepth; // 1=8bit / 2=16bit / 4=BGRA / иначе 24bit
    const int bpp      = (depth == 1 || depth == 2 || depth == 4) ? depth : 3;
    uint8* img         = (uint8*)tex->mImageData;

    const int charW          = tex->mWidth >> 4;        // 16 колонок
    const int charH          = (tex->mHeight >> 4) - 1; // 16 рядов, минус разделительный ряд
    font->mDefaultCharWidth  = charW;
    font->mDefaultCharHeight = charH;

    font->mCharWidths      = new uint8[256];
    font->mCharOffsets     = new uint8[256];
    const int bytesPerRow  = (charW - 1) / 8 + 1;
    const int bytesPerChar = charH * bytesPerRow;
    font->mBits            = new uint8[bytesPerChar << 8];

    int bitsOffset = 0;
    for (int ch = 0; ch < 256; ch++) {
        const int col = ch % 16;
        const int row = ch / 16;
        // база глифа в пикселях: (charH+1) - высота ячейки атласа (с разделителем)
        const int base = texWidth * (charH + 1) * row + charW * col;

        // левая/правая границы глифа (первый непустой .. первый пустой столбец)
        int left = 0, right;
        if (depth == 1) {
            uint8* g = img + base;
            while (left < charW && g[left] == 0)
                left++;
            right = left;
            while (right < charW && g[right] != 0)
                right++;
        } else if (depth == 2) {
            uint16* g = (uint16*)(img + 2 * base);
            while (left < charW && g[left] == 0)
                left++;
            right = left;
            while (right < charW && g[right] != 0)
                right++;
        } else {
            uint8* g = img + bpp * base;
            while (left < charW && g[bpp * left] == 0)
                left++;
            right = left;
            while (right < charW && g[bpp * right] != 0)
                right++;
        }
        font->mCharOffsets[ch] = (uint8)left;
        font->mCharWidths[ch]  = (uint8)(right != 0 ? right + 1 : right);

        // упаковка глифа в 1bpp: ряды 1..charH ячейки (ряд 0 - разделитель, пропуск)
        uint8* rowPtr = img + bpp * base;
        uint8* dst    = font->mBits + bitsOffset;
        for (int r = 0; r < charH; r++) {
            rowPtr += bpp * texWidth; // шаг на следующий ряд (пропуск ряда 0)
            for (int x = 0; x < charW; x++) {
                const int byteIdx = x >> 3;
                if ((x & 7) == 0)
                    dst[byteIdx] = 0;
                bool set;
                if (depth == 1)
                    set = rowPtr[x] != 0;
                else if (depth == 2)
                    set = *(uint16*)(rowPtr + 2 * x) != 0;
                else
                    set = rowPtr[bpp * x] != 0;
                if (set)
                    dst[byteIdx] |= (uint8)(0x80 >> (x & 7));
            }
            dst += bytesPerRow;
        }
        bitsOffset += bytesPerChar;
    }
    font->mFlags |= Font::kProportional;

    // Маска - поверхность размером атласа, пиксели копируются как есть
    const int depthMode = GetCurrentDepthMode();

    RenderSurface* const surface = gSurfaces.CreateSurface(tex->mWidth, tex->mHeight);
    gSurfaces.SetSurfaceColorKey(surface, 0);

    SurfaceLock lock;
    if (!gSurfaces.LockSurface(surface, &lock)) {
        WriteDebugWarning("can not Lock Font", 0);
        font->mSurface = surface;
    } else {
        const int count = tex->mWidth * tex->mHeight;
        if (depth == 4 && lock.mBytesPerPixel == 2) {
            const uint32* const src = reinterpret_cast<const uint32*>(tex->mImageData);
            uint16* const dst       = static_cast<uint16*>(lock.mData);
            for (int i = 0; i < count; ++i) {
                dst[i] = Pack565(src[i]);
            }
        } else {
            // Копия без учёта шага строки поверхности и с глубиной текущего режима, а не текстуры
            memcpy(lock.mData, tex->mImageData, count * depthMode);
        }
        gSurfaces.UnlockSurface(surface);
        font->mSurface = surface;
    }

    if (tex) {
        delete tex;
    }
    return font;
}

// 0x5E8C00 - загрузка шрифта из файла: диспетч по расширению (.fon / прочее -> .sft).
Font* Font::LoadFromFile(const char* path) {
    FILE* file = FilePath::OpenFile(path, "rb");
    if (!file) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return nullptr;
    }

    // Индекс последней '.'; нет точки - nullptr
    int len = 0;
    if (*path) {
        while (path[++len]) {
        }
    }
    int i      = len - 1;
    bool noDot = (i == 0);
    if (i > 0) {
        do {
            if (path[i] == '.') {
                break;
            }
            --i;
        } while (i > 0);
        noDot = (i == 0);
    }
    if (noDot) {
        // Файл не закрывается: путь без расширения оставляет открытый хендл
        return nullptr;
    }

    Font* result;
    if (!strcmp(&path[i], ".fon")) {
        result = LoadFontFon(file);
    } else {
        result = LoadFontSft(file);
    }
    fclose(file);
    return result;
}

// 0x50C8A0. Шрифты меню: крупный (заголовки) и основной
Font* PrepareFonts() {
    gLargeFont   = Font::LoadFromFile("large.fon");
    gMatrix1Font = Font::LoadFromFile("menu.fon");
    return gMatrix1Font;
}

// 0x5BC280
Font::~Font() {
    delete[] mBits;
    delete[] mCharWidths;
    delete[] mCharOffsets;
    gSurfaces.ReleaseSurface(mSurface);
    gSurfaces.ReleaseSurface(mCoverage);
}

RenderSurface* Font::GetCoverage() {
    if (mCoverage || !mBits || mDefaultCharHeight <= 0 || mDefaultCharWidth <= 0) {
        return mCoverage;
    }
    const int32 height      = mDefaultCharHeight;
    const int32 bytesPerRow = (mDefaultCharWidth - 1) / 8 + 1;
    const int32 columns     = bytesPerRow * 8 < kCoverageCell ? bytesPerRow * 8 : kCoverageCell;
    const uint32 width      = 16 * kCoverageCell;
    std::vector<uint32> pixels(static_cast<size_t>(width) * 16 * height, 0);
    for (int32 ch = mStartChar; ch <= mNumChars && ch < 256; ++ch) {
        const uint8* glyph = mBits + (ch - mStartChar) * bytesPerRow * height;
        uint32* const cell = pixels.data() + static_cast<size_t>(ch / 16) * height * width + (ch % 16) * kCoverageCell;
        for (int32 r = 0; r < height; ++r) {
            const uint8* const bits = glyph + r * bytesPerRow;
            for (int32 x = 0; x < columns; ++x) {
                if (bits[x >> 3] & (0x80 >> (x & 7))) {
                    cell[static_cast<size_t>(r) * width + x] = 0xFFFFFFFFu;
                }
            }
        }
    }
    mCoverage = gSurfaces.CreateArgbSurface(width, static_cast<uint32>(16 * height), pixels.data());
    return mCoverage;
}

// 0x5EA080. Ширина строки в пикселях: у
// моноширинного шрифта (kProportional сброшен) - strlen * mDefaultCharWidth, иначе
// сумма ширин символов, а '\n' начинает новую строку и берётся максимум по строкам.
// Символ вне [mStartChar, mNumChars] считается по mDefaultCharWidth.
int Font::GetProportionalTextLen(const char* text) {
    if ((mFlags & kProportional) == 0) {
        return mDefaultCharWidth * static_cast<int>(strlen(text));
    }

    unsigned char nextChar = *text;
    int realMaxLen         = 0;
    int maxlen             = 0;

    if (!*text) {
        return realMaxLen;
    }

    do {
        if (nextChar == '\n') {
            if (maxlen > realMaxLen) {
                realMaxLen = maxlen;
            }
            maxlen = 0;
        } else {
            if (nextChar < mStartChar || nextChar > mNumChars) {
                maxlen += mDefaultCharWidth;
            } else {
                maxlen += mCharWidths[nextChar - mStartChar];
            }
        }
        nextChar = *++text;
    } while (nextChar);

    return maxlen > realMaxLen ? maxlen : realMaxLen;
}

// 0x5E9FC0. Пробел и моноширинный шрифт - ширина по умолчанию. Диапазон
// [mStartChar, mNumChars] не проверяется: символ вне его читает за mCharWidths
int Font::GetGlyphWidth(uint8 ch) {
    if (ch == ' ' || (mFlags & kProportional) == 0) {
        return mDefaultCharWidth;
    }
    return mCharWidths[ch - mStartChar];
}

// 0x5E9FF0. Ширина первых count символов строки (до '\n' или конца)
int Font::GetTextLenN(const char* text, int count) {
    if (!text) {
        return 0;
    }
    if ((mFlags & kProportional) == 0) {
        int len = static_cast<int>(strlen(text));
        if (count < len) {
            len = count;
        }
        return mDefaultCharWidth * len;
    }

    int width = 0;
    for (int i = 0; *text && i < count && *text != '\n'; ++i, ++text) {
        const int ch = static_cast<uint8>(*text);
        if (ch < mStartChar || ch > mNumChars) {
            width += mDefaultCharWidth;
        } else {
            width += mCharWidths[ch - mStartChar];
        }
    }
    return width;
}
