#include "graphics/rhi/ThreadedDevice.h"

#include "core/Log.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/rhi/RenderCommands.h"
#include "platform/Window.h"

#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <new>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace rhi {

namespace {

// Порог памяти записи, после которого накопленное проигрывается посреди кадра:
// загрузка уровня заливает сотни текстур без вывода кадра
constexpr size_t kFlushUploadBytes  = 32 * 1024 * 1024;
constexpr size_t kFlushCommandBytes = 16 * 1024 * 1024;
// Участок, с которым поток рендера начинает работу посреди записи кадра
constexpr size_t kSendBytes = 32 * 1024;

const char kCommandLogFile[] = "render_commands.log";

// Пересечение участков кольца длиной storage
[[maybe_unused]] bool RingOverlaps(uint32 aBegin, uint32 aLength, uint32 bBegin, uint32 bLength, uint32 storage) {
    if (aLength == 0 || bLength == 0) {
        return false;
    }
    return (bBegin + storage - aBegin) % storage < aLength || (aBegin + storage - bBegin) % storage < bLength;
}

} // namespace

ThreadedDevice::ThreadedDevice(Device* backend, PersistentAccess* persistent, bool threaded)
    : mBackend(backend), mPersistent(persistent), mBackendType(backend->GetBackend()), mRecordThread(platform::CurrentThreadId()), mThreaded(threaded),
      mSendAt(SIZE_MAX) {
    mPlayer.SetBackend(backend, persistent);
    if (gCommandLogFrames != 0) {
#ifdef KING_TEST_HARNESS
        FILE* const log = fopen(harness::MapOutputFile(kCommandLogFile).c_str(), "w");
#else
        FILE* const log = fopen(kCommandLogFile, "w");
#endif
        if (log) {
            fprintf(log, "frame 0\n");
        }
        mPlayer.SetLog(log, gCommandLogFrames);
    }
}

ThreadedDevice::~ThreadedDevice() {
    if (mThread) {
        platform::SetAppLifecycleHandler(nullptr, nullptr);
        mThread->Stop();
    }
    if (FILE* const log = mPlayer.GetLog()) {
        fclose(log);
    }
    delete mBackend;
}

void ThreadedDevice::LogSync(const char* format, ...) {
    va_list args;
    va_start(args, format);
    mPlayer.LogSync(format, args);
    va_end(args);
}

bool ThreadedDevice::Init(const WindowHandles& window) {
    if (mReady) {
        return true;
    }
    const uint32 windowId = mTargets.Add(TargetInfo {true});
    bool ready            = false;
    auto init             = [&] {
        ready = mBackend->Init(window);
        if (ready) {
            mNative            = mBackend->GetNativeHandles();
            mConstantAlignment = mBackend->GetConstantAlignment();
            mSrgbViews         = mBackend->SupportsSrgbViews();
            mPlayer.BindTarget(windowId, mBackend->GetWindowTarget());
        }
    };
    if (mThreaded) {
        // Контекст создаётся в главном потоке (macOS иначе не умеет), команды
        // исполняет поток рендера
        init();
        if (ready) {
            mBackend->SetContextCurrent(false);
            mThread = std::make_unique<RenderThread>();
            mThread->Start(&mPlayer, mBackend);
            RunOnRenderThread([](void*) {}, nullptr);
            if (mThread->HasContext()) {
                mSendAt = kSendBytes;
                platform::SetAppLifecycleHandler(&ThreadedDevice::OnAppLifecycle, this);
                DebugLog("Render thread: started");
            } else {
                mThread->Stop();
                mThread.reset();
                ready = mBackend->SetContextCurrent(true);
                DebugLog("Render thread: the context is not current in the render thread, commands are played on the main thread");
            }
        }
    } else {
        RunSync(init);
    }
    LogSync("Init %u", ready ? 1u : 0u);
    if (!ready) {
        mTargets.Remove(windowId);
        return false;
    }
    mBackendType  = mBackend->GetBackend();
    mWindowTarget = RenderTarget {windowId};
    mReady        = true;
    return true;
}

