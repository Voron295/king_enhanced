#pragma once
#include "graphics/rhi/CommandBuffer.h"
#include "graphics/rhi/CommandPlayer.h"
#include "graphics/rhi/Device.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/rhi/HandleTable.h"
#include "graphics/rhi/PersistentAccess.h"
#include "graphics/rhi/PersistentRing.h"
#include "graphics/rhi/RenderThread.h"

#include <cstdio>
#include <memory>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace rhi {

// Устройство, которое записывает вызовы в буфер команд и отдаёт их бэкенду. Без
// потока рендера накопленное проигрывается на выводе кадра, при переполнении
// памяти записи и перед синхронным вызовом. С потоком рендера готовые участки
// уходят ему по мере записи, а запись следующего кадра ждёт, пока поток закончит
// прошлый. Хэндлы выдаёт само, бэкенду их переводит CommandPlayer. Синхронно, с
// исполнением накопленного, идут вызовы, результат которых нужен сразу: Init,
// CreateProgram, MapReadback, создание Dynamic-буферов, смена размера заднего
// буфера. Запись в постоянно отображённые буферы бэкенда идёт прямо в их память,
// учёт колец - здесь
class ThreadedDevice final : public Device {
public:
    // Владеет backend; persistent - его доступ к кольцам либо nullptr; threaded -
    // команды исполняет отдельный поток
    ThreadedDevice(Device* backend, PersistentAccess* persistent, bool threaded);
    ~ThreadedDevice() override;

    bool Init(const WindowHandles& window) override;
    void Shutdown() override;
    Backend GetBackend() const override { return mBackendType; }
    NativeHandles GetNativeHandles() const override { return mNative; }
    bool HasPersistentBuffers() const override { return mPersistent && mBackend->HasPersistentBuffers(); }
    uint32 GetConstantAlignment() const override { return mConstantAlignment; }
    bool SupportsSrgbViews() const override { return mSrgbViews; }

    Buffer CreateBuffer(const BufferDesc& desc, const void* initialData) override;
    Texture CreateTexture(const TextureDesc& desc) override;
    Sampler CreateSampler(const SamplerDesc& desc) override;
    Program CreateProgram(ProgramId id) override;
    Program CreateSceneProgram(const SceneShaderKey& key) override;
    Pipeline CreatePipeline(const PipelineDesc& desc) override;
    Texture CreateSrgbView(Texture texture) override;
    void DestroyBuffer(Buffer buffer) override;
    void DestroyTexture(Texture texture) override;

    void* MapBuffer(Buffer buffer, uint32 offset, uint32 size, MapMode mode) override;
    void UnmapBuffer(Buffer buffer) override;
    void UpdateTexture(Texture texture, const void* data, uint32 pitch) override;
    void UpdateTextureRegion(Texture texture, uint32 x, uint32 y, uint32 width, uint32 height, const void* data, uint32 pitch) override;
    bool MapTexture(Texture texture, MappedData* mapped) override;
    void UnmapTexture(Texture texture) override;
    void GenerateMips(Texture texture) override;
    void CopyTexture(Texture dst, Texture src) override;
    bool MapReadback(Texture texture, MappedData* mapped) override;
    void UnmapReadback(Texture texture) override;

    RenderTarget CreateRenderTarget(const RenderTargetDesc& desc) override;
    void DestroyRenderTarget(RenderTarget target) override;
    RenderTarget GetWindowTarget() const override { return mWindowTarget; }
    bool ResizeBackBuffer(uint32 width, uint32 height) override;
    void BeginPass(RenderTarget target, const PassActions& actions) override;
    void EndPass() override;
    void SetPassStore(StoreAction colorStore, StoreAction depthStore) override;
    void ClearColor(const float* rgba) override;
    void ClearColorTarget(uint32 index, const float* rgba) override;
    void ClearDepth(float z) override;
    void SetViewport(const Viewport& viewport) override;

    void SetPipeline(Pipeline pipeline) override;
    void SetVertexBuffer(Buffer buffer, uint32 stride) override;
    void SetIndexBuffer(Buffer buffer) override;
    void SetConstantBuffer(uint32 stages, uint32 slot, Buffer buffer, uint32 offset, uint32 size) override;
    void SetTextures(uint32 first, uint32 count, const Texture* textures) override;
    void SetSamplers(uint32 first, uint32 count, const Sampler* samplers) override;
    void Draw(uint32 vertexCount, uint32 firstVertex) override;
    void DrawIndexed(uint32 indexCount, uint32 firstIndex, int32 baseVertex, uint32 vertexCount) override;

    void Present(bool vsync) override;
    void InvalidateState() override;
    void RunNative(NativeCallback callback, void* context, bool wait) override;

private:
    // Участок кольца, пройденный записью за одну эпоху: эпоха - кадр либо его
    // часть после ожидания всей работы видеокарты
    struct RingSegment {
        uint64 mEpoch {};
        uint32 mBegin {};
        uint32 mLength {};
    };

