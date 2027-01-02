#pragma once
#include "graphics/rhi/CommandBuffer.h"
#include "graphics/rhi/Device.h"
#include "graphics/rhi/PersistentAccess.h"
#include "graphics/rhi/RenderCommands.h"

#include <cstdarg>
#include <cstdio>
#include <mutex>
#include <vector>

namespace rhi {

// Исполнение записанных команд на бэкенде: живёт на стороне, где вызывается
// бэкенд, и держит перевод номеров обёртки в хэндлы бэкенда. Объект, который
// бэкенд не создал, переводится в пустой; проход в пустую цель и отрисовка с
// пустым конвейером или несозданной текстурой пропускаются
class CommandPlayer {
public:
    void SetBackend(Device* backend, PersistentAccess* persistent) {
        mBackend    = backend;
        mPersistent = persistent;
    }
    // Номера в командах - хэндлы самого device, перевод не нужен
    void SetDirect(Device* device) {
        mBackend = device;
        mDirect  = true;
    }
    // Участок буфера команд из CommandBuffer::TakeUnsent
    void Play(const uint8* begin, const uint8* end);
    void Reset();

    // Объекты, созданные синхронно
    void BindBuffer(uint32 id, Buffer buffer);
    void BindProgram(uint32 id, Program program);
    void BindTarget(uint32 id, RenderTarget target);
    Buffer GetBuffer(uint32 id) const { return Buffer {Find(mBuffers, id)}; }
    Texture GetTexture(uint32 id) const { return Texture {Find(mTextures, id)}; }

    // Журнал первых frames кадров; закрывается после них. nullptr - журнал выключен
    void SetLog(FILE* log, uint32 frames) {
        mLog       = log;
        mLogFrames = frames;
    }
    FILE* GetLog() const { return mLog; }
    // Строка синхронного вызова из записывающего потока
    void LogSync(const char* format, va_list args);

private:
    uint32 Find(const std::vector<uint32>& table, uint32 id) const { return mDirect ? id : (id < table.size() ? table.data()[id] : 0); }
    static void Store(std::vector<uint32>& table, uint32 id, uint32 value);
    // Пустой результат создания при непустом номере уходит в журнал отладки
    static void StoreCreated(std::vector<uint32>& table, uint32 id, uint32 value, const char* kind);

    void Execute(CommandType type, const void* payload);
    void LogCommand(CommandType type, const void* payload);
    void LogFrameEnd();

    Device* mBackend {};
    PersistentAccess* mPersistent {};
    bool mDirect {};
    std::vector<uint32> mBuffers;
    std::vector<uint32> mTextures;
    std::vector<uint32> mSamplers;
    std::vector<uint32> mPrograms;
    std::vector<uint32> mPipelines;
    std::vector<uint32> mTargets;
    // Открытый проход пропущен: цель не создана
    bool mPassSkipped {};
    // Выбран конвейер, который бэкенд не создал
    bool mPipelineMissing {};
    // Последняя привязка текстур содержит текстуру, которую бэкенд не создал.
    // Scene3D и Canvas привязывают текстуры перед каждой отрисовкой, а без
    // записи команд отрисовку с несозданной текстурой пропускает сам
    bool mTextureMissing {};
    // Начало ещё не учтённого времени проигрывания; 0 - время не меряется
    uint64 mPlayStart {};
    // Журнал пишут поток рендера и записывающий поток (LogSync)
    std::mutex mLogMutex;
    FILE* mLog {};
    uint32 mLogFrames {};
    uint32 mLoggedFrames {};
};

} // namespace rhi