// Поток рендера исполняет очередь и отпускает контекст; бэкенд закрывается в
// главном потоке, где контекст создавался
void ThreadedDevice::Shutdown() {
    if (mThread) {
        platform::SetAppLifecycleHandler(nullptr, nullptr);
        Flush();
        mThread->Stop();
        mThread.reset();
        mCommands[0].Reset();
        mCommands[1].Reset();
        mBufferDone[0] = 0;
        mBufferDone[1] = 0;
        mPresentDone   = 0;
        mSendAt        = SIZE_MAX;
        mBackend->Shutdown();
        mPlayer.Reset();
    } else {
        RunSync([&] {
            mBackend->Shutdown();
            mPlayer.Reset();
        });
    }
    LogSync("Shutdown");
    ResetTables();
    mReady = false;
}

void ThreadedDevice::ResetTables() {
    mBuffers         = {};
    mTextures        = {};
    mTargets         = {};
    mSamplerCount    = 0;
    mProgramCount    = 0;
    mPipelineCount   = 0;
    mOpenMaps        = 0;
    mWindowTarget    = {};
    mBackBufferReady = false;
    mScenePrograms.clear();
}

// --- запись ---

uint8* ThreadedDevice::AllocUpload(size_t size) {
    const CommandBuffer& buffer = mCommands[mRecording];
    if (mOpenMaps == 0 && (buffer.GetUploadBytes() + size > kFlushUploadBytes || buffer.GetCommandBytes() > kFlushCommandBytes)) {
        Flush();
    }
    return mCommands[mRecording].AllocUpload(size);
}

void ThreadedDevice::Flush() {
    CheckThread();
    CommandBuffer& buffer = mCommands[mRecording];
    if (buffer.IsEmpty()) {
        return;
    }
    assert(mOpenMaps == 0);
    gFrameCounters.mCommands += buffer.GetCommandCount();
    gFrameCounters.mCommandBytes += static_cast<uint32>(buffer.GetCommandBytes());
    gFrameCounters.mUploadBytes += static_cast<uint32>(buffer.GetUploadBytes());
    ++gFrameCounters.mFlushes;
    if (mThread) {
        SendCommands();
        mBufferDone[mRecording] = mThread->GetSubmitted();
        mRecording ^= 1;
        WaitForRender(mBufferDone[mRecording], "command buffer");
        mCommands[mRecording].Reset();
        mSendAt = kSendBytes;
        return;
    }
    const uint64 start = gFrameTiming && gFrameCounters.mDeviceDepth != 0 ? platform::PerfCounter() : 0;
    buffer.TakeUnsent([this](const uint8* begin, const uint8* end) { mPlayer.Play(begin, end); });
    buffer.Reset();
    mRecording ^= 1;
    ++mSendCount;
    if (start != 0) {
        AddDeviceReplay(platform::PerfCounter() - start);
    }
}

void ThreadedDevice::SendCommands() {
    CommandBuffer& buffer = mCommands[mRecording];
    buffer.TakeUnsent([this](const uint8* begin, const uint8* end) { mThread->SubmitCommands(begin, end); });
    ++mSendCount;
    mSendAt = buffer.GetCommandBytes() + kSendBytes;
}

// Поверхность окна в фоне уничтожается, и SDL ждёт, пока контекст отпустят; при
// возврате контекст привязывается к новой поверхности. Кадры в фоне не идут:
// поток игры стоит в опросе событий
void ThreadedDevice::OnAppLifecycle(void* context, bool background) {
    ThreadedDevice* const device = static_cast<ThreadedDevice*>(context);
    device->RunSync([device, background] { device->mBackend->SetContextCurrent(!background); });
    DebugLog(background ? "Render thread: context released" : "Render thread: context restored");
}

