#pragma once
#include "GfxSurface.h"
#include "graphics/RenderTypes.h"
#include "io/StreamManager.h"

#include <atomic>

enum TextureFlags {
    TEXTURE_LOADED      = 0x1,   // пиксельные данные загружены
    TEXTURE_HAS_SURFACE = 0x2,   // поверхность устройства выделена
    TEXTURE_INITIALIZED = 0x4,   // пиксели дочитывает Texture::Load или они в чужом блоке
    TEXTURE_COLOR_KEY   = 0x8,   // материал с TTX - прозрачный цветовой ключ
    TEXTURE_LV_MAPPED   = 0x10,  // есть mip-цепочка LVMP
    TEXTURE_ITX         = 0x40,  // материал с ITX без цветового ключа
    TEXTURE_NOTILE      = 0x100, // материал NOTILE - адресация clamp
    TEXTURE_MMAPPED     = 0x200, // данные в memory-mapped .rmp
    TEXTURE_STREAMED    = 0x400, // пиксели читаются из потока (нет "memfix")
    TEXTURE_SOURCE_MASK = TEXTURE_MMAPPED | TEXTURE_STREAMED,
    TEXTURE_NO_SURFACE  = 0x800  // без поверхности устройства; никто не взводит
};

// Аргумент Texture::AllocSurface
enum : int32 {
    kTextureAllocFromStream   = 0x1, // источник - поток .rmp, иначе mImageData
    kTextureAllocPlainSurface = 0x2, // поверхность в формате кадра, без mip-цепочки
};

// 16-битные форматы - 2 байта на пиксель; 888 и 8888 - 4 байта BGRA, у 888 альфа не действует
enum TextureFormat {
    TextureFormatInvalid,
    Texture8    = 1,
    Texture565  = 2,
    Texture555  = 3,
    Texture4444 = 5,
    Texture888  = 6,
    Texture8888 = 7,
    TextureBump = 8
};

// Заголовок TGA, с которого начинается текстура в файле
enum : int32 {
    kTgaColorMapped = 1,    // тип образа: индексы палитры
    kTgaTrueColor   = 2,    // тип образа: цвет
    kTgaTopOrigin   = 0x20, // бит дескриптора: строки сверху вниз
};

// Второй аргумент Texture::CreateSurface - описание частичного обновления поверхности:
// прямоугольник назначения плюс собственный источник. Все вызыватели передают nullptr.
struct TextureSubImage {
    int32 mDstX {};     // 0x00 - левый край прямоугольника, в пикселях
    int32 mDstY {};     // 0x04 - верхний край, в строках
    int32 mSrcPitch {}; // 0x08 - байт в строке источника
    int32 mHeight {};   // 0x0C - строк
    int32 mWidth {};    // 0x10 - пикселей в строке
    char* mSrcData {};  // 0x14 - данные источника (или смещение в потоке)
};

class Texture {
public:
    char* mName {};
    char* mImageData {};
    char* mMapEndOfFileAddress {};
    GraphicsPalette* mPalette {};
    uint16 mWidth {};
    uint16 mHeight {};
    uint16 mDepth {};
    int16 mMaxMipLevels {};
    int mOffset {};
    // У потоковых текстур (TEXTURE_STREAMED) 0x24 / 0x28 - не адреса, а относительные смещения
    // внутри .rmp: пиксели верхнего уровня и LVMP-блок mip-цепочки (пишет GameModule::LoadRes,
    // читает Texture::CreateSurface, складывая с mOffset). Типы полей расходятся (char* и int):
    // это один и тот же слот источника, поэтому в CreateSurface стоит явный каст.
    char* sectionStart {};
    int mLvmpStructOffset {};

    // 0x2C - off-screen поверхность, собранная из пиксельных данных
    RenderSurface* mImageDataSurface {};
    FILE* mFile {};
    int mFlags {};
    // 0x38 - читается только как флаг "класть поверхность в видеопамять"
    int mDdCaps {};
    int mRefCount {};
    int mTextureFormat {};
    RenderSurface* mDDSurface {}; // 0x48 DD-поверхность (из SurfaceCachePool)
    // 0x4C - вторая ссылка на mDDSurface. Ненулевой бывает только на пути через SurfaceCachePool;
    // ReleaseSurface по этому различает, возвращать поверхность в пул или просто отпустить.
    RenderSurface* mSurface {};
    StreamManager* mStreamManager {};
    // Байт на пиксель источника 24- или 32-битной текстуры, который читается без разбора: поток
    // .res или отображение .rmp. 0 - источник уже в mDepth байт на пиксель, строки сверху вниз
    uint8 mSourceBytesPerPixel {};
    bool mSourceBottomUp {};
    // Кеш FindTunnelLampTexture: -1 - не она, kTunnelLampUnknown - не сверялась; пишут два потока
    static constexpr int8 kTunnelLampUnknown = -2;
    mutable std::atomic<int8> mTunnelLamp {kTunnelLampUnknown};

