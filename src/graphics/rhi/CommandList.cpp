#include "graphics/rhi/CommandList.h"

#include <algorithm>
#include <cassert>
#include <new>

namespace rhi {

namespace {

// Списков в кадре десятки, и записи каждого немного
constexpr size_t kListUploadBlock = 512 * 1024;

} // namespace

CommandList::CommandList()
    : mCommands(std::make_unique<CommandBuffer>(kListUploadBlock)) {
}

void* CommandList::MapBuffer(Buffer buffer, uint32 offset, uint32 size, MapMode mode) {
    assert(!mMapPiece && size != 0);
    if (!buffer.IsValid()) {
        return nullptr;
    }
    mMapPiece  = new (mCommands->AllocUpload(sizeof(BufferPiece) + size)) BufferPiece {nullptr, size};
    mMapOffset = offset;
    mMapMode   = mode;
    return mMapPiece->GetData();
}

void CommandList::UnmapBuffer(Buffer buffer) {
    BufferPiece* const piece = mMapPiece;
    if (!piece) {
        return;
    }
    mMapPiece  = nullptr;
    auto write = std::find_if(mWrites.begin(), mWrites.end(), [buffer](const BufferWrite& known) { return known.mId == buffer.mId; });
    if (write == mWrites.end()) {
        write = mWrites.insert(mWrites.end(), BufferWrite {buffer.mId});
    }
    // Отрисовки между записями встык читают только уже записанное: по договору
    // NoOverwrite участок новой записи ещё никем не используется
    CmdWriteBuffer* const last = write->mCommand;
    if (last && mMapMode == MapMode::NoOverwrite && mMapOffset == last->mOffset + last->mSize) {
        write->mTail->mNext = piece;
        write->mTail        = piece;
        last->mSize += piece->mSize;
        return;
    }
    CmdWriteBuffer* const cmd = Record<CmdWriteBuffer>();
    cmd->mId                  = buffer.mId;
    cmd->mOffset              = mMapOffset;
    cmd->mSize                = piece->mSize;
    cmd->mMode                = mMapMode;
    cmd->mPieces              = piece;
    write->mCommand           = cmd;
    write->mTail              = piece;
}

std::unique_ptr<CommandBuffer> CommandList::Detach(std::unique_ptr<CommandBuffer> spare) {
    assert(!mMapPiece);
    std::unique_ptr<CommandBuffer> recorded = std::move(mCommands);
    mCommands                               = spare ? std::move(spare) : std::make_unique<CommandBuffer>(kListUploadBlock);
    mWrites.clear();
    return recorded;
}

void CommandList::Reset() {
    mCommands->Reset();
    mWrites.clear();
    mMapPiece = nullptr;
}

} // namespace rhi
