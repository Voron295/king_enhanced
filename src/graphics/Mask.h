#pragma once
#include "GfxSurface.h"
#include "graphics/RenderTypes.h"

#include <iostream>

enum ResMaskFlags {
    MASK_LOADED = 0x1,
    // Поверхность маски уже создана и залита (InitSurface): гейт входа InitSurface и признак
    // того, что mSurface годен для блита
    MASK_SURFACE  = 0x2,
    MASK_EXTERNAL = 0x4,
    // Данные уже переведены из палитры в 16 бит (UsePalette); Unload снимает
    // этот бит вместе с LOADED, возвращая маску в исходное 8-битное состояние
    MASK_CONVERTED = 0x20,
    MASK_BIT8      = 0x80,
    // Данные лежат в memory-mapped .rmp (mDataOffset указывает в маппинг, не
    // владеем): выставляется LoadMaskFromFile2 при загрузке из mmap
    MASK_MMAPPED = 0x200,
};

// Управляющий байт построчного RLE маски: младшие 7 бит - длина пробега,
// kMaskRleSkip - пробег пропуска без пикселей в потоке
enum : uint8 {
    kMaskRleLengthMask = 0x7F,
    kMaskRleSkip       = 0x80,
};

class Mask {
public:
    char* mName {};
    // Ширина, высота и глубина беззнаковые
    uint16 mWidth {};
    uint16 mHeight {};
    uint16 mDepth {}; // байт на пиксель (1 = палитра, 2 = 16 бит)
    int mBlockSize {};
    void* mDataOffset {};
    int mBlockPos {};
    FILE* m_pFile {};
    int mFlags {};
    // Поверхность маски, её снимает блит в DrawMask2
    RenderSurface* mSurface {};

    // Пустая маска (все поля 0)
    Mask() = default;
    Mask(const char* name);
    Mask(FILE* f, int startOffset, int size);
    ~Mask();

    bool Load();
    int GetSize() { return mBlockSize; }

    // 0x5BBE40 - привязать данные к внешнему буферу (mmap), выставить EXTERNAL
    // (+ LOADED при setLoaded). 0, если уже привязаны к другому буферу.
    int InitAtMemory(void* data, int setLoaded);

    // 0x5BBE10 - выгрузить внешнюю (EXTERNAL) маску: снять биты LOADED|CONVERTED
    // и, если маска осталась 8-битной, освободить буфер данных.
    void Unload();

    // 0x5BBE90 - перевести 8-битную RLE-маску в 16 бит через палитру модуля.
    // Работает только для ещё не сконвертированной 8-битной маски в 16-битном
    // режиме экрана; по окончании ставит CONVERTED и mDepth = 2.
    void UsePalette(GraphicsPalette* palette);

    // 0x5BBFF0 - создать поверхность маски и залить в неё пиксели, развернув построчный RLE;
    // исходный буфер после этого освобождается. 1 - поверхность есть (в т.ч. если она уже была),
    // 0 - девайса нет либо создание не удалось.
    int InitSurface();
    // Поверхность 8-битной маски в BGRA через палитру: пропуски RLE прозрачны,
    // данные RLE остаются. false - данных нет
    bool PreparePaletteSurface(const GraphicsPalette& palette);

    static bool LoadFromFile(Mask* mask, const char* path);
    static bool LoadFromFile(Mask* mask, FILE* f, int offset);
};