void ThreadedDevice::RunOnRenderThread(RenderThread::Work work, void* context) {
    AddThrottle(mThread->RunSync(work, context));
}

void ThreadedDevice::WaitForRender(uint64 number, const char* what) {
    AddThrottle(mThread->WaitFor(number, what));
}

void ThreadedDevice::AddThrottle(uint64 ticks) {
    if (ticks == 0) {
        return;
    }
    gFrameCounters.mThrottleTicks += ticks;
    if (gFrameCounters.mDeviceDepth != 0) {
        gFrameCounters.mDeviceThrottleTicks += ticks;
        AddDeviceReplay(ticks);
    }
}

// --- ресурсы ---

Buffer ThreadedDevice::CreateBuffer(const BufferDesc& desc, const void* initialData) {
    CheckThread();
    if (!mReady || desc.mSize == 0) {
        return {};
    }
    BufferInfo info;
    info.mSize      = desc.mSize;
    const uint32 id = mBuffers.Add(info);
    if (desc.mUsage == BufferUsage::Dynamic) {
        // Постоянное отображение и размер кольца известны только бэкенду
        Buffer created;
        PersistentMemory memory;
        bool persistent = false;
        RunSync([&] {
            created    = mBackend->CreateBuffer(desc, initialData);
            persistent = created.IsValid() && mPersistent && mPersistent->GetPersistentMemory(created, &memory);
            mPlayer.BindBuffer(id, created);
        });
        LogSync("CreateBuffer %u size %u bind %u persistent %u", created.IsValid() ? id : 0, desc.mSize, static_cast<uint32>(desc.mBind), persistent ? 1u : 0u);
        if (!created.IsValid()) {
            mBuffers.Remove(id);
            return {};
        }
        if (persistent) {
            BufferInfo* const entry = mBuffers.Get(id);
            entry->mPersistent      = memory.mData;
            entry->mConstantRing    = memory.mSlotSize != 0;
            entry->mRing.Init(memory.mStorageSize, memory.mSlotSize);
        }
        return Buffer {id};
    }
    uint8* copy = nullptr;
    if (initialData) {
        copy = AllocUpload(desc.mSize);
        memcpy(copy, initialData, desc.mSize);
    }
    CmdCreateBuffer* const cmd = Record<CmdCreateBuffer>();
    cmd->mId                   = id;
    cmd->mDesc                 = desc;
    cmd->mData                 = copy;
    return Buffer {id};
}

Texture ThreadedDevice::CreateTexture(const TextureDesc& desc) {
    CheckThread();
    if (!mReady || desc.mWidth == 0 || desc.mHeight == 0) {
        return {};
    }
    TextureInfo info;
    info.mWidth                 = desc.mWidth;
    info.mHeight                = desc.mHeight;
    info.mFlags                 = desc.mFlags;
    info.mFormat                = desc.mFormat;
    info.mType                  = desc.mType;
    const uint32 id             = mTextures.Add(info);
    CmdCreateTexture* const cmd = Record<CmdCreateTexture>();
    cmd->mId                    = id;
    cmd->mDesc                  = desc;
    return Texture {id};
}

Sampler ThreadedDevice::CreateSampler(const SamplerDesc& desc) {
    CheckThread();
    if (!mReady) {
        return {};
    }
    CmdCreateSampler* const cmd = Record<CmdCreateSampler>();
    cmd->mId                    = ++mSamplerCount;
    cmd->mDesc                  = desc;
    return Sampler {cmd->mId};
}

Program ThreadedDevice::CreateProgram(ProgramId programId) {
    if (!mReady) {
        return {};
    }
    const uint32 id = ++mProgramCount;
    Program created;
    RunSync([&] {
        created = mBackend->CreateProgram(programId);
        mPlayer.BindProgram(id, created);
    });
    LogSync("CreateProgram %u kind %u", created.IsValid() ? id : 0, static_cast<uint32>(programId));
    return created.IsValid() ? Program {id} : Program {};
}

