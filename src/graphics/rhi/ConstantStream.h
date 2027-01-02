#pragma once
#include "graphics/rhi/Device.h"

namespace rhi {

// Кольцо блоков констант в одном буфере ConstantStream: каждый блок - свой
// выровненный участок, привязка - SetConstantBuffer с его смещением
class ConstantStream {
public:
    // capacity - байт на кадр; постоянно отображённое кольцо вмещает три кадра.
    // commands - куда идут записи: device или список команд
    bool Init(Device* device, CommandContext* commands, uint32 capacity);
    void Shutdown();
    // Буфер остаётся у вызывающего, кольцо пусто до Init
    Buffer Detach();

    // Участок под size байт, открытый для записи до Unmap; *offset - его начало.
    // nullptr - бэкенд отказал
    uint8* Map(uint32 size, uint32* offset);
    void Unmap();

    uint32 Align(uint32 size) const { return (size + mAlignment - 1) / mAlignment * mAlignment; }
    // Map(size) начнёт круг заново: Discard, прежние участки больше не читаются
    bool WillRestart(uint32 size) const { return mOffset == 0 || mOffset + Align(size) > mCapacity; }
    Buffer GetBuffer() const { return mBuffer; }

private:
    Device* mDevice {};
    CommandContext* mCommands {};
    Buffer mBuffer;
    uint32 mCapacity {};
    uint32 mAlignment {256};
    uint32 mOffset {};
};

} // namespace rhi
