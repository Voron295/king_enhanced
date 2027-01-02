#pragma once
#include "graphics/rhi/RhiTypes.h"

namespace rhi {

// Команды внутри открытого прохода: запись динамических буферов, состояние и отрисовка.
// Исполняются в порядке вызова. Привязки, совпадающие с уже выставленными, могут
// пропускаться
class CommandContext {
public:
    virtual ~CommandContext() = default;

    // Указатель на байт offset; размер - до конца записываемой области
    virtual void* MapBuffer(Buffer buffer, uint32 offset, uint32 size, MapMode mode) = 0;
    virtual void UnmapBuffer(Buffer buffer)                                          = 0;

    // Глубина цели открытого прохода целиком; прямоугольник очищается отрисовкой
    virtual void ClearDepth(float z) = 0;
    // BeginPass выставляет вьюпорт на всю цель с глубиной [0, 1], отсечения нет
    virtual void SetViewport(const Viewport& viewport) = 0;

    virtual void SetPipeline(Pipeline pipeline)                                          = 0;
    virtual void SetVertexBuffer(Buffer buffer, uint32 stride)                           = 0;
    virtual void SetIndexBuffer(Buffer buffer, IndexFormat format = IndexFormat::Uint16) = 0;
    // size == 0 - буфер целиком; участок задаётся только у ConstantStream
    virtual void SetConstantBuffer(uint32 stages, uint32 slot, Buffer buffer, uint32 offset, uint32 size) = 0;
    virtual void SetTextures(uint32 first, uint32 count, const Texture* textures)                         = 0;
    virtual void SetSamplers(uint32 first, uint32 count, const Sampler* samplers)                         = 0;
    virtual void Draw(uint32 vertexCount, uint32 firstVertex)                                             = 0;
    // Индексы лежат в [0, vertexCount) относительно baseVertex
    virtual void DrawIndexed(uint32 indexCount, uint32 firstIndex, int32 baseVertex, uint32 vertexCount) = 0;
};

} // namespace rhi