// Игра просит программу на каждую смену состояния стадий: номер один на ключ
Program ThreadedDevice::CreateSceneProgram(const SceneShaderKey& key) {
    CheckThread();
    if (!mReady) {
        return {};
    }
    if (const auto found = mScenePrograms.find(key); found != mScenePrograms.end()) {
        return found->second;
    }
    CmdCreateSceneProgram* const cmd = Record<CmdCreateSceneProgram>();
    cmd->mId                         = ++mProgramCount;
    cmd->mKey                        = key;
    const Program program {cmd->mId};
    mScenePrograms.emplace(key, program);
    return program;
}

Pipeline ThreadedDevice::CreatePipeline(const PipelineDesc& desc) {
    CheckThread();
    if (!mReady) {
        return {};
    }
    CmdCreatePipeline* const cmd = Record<CmdCreatePipeline>();
    cmd->mId                     = ++mPipelineCount;
    cmd->mDesc                   = desc;
    return Pipeline {cmd->mId};
}

Texture ThreadedDevice::CreateSrgbView(Texture texture) {
    CheckThread();
    const TextureInfo* const source = mTextures.Get(texture.mId);
    // Хэндл выдаётся до работы бэкенда: условия его отказа проверяются здесь
    if (!mReady || !mSrgbViews || !source || !(source->mFlags & kTextureSrgbView) || source->mType != TextureType::Tex2D ||
        (source->mFormat != Format::BGRA8 && source->mFormat != Format::RGBA8)) {
        return {};
    }
    TextureInfo info             = *source;
    info.mFlags                  = kTextureSampled;
    info.mMapData                = nullptr;
    CmdCreateSrgbView* const cmd = Record<CmdCreateSrgbView>();
    cmd->mId                     = mTextures.Add(info);
    cmd->mSource                 = texture.mId;
    return Texture {cmd->mId};
}

void ThreadedDevice::DestroyBuffer(Buffer buffer) {
    CheckThread();
    if (!mBuffers.Get(buffer.mId)) {
        return;
    }
    mBuffers.Remove(buffer.mId);
    Record<CmdDestroyBuffer>()->mId = buffer.mId;
}

void ThreadedDevice::DestroyTexture(Texture texture) {
    CheckThread();
    if (!mTextures.Get(texture.mId)) {
        return;
    }
    mTextures.Remove(texture.mId);
    Record<CmdDestroyTexture>()->mId = texture.mId;
}

// --- запись и чтение ---

void* ThreadedDevice::MapBuffer(Buffer buffer, uint32 offset, uint32 size, MapMode mode) {
    BufferInfo* info = mBuffers.Get(buffer.mId);
    if (!info || offset >= info->mSize) {
        return nullptr;
    }
    if (size == 0 || size > info->mSize - offset) {
        size = info->mSize - offset;
    }
    if (info->mPersistent) {
        return ReservePersistent(buffer.mId, *info, offset, size);
    }
    assert(!info->mMapPiece);
    BufferPiece* const piece = new (AllocUpload(sizeof(BufferPiece) + size)) BufferPiece {nullptr, size};
    info->mMapPiece          = piece;
    info->mMapOffset         = offset;
    info->mMapMode           = mode;
    ++mOpenMaps;
    return piece->GetData();
}

