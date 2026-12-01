#pragma once
#include "core/common.h"
#include "graphics/DrawTransformScope.h"
#include "graphics/GraphicsPalette.h"
#include "graphics/SurfaceColor.h"
#include "math/Rect.h"

#include <span>

class GfxSurface;
class Texture;
class Mask;

// Глубина видеорежима в байтах на пиксель: gDepthMode, gDisplayDepthMode,
// GameApp::mDepth, GraphicsPalette::mDepthMode
enum : int32 {
    kDepth8  = 1, // палитра
    kDepth16 = 2,
    kDepth24 = 3,
    kDepth32 = 4,
};

// Формат пикселя: GetDepthMode и формат, которым пакуются цвета (ConvertRGB)
enum : int32 {
    kPixelPalette8 = 1,
    kPixel565      = 2,
    kPixel555      = 3,
    kPixel32       = 6, // 24 и 32 бита
};

// 0x5D3A10 - формат пикселя текущего режима (kPixel*), 0 - режим неизвестен
int GetDepthMode();

// 0x7208B4 - байт/пиксель текущего режима (kDepth*).
extern int gDepthMode;

// 0x5D82A0 - байт/пиксель текущего режима (kDepth*); не путать с GetDepthMode (формат kPixel*).
int GetCurrentDepthMode();

// 0x5B61A0 - упаковать RGB в 16-битный пиксель по глобальному режиму 0x702EB4:
// 2 -> 565, 3 -> 555, прочее -> 0. Используют маски (Mask::UsePalette), палитра
// (построители LUT'ов) и карта.
uint16 ConvertRGB(uint8 r, uint8 g, uint8 b);

// 0x5B6210 / 0x5B6250 / 0x5B6290 - обратные к ConvertRGB: 8-битный канал пикселя по режиму
// 0x702EB4 (2 = 565, 3 = 555, 6 = 24/32 бит, иначе 0).
uint8 PixelRed(uint32 pixel);
uint8 PixelGreen(uint32 pixel);
uint8 PixelBlue(uint32 pixel);

// --- 2D-блиты на поверхность ---
// Общие для главного меню, внутриигровых меню и HUD. У поверхности кадра
// (kD3D) mIsD3D = 1 и буфера нет - рисует видеокарта; в память поверхности
// рисуются только заливка и отрезки.

// 0x5B8650 - блит текстуры целиком в точку (x, y).
void DrawTexture2(GfxSurface* surface, int x, int y, Texture* texture);

// 0x5B8150 - блит прямоугольника rect текстуры в точку (x, y). Клипует rect и по поверхности,
// и по размеру текстуры; рисует только на аппаратной поверхности.
void DrawTextureRect(GfxSurface* surface, Texture* texture, Rect* rect, int x, int y);

// 0x5B8910 - блит маски в точку (x, y); flags не участвует. Рисует только на аппаратной
// поверхности.
void DrawMask2(GfxSurface* surface, int x, int y, Mask* mask, int flags);

// 0x5B6F20 - залить прямоугольник; правая и нижняя границы не включаются. Аппаратный путь -
// очистка устройства (полупрозрачная - очередь 2D), в память - только непрозрачная. Имя не
// FillRect, чтобы не спорить с WinAPI.
void DrawFillRect(GfxSurface* surface, const Rect& rect, SurfaceColor color);

// 0x5B7C70 - горизонтальная линия на строке y от x1 до x2 включительно. На палитровом кадре -
// заливка, на другом аппаратном - DrawLine.
void DrawHLine(GfxSurface* surface, int y, int x1, int x2, SurfaceColor color);

// 0x5B7EB0 - вертикальный близнец DrawHLine: столбец x от y1 до y2.
void DrawVLine(GfxSurface* surface, int x, int y1, int y2, SurfaceColor color);

// 0x5B7330 - отрезок (концы включительно). D3D-путь - LINELIST из двух TL-вершин
// (полупрозрачный при kBlendTranslucent), SW - клип по краям и пошаговая развёртка без
// смешивания.
void DrawLine(GfxSurface* surface, int x1, int y1, int x2, int y2, SurfaceColor color);

// Отрезок в координатах поверхности
struct LineSegment {
    float x1;
    float y1;
    float x2;
    float y2;
};

// Много отрезков одного цвета толщиной width пикселей кадра, концы круглые. Только для
// аппаратного кадра
void DrawThickLines(GfxSurface* surface, std::span<const LineSegment> lines, float width, SurfaceColor color);

struct RGBA {
    uint8 r;
    uint8 g;
    uint8 b;
    uint8 a;
};