    struct BufferInfo {
        uint32 mSize {};
        // Постоянно отображённая память бэкенда; nullptr - запись через команду
        uint8* mPersistent {};
        PersistentRing mRing;
        bool mConstantRing {};
        std::vector<RingSegment> mSegments;
        // Открытая запись MapBuffer
        BufferPiece* mMapPiece {};
        uint32 mMapOffset {};
        MapMode mMapMode {};
        // Последняя команда записи и её последний кусок: следующая запись встык
        // дописывается в неё, пока команду не отдали на исполнение (номер mWriteSend)
        CmdWriteBuffer* mWrite {};
        BufferPiece* mWriteTail {};
        uint32 mWriteSend {};
    };

    struct TextureInfo {
        uint32 mWidth {};
        uint32 mHeight {};
        uint32 mFlags {};
        Format mFormat {};
        TextureType mType {};
        // Открытая запись MapTexture
        uint8* mMapData {};
    };

    struct TargetInfo {
        bool mWindow {};
    };

    // Записанное до новой команды целиком заполнено и может уходить потоку рендера
    template <typename T>
    T* Record(uint32 extraBytes = 0) {
        CommandBuffer& buffer = mCommands[mRecording];
        if (buffer.GetCommandBytes() >= mSendAt) {
            SendCommands();
        }
        return buffer.Push<T>(extraBytes);
    }
    // Память загрузок кадра; при переполнении накопленное сначала отдаётся бэкенду
    uint8* AllocUpload(size_t size);
    // Отдать накопленное бэкенду и перейти к другому буферу команд
    void Flush();
    // Отдать потоку рендера записанное, но ещё не отданное
    void SendCommands();
    // Исполнить накопленное и work на стороне бэкенда; её время - время бэкенда, а
    // не записи
    template <typename F>
    void RunSync(F&& work) {
        if (mThread && mThread->IsCurrentThread()) {
            mThread->ReportReentry("ThreadedDevice::RunSync");
            work();
            return;
        }
        if (mThread) {
            CheckThread();
            SendCommands();
            RunOnRenderThread([](void* context) { (*static_cast<std::remove_reference_t<F>*>(context))(); }, &work);
            return;
        }
        Flush();
        const uint64 start = gFrameTiming ? platform::PerfCounter() : 0;
        work();
        if (start != 0) {
            const uint64 elapsed = platform::PerfCounter() - start;
            gBackendCounters.mReplayTicks += elapsed;
            AddDeviceReplay(elapsed);
        }
    }
    static void OnAppLifecycle(void* context, bool background);
    void RunOnRenderThread(RenderThread::Work work, void* context);
    void WaitForRender(uint64 number, const char* what);
    void AddThrottle(uint64 ticks);
    // Проигрывание и ожидание потока рендера внутри вызова устройства
    // вычитаются из времени записи
    static void AddDeviceReplay(uint64 ticks) {
        if (gFrameCounters.mDeviceDepth != 0) {
            gFrameCounters.mDeviceReplayTicks += ticks;
        }
    }
    // Запись не потокобезопасна: все вызовы - из потока, создавшего устройство.
    // Проверяются редкие вызовы и граница кадра, частые (привязки, отрисовки) - нет
    void CheckThread() const { assert(platform::CurrentThreadId() == mRecordThread); }
    uint8* ReservePersistent(uint32 id, BufferInfo& info, uint32 offset, uint32 size);
    void WaitForGpu(PersistentRing::Wait wait);
    void CheckRingWrite(BufferInfo& info, const PersistentRing::Reservation& reservation);
    // Строка синхронного вызова в журнал команд
    void LogSync(const char* format, ...);
    void ResetTables();

    Device* mBackend {};
    PersistentAccess* mPersistent {};
    Backend mBackendType {};
    uint32 mRecordThread {};
    NativeHandles mNative;
    uint32 mConstantAlignment {256};
    bool mSrgbViews {};
    bool mReady {};
    bool mThreaded {};
    // Исполняет mPlayer; без потока рендера (thread=2) mPlayer зовётся здесь же
    std::unique_ptr<RenderThread> mThread;
    CommandPlayer mPlayer;

    // Пока один буфер исполняется, в другой идёт запись
    CommandBuffer mCommands[2];
    uint32 mRecording {};
    // Номер работы потока рендера, с исполнением которой буфер свободен
    uint64 mBufferDone[2] {};
    // Номер работы с выводом прошлого кадра
    uint64 mPresentDone {};
    // Объём записи, после которого готовое уходит потоку рендера
    size_t mSendAt {};
    // Отдачи бэкенду: участками потоку рендера или проигрыванием
    uint32 mSendCount {};
    // Открытые MapBuffer и MapTexture: их память загрузок нельзя отпускать
    uint32 mOpenMaps {};

    HandleTable<BufferInfo> mBuffers;
    HandleTable<TextureInfo> mTextures;
    HandleTable<TargetInfo> mTargets;
    uint32 mSamplerCount {};
    uint32 mProgramCount {};
    uint32 mPipelineCount {};
    std::unordered_map<SceneShaderKey, Program, SceneShaderKeyHash> mScenePrograms;
    RenderTarget mWindowTarget;
    uint32 mBackBufferWidth {};
    uint32 mBackBufferHeight {};
    bool mBackBufferReady {};

    // Эпохи колец: mDoneEpoch и раньше видеокарта закончила; mFrameEpochs -
    // последние эпохи прошлого кадра и кадра перед ним
    uint64 mEpoch {1};
    uint64 mFrameEpochs[2] {};
    uint64 mDoneEpoch {};
};

} // namespace rhi
