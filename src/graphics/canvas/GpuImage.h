#pragma once
#include "graphics/rhi/Device.h"
#include "math/Rect.h"

// Текстура картинки на видеокарте и её отставание от пикселей в памяти: грязный
// прямоугольник заливается при следующей подготовке к рисованию
class GpuImage {
public:
    rhi::Texture GetTexture() const { return mTexture; }
    // Вид с переводом из sRGB в линейный (текстура с rhi::kTextureSrgbView);
    // пусто - вида нет
    rhi::Texture GetSrgbView() const { return mSrgbView; }
    bool Create(rhi::Device& device, const rhi::TextureDesc& desc);
    void Destroy(rhi::Device& device);

    // Картинку, уже поставленную в очередь 2D или в пакет 3D, сначала дорисовывают
    // старыми пикселями
    void Invalidate(const Rect& rect);
    void InvalidateAll();
    bool IsDirty() const { return mDirtyAll || mDirty.right > mDirty.left; }
    bool IsDirtyAll() const { return mDirtyAll; }
    // Грязный прямоугольник в пределах width x height
    Rect GetDirtyRect(uint32 width, uint32 height) const;
    void ClearDirty();

    uint32 GetCanvasEpoch() const { return mCanvasEpoch; }
    void SetCanvasEpoch(uint32 epoch) { mCanvasEpoch = epoch; }

private:
    rhi::Texture mTexture;
    rhi::Texture mSrgbView;
    Rect mDirty;
    bool mDirtyAll {true};
    // Эпоха очереди 2D, в которой картинку последний раз ставили на рисование
    uint32 mCanvasEpoch {};
};
