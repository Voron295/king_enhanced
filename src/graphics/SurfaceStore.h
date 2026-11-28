#pragma once
#include "core/common.h"
#include "graphics/CpuSurface.h"
#include "graphics/canvas/CanvasImageSource.h"
#include "graphics/rhi/Device.h"

#include <mutex>
#include <vector>

class Texture;
class Mask;
struct GlassCapture;
struct TextureSubImage;

// Флаги CopySurface16
enum : uint32 {
    COPY_FLIP_VERTICAL = 0x1, // строки снизу вверх
    COPY_MIRROR        = 0x2, // зеркало по горизонтали
    COPY_STEP2         = 0x4, // прореживание с шагом 2
    COPY_STEP3         = 0x8,
    COPY_STEP4         = 0x10,
};

// Захват памяти поверхности
struct SurfaceLock {
    void* mData {};
    int32 mPitch {}; // байт на строку
    uint32 mWidth {};
    uint32 mHeight {};
    uint32 mBytesPerPixel {};
};

// Поверхности в памяти процесса: спрайты, маски, атласы шрифтов и текстуры.
// Текстура поверхности заводится при первом рисовании и заливается изменённым
// прямоугольником после записи; копии кадра для паузы и стекла кабины рисует
// видеокарта прямо в текстуру поверхности
class SurfaceStore final : public CanvasImageSource {
public:
    // palette - аппаратная палитра 8-битного режима, по ней переводятся
    // палитровые поверхности
    void Init(rhi::Device* device, const uint32* palette);
    // Текстуры поверхностей, которые только читаются шейдерами, создаются с видом
    // sRGB (rhi::kTextureSrgbView)
    void SetSrgbViews(bool enabled) { mSrgbViews = enabled; }
    void Shutdown();
    // Поверхности, освобождённые из других потоков
    void ReleaseDeferred();

    bool PrepareCanvasImage(CpuSurface& surface) override;

    // Поверхность в формате экрана
    RenderSurface* CreateSurface(uint32 width, uint32 height);
    // Пиксели цвета key прозрачны при рисовании с ключом
    void SetSurfaceColorKey(RenderSurface* surface, uint32 key);
    // false - у поверхности нет памяти
    bool LockSurface(RenderSurface* surface, SurfaceLock* lock);
    void UnlockSurface(RenderSurface* surface);
    void ReleaseSurface(RenderSurface* surface);
    // Картинка шире кадра режется на вертикальные полосы шириной в кадр, полосы
    // кладутся одна под другой
    RenderSurface* CreateSurfaceFromImage(int width, int height, const void* imageData);
    // Поверхность SURFACE_ARGB из width * height пикселей BGRA с умноженной альфой
    RenderSurface* CreateArgbSurface(uint32 width, uint32 height, const uint32* pixels);
    // Копия с прореживанием, флаги COPY_*
    void CopySurface16(RenderSurface* dst, RenderSurface* src, uint32 flags);
    // Пиксели поверхности в BGRA, как их видит отрисовка (ключевой цвет
    // прозрачен). false - у поверхности нет памяти
    bool ReadPixels(RenderSurface* surface, std::vector<uint32>& pixels, uint32& width, uint32& height) const;

    // --- поверхности текстур и масок ---
    // 0 - поверхность не выделена
    int AllocTextureSurface(Texture* texture, int flags);
    // Залить поверхность текстуры (только нулевой уровень)
    void FillTextureSurface(Texture* texture, int32 streamFlag, const TextureSubImage* region, double brightness);
    void ReleaseTextureSurface(Texture* texture);
    void SetTextureColorKey(Texture* texture, uint32 key);
    // Поверхность в глубине экрана с цветовым ключом 0; построчный RLE маски
    // разворачивается в неё, исходный буфер после этого освобождается
    int InitMaskSurface(Mask* mask);

    // --- копии кадра ---
    // Кадр сцены в поверхность текстуры того же размера без потери цвета;
    // пиксели текстуры в памяти не меняются. Кадр берётся целым: прошлый, пока
    // в текущий ничего не нарисовано, или текущий после MarkFrameComplete.
    // false - копии нет
    bool CopyFrameToTexture(Texture* texture);
    // Копия CopyFrameToTexture в пиксели текстуры в памяти, 16 бит 565; читается
    // из видеопамяти при первом обращении
    void ReadFrameCopy(Texture* texture);
    // Текстура как цель копии сцены для стекла: цель, текстура и размер - в заявку.
    // Копия идёт в цвет квадратной текстуры, альфа текстуры сохраняется. За копию
    // обновляется половина строк и половина столбцов, выбор зависит от такта.
    // Столбец выборки сдвигается на 2 * (wobble[строка] + wobble[столбец]) пикселей
    // кадра; wobble - 256 значений. false - копии не будет
    bool PrepareGlassTarget(Texture* texture, GlassCapture* capture);

private:
    static CpuSurface* NewSurface(uint32 width, uint32 height, uint32 bytesPerPixel);
    bool PrepareSurfaceTexture(CpuSurface* surface);
    void DestroySurface(CpuSurface* surface);

    rhi::Device* mDevice {};
    const uint32* mPalette {};
    bool mSrgbViews {};
    // Поток, который вызывает устройство. Поверхности освобождает и фоновая
    // загрузка модулей: такие поверхности уничтожаются на следующем выводе кадра
    uint32 mDeviceThread {};
    std::mutex mDeferredMutex;
    std::vector<CpuSurface*> mDeferredSurfaces;
    std::vector<uint8> mConvertBuffer;
};

extern SurfaceStore gSurfaces;