void ThreadedDevice::UnmapBuffer(Buffer buffer) {
    BufferInfo* const info = mBuffers.Get(buffer.mId);
    if (!info || !info->mMapPiece) {
        return;
    }
    BufferPiece* const piece = info->mMapPiece;
    info->mMapPiece          = nullptr;
    --mOpenMaps;
    // Запись встык без Discard исполняется вместе с прошлой, на её месте в
    // потоке команд. Отрисовки между ними читают только уже записанное: по
    // договору NoOverwrite участок новой записи ещё никем не используется
    CmdWriteBuffer* const last = info->mWriteSend == mSendCount ? info->mWrite : nullptr;
    if (last && info->mMapMode == MapMode::NoOverwrite && info->mMapOffset == last->mOffset + last->mSize) {
        info->mWriteTail->mNext = piece;
        info->mWriteTail        = piece;
        last->mSize += piece->mSize;
        return;
    }
    CmdWriteBuffer* const cmd = Record<CmdWriteBuffer>();
    cmd->mId                  = buffer.mId;
    cmd->mOffset              = info->mMapOffset;
    cmd->mSize                = piece->mSize;
    cmd->mMode                = info->mMapMode;
    cmd->mPieces              = piece;
    info->mWrite              = cmd;
    info->mWriteTail          = piece;
    info->mWriteSend          = mSendCount;
}

// Порядок как у бэкенда: ожидание, сдвиг кольца, выбор куска констант
uint8* ThreadedDevice::ReservePersistent(uint32 id, BufferInfo& info, uint32 offset, uint32 size) {
    const PersistentRing::Reservation reservation = info.mRing.Reserve(offset, size);
    WaitForGpu(reservation.mWait);
    CheckRingWrite(info, reservation);
    info.mRing.Commit(reservation);
    if (info.mConstantRing) {
        CmdSetRingOffset* const cmd = Record<CmdSetRingOffset>();
        cmd->mId                    = id;
        cmd->mOffset                = reservation.mOffset;
    }
    return info.mPersistent + reservation.mOffset;
}

// Кадр перед прошлым закончен, когда бэкенд исполнил вывод прошлого кадра: его
// Present ждёт видеокарту на кадр назад. Ожидание прошлого кадра и всей работы
// касается и записанного, но ещё не отданного бэкенду
void ThreadedDevice::WaitForGpu(PersistentRing::Wait wait) {
    if (wait == PersistentRing::Wait::None) {
        return;
    }
    ++gFrameCounters.mRingWaits;
    if (wait == PersistentRing::Wait::FrameBeforePrevious) {
        if (mThread) {
            WaitForRender(mPresentDone, "frame before previous");
        }
    } else {
        RunSync([&] { mPersistent->WaitForGpu(wait); });
        LogSync("WaitForGpu %u", static_cast<uint32>(wait));
    }
    for (uint32 id = 1; id <= mBuffers.mItems.size(); ++id) {
        if (BufferInfo* const info = mBuffers.Get(id); info && info->mPersistent) {
            info->mRing.Release(wait);
        }
    }
    switch (wait) {
        case PersistentRing::Wait::None:
            break;
        case PersistentRing::Wait::FrameBeforePrevious:
            mDoneEpoch = std::max(mDoneEpoch, mFrameEpochs[1]);
            break;
        case PersistentRing::Wait::PreviousFrame:
            mDoneEpoch = std::max(mDoneEpoch, mFrameEpochs[0]);
            break;
        case PersistentRing::Wait::AllWork:
            mDoneEpoch = mEpoch++;
            break;
    }
}

// Проверка, независимая от учёта PersistentRing: запись не должна попасть в
// участок, который видеокарта ещё может читать
void ThreadedDevice::CheckRingWrite(BufferInfo& info, const PersistentRing::Reservation& reservation) {
#ifndef NDEBUG
    const uint32 storage = info.mRing.GetStorageSize();
    std::erase_if(info.mSegments, [this](const RingSegment& segment) { return segment.mEpoch <= mDoneEpoch; });
    for (const RingSegment& segment : info.mSegments) {
        if (RingOverlaps(segment.mBegin, segment.mLength, reservation.mOffset, reservation.mSize, storage)) {
            DebugLog("Render commands: ring write %u+%u overlaps unfinished epoch %llu at %u+%u", reservation.mOffset, reservation.mSize, static_cast<unsigned long long>(segment.mEpoch), segment.mBegin, segment.mLength);
            assert(!"ring write overlaps an unfinished frame");
        }
    }
    if (!info.mSegments.empty() && info.mSegments.back().mEpoch == mEpoch) {
        info.mSegments.back().mLength += reservation.mAdvance;
    } else {
        const uint32 end = reservation.mOffset + reservation.mSize;
        info.mSegments.push_back({mEpoch, (end + storage - reservation.mAdvance % storage) % storage, reservation.mAdvance});
    }
#else
    (void)info;
    (void)reservation;
#endif
}

