#include "GfxSurface.h"

#include "Mask.h"
#include "MemoryCanvas.h"
#include "Texture.h"
#include "graphics/DisplayState.h"
#include "graphics/GraphicsDevice.h"
#include "graphics/canvas/Canvas.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/scene3d/Scene3D.h"

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <span>
#include <vector>

// 0x702EB4 - формат пикселя kPixel* (задаётся GetDepthMode); не путать с gDepthMode - там
// байт/пиксель
static int gPixelFormatMode = 0;

// ---------------------------------------------------------------------------
// 2D-блиты
// ---------------------------------------------------------------------------

// NaN считается равенством
static bool IsOpacityOne(float opacity) {
    return !(opacity < 1.0 || opacity > 1.0);
}

// ARGB для аппаратного кадра; false - индекс без палитры
static bool ToArgb(SurfaceColor color, const GraphicsPalette* palette, uint32* argb) {
    const uint32 value = color.GetValue();
    switch (color.GetKind()) {
        case SurfaceColor::Kind::Index: {
            if (!palette) {
                return false;
            }
            const RGB& c = palette->mColors[value];
            *argb        = 0xFF000000u | ((uint32)c.r << 16) | ((uint32)c.g << 8) | c.b;
            return true;
        }
        case SurfaceColor::Kind::Pixel:
            *argb = 0xFF000000u | ((uint32)PixelRed(value) << 16) | ((uint32)PixelGreen(value) << 8) | PixelBlue(value);
            return true;
        case SurfaceColor::Kind::Argb:
            *argb = value;
            return true;
    }
    return false;
}

// Прямоугольник поверхности (правая и нижняя границы не включаются) в очередь
// 2D по режиму смешивания поверхности
static void QueueFillRect(GfxSurface* surface, const Rect& rect, SurfaceColor color) {
    uint32 argb = 0;
    if (!ToArgb(color, surface->GetPalette(), &argb)) {
        return;
    }
    bool blend = false;
    if (surface->mBlendMode == GfxSurface::kBlendTranslucent) {
        if (!IsOpacityOne(surface->mOpacity)) {
            if (!(surface->mOpacity > 0.0f)) {
                return;
            }
            const uint32 alpha = static_cast<uint32>(static_cast<int32>(static_cast<double>(surface->mOpacity) * 255.0));
            argb               = (argb & 0x00FFFFFFu) | (alpha << 24);
            blend              = true;
        }
    } else if (surface->mBlendMode != GfxSurface::kBlendOpaque) {
        return;
    }
    const Rect window = surface->GetWindowRect();
    Rect fill         = {rect.left + window.left, rect.top + window.top, rect.right + window.left, rect.bottom + window.top};
    TransformDrawRect(fill);
    const RectF dst = {static_cast<float>(fill.left), static_cast<float>(fill.top), static_cast<float>(fill.right), static_cast<float>(fill.bottom)};
    gCanvas.FillRect(dst, argb, blend);
}

// 0x5D78F0 - переходник от DrawTextureRect к блиту в кадр
static void DrawTexBlit(int srcX, int srcY, int dstX, int dstY, int width, int height, int /*texHeight*/, RenderSurface* srcSurface) {
    const Rect src = {srcX, srcY, srcX + width, srcY + height};
    if (IsDrawTransformActive()) {
        const Rect dst = {dstX, dstY, dstX + width, dstY + height};
        gCanvas.DrawImage(srcSurface, TransformedDrawRect(dst), src, false);
        return;
    }
    const RectF dst = {static_cast<float>(dstX), static_cast<float>(dstY), static_cast<float>(dstX + width), static_cast<float>(dstY + height)};
    gCanvas.DrawImage(srcSurface, dst, src, false);
}