class GfxSurface {
public:
    // Биты mFlags; те же значения несут флаги видеорежима GameApp::mDrawFlags
    enum : int32 {
        kTripleBuffer  = 0x1,
        kSubRect       = 0x20,   // окно внутри родителя, своих буферов нет
        kStereoBuffers = 0x100,  // при kTripleBuffer - шесть буферов
        kFrameBits     = 0x200,  // буферы кадра устройства (иначе системная память)
        kFullScreen    = 0x400,
        kTextureBlit   = 0x800,  // текстуры с поверхностью блитятся устройством
        kD3D           = 0x1000,
        kForeignFlip   = 0x2000, // задний буфер flip-цепочки чужой
        kZBuffer       = 0x4000, // Z-буфер устройства
        // Не наследуются окном внутри родителя
        kNotInherited = kZBuffer | kTextureBlit | kFrameBits | kStereoBuffers | kTripleBuffer,
    };

    // mBlendMode
    enum : int32 {
        kBlendOpaque      = 0,
        kBlendTranslucent = 2, // по mOpacity
    };

    uint16 mWidth {};         // 0x00  ширина, пиксели
    uint16 mHeight {};        // 0x02  высота, пиксели
    uint16 mBytesPerPixel {}; // 0x04  байт на пиксель (1/2/4); mPitch = width*bpp
    uint16 mPitch {};         // 0x06  байт на строку буфера
    union {
        uint8 mFlagsByte[4];
        int mFlags; // 0x0C
    };

    int mActiveBuffer {};          // 0x10  индекс активного буфера в массиве поверхностей
    int mBufferCount {1};          // 0x14  число буферов (1 / 3 / 6)
    void* mSurfaceData {};         // 0x18  биты активного/нулевого буфера
    void* mExtraSurfaces[5] {};    // 0x1C  доп. back-буферы (буферы 2..6)
    int mBlendMode {kBlendOpaque}; // 0x50  kBlend*
    GraphicsPalette* mPalette {};  // 0x54
    float mOpacity {0.5f};         // 0x58  прозрачность 0..1
    GfxSurface* mParent {};        // 0x60  родительская поверхность (subrect); корень держит палитру
    Rect mClipRect;                // 0x64  clip-прямоугольник относительно родителя
    int mIsD3D {};                 // 0x74  1 = аппаратный D3D-путь
    // Режим 6 буферов: кадр выводится через раз, переключается каждым Flip
    int mPresentOnNextFlip {}; // 0x78

    GfxSurface(uint16 width, uint16 height, uint16 depth, int flags);
    GfxSurface(GfxSurface* src, Rect* clipRect, int flags);

    // Поверхность-копия пиксельных данных текстуры: размеры и глубина берутся у текстуры, буфер
    // выделяется свой, содержимое копируется, и текстура пересаживается на этот буфер
    // (Texture::SetImageData) со сбросом TEXTURE_SOURCE_MASK и взводом TEXTURE_INITIALIZED - дальше
    // рисовать в текстуру можно прямо через поверхность. Нужна TaskWipers (капли на стекле).
    explicit GfxSurface(Texture* texture); // 0x5B6370

    // 0x5B6A20 - освободить свои буферы. D3D-поверхность при живом устройстве и окно внутри
    // родителя их не освобождают.
    ~GfxSurface();

    // Палитровый кадр на видеокарте: цвета - индексы палитры поверхности,
    // 8-битные картинки рисуются через неё
    bool IsPaletteFrame() const { return mIsD3D == 1 && mBytesPerPixel == 1; }

    // Шесть слотов буферов: нулевой - mSurfaceData, остальные - mExtraSurfaces
    void*& BufferSlot(int32 index) { return index == 0 ? mSurfaceData : mExtraSurfaces[index - 1]; }

    // 0x5B6700 - kD3D без буфера, иначе буфер в памяти
    void Init(uint16 width, uint16 height, uint16 depth, int flags);

    // 0x5B6A90 - ставит режим смешивания, возвращает прежний
    int SetBlendMode(int mode) {
        const int previous = mBlendMode;
        mBlendMode         = mode;
        return previous;
    }

    // 0x5B6450 - палитра корня цепочки mParent
    GraphicsPalette* GetPalette();
    // 0x5B6470 - ставит палитру себе и цепочке родителей; возвращает прежнюю
    GraphicsPalette* SetPalette(GraphicsPalette* palette);

    // 0x5B6B80 - выставить viewport устройства по окну поверхности
    void SetupViewport();

    // 0x5B66A0 - окно поверхности: clip-прямоугольник (если subrect) или полный размер
    Rect GetWindowRect();
    // 0x5B6490 - клиентские координаты поверхности в координаты корневой
    void ClientToParent(int16* x, int16* y);
    // 0x5B6E60 - очистить Z-буфер устройства при kZBuffer
    void ClearGraphicsBuffers();
    // 0x5B6D90 - залить поверхность цветом: аппаратную - прямоугольник кадра
    // размером с неё, в памяти - её пиксели
    void ClearDevice(SurfaceColor color);
    // 0x5B6AA0 - вывести кадр: subrect и системная память - ничего, кадр устройства - вывод с
    // перебором буферов (1 / 3 / 6)
    void Flip();
};
