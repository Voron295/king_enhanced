#pragma once
#include "graphics/Texture.h"

class GfxSurface;

class Font {
public:
    // Биты mFlags
    enum : int {
        // Свои ширины символов в mCharWidths; без бита шрифт моноширинный
        kProportional = 0x1,
    };

    int mFlags {};
    int mStartChar {};
    int mNumChars {};              // код ПОСЛЕДНЕГО символа шрифта
    uint8* mCharWidths  = nullptr; // ширина каждого символа (advance)
    uint8* mCharOffsets = nullptr; // левый офсет (bearing) каждого символа; 0 для .sft
    int mDefaultCharHeight {};
    int mDefaultCharWidth {};
    uint8* mBits            = nullptr; // 1bpp-глифы подряд, строка - (mDefaultCharWidth - 1) / 8 + 1 байт
    RenderSurface* mSurface = nullptr;

    // Ширина ячейки атласа покрытия: строка глифа читается 16 битами
    static constexpr int32 kCoverageCell = 16;

    Font()                       = default;
    Font(const Font&)            = delete;
    Font& operator=(const Font&) = delete;
    ~Font(); // 0x5BC280

    // Атлас покрытия глифов из mBits: белый там, где бит взведён, ячейки
    // kCoverageCell x mDefaultCharHeight по 16 в ряд, индекс - код символа
    RenderSurface* GetCoverage();

    int GetProportionalTextLen(const char* text);
    int GetGlyphWidth(uint8 ch);                  // 0x5E9FC0
    int GetTextLenN(const char* text, int count); // 0x5E9FF0
    static void SurfaceCreateHook(Font* font, Texture* texture);
    static Font* LoadFromFile(const char* path);  // 0x5E8C00

private:
    RenderSurface* mCoverage = nullptr;
};

extern Font* gMatrix1Font;
extern Font* gLargeFont;
extern Font* gMatrix2Font;
extern Font* gMenublkFont;

// 0x50C8A0 - загрузить шрифты меню (large.fon -> gLargeFont, menu.fon ->
// gMatrix1Font); возвращает шрифт меню
Font* PrepareFonts();

// 0x5EA110 - строка шрифтом с базовой линией y. color - индекс палитры: им
// окрашивается текст палитрового кадра, на другом аппаратном цвет берётся из
// атласа шрифта. rawColor не читается
void DrawMenuText(GfxSurface* surface, int x, int y, Font* font, const char* text, uint32 color, int rawColor);

// 0x5EA150 - то же с пределом ширины width: символ, не влезающий в остаток, обрывает
// строку.
void DrawMenuTextClipped(GfxSurface* surface, int x, int y, int width, Font* font, const char* text, uint32 color, int rawColor);