// 0x5B8150. SW-развёртка живёт у offscreen-поверхностей с собственным буфером (фон главного
// меню).
void DrawTextureRect(GfxSurface* surface, Texture* texture, Rect* rect, int x, int y) {
    GraphicsPalette* const palette = surface->GetPalette();
    if (!(texture->mFlags & TEXTURE_LOADED)) {
        return;
    }

    int srcLeft   = rect->left;
    int srcTop    = rect->top;
    int srcRight  = rect->right;
    int srcBottom = rect->bottom;

    if (x < 0) {
        srcLeft -= x;
        x = 0;
    }
    if (y < 0) {
        srcTop -= y;
        y = 0;
    }

    const int surfWidth = DrawClipWidth(surface);
    if (x >= surfWidth) {
        return;
    }
    const int surfHeight = DrawClipHeight(surface);
    if (y >= surfHeight) {
        return;
    }

    // клип по поверхности-приёмнику
    if (srcRight - srcLeft + x >= surfWidth) {
        srcRight = surfWidth - x + srcLeft - 1;
    }
    if (srcBottom - srcTop + y >= surfHeight) {
        srcBottom = surfHeight - y + srcTop - 1;
    }

    // Клип по текстуре-источнику (порядок проверок по осям разный)
    const int texWidth = texture->mWidth;
    if (srcLeft >= texWidth) {
        return;
    }
    if (srcLeft < 0) {
        x -= srcLeft;
        srcLeft = 0;
    }
    if (srcLeft > srcRight) {
        return;
    }
    if (srcRight < 0) {
        return;
    }
    if (srcRight >= texWidth) {
        srcRight = texWidth - 1;
    }

    const int texHeight = texture->mHeight;
    if (srcTop >= texHeight) {
        return;
    }
    if (srcTop < 0) {
        y -= srcTop;
        srcTop = 0;
    }
    if (srcBottom < 0) {
        return;
    }
    if (srcTop > srcBottom) {
        return;
    }
    if (srcBottom >= texHeight) {
        srcBottom = texHeight - 1;
    }

    const int width = srcRight - srcLeft + 1;

    if (!(texture->mFlags & TEXTURE_HAS_SURFACE) && texture->mDepth == 1 && surface->IsPaletteFrame() && palette) {
        texture->PreparePaletteSurface(*palette);
    }
    if (texture->mFlags & TEXTURE_HAS_SURFACE) { // готова аппаратная поверхность mDDSurface
        const int height = srcBottom - srcTop + 1;
        if (surface->mFlags & GfxSurface::kTextureBlit) {
            DrawTexBlit(srcLeft, srcTop, x, y, width, height, texHeight, texture->mDDSurface);
            return;
        }
        // у sub-поверхности флаг 0x800 сброшен конструктором - смотрим на
        // родителя и сдвигаем приёмник на mClipRect
        GfxSurface* const parent = surface->mParent;
        if (parent && (parent->mFlags & GfxSurface::kTextureBlit)) {
            DrawTexBlit(srcLeft, srcTop, x + surface->mClipRect.left, y + surface->mClipRect.top, width, height, texHeight, texture->mDDSurface);
            return;
        }
    }
}

// 0x5B8650
void DrawTexture2(GfxSurface* surface, int x, int y, Texture* texture) {
    Rect rect = {0, 0, 0, 0};
    if (!texture) {
        return;
    }
    rect.left   = 0;
    rect.top    = 0;
    rect.right  = texture->mWidth;
    rect.bottom = texture->mHeight;
    DrawTextureRect(surface, texture, &rect, x, y);
}