    Texture(const char* name);
    Texture(const char* name, FILE* f, int pos);
    Texture(int width, int height, int depth);

    // 0x5BBC30. Освобождает пиксельные данные (только если не INITIALIZED - у mmap-текстур блок
    // чужой), буфер mip-цепочки, палитру и имя, затем снимает ссылку через InternalDestroy.
    virtual ~Texture();

    void Load();
    int GetSize();
    bool HasAlpha() const { return mTextureFormat == Texture4444 || mTextureFormat == Texture8888; }
    // 0x5BA740 - пиксель (x, y) с заворотом по размеру для глубины 1, 2 и 4 (BGRA); при иной
    // глубине возвращается сам y
    uint32 GetPixel(int32 x, int32 y);

    // 0x5BA420 - подменить mImageData, вернув прежний указатель.
    char* SetImageData(char* data);

    // 0x5BADC0 - выделить поверхность текстуры; возвращает успех. На уже выделенной поверхности
    // (TEXTURE_HAS_SURFACE) ничего не делает.
    int AllocSurface(int flags);
    // Поверхность 8-битной текстуры в BGRA через палитру; false - пикселей нет
    bool PreparePaletteSurface(const GraphicsPalette& palette);

    // 0x5BB5F0 - залить содержимое поверхности и всей её mip-цепочки. streamFlag бит 0 выбирает
    // источник (взведён - секция .rmp через StreamManager, снят - mImageData). region - частичное
    // обновление; все вызыватели шлют nullptr.
    void CreateSurface(int32 streamFlag, const TextureSubImage* region, double param);

    // 0x5BB1F0 - залить пиксели одного уровня: строки источника (память либо StreamManager)
    // раскладываются в dst с шагом dstPitch, яркость правит AdjustBrightness; bump-формат при
    // поддержке bump генерирует уровень процедурно.
    void LoadLevelPixels(char* dst, int32 dstPitch, char* src, int32 srcPitch, int32 height, int32 width, double param, int32 streamFlag);
    // Строки 4-байтной текстуры: источник 24 бита дополняется альфой 0xFF, строки снизу
    // вверх переворачиваются
    void LoadTrueColorRows(char* dst, int32 dstPitch, char* src, int32 srcPitch, int32 height, int32 width, int32 streamFlag);

    // 0x5BAC20 - отпустить поверхность.
    void ReleaseSurface();
    // Цветовой ключ поверхности mDDSurface: пиксели цвета key прозрачны
    void SetSourceColorKey(uint32 key);

    // 0x5BACA0 - снять ссылку (--mRefCount); на нуле у 8-битной текстуры освобождаются пиксельные
    // данные, у остальных - поверхность (кроме TEXTURE_NO_SURFACE), и сбрасывается TEXTURE_LOADED.
    void InternalDestroy();

    // 0x5BAD20 - привязать пиксельные данные к внешнему буферу (mmap): mImageData = mainBlock, при
    // LV_MAPPED - mMapEndOfFileAddress (lvmpBlock или конец данных). Ставит INITIALIZED (+ флаг 1
    // при setLoaded). 0, если уже привязано к другому буферу.
    int InitAtMemory(char* mainBlock, char* lvmpBlock, int setLoaded);

    static Texture* GetTextureFromPool(const char* name);

    static bool LoadTextureFromFile(Texture* tex, FILE* f, int offset);
    static bool LoadTextureFromFile(Texture* tex, const char* path);
};

// 0x5BB520 - подкрутить яркость ряда 16-битных 4444-пикселей на месте. При brightness > 0.99
// (штатное 1.0) ничего не делает; в ветке brightness >= 0 старший ниббл обнуляется.
void AdjustBrightness(uint16* pixels, int32 pixelCount, double brightness);
