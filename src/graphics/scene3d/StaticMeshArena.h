#pragma once
#include "core/common.h"
#include "graphics/rhi/RhiTypes.h"

#include <atomic>
#include <functional>
#include <utility>
#include <vector>

namespace scene3d {

// Раскладка вершин статического меша: позиция float3, нормаль float3 или цвет
// BGRA, 2 или 4 набора UV float2
enum class MeshLayout : uint8 {
    Lit2,
    Lit4,
    Color2,
    Color4,
};

constexpr uint32 kMeshLayoutCount = 4;

uint32 MeshLayoutStride(MeshLayout layout);
inline bool MeshLayoutLit(MeshLayout layout) {
    return layout == MeshLayout::Lit2 || layout == MeshLayout::Lit4;
}

} // namespace scene3d

class StaticMeshArena;

// Место меша или списка индексов в арене
struct StaticMeshRange {
    StaticMeshArena* mArena {};
    uint32 mChunk {};
    scene3d::MeshLayout mLayout {};
    uint32 mBaseVertex {};
    uint32 mVertexCount {};
    uint32 mFirstIndex {};
    uint32 mIndexCount {};
    // Наборы UV, которые видит отрисовка: наборы цепочки материала, у которых есть данные
    uint8 mUvCount {};

    bool IsValid() const { return mArena != nullptr; }
};

// Статические буферы вершин и индексов модуля. Модуль загружается и выгружается
// целиком, поэтому буферы живут вместе с ним. Арена - несколько кусков (буфер
// вершин и буфер индексов): один CreateBuffer не должен упираться в память
// загрузок ThreadedDevice. Меш не делится между кусками; вершины разных раскладок
// лежат в одном буфере, начало меша выровнено на шаг его раскладки.
// Упаковка - в любом потоке, создание буферов - в потоке устройства, после него
// копии данных отрисовки модуля в памяти процесса освобождаются, кроме индексов
class StaticMeshArena {
public:
    StaticMeshArena();
    ~StaticMeshArena();
    StaticMeshArena(const StaticMeshArena&)            = delete;
    StaticMeshArena& operator=(const StaticMeshArena&) = delete;

    // Начало меша из vertexBytes байт: следующий кусок, если текущий заполнен
    void BeginMesh(uint32 vertexBytes);
    // Вершины в формате раскладки (count * шаг байт) в текущий кусок
    StaticMeshRange AddVertices(scene3d::MeshLayout layout, const void* data, uint32 count);
    // Индексы в кусок меша range: firstIndex, индексы - от начала меша
    uint32 AddIndices(uint32 chunk, const uint16* indices, uint32 count);

    bool IsEmpty() const { return mChunks.empty(); }
    bool IsUploaded() const { return mUploaded; }
    // Все меши добавлены (ставит поток загрузки после обхода модуля); до этого
    // заливка испортила бы арену: меши, добавленные позже, в буферы не попали бы
    void MarkBuilt() { mBuilt.store(true, std::memory_order_release); }
    bool IsBuilt() const { return mBuilt.load(std::memory_order_acquire); }
    // Только в потоке устройства
    void Upload();
    // Буферы созданы, копии данных отрисовки модуля ещё не освобождены; сбрасывает признак
    bool TakeCopiesPending();

    // Освобождение копий данных отрисовки у владельца арены
    void SetCopiesRelease(std::function<void()> release) { mCopiesRelease = std::move(release); }
    void ReleaseCopies() const;
    rhi::Buffer GetVertexBuffer(uint32 chunk) const { return mChunks[chunk].mVertexBuffer; }
    rhi::Buffer GetIndexBuffer(uint32 chunk) const { return mChunks[chunk].mIndexBuffer; }
    // Индексы куска арены: из них виды склеивают общие индексы групп
    const uint16* GetIndices(uint32 chunk) const { return mChunks[chunk].mIndices.data(); }
    uint32 GetChunkCount() const { return static_cast<uint32>(mChunks.size()); }

    // Байты вершин и индексов, залитые в буферы
    uint32 GetVertexBytes() const { return mVertexBytes; }
    uint32 GetIndexBytes() const { return mIndexBytes; }

    // Устройство разбирается: буферы уже недействительны
    void DropBuffers();

private:
    struct Chunk {
        std::vector<uint8> mVertices;
        std::vector<uint16> mIndices;
        rhi::Buffer mVertexBuffer;
        rhi::Buffer mIndexBuffer;
    };

    std::vector<Chunk> mChunks;
    std::function<void()> mCopiesRelease;
    bool mUploaded {};
    std::atomic<bool> mBuilt {};
    bool mCopiesPending {};
    uint32 mVertexBytes {};
    uint32 mIndexBytes {};
};
