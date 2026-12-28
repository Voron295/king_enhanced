#include "graphics/rhi/CommandPlayer.h"

#include "core/Log.h"
#include "graphics/rhi/FrameCounters.h"

#include <cstring>

namespace rhi {

namespace {

constexpr uint32 kMaxBindings = 16;

constexpr uint64 kHashSeed = 1469598103934665603ull;

uint64 HashBytes(const uint8* data, size_t size, uint64 hash = kHashSeed) {
    for (size_t i = 0; i < size; ++i) {
        hash = (hash ^ data[i]) * 1099511628211ull;
    }
    return hash;
}

unsigned long long Hash64(const uint8* data, size_t size) {
    return static_cast<unsigned long long>(data ? HashBytes(data, size) : 0);
}

// Хэш кусков равен хэшу тех же данных одним куском
unsigned long long HashPieces(const BufferPiece* piece) {
    uint64 hash = kHashSeed;
    for (; piece; piece = piece->mNext) {
        hash = HashBytes(piece->GetData(), piece->mSize, hash);
    }
    return static_cast<unsigned long long>(hash);
}

const uint32* Ids(const void* payload, size_t headerSize) {
    return reinterpret_cast<const uint32*>(static_cast<const uint8*>(payload) + headerSize);
}

} // namespace

void CommandPlayer::Store(std::vector<uint32>& table, uint32 id, uint32 value) {
    if (id >= table.size()) {
        table.resize(id + 64, 0);
    }
    table[id] = value;
}

void CommandPlayer::StoreCreated(std::vector<uint32>& table, uint32 id, uint32 value, const char* kind) {
    if (value == 0 && id != 0) {
        DebugLog("Render commands: the backend did not create %s %u", kind, id);
    }
    Store(table, id, value);
}

void CommandPlayer::BindBuffer(uint32 id, Buffer buffer) {
    StoreCreated(mBuffers, id, buffer.mId, "buffer");
}

void CommandPlayer::BindProgram(uint32 id, Program program) {
    StoreCreated(mPrograms, id, program.mId, "program");
}

void CommandPlayer::BindTarget(uint32 id, RenderTarget target) {
    StoreCreated(mTargets, id, target.mId, "render target");
}

void CommandPlayer::Reset() {
    mBuffers.clear();
    mTextures.clear();
    mSamplers.clear();
    mPrograms.clear();
    mPipelines.clear();
    mTargets.clear();
    mPassSkipped     = false;
    mPipelineMissing = false;
    mTextureMissing  = false;
}

void CommandPlayer::LogSync(const char* format, va_list args) {
    const std::lock_guard<std::mutex> lock(mLogMutex);
    if (!mLog) {
        return;
    }
    fprintf(mLog, "sync ");
    vfprintf(mLog, format, args);
    fprintf(mLog, "\n");
}

void CommandPlayer::Play(const uint8* begin, const uint8* end) {
    // mLog меняет только этот поток, читать его без блокировки можно
    std::unique_lock<std::mutex> logLock(mLogMutex, std::defer_lock);
    if (mLog) {
        logLock.lock();
    }
    mPlayStart = gFrameTiming && !mDirect ? platform::PerfCounter() : 0;
    CommandBuffer::ForEachIn(begin, end, [this](const CommandBuffer::Header& header, const void* payload) {
        const CommandType type = static_cast<CommandType>(header.mType);
        if (mLog) {
            LogCommand(type, payload);
        }
        Execute(type, payload);
    });
    if (mPlayStart != 0) {
        gBackendCounters.mReplayTicks += platform::PerfCounter() - mPlayStart;
    }
    mPlayStart = 0;
}

void CommandPlayer::LogFrameEnd() {
    ++mLoggedFrames;
    if (mLoggedFrames < mLogFrames) {
        fprintf(mLog, "frame %u\n", mLoggedFrames);
        return;
    }
    fclose(mLog);
    mLog = nullptr;
}

void CommandPlayer::Execute(CommandType type, const void* payload) {
    switch (type) {
        case CommandType::CreateBuffer: {
            const CmdCreateBuffer& cmd = *static_cast<const CmdCreateBuffer*>(payload);
            StoreCreated(mBuffers, cmd.mId, mBackend->CreateBuffer(cmd.mDesc, cmd.mData).mId, "buffer");
            break;
        }
        case CommandType::CreateTexture: {
            const CmdCreateTexture& cmd = *static_cast<const CmdCreateTexture*>(payload);
            StoreCreated(mTextures, cmd.mId, mBackend->CreateTexture(cmd.mDesc).mId, "texture");
            break;
        }
        case CommandType::CreateSampler: {
            const CmdCreateSampler& cmd = *static_cast<const CmdCreateSampler*>(payload);
            StoreCreated(mSamplers, cmd.mId, mBackend->CreateSampler(cmd.mDesc).mId, "sampler");
            break;
        }
        case CommandType::CreateSceneProgram: {
            const CmdCreateSceneProgram& cmd = *static_cast<const CmdCreateSceneProgram*>(payload);
            StoreCreated(mPrograms, cmd.mId, mBackend->CreateSceneProgram(cmd.mKey).mId, "scene program");
            break;
        }
        case CommandType::CreatePipeline: {
            const CmdCreatePipeline& cmd = *static_cast<const CmdCreatePipeline*>(payload);
            PipelineDesc desc            = cmd.mDesc;
            desc.mProgram                = Program {Find(mPrograms, desc.mProgram.mId)};
            StoreCreated(mPipelines, cmd.mId, desc.mProgram.IsValid() ? mBackend->CreatePipeline(desc).mId : 0, "pipeline");
            break;
        }
        case CommandType::CreateRenderTarget: {
            const CmdCreateRenderTarget& cmd = *static_cast<const CmdCreateRenderTarget*>(payload);
            RenderTargetDesc desc            = cmd.mDesc;
            for (TargetAttachment& color : desc.mColor) {
                color.mTexture = Texture {Find(mTextures, color.mTexture.mId)};
            }
            desc.mDepth.mTexture = Texture {Find(mTextures, desc.mDepth.mTexture.mId)};
            StoreCreated(mTargets, cmd.mId, mBackend->CreateRenderTarget(desc).mId, "render target");
            break;
        }
        case CommandType::CreateSrgbView: {
            const CmdCreateSrgbView& cmd = *static_cast<const CmdCreateSrgbView*>(payload);
            StoreCreated(mTextures, cmd.mId, mBackend->CreateSrgbView(Texture {Find(mTextures, cmd.mSource)}).mId, "sRGB view");
            break;
        }
        case CommandType::DestroyBuffer: {
            const uint32 id = static_cast<const CmdDestroyBuffer*>(payload)->mId;
            mBackend->DestroyBuffer(Buffer {Find(mBuffers, id)});
            Store(mBuffers, id, 0);
            break;
        }
        case CommandType::DestroyTexture: {
            const uint32 id = static_cast<const CmdDestroyTexture*>(payload)->mId;
            mBackend->DestroyTexture(Texture {Find(mTextures, id)});
            Store(mTextures, id, 0);
            break;
        }
        case CommandType::DestroyRenderTarget: {
            const uint32 id = static_cast<const CmdDestroyRenderTarget*>(payload)->mId;
            mBackend->DestroyRenderTarget(RenderTarget {Find(mTargets, id)});
            Store(mTargets, id, 0);
            break;
        }
        case CommandType::WriteBuffer: {
            const CmdWriteBuffer& cmd = *static_cast<const CmdWriteBuffer*>(payload);
            const Buffer buffer {Find(mBuffers, cmd.mId)};
            uint8* data = buffer.IsValid() ? static_cast<uint8*>(mBackend->MapBuffer(buffer, cmd.mOffset, cmd.mSize, cmd.mMode)) : nullptr;
            if (data) {
                for (const BufferPiece* piece = cmd.mPieces; piece; piece = piece->mNext) {
                    memcpy(data, piece->GetData(), piece->mSize);
                    data += piece->mSize;
                }
                mBackend->UnmapBuffer(buffer);
            }
            break;
        }
        case CommandType::SetRingOffset: {
            const CmdSetRingOffset& cmd = *static_cast<const CmdSetRingOffset*>(payload);
            if (mPersistent) {
                mPersistent->SetRingOffset(Buffer {Find(mBuffers, cmd.mId)}, cmd.mOffset);
            }
            break;
        }
        case CommandType::UpdateTexture: {
            const CmdUpdateTexture& cmd = *static_cast<const CmdUpdateTexture*>(payload);
            const Texture texture {Find(mTextures, cmd.mId)};
            if (texture.IsValid()) {
                mBackend->UpdateTexture(texture, cmd.mData, cmd.mPitch);
            }
            break;
        }
        case CommandType::UpdateTextureRegion: {
            const CmdUpdateTextureRegion& cmd = *static_cast<const CmdUpdateTextureRegion*>(payload);
            const Texture texture {Find(mTextures, cmd.mId)};
            if (texture.IsValid()) {
                mBackend->UpdateTextureRegion(texture, cmd.mX, cmd.mY, cmd.mWidth, cmd.mHeight, cmd.mData, cmd.mPitch);
            }
            break;
        }
        case CommandType::WriteTexture: {
            const CmdWriteTexture& cmd = *static_cast<const CmdWriteTexture*>(payload);
            const Texture texture {Find(mTextures, cmd.mId)};
            MappedData mapped;
            if (texture.IsValid() && mBackend->MapTexture(texture, &mapped)) {
                const uint32 rowBytes = cmd.mPitch < mapped.mPitch ? cmd.mPitch : mapped.mPitch;
                for (uint32 y = 0; y < cmd.mHeight; ++y) {
                    memcpy(static_cast<uint8*>(mapped.mData) + static_cast<size_t>(y) * mapped.mPitch, cmd.mData + static_cast<size_t>(y) * cmd.mPitch, rowBytes);
                }
                mBackend->UnmapTexture(texture);
            }
            break;
        }
        case CommandType::GenerateMips:
            mBackend->GenerateMips(Texture {Find(mTextures, static_cast<const CmdGenerateMips*>(payload)->mId)});
            break;
        case CommandType::CopyTexture: {
            const CmdCopyTexture& cmd = *static_cast<const CmdCopyTexture*>(payload);
            mBackend->CopyTexture(Texture {Find(mTextures, cmd.mDst)}, Texture {Find(mTextures, cmd.mSrc)});
            break;
        }
        case CommandType::BeginPass: {
            const CmdBeginPass& cmd = *static_cast<const CmdBeginPass*>(payload);
            const RenderTarget target {Find(mTargets, cmd.mTarget)};
            mPassSkipped = !target.IsValid();
            if (!mPassSkipped) {
                mBackend->BeginPass(target, cmd.mActions);
            }
            break;
        }
        case CommandType::EndPass:
            if (!mPassSkipped) {
                mBackend->EndPass();
            }
            mPassSkipped = false;
            break;
        case CommandType::SetPassStore: {
            const CmdSetPassStore& cmd = *static_cast<const CmdSetPassStore*>(payload);
            if (!mPassSkipped) {
                mBackend->SetPassStore(cmd.mColor, cmd.mDepth);
            }
            break;
        }
        case CommandType::ClearColor:
            if (!mPassSkipped) {
                mBackend->ClearColor(static_cast<const CmdClearColor*>(payload)->mRgba);
            }
            break;
        case CommandType::ClearColorTarget:
            if (!mPassSkipped) {
                const CmdClearColorTarget& cmd = *static_cast<const CmdClearColorTarget*>(payload);
                mBackend->ClearColorTarget(cmd.mIndex, cmd.mRgba);
            }
            break;
        case CommandType::ClearDepth:
            if (!mPassSkipped) {
                mBackend->ClearDepth(static_cast<const CmdClearDepth*>(payload)->mZ);
            }
            break;
        case CommandType::SetViewport:
            if (!mPassSkipped) {
                mBackend->SetViewport(static_cast<const CmdSetViewport*>(payload)->mViewport);
            }
            break;
        case CommandType::SetPipeline: {
            const uint32 id = static_cast<const CmdSetPipeline*>(payload)->mId;
            const Pipeline pipeline {Find(mPipelines, id)};
            mPipelineMissing = id != 0 && !pipeline.IsValid();
            mBackend->SetPipeline(pipeline);
            break;
        }
        case CommandType::SetVertexBuffer: {
            const CmdSetVertexBuffer& cmd = *static_cast<const CmdSetVertexBuffer*>(payload);
            mBackend->SetVertexBuffer(Buffer {Find(mBuffers, cmd.mId)}, cmd.mStride);
            break;
        }
        case CommandType::SetIndexBuffer: {
            const CmdSetIndexBuffer& cmd = *static_cast<const CmdSetIndexBuffer*>(payload);
            mBackend->SetIndexBuffer(Buffer {Find(mBuffers, cmd.mId)}, cmd.mFormat);
            break;
        }
        case CommandType::SetConstantBuffer: {
            const CmdSetConstantBuffer& cmd = *static_cast<const CmdSetConstantBuffer*>(payload);
            mBackend->SetConstantBuffer(cmd.mStages, cmd.mSlot, Buffer {Find(mBuffers, cmd.mId)}, cmd.mOffset, cmd.mSize);
            break;
        }
        case CommandType::SetTextures: {
            const CmdSetTextures& cmd = *static_cast<const CmdSetTextures*>(payload);
            const uint32* const ids   = Ids(payload, sizeof(CmdSetTextures));
            Texture textures[kMaxBindings];
            mTextureMissing = false;
            for (uint32 done = 0; done < cmd.mCount; done += kMaxBindings) {
                const uint32 count = cmd.mCount - done < kMaxBindings ? cmd.mCount - done : kMaxBindings;
                for (uint32 i = 0; i < count; ++i) {
                    textures[i]     = Texture {Find(mTextures, ids[done + i])};
                    mTextureMissing = mTextureMissing || (ids[done + i] != 0 && !textures[i].IsValid());
                }
                mBackend->SetTextures(cmd.mFirst + done, count, textures);
            }
            break;
        }
        case CommandType::SetSamplers: {
            const CmdSetSamplers& cmd = *static_cast<const CmdSetSamplers*>(payload);
            const uint32* const ids   = Ids(payload, sizeof(CmdSetSamplers));
            Sampler samplers[kMaxBindings];
            for (uint32 done = 0; done < cmd.mCount; done += kMaxBindings) {
                const uint32 count = cmd.mCount - done < kMaxBindings ? cmd.mCount - done : kMaxBindings;
                for (uint32 i = 0; i < count; ++i) {
                    samplers[i] = Sampler {Find(mSamplers, ids[done + i])};
                }
                mBackend->SetSamplers(cmd.mFirst + done, count, samplers);
            }
            break;
        }
        case CommandType::Draw:
            if (!mPassSkipped && !mPipelineMissing && !mTextureMissing) {
                const CmdDraw& cmd = *static_cast<const CmdDraw*>(payload);
                mBackend->Draw(cmd.mVertexCount, cmd.mFirstVertex);
            }
            break;
        case CommandType::DrawIndexed:
            if (!mPassSkipped && !mPipelineMissing && !mTextureMissing) {
                const CmdDrawIndexed& cmd = *static_cast<const CmdDrawIndexed*>(payload);
                mBackend->DrawIndexed(cmd.mIndexCount, cmd.mFirstIndex, cmd.mBaseVertex, cmd.mVertexCount);
            }
            break;
        case CommandType::Present: {
            // Вывод кадра - ожидание, а не проигрывание
            if (mPlayStart != 0) {
                gBackendCounters.mReplayTicks += platform::PerfCounter() - mPlayStart;
            }
            mBackend->Present(static_cast<const CmdPresent*>(payload)->mVsync);
            if (mPlayStart != 0) {
                mPlayStart = platform::PerfCounter();
            }
            if (mLog) {
                LogFrameEnd();
            }
            break;
        }
        case CommandType::InvalidateState:
            mBackend->InvalidateState();
            break;
        case CommandType::RunNative: {
            const CmdRunNative& cmd = *static_cast<const CmdRunNative*>(payload);
            cmd.mCallback(cmd.mContext);
            break;
        }
    }
}

// Строка на команду, в номерах обёртки: журналы двух запусков сравниваются построчно
void CommandPlayer::LogCommand(CommandType type, const void* payload) {
    FILE* const log = mLog;
    switch (type) {
        case CommandType::CreateBuffer: {
            const CmdCreateBuffer& cmd = *static_cast<const CmdCreateBuffer*>(payload);
            fprintf(log, "CreateBuffer %u size %u bind %u usage %u data %016llx\n", cmd.mId, cmd.mDesc.mSize, static_cast<uint32>(cmd.mDesc.mBind), static_cast<uint32>(cmd.mDesc.mUsage), Hash64(cmd.mData, cmd.mDesc.mSize));
            break;
        }
        case CommandType::CreateTexture: {
            const CmdCreateTexture& cmd = *static_cast<const CmdCreateTexture*>(payload);
            fprintf(log, "CreateTexture %u %ux%u mips %u format %u flags %x type %u layers %u\n", cmd.mId, cmd.mDesc.mWidth, cmd.mDesc.mHeight, cmd.mDesc.mMipLevels, static_cast<uint32>(cmd.mDesc.mFormat), cmd.mDesc.mFlags, static_cast<uint32>(cmd.mDesc.mType), cmd.mDesc.mLayers);
            break;
        }
        case CommandType::CreateSampler:
            fprintf(log, "CreateSampler %u\n", static_cast<const CmdCreateSampler*>(payload)->mId);
            break;
        case CommandType::CreateSceneProgram: {
            const CmdCreateSceneProgram& cmd = *static_cast<const CmdCreateSceneProgram*>(payload);
            fprintf(log, "CreateSceneProgram %u %x %x %x %x %x\n", cmd.mId, cmd.mKey.mStages[0], cmd.mKey.mStages[1], cmd.mKey.mStages[2], cmd.mKey.mStages[3], cmd.mKey.mFlags);
            break;
        }
        case CommandType::CreatePipeline: {
            const CmdCreatePipeline& cmd = *static_cast<const CmdCreatePipeline*>(payload);
            fprintf(log, "CreatePipeline %u program %u topology %u\n", cmd.mId, cmd.mDesc.mProgram.mId, static_cast<uint32>(cmd.mDesc.mTopology));
            break;
        }
        case CommandType::CreateRenderTarget: {
            const CmdCreateRenderTarget& cmd = *static_cast<const CmdCreateRenderTarget*>(payload);
            fprintf(log, "CreateRenderTarget %u color", cmd.mId);
            for (const TargetAttachment& color : cmd.mDesc.mColor) {
                fprintf(log, " %u:%u:%u", color.mTexture.mId, color.mLayer, color.mLevel);
            }
            fprintf(log, " depth %u:%u:%u\n", cmd.mDesc.mDepth.mTexture.mId, cmd.mDesc.mDepth.mLayer, cmd.mDesc.mDepth.mLevel);
            break;
        }
        case CommandType::CreateSrgbView: {
            const CmdCreateSrgbView& cmd = *static_cast<const CmdCreateSrgbView*>(payload);
            fprintf(log, "CreateSrgbView %u <- %u\n", cmd.mId, cmd.mSource);
            break;
        }
        case CommandType::DestroyBuffer:
            fprintf(log, "DestroyBuffer %u\n", static_cast<const CmdDestroyBuffer*>(payload)->mId);
            break;
        case CommandType::DestroyTexture:
            fprintf(log, "DestroyTexture %u\n", static_cast<const CmdDestroyTexture*>(payload)->mId);
            break;
        case CommandType::DestroyRenderTarget:
            fprintf(log, "DestroyRenderTarget %u\n", static_cast<const CmdDestroyRenderTarget*>(payload)->mId);
            break;
        case CommandType::WriteBuffer: {
            const CmdWriteBuffer& cmd = *static_cast<const CmdWriteBuffer*>(payload);
            fprintf(log, "WriteBuffer %u at %u size %u mode %u data %016llx\n", cmd.mId, cmd.mOffset, cmd.mSize, static_cast<uint32>(cmd.mMode), HashPieces(cmd.mPieces));
            break;
        }
        case CommandType::SetRingOffset: {
            const CmdSetRingOffset& cmd = *static_cast<const CmdSetRingOffset*>(payload);
            fprintf(log, "SetRingOffset %u %u\n", cmd.mId, cmd.mOffset);
            break;
        }
        case CommandType::UpdateTexture: {
            const CmdUpdateTexture& cmd = *static_cast<const CmdUpdateTexture*>(payload);
            fprintf(log, "UpdateTexture %u pitch %u data %016llx\n", cmd.mId, cmd.mPitch, Hash64(cmd.mData, static_cast<size_t>(cmd.mPitch) * cmd.mHeight));
            break;
        }
        case CommandType::UpdateTextureRegion: {
            const CmdUpdateTextureRegion& cmd = *static_cast<const CmdUpdateTextureRegion*>(payload);
            fprintf(log, "UpdateTextureRegion %u %u %u %ux%u data %016llx\n", cmd.mId, cmd.mX, cmd.mY, cmd.mWidth, cmd.mHeight, Hash64(cmd.mData, static_cast<size_t>(cmd.mPitch) * cmd.mHeight));
            break;
        }
        case CommandType::WriteTexture: {
            const CmdWriteTexture& cmd = *static_cast<const CmdWriteTexture*>(payload);
            fprintf(log, "WriteTexture %u pitch %u data %016llx\n", cmd.mId, cmd.mPitch, Hash64(cmd.mData, static_cast<size_t>(cmd.mPitch) * cmd.mHeight));
            break;
        }
        case CommandType::GenerateMips:
            fprintf(log, "GenerateMips %u\n", static_cast<const CmdGenerateMips*>(payload)->mId);
            break;
        case CommandType::CopyTexture: {
            const CmdCopyTexture& cmd = *static_cast<const CmdCopyTexture*>(payload);
            fprintf(log, "CopyTexture %u <- %u\n", cmd.mDst, cmd.mSrc);
            break;
        }
        case CommandType::BeginPass: {
            const CmdBeginPass& cmd = *static_cast<const CmdBeginPass*>(payload);
            fprintf(log, "BeginPass %u load %u %u store %u %u\n", cmd.mTarget, static_cast<uint32>(cmd.mActions.mColorLoad), static_cast<uint32>(cmd.mActions.mDepthLoad), static_cast<uint32>(cmd.mActions.mColorStore), static_cast<uint32>(cmd.mActions.mDepthStore));
            break;
        }
        case CommandType::EndPass:
            fprintf(log, "EndPass\n");
            break;
        case CommandType::SetPassStore: {
            const CmdSetPassStore& cmd = *static_cast<const CmdSetPassStore*>(payload);
            fprintf(log, "SetPassStore %u %u\n", static_cast<uint32>(cmd.mColor), static_cast<uint32>(cmd.mDepth));
            break;
        }
        case CommandType::ClearColor: {
            const float* const rgba = static_cast<const CmdClearColor*>(payload)->mRgba;
            fprintf(log, "ClearColor %g %g %g %g\n", rgba[0], rgba[1], rgba[2], rgba[3]);
            break;
        }
        case CommandType::ClearColorTarget: {
            const CmdClearColorTarget& cmd = *static_cast<const CmdClearColorTarget*>(payload);
            fprintf(log, "ClearColorTarget %u %g %g %g %g\n", cmd.mIndex, cmd.mRgba[0], cmd.mRgba[1], cmd.mRgba[2], cmd.mRgba[3]);
            break;
        }
        case CommandType::ClearDepth:
            fprintf(log, "ClearDepth %g\n", static_cast<const CmdClearDepth*>(payload)->mZ);
            break;
        case CommandType::SetViewport: {
            const Viewport& viewport = static_cast<const CmdSetViewport*>(payload)->mViewport;
            fprintf(log, "SetViewport %g %g %g %g %g %g\n", viewport.mX, viewport.mY, viewport.mWidth, viewport.mHeight, viewport.mMinDepth, viewport.mMaxDepth);
            break;
        }
        case CommandType::SetPipeline:
            fprintf(log, "SetPipeline %u\n", static_cast<const CmdSetPipeline*>(payload)->mId);
            break;
        case CommandType::SetVertexBuffer: {
            const CmdSetVertexBuffer& cmd = *static_cast<const CmdSetVertexBuffer*>(payload);
            fprintf(log, "SetVertexBuffer %u stride %u\n", cmd.mId, cmd.mStride);
            break;
        }
        case CommandType::SetIndexBuffer: {
            const CmdSetIndexBuffer& cmd = *static_cast<const CmdSetIndexBuffer*>(payload);
            fprintf(log, "SetIndexBuffer %u%s\n", cmd.mId, cmd.mFormat == IndexFormat::Uint32 ? " uint32" : "");
            break;
        }
        case CommandType::SetConstantBuffer: {
            const CmdSetConstantBuffer& cmd = *static_cast<const CmdSetConstantBuffer*>(payload);
            fprintf(log, "SetConstantBuffer stages %u slot %u %u +%u %u\n", cmd.mStages, cmd.mSlot, cmd.mId, cmd.mOffset, cmd.mSize);
            break;
        }
        case CommandType::SetTextures:
        case CommandType::SetSamplers: {
            const CmdSetTextures& cmd = *static_cast<const CmdSetTextures*>(payload);
            const uint32* const ids   = Ids(payload, sizeof(CmdSetTextures));
            fprintf(log, "%s %u:", type == CommandType::SetTextures ? "SetTextures" : "SetSamplers", cmd.mFirst);
            for (uint32 i = 0; i < cmd.mCount; ++i) {
                fprintf(log, " %u", ids[i]);
            }
            fprintf(log, "\n");
            break;
        }
        case CommandType::Draw: {
            const CmdDraw& cmd = *static_cast<const CmdDraw*>(payload);
            fprintf(log, "Draw %u from %u\n", cmd.mVertexCount, cmd.mFirstVertex);
            break;
        }
        case CommandType::DrawIndexed: {
            const CmdDrawIndexed& cmd = *static_cast<const CmdDrawIndexed*>(payload);
            fprintf(log, "DrawIndexed %u from %u base %d vertices %u\n", cmd.mIndexCount, cmd.mFirstIndex, cmd.mBaseVertex, cmd.mVertexCount);
            break;
        }
        case CommandType::Present:
            fprintf(log, "Present %u\n", static_cast<const CmdPresent*>(payload)->mVsync ? 1u : 0u);
            break;
        case CommandType::InvalidateState:
            fprintf(log, "InvalidateState\n");
            break;
        case CommandType::RunNative:
            fprintf(log, "RunNative\n");
            break;
    }
}

} // namespace rhi