// 0x5B6F20
void DrawFillRect(GfxSurface* surface, const Rect& rect, SurfaceColor color) {
    GraphicsPalette* const palette = surface->GetPalette();

    int32 left   = rect.left;
    int32 right  = rect.right;
    int32 bottom = rect.bottom;
    int32 top    = rect.top;
    if (left >= right || top >= bottom || right <= 0 || bottom <= 0) {
        return;
    }
    const int32 width = surface->mWidth;
    if (left >= width) {
        return;
    }
    const int32 height = surface->mHeight;
    if (top >= height) {
        return;
    }
    if (left < 0) {
        left = 0;
    }
    if (top < 0) {
        top = 0;
    }
    if (right > width) {
        right = width;
    }
    if (bottom > height) {
        bottom = height;
    }

    const int32 blendMode = surface->mBlendMode;
    if (blendMode != GfxSurface::kBlendOpaque) {
        if (blendMode != GfxSurface::kBlendTranslucent) {
            return;
        }
        if (!IsOpacityOne(surface->mOpacity)) {
            if (surface->mIsD3D == 1) {
                QueueFillRect(surface, {left, top, right, bottom}, color);
            }
            return;
        }
    }

    if (surface->mIsD3D == 1) {
        uint32 argb = 0;
        if (!ToArgb(color, palette, &argb)) {
            return;
        }
        const Rect window = surface->GetWindowRect();
        Rect fill         = {left + window.left, top + window.top, right + window.left, bottom + window.top};
        TransformDrawRect(fill);
        gFrameRenderer.Clear(1, &fill, CLEAR_TARGET, argb, 1.0f);
        return;
    }

    MemoryCanvas::FillRect(surface, left, top, right, bottom, color, palette);
}

