#pragma once
#include "graphics/rhi/RenderCommands.h"

namespace rhi {

// Запись состояния и отрисовки командами; Recorder даёт Record<T>(extraBytes)
template <typename Recorder, typename Base>
class StateCommands : public Base {
public:
    void ClearDepth(float z) override { Push<CmdClearDepth>()->mZ = z; }
    void SetViewport(const Viewport& viewport) override { Push<CmdSetViewport>()->mViewport = viewport; }
    void SetPipeline(Pipeline pipeline) override { Push<CmdSetPipeline>()->mId = pipeline.mId; }
    void SetVertexBuffer(Buffer buffer, uint32 stride) override {
        CmdSetVertexBuffer* const cmd = Push<CmdSetVertexBuffer>();
        cmd->mId                      = buffer.mId;
        cmd->mStride                  = stride;
    }
    void SetIndexBuffer(Buffer buffer, IndexFormat format) override {
        CmdSetIndexBuffer* const cmd = Push<CmdSetIndexBuffer>();
        cmd->mId                     = buffer.mId;
        cmd->mFormat                 = format;
    }
    void SetConstantBuffer(uint32 stages, uint32 slot, Buffer buffer, uint32 offset, uint32 size) override {
        CmdSetConstantBuffer* const cmd = Push<CmdSetConstantBuffer>();
        cmd->mStages                    = stages;
        cmd->mSlot                      = slot;
        cmd->mId                        = buffer.mId;
        cmd->mOffset                    = offset;
        cmd->mSize                      = size;
    }
    void SetTextures(uint32 first, uint32 count, const Texture* textures) override { PushHandles<CmdSetTextures>(first, count, textures); }
    void SetSamplers(uint32 first, uint32 count, const Sampler* samplers) override { PushHandles<CmdSetSamplers>(first, count, samplers); }
    void Draw(uint32 vertexCount, uint32 firstVertex) override {
        CmdDraw* const cmd = Push<CmdDraw>();
        cmd->mVertexCount  = vertexCount;
        cmd->mFirstVertex  = firstVertex;
    }
    void DrawIndexed(uint32 indexCount, uint32 firstIndex, int32 baseVertex, uint32 vertexCount) override {
        CmdDrawIndexed* const cmd = Push<CmdDrawIndexed>();
        cmd->mIndexCount          = indexCount;
        cmd->mFirstIndex          = firstIndex;
        cmd->mBaseVertex          = baseVertex;
        cmd->mVertexCount         = vertexCount;
    }

private:
    template <typename T>
    T* Push(uint32 extraBytes = 0) {
        return static_cast<Recorder*>(this)->template Record<T>(extraBytes);
    }
    template <typename T, typename Handle>
    void PushHandles(uint32 first, uint32 count, const Handle* handles) {
        T* const cmd      = Push<T>(count * sizeof(uint32));
        cmd->mFirst       = first;
        cmd->mCount       = count;
        uint32* const ids = reinterpret_cast<uint32*>(cmd + 1);
        for (uint32 i = 0; i < count; ++i) {
            ids[i] = handles[i].mId;
        }
    }
};

} // namespace rhi
