#pragma once
#include "graphics/rhi/CommandBuffer.h"
#include "graphics/rhi/StateCommands.h"

#include <memory>
#include <vector>

namespace rhi {

// Список команд одного прохода: пишется отдельно от устройства и вставляется в его поток
// команд целиком через Device::InsertCommands. Объекты создаёт и уничтожает устройство, их
// хэндлы должны жить до вставки. Динамический буфер пишет либо устройство, либо списки;
// списки, пишущие в один буфер, вставляются в порядке записи
class CommandList final : public StateCommands<CommandList, CommandContext> {
public:
    CommandList();

    void* MapBuffer(Buffer buffer, uint32 offset, uint32 size, MapMode mode) override;
    void UnmapBuffer(Buffer buffer) override;

    CommandBuffer& GetCommands() { return *mCommands; }
    // Записанное остаётся у вызывающего, запись продолжается в пустой буфер spare
    // (nullptr - в новый)
    std::unique_ptr<CommandBuffer> Detach(std::unique_ptr<CommandBuffer> spare);
    void Reset();

private:
    friend class StateCommands<CommandList, CommandContext>;

    // Последняя команда записи буфера и её последний кусок: следующая запись встык
    // дописывается в неё
    struct BufferWrite {
        uint32 mId {};
        CmdWriteBuffer* mCommand {};
        BufferPiece* mTail {};
    };

    template <typename T>
    T* Record(uint32 extraBytes = 0) {
        return mCommands->Push<T>(extraBytes);
    }

    std::unique_ptr<CommandBuffer> mCommands;
    std::vector<BufferWrite> mWrites;
    // Открытая запись MapBuffer
    BufferPiece* mMapPiece {};
    uint32 mMapOffset {};
    MapMode mMapMode {};
};

} // namespace rhi