void ThreadedDevice::UpdateTexture(Texture texture, const void* data, uint32 pitch) {
    CheckThread();
    const TextureInfo* info = mTextures.Get(texture.mId);
    if (!info || !data) {
        return;
    }
    const uint32 rowBytes = info->mWidth * FormatBytes(info->mFormat);
    const uint32 height   = info->mHeight;
    uint8* const copy     = AllocUpload(static_cast<size_t>(rowBytes) * height);
    if (pitch == rowBytes) {
        memcpy(copy, data, static_cast<size_t>(rowBytes) * height);
    } else {
        for (uint32 y = 0; y < height; ++y) {
            memcpy(copy + static_cast<size_t>(y) * rowBytes, static_cast<const uint8*>(data) + static_cast<size_t>(y) * pitch, rowBytes);
        }
    }
    CmdUpdateTexture* const cmd = Record<CmdUpdateTexture>();
    cmd->mId                    = texture.mId;
    cmd->mPitch                 = rowBytes;
    cmd->mHeight                = height;
    cmd->mData                  = copy;
}

bool ThreadedDevice::MapTexture(Texture texture, MappedData* mapped) {
    CheckThread();
    TextureInfo* info = mTextures.Get(texture.mId);
    if (!info || !(info->mFlags & kTextureStream)) {
        return false;
    }
    assert(!info->mMapData);
    const uint32 rowBytes = info->mWidth * FormatBytes(info->mFormat);
    uint8* const data     = AllocUpload(static_cast<size_t>(rowBytes) * info->mHeight);
    info->mMapData        = data;
    ++mOpenMaps;
    mapped->mData  = data;
    mapped->mPitch = rowBytes;
    return true;
}

void ThreadedDevice::UnmapTexture(Texture texture) {
    TextureInfo* const info = mTextures.Get(texture.mId);
    if (!info || !info->mMapData) {
        return;
    }
    CmdWriteTexture* const cmd = Record<CmdWriteTexture>();
    cmd->mId                   = texture.mId;
    cmd->mPitch                = info->mWidth * FormatBytes(info->mFormat);
    cmd->mHeight               = info->mHeight;
    cmd->mData                 = info->mMapData;
    info->mMapData             = nullptr;
    --mOpenMaps;
}

void ThreadedDevice::GenerateMips(Texture texture) {
    Record<CmdGenerateMips>()->mId = texture.mId;
}

void ThreadedDevice::UpdateTextureRegion(Texture texture, uint32 x, uint32 y, uint32 width, uint32 height, const void* data, uint32 pitch) {
    CheckThread();
    const TextureInfo* const info = mTextures.Get(texture.mId);
    if (!info || !data || width == 0 || height == 0) {
        return;
    }
    const uint32 rowBytes = width * FormatBytes(info->mFormat);
    uint8* const copy     = AllocUpload(static_cast<size_t>(rowBytes) * height);
    for (uint32 row = 0; row < height; ++row) {
        memcpy(copy + static_cast<size_t>(row) * rowBytes, static_cast<const uint8*>(data) + static_cast<size_t>(row) * pitch, rowBytes);
    }
    CmdUpdateTextureRegion* const cmd = Record<CmdUpdateTextureRegion>();
    cmd->mId                          = texture.mId;
    cmd->mX                           = x;
    cmd->mY                           = y;
    cmd->mWidth                       = width;
    cmd->mHeight                      = height;
    cmd->mPitch                       = rowBytes;
    cmd->mData                        = copy;
}