// 0x5B7C70
void DrawHLine(GfxSurface* surface, int y, int x1, int x2, SurfaceColor color) {
    if (y < 0 || y >= surface->mHeight) {
        return;
    }
    if (x2 < x1) {
        const int t = x1;
        x1          = x2;
        x2          = t;
    }
    const int32 width = surface->mWidth;
    if (x1 >= width || x2 < 0) {
        return;
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (x2 >= width) {
        x2 = width - 1;
    }

    // Линия видеокарты не рисует последний пиксель
    if (surface->IsPaletteFrame()) {
        QueueFillRect(surface, {x1, y, x2 + 1, y + 1}, color);
        return;
    }
    if (surface->mIsD3D == 1) {
        DrawLine(surface, x1, y, x2, y, color);
    }
}

// 0x5B7EB0
void DrawVLine(GfxSurface* surface, int x, int y1, int y2, SurfaceColor color) {
    if (x < 0 || x >= surface->mWidth) {
        return;
    }
    if (y2 < y1) {
        const int t = y1;
        y1          = y2;
        y2          = t;
    }
    const int32 height = surface->mHeight;
    if (y1 >= height || y2 < 0) {
        return;
    }
    if (y1 < 0) {
        y1 = 0;
    }
    if (y2 >= height) {
        y2 = height - 1;
    }

    if (surface->IsPaletteFrame()) {
        QueueFillRect(surface, {x, y1, x + 1, y2 + 1}, color);
        return;
    }
    if (surface->mIsD3D == 1) {
        DrawLine(surface, x, y1, x, y2, color);
    }
}

// Канал в D3D-цвет через * 1/255 * 255 с усечением: для части значений даёт на единицу меньше
// исходного
static uint32 ChannelToD3D(uint8 v) {
    return (uint32)(int32)((double)v * (1.0 / 255.0) * 255.0);
}

static bool IsTranslucent(const GfxSurface* surface) {
    return surface->mBlendMode == GfxSurface::kBlendTranslucent;
}

// Цвет и прозрачность линий поверхности
static uint32 LineArgb(GfxSurface* surface, SurfaceColor color) {
    uint32 rgb = 0;
    ToArgb(color, surface->GetPalette(), &rgb);
    const uint8 r = (uint8)(rgb >> 16);
    const uint8 g = (uint8)(rgb >> 8);
    const uint8 b = (uint8)rgb;

    uint32 alpha = 0xFF;
    if (IsTranslucent(surface)) {
        alpha = (uint32)(int32)((1.0 - (double)surface->mOpacity) * 255.0);
    }
    return (alpha << 24) | (ChannelToD3D(r) << 16) | (ChannelToD3D(g) << 8) | ChannelToD3D(b);
}

// Точка поверхности в кадре
static CanvasPoint FramePoint(const Rect& window, float x, float y) {
    CanvasPoint point = {x + static_cast<float>(window.left), y + static_cast<float>(window.top)};
    TransformDrawPoint(point.mX, point.mY);
    return point;
}

void DrawThickLines(GfxSurface* surface, std::span<const LineSegment> lines, float width, SurfaceColor color) {
    if (surface->mIsD3D != 1 || !surface->GetPalette() || lines.empty()) {
        return;
    }
    const Rect window = surface->GetWindowRect();
    const uint32 argb = LineArgb(surface, color);

    static std::vector<CanvasPoint> ends;
    ends.clear();
    for (const LineSegment& line : lines) {
        ends.push_back(FramePoint(window, line.x1, line.y1));
        ends.push_back(FramePoint(window, line.x2, line.y2));
    }
    gCanvas.DrawThickLines(ends, width, argb);
}

// 0x5B7330
void DrawLine(GfxSurface* surface, int x1, int y1, int x2, int y2, SurfaceColor color) {
    GraphicsPalette* palette = surface->GetPalette();

    if (surface->mIsD3D == 1) {
        if (!palette) {
            return;
        }
        const Rect window        = surface->GetWindowRect();
        const uint32 argb        = LineArgb(surface, color);
        const CanvasPoint ends[] = {FramePoint(window, static_cast<float>(x1), static_cast<float>(y1)), FramePoint(window, static_cast<float>(x2), static_cast<float>(y2))};
        // Линии рисуются в цель трёхмерной сцены, в том числе уменьшенную
        gCanvas.DrawLines(ends, argb, IsTranslucent(surface));
        return;
    }

    MemoryCanvas::Line(surface, x1, y1, x2, y2, color, palette);
}

// 0x5B8910
void DrawMask2(GfxSurface* surface, int x, int y, Mask* mask, int /*flags*/) {
    GraphicsPalette* const palette = surface->GetPalette();

    if (!mask) {
        return;
    }
    if (!(mask->mFlags & MASK_LOADED)) {
        return;
    }
    if (surface->mIsD3D != 1) {
        return;
    }

    if (!(mask->mFlags & MASK_SURFACE) && mask->mDepth == 1 && surface->IsPaletteFrame() && palette) {
        mask->PreparePaletteSurface(*palette);
    }

    // Поля маски читаются без знака
    const int maskWidth  = (uint16)mask->mWidth;
    const int maskHeight = (uint16)mask->mHeight;

    Rect dst;
    Rect src;

    int dstLeft;
    int srcLeft;
    if (x >= 0) {
        dstLeft = x;
        srcLeft = 0;
    } else {
        dstLeft = 0;
        srcLeft = -x;
    }
    dst.left = dstLeft;
    src.left = srcLeft;

    int dstRight = x + maskWidth;
    dst.right    = dstRight;
    if (dstRight < 0) {
        return;
    }
    const int surfWidth = DrawClipWidth(surface);
    if (dstRight >= surfWidth) {
        dstRight  = surfWidth;
        dst.right = dstRight;
    }
    src.right = dstRight - dstLeft + srcLeft;

    int dstTop;
    int srcTop;
    if (y >= 0) {
        dstTop = y;
        srcTop = 0;
    } else {
        dstTop = 0;
        srcTop = -y;
    }
    dst.top = dstTop;
    src.top = srcTop;

    int dstBottom = y + maskHeight;
    dst.bottom    = dstBottom;
    if (dstBottom < 0) {
        return;
    }
    const int surfHeight = DrawClipHeight(surface);
    if (dstBottom >= surfHeight) {
        dstBottom  = surfHeight;
        dst.bottom = dstBottom;
    }
    src.bottom = dstBottom - dstTop + srcTop;

    if (dstTop > dstBottom) {
        return;
    }
    if (dstLeft > dstRight) {
        return;
    }

    // Приёмник - всегда задний буфер; принадлежность к sub-поверхности учитывается прибавлением
    // mClipRect
    if (surface->mParent) {
        const int32 clipLeft = surface->mClipRect.left;
        const int32 clipTop  = surface->mClipRect.top;
        dstLeft += clipLeft;
        dstTop += clipTop;
        dstRight += clipLeft;
        dstBottom += clipTop;
        dst.left   = dstLeft;
        dst.top    = dstTop;
        dst.right  = dstRight;
        dst.bottom = dstBottom;
    }

    gCanvas.DrawImage(mask->mSurface, TransformedDrawRect(dst), src, true);
}

// 0x5D3A10 - текущий режим цветности железа по g_dDepth:
// 1 -> 1 (8бит палитра); 2 -> 2 если 565 иначе 3 (16бит); 3/4 -> 6 (24/32бит).

// 0x7208B4 - байт/пиксель текущего режима (1 = 8 бит, 2 = 16 бит); объявлен в GfxSurface.h
int gDepthMode = 0;

// 0x5D82A0
int GetCurrentDepthMode() {
    return gDepthMode;
}

// 0x5B61A0
uint16 ConvertRGB(uint8 r, uint8 g, uint8 b) {
    if (gPixelFormatMode == kPixel565) {
        return (uint16)((((r & 0xF8) << 5 | (g & 0xFC)) << 3) | (b >> 3));
    }
    if (gPixelFormatMode == kPixel555) {
        return (uint16)((((r & 0xF8) << 5 | (g & 0xF8)) << 2) | (b >> 3));
    }
    return 0;
}

// 0x5B6210
uint8 PixelRed(uint32 pixel) {
    switch (gPixelFormatMode) {
        case 2:
            return (uint8)((pixel >> 8) & 0xF8);
        case 3:
            return (uint8)((pixel >> 7) & 0xF8);
        case 6:
            return (uint8)(pixel >> 16);
        default:
            return 0;
    }
}

// 0x5B6250
uint8 PixelGreen(uint32 pixel) {
    switch (gPixelFormatMode) {
        case 2:
            return (uint8)((pixel >> 3) & 0xFC);
        case 3:
            return (uint8)((pixel >> 2) & 0xF8);
        case 6:
            return (uint8)(pixel >> 8);
        default:
            return 0;
    }
}

// 0x5B6290
uint8 PixelBlue(uint32 pixel) {
    switch (gPixelFormatMode) {
        case 2:
        case 3:
            return (uint8)((pixel & 0x1F) << 3);
        case 6:
            return (uint8)pixel;
        default:
            return 0;
    }
}

int GetDepthMode() {
    switch (gDisplayDepthMode) {
        case kDepth8:
            return kPixelPalette8;
        case kDepth16:
            return gSurfaceIs565 ? kPixel565 : kPixel555;
        case kDepth24:
        case kDepth32:
            return kPixel32;
        default:
            return 0;
    }
}

GfxSurface::GfxSurface(uint16 width, uint16 height, uint16 depth, int flags) {
    Init(width, height, depth, flags);
}

// 0x5B6700 - аппаратная поверхность (kD3D) буфера не имеет и запоминает только формат пикселя;
// остальные получают блок памяти
void GfxSurface::Init(uint16 width, uint16 height, uint16 depth, int flags) {
    mPitch         = (uint16)(depth * width);
    mFlags         = flags;
    mWidth         = width;
    mHeight        = height;
    mBytesPerPixel = depth;

    if ((flags & kD3D) != 0) {
        gPixelFormatMode = GetDepthMode();
        mIsD3D           = 1;
        mSurfaceData     = nullptr;
        return;
    }

    mSurfaceData  = new char[depth * height * width];
    mActiveBuffer = 0;
    mBufferCount  = 1;
}

// 0x5B64C0. Отсечённый clipRect пишется обратно вызывателю
GfxSurface::GfxSurface(GfxSurface* src, Rect* clipRect, int _flags) {
    mClipRect = *clipRect;
    mFlags    = _flags | (src->mFlags & ~kNotInherited) | kSubRect;

    int right = clipRect->right;
    if (right >= src->mWidth) {
        right = src->mWidth - 1;
    }
    clipRect->right = right;

    int bottom = clipRect->bottom;
    if (bottom >= src->mHeight) {
        bottom = src->mHeight - 1;
    }
    clipRect->bottom = bottom;

    int left       = (right >= 0) ? clipRect->left : 0;
    clipRect->left = left;
    int top        = (bottom >= 0) ? clipRect->top : 0;
    clipRect->top  = top;

    if (left > right || top > bottom || right < 0 || bottom < 0) {
        mBufferCount = 0;
        return;
    }

    mWidth         = (uint16)(clipRect->right - clipRect->left + 1);
    mHeight        = (uint16)(clipRect->bottom - clipRect->top + 1);
    mBytesPerPixel = src->mBytesPerPixel;
    mPitch         = src->mPitch;
    mParent        = src;

    if ((src->mFlags & kD3D) != 0) {
        gPixelFormatMode = GetDepthMode();
        mIsD3D           = 1;
        return;
    }

    char* surf = (char*)src->mSurfaceData;
    if (surf) {
        mSurfaceData = surf + clipRect->top * mPitch + clipRect->left * mBytesPerPixel;
    }
}

// 0x5B6370. Снимаются биты TEXTURE_SOURCE_MASK: пиксели лежат в своём буфере. mPitch считается
// 16-битным умножением с усечением: на текстурах шире 32К он расходится с размером буфера.
GfxSurface::GfxSurface(Texture* texture) {
    mBytesPerPixel = texture->mDepth;
    mWidth         = texture->mWidth;
    mHeight        = texture->mHeight;

    char* const bits = new char[(uint32)mBytesPerPixel * mHeight * mWidth];
    mSurfaceData     = bits;

    if (texture->mImageData) {
        memcpy(bits, texture->mImageData, (uint32)mBytesPerPixel * mWidth * mHeight);
    } else {
        memset(bits, 0, (uint32)mBytesPerPixel * mWidth * mHeight);
    }

    texture->mFlags = (texture->mFlags & ~TEXTURE_SOURCE_MASK) | TEXTURE_INITIALIZED;
    texture->SetImageData(bits);

    mFlags = 0;
    mPitch = (uint16)(mBytesPerPixel * mWidth);
}

GraphicsPalette* GfxSurface::GetPalette() {
    GfxSurface* root = this;
    for (GfxSurface* i = root->mParent; i; i = i->mParent) {
        root = i;
    }
    return root->mPalette;
}

GfxSurface::~GfxSurface() {
    // Аппаратная поверхность и подокно своих буферов не имеют
    if (mFlags & (kD3D | kSubRect)) {
        return;
    }
    for (uint32 i = 0; i < static_cast<uint32>(mBufferCount); ++i) {
        delete[] static_cast<char*>(BufferSlot(i));
    }
}

// 0x5B6470 - поставить палитру себе и всей цепочке родителей; возвращает прежнюю палитру.
GraphicsPalette* GfxSurface::SetPalette(GraphicsPalette* palette) {
    GraphicsPalette* const prev = mPalette;
    mPalette                    = palette;
    if (mParent) {
        mParent->SetPalette(palette);
    }
    return prev;
}

// 0x5B6B80. Аппаратный путь ставит viewport устройства и обнуляет слот буфера; окно в памяти
// берёт биты родителя со сдвигом на свой clip-прямоугольник. Ширина и высота viewport'а
// берутся у самой поверхности: клип уменьшает их только при отрицательном левом/верхнем крае.
void GfxSurface::SetupViewport() {
    GfxSurface* const parent = mParent;
    const bool isD3D         = (mFlags & kD3D) != 0 || (parent && (parent->mFlags & kD3D) != 0);

    if (!isD3D) {
        if (!parent) {
            return;
        }
        void* const src = parent->BufferSlot(parent->mActiveBuffer);
        if (!src) {
            mSurfaceData = nullptr;
            mPitch       = parent->mPitch;
            return;
        }
        mSurfaceData = (char*)src + parent->mPitch * mClipRect.top + mBytesPerPixel * mClipRect.left;
        mPitch       = parent->mPitch;
        return;
    }

    Rect window = GetWindowRect();

    int32 x     = window.left;
    int32 width = mWidth;
    if (x < 0) {
        width += x;
        x           = 0;
        window.left = 0;
    }
    int32 y      = window.top;
    int32 height = mHeight;
    if (y < 0) {
        height += y;
        y          = 0;
        window.top = 0;
    }
    const Rect viewport = {x, y, x + width, y + height};
    gScene3D.SetViewport(&viewport);
    BufferSlot(mActiveBuffer) = nullptr;
}

// 0x5B66A0
Rect GfxSurface::GetWindowRect() {
    if (mParent) {
        return mClipRect;
    }
    Rect out;
    out.left   = 0;
    out.right  = (uint16)mWidth;
    out.top    = 0;
    out.bottom = (uint16)mHeight;
    return out;
}

// 0x5B6E60 - очистка Z-буфера кадра (при флаге 0x4000)
void GfxSurface::ClearGraphicsBuffers() {
    if (!(mFlags & kZBuffer)) {
        return;
    }
    if (mIsD3D != 1) {
        return;
    }
    // У подокна окно - clip-прямоугольник с включёнными границами, поэтому
    // правая и нижняя границы берутся по размеру поверхности
    const Rect window = GetWindowRect();
    const Rect wr     = {window.left, window.top, window.left + mWidth, window.top + mHeight};
    gFrameRenderer.Clear(1, &wr, CLEAR_ZBUFFER, 0, 1.0f);
}

// 0x5B6D90
void GfxSurface::ClearDevice(SurfaceColor color) {
    if (mIsD3D != 1) {
        MemoryCanvas::FillRect(this, 0, 0, mWidth, mHeight, color, GetPalette());
        return;
    }
    const Rect r = {0, 0, mWidth, mHeight};
    uint32 argb  = 0;
    if (!ToArgb(color, mPalette, &argb)) {
        return;
    }
    gFrameRenderer.Clear(1, &r, CLEAR_TARGET, argb, 1.0f);
}

// 0x5B6AA0. Индекс буфера делится беззнаково
void GfxSurface::Flip() {
    // Кадр в системной памяти выводить некуда: главное меню переводит корневой
    // экран в буферы устройства раньше первого показа кадра
    if ((mFlags & kSubRect) || !(mFlags & kFrameBits)) {
        return;
    }
    if (!(mFlags & kTripleBuffer)) {
        gGraphicsDevice.PresentFrame();
        SetupViewport();
        return;
    }
    if (!(mFlags & kStereoBuffers)) {
        gGraphicsDevice.PresentFrame();
        mActiveBuffer = static_cast<int>((static_cast<uint32>(mActiveBuffer) + 1) % 3);
        return;
    }
    if (mPresentOnNextFlip) {
        gGraphicsDevice.PresentFrame();
        mActiveBuffer = static_cast<int>((static_cast<uint32>(mActiveBuffer) + 4) % 3);
    } else {
        mActiveBuffer = static_cast<int>((static_cast<uint32>(mActiveBuffer) + 3) % 6);
    }
    mPresentOnNextFlip ^= 1;
}

// 0x5B6490 - перевести клиентские координаты (*x, *y) поверхности в координаты корневой
// поверхности: рекурсия вверх по mParent, вычитание mClipRect.left/top на обратном пути.
// Вычитания 16-битные: от полей clip-прямоугольника берутся младшие 16 бит, результат
// усекается без клампа.
void GfxSurface::ClientToParent(int16* x, int16* y) {
    GfxSurface* parent = mParent;
    if (!parent) {
        return;
    }
    parent->ClientToParent(x, y);
    *x -= static_cast<int16>(mClipRect.left);
    *y -= static_cast<int16>(mClipRect.top);
}
