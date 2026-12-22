#pragma once
#include "graphics/rhi/ConstantStream.h"
#include "graphics/rhi/Device.h"
#include "graphics/rhi/Programs.h"
#include "graphics/scene3d/MaterialSlot.h"

#include <mutex>
#include <unordered_map>
#include <vector>

class CanvasImageSource;
class StaticMeshArena;

namespace scene3d {

// Ключ сэмплера стадии: адрес, фильтры увеличения и уменьшения, мипы
struct SamplerKey {
    bool mClampU {};
    bool mClampV {};
    bool mMagLinear {};
    bool mMinLinear {};
    bool mMipLinear {};
    bool mMipNone {};
};

enum class BlendMode : uint8 {
    Off,
    Alpha,
    // Прибавление по альфе: светящееся отложенное
    Add,
};

// Постоянные индексные буферы
enum class IndexPattern : uint8 {
    // Квады по 4 вершины: (0, 1, 2, 0, 2, 3) + 4k, kPatternQuads квадов
    Quads,
    // Сетка тени 6 столбцов x 36 строк: клетки от строки 1 и столбца 1, по два
    // треугольника; меньшая сетка - начало узора
    ShadowGrid,
    Count,
};

constexpr uint32 kPatternQuads = 16383;

// От чего зависит конвейер отрисовки
struct PipelineState {
    rhi::Program mProgram;
    const rhi::VertexLayout* mLayout {};
    // Номер раскладки в ключе конвейера
    uint32 mLayoutId {};
    BlendMode mBlend {};
    bool mDepthTest {};
    bool mDepthWrite {};
    rhi::CompareFunc mDepthFunc {rhi::CompareFunc::Always};
    rhi::CullMode mCull {rhi::CullMode::None};
    rhi::Topology mTopology {rhi::Topology::Triangles};
    // Цвет не пишется
    bool mDepthOnly {};
    // Из SceneResources::GetRasterVariant
    uint32 mRasterVariant {};
};

} // namespace scene3d

// Общее для всех контекстов записи (Scene3D): конвейеры, сэмплеры, хранилище блоков
// материалов, постоянные индексы, арены мешей и номер кадра. Состояния отрисовки здесь нет
class SceneResources {
public:
    bool Init(rhi::Device* device, CanvasImageSource* images);
    void Shutdown();
    rhi::Device* GetDevice() const { return mDevice; }
    CanvasImageSource* GetImages() const { return mImages; }
    // Вызов из потока, который вызывает устройство
    bool IsDeviceThread() const;

    rhi::Buffer GetIndexPattern(scene3d::IndexPattern pattern) const { return mPatterns[static_cast<uint32>(pattern)]; }
    rhi::Sampler GetSampler(const scene3d::SamplerKey& key);
    rhi::Pipeline GetPipeline(const scene3d::PipelineState& state);
    // Номер смещения и зажима глубины для ключа конвейера, 0 - без смещения
    uint32 GetRasterVariant(const rhi::RasterState& raster);

    // Материалы изменились на ходу: постоянные блоки собираются заново
    void InvalidateMaterials() { ++mMaterialGeneration; }
    uint32 GetMaterialGeneration() const { return mMaterialGeneration; }
    // Блок слота лежит в текущем хранилище
    bool IsMaterialStored(const scene3d::MaterialSlot& slot) const { return mStoreLap != 0 && slot.mLap == mStoreLap; }
    // Запись блока в хранилище и его места в slot. Переполненное хранилище заменяется
    // новым буфером, и прежние блоки больше не годны. false - бэкенд отказал
    bool StoreMaterial(const rhi::SceneMaterialConstants& block, scene3d::MaterialSlot& slot);
    rhi::Buffer GetMaterialStore() const { return mMaterialStore.GetBuffer(); }

    // Конец кадра: куски колец прошлого кадра не годны
    void EndFrame() { ++mFrameSerial; }
    // Номер кадра: растёт в конце каждого кадра
    uint32 GetFrameSerial() const { return mFrameSerial; }

    // --- арены статических мешей; из любого потока
    void RegisterArena(StaticMeshArena* arena);
    void UnregisterArena(StaticMeshArena* arena);
    // Буфер уничтожается сразу в потоке устройства, иначе на следующем выводе кадра
    void ReleaseBuffer(rhi::Buffer buffer);
    // Поток устройства: уничтожение отложенных буферов
    void ReleaseDeferred();
    // Арены, чьи копии данных отрисовки ждут освобождения (залиты с отрисовки);
    // visit зовётся под замком реестра: модуль не удаляется, пока его обходят
    void VisitArenasWithPendingCopies(void (*visit)(StaticMeshArena& arena));

private:
    // Буфер уничтожается на следующем выводе кадра
    void DeferRelease(rhi::Buffer buffer);

    rhi::Device* mDevice {};
    CanvasImageSource* mImages {};
    uint32 mDeviceThread {};

    std::unordered_map<uint64, rhi::Pipeline> mPipelines;
    std::vector<rhi::RasterState> mRasterVariants;
    rhi::Sampler mSamplers[64];
    rhi::Buffer mPatterns[static_cast<uint32>(scene3d::IndexPattern::Count)];

    // Дописывается; прежний буфер переполненного хранилища дочитывают уже записанные отрисовки
    rhi::ConstantStream mMaterialStore;
    uint32 mStoreLap {};
    uint32 mMaterialGeneration {1};
    uint32 mFrameSerial {1};

    std::mutex mArenaMutex;
    std::vector<StaticMeshArena*> mArenas;
    std::vector<rhi::Buffer> mDeferredBuffers;
};

extern SceneResources gSceneResources;