void ThreadedDevice::CopyTexture(Texture dst, Texture src) {
    CmdCopyTexture* const cmd = Record<CmdCopyTexture>();
    cmd->mDst                 = dst.mId;
    cmd->mSrc                 = src.mId;
}

bool ThreadedDevice::MapReadback(Texture texture, MappedData* mapped) {
    if (!mTextures.Get(texture.mId)) {
        return false;
    }
    bool mappedOk = false;
    RunSync([&] { mappedOk = mBackend->MapReadback(mPlayer.GetTexture(texture.mId), mapped); });
    LogSync("MapReadback %u %u", texture.mId, mappedOk ? 1u : 0u);
    return mappedOk;
}

void ThreadedDevice::UnmapReadback(Texture texture) {
    if (!mTextures.Get(texture.mId)) {
        return;
    }
    RunSync([&] { mBackend->UnmapReadback(mPlayer.GetTexture(texture.mId)); });
    LogSync("UnmapReadback %u", texture.mId);
}

// --- цели и проходы ---

RenderTarget ThreadedDevice::CreateRenderTarget(const RenderTargetDesc& desc) {
    CheckThread();
    if (!mReady || (!mTextures.Get(desc.mColor[0].mTexture.mId) && !mTextures.Get(desc.mDepth.mTexture.mId))) {
        return {};
    }
    CmdCreateRenderTarget* const cmd = Record<CmdCreateRenderTarget>();
    cmd->mId                         = mTargets.Add(TargetInfo {});
    cmd->mDesc                       = desc;
    return RenderTarget {cmd->mId};
}

void ThreadedDevice::DestroyRenderTarget(RenderTarget target) {
    CheckThread();
    const TargetInfo* const info = mTargets.Get(target.mId);
    if (!info || info->mWindow) {
        return;
    }
    mTargets.Remove(target.mId);
    Record<CmdDestroyRenderTarget>()->mId = target.mId;
}

// Размер окна запрашивается каждый кадр; бэкенд зовётся только при смене
bool ThreadedDevice::ResizeBackBuffer(uint32 width, uint32 height) {
    if (mBackBufferReady && width == mBackBufferWidth && height == mBackBufferHeight) {
        return true;
    }
    bool resized = false;
    RunSync([&] { resized = mBackend->ResizeBackBuffer(width, height); });
    LogSync("ResizeBackBuffer %ux%u %u", width, height, resized ? 1u : 0u);
    mBackBufferReady  = resized;
    mBackBufferWidth  = width;
    mBackBufferHeight = height;
    return resized;
}

void ThreadedDevice::BeginPass(RenderTarget target, const PassActions& actions) {
    CmdBeginPass* const cmd = Record<CmdBeginPass>();
    cmd->mTarget            = target.mId;
    cmd->mActions           = actions;
}

void ThreadedDevice::EndPass() {
    Record<CmdEndPass>();
}

void ThreadedDevice::SetPassStore(StoreAction colorStore, StoreAction depthStore) {
    CmdSetPassStore* const cmd = Record<CmdSetPassStore>();
    cmd->mColor                = colorStore;
    cmd->mDepth                = depthStore;
}

void ThreadedDevice::ClearColor(const float* rgba) {
    memcpy(Record<CmdClearColor>()->mRgba, rgba, sizeof(float) * 4);
}

void ThreadedDevice::ClearColorTarget(uint32 index, const float* rgba) {
    CmdClearColorTarget* const cmd = Record<CmdClearColorTarget>();
    cmd->mIndex                    = index;
    memcpy(cmd->mRgba, rgba, sizeof(float) * 4);
}

void ThreadedDevice::ClearDepth(float z) {
    Record<CmdClearDepth>()->mZ = z;
}

void ThreadedDevice::SetViewport(const Viewport& viewport) {
    Record<CmdSetViewport>()->mViewport = viewport;
}

// --- отрисовка ---

void ThreadedDevice::SetPipeline(Pipeline pipeline) {
    Record<CmdSetPipeline>()->mId = pipeline.mId;
}

void ThreadedDevice::SetVertexBuffer(Buffer buffer, uint32 stride) {
    CmdSetVertexBuffer* const cmd = Record<CmdSetVertexBuffer>();
    cmd->mId                      = buffer.mId;
    cmd->mStride                  = stride;
}

void ThreadedDevice::SetIndexBuffer(Buffer buffer) {
    Record<CmdSetIndexBuffer>()->mId = buffer.mId;
}

void ThreadedDevice::SetConstantBuffer(uint32 stages, uint32 slot, Buffer buffer, uint32 offset, uint32 size) {
    CmdSetConstantBuffer* const cmd = Record<CmdSetConstantBuffer>();
    cmd->mStages                    = stages;
    cmd->mSlot                      = slot;
    cmd->mId                        = buffer.mId;
    cmd->mOffset                    = offset;
    cmd->mSize                      = size;
}

void ThreadedDevice::SetTextures(uint32 first, uint32 count, const Texture* textures) {
    CmdSetTextures* const cmd = Record<CmdSetTextures>(count * sizeof(uint32));
    cmd->mFirst               = first;
    cmd->mCount               = count;
    uint32* const ids         = reinterpret_cast<uint32*>(cmd + 1);
    for (uint32 i = 0; i < count; ++i) {
        ids[i] = textures[i].mId;
    }
}

void ThreadedDevice::SetSamplers(uint32 first, uint32 count, const Sampler* samplers) {
    CmdSetSamplers* const cmd = Record<CmdSetSamplers>(count * sizeof(uint32));
    cmd->mFirst               = first;
    cmd->mCount               = count;
    uint32* const ids         = reinterpret_cast<uint32*>(cmd + 1);
    for (uint32 i = 0; i < count; ++i) {
        ids[i] = samplers[i].mId;
    }
}

void ThreadedDevice::Draw(uint32 vertexCount, uint32 firstVertex) {
    CmdDraw* const cmd = Record<CmdDraw>();
    cmd->mVertexCount  = vertexCount;
    cmd->mFirstVertex  = firstVertex;
}

void ThreadedDevice::DrawIndexed(uint32 indexCount, uint32 firstIndex, int32 baseVertex, uint32 vertexCount) {
    CmdDrawIndexed* const cmd = Record<CmdDrawIndexed>();
    cmd->mIndexCount          = indexCount;
    cmd->mFirstIndex          = firstIndex;
    cmd->mBaseVertex          = baseVertex;
    cmd->mVertexCount         = vertexCount;
}

// Граница кадра: всё записанное уходит бэкенду. С потоком рендера Flush ждёт,
// пока поток закончит прошлый кадр, вместе с его Present, который у GL
// дожидается видеокарты на кадр назад: кадр перед прошлым закончен
void ThreadedDevice::Present(bool vsync) {
    CheckThread();
    Record<CmdPresent>()->mVsync = vsync;
    Flush();
    mPresentDone = mBufferDone[mRecording ^ 1];
    for (uint32 id = 1; id <= mBuffers.mItems.size(); ++id) {
        if (BufferInfo* const info = mBuffers.Get(id); info && info->mPersistent) {
            info->mRing.EndFrame();
        }
    }
    mDoneEpoch      = std::max(mDoneEpoch, mFrameEpochs[1]);
    mFrameEpochs[1] = mFrameEpochs[0];
    mFrameEpochs[0] = mEpoch++;
}

void ThreadedDevice::InvalidateState() {
    Record<CmdInvalidateState>();
}

void ThreadedDevice::RunNative(NativeCallback callback, void* context, bool wait) {
    if (wait) {
        RunSync([&] { callback(context); });
        LogSync("RunNative");
        return;
    }
    CmdRunNative* const cmd = Record<CmdRunNative>();
    cmd->mCallback          = callback;
    cmd->mContext           = context;
}

} // namespace rhi
