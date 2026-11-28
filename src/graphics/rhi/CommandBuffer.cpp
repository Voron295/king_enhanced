#include "graphics/rhi/CommandBuffer.h"

namespace rhi {

namespace {

constexpr size_t kCommandBlockSize = 256 * 1024;
constexpr size_t kUploadBlockSize  = 4 * 1024 * 1024;
constexpr size_t kLargeUploadSize  = kUploadBlockSize / 4;
// Блоков загрузок, которые остаются после Reset: загрузка уровня не держит память до выхода
constexpr size_t kKeptUploadBlocks = 4;
constexpr size_t kUploadAlignment  = 16;

size_t AlignUp(size_t value, size_t alignment) {
    return (value + alignment - 1) & ~(alignment - 1);
}

} // namespace

void* CommandBuffer::Allocate(uint16 type, uint32 payloadSize) {
    const size_t size = AlignUp(sizeof(Header) + payloadSize, alignof(Header));
    assert(size <= kMaxCommandSize);
    Block* block = mCurrentCommands;
    if (!block || block->mUsed + size > block->mCapacity) {
        block = NextCommandBlock();
    }
    uint8* const at      = block->mData.get() + block->mUsed;
    Header* const header = reinterpret_cast<Header*>(at);
    header->mType        = type;
    header->mSize        = static_cast<uint16>(size);
    block->mUsed += size;
    mCommandBytes += size;
    ++mCommandCount;
    return at + sizeof(Header);
}

CommandBuffer::Block* CommandBuffer::NextCommandBlock() {
    if (mCurrentCommands) {
        ++mCommandBlock;
    }
    if (mCommandBlock == mCommandBlocks.size()) {
        mCommandBlocks.push_back({std::make_unique<uint8[]>(kCommandBlockSize), kCommandBlockSize, 0});
    }
    mCurrentCommands = &mCommandBlocks[mCommandBlock];
    return mCurrentCommands;
}

uint8* CommandBuffer::AllocUpload(size_t size) {
    mUploadBytes += size;
    if (size > kLargeUploadSize) {
        mLargeUploads.push_back(std::make_unique<uint8[]>(size + kUploadAlignment));
        const uintptr_t base = reinterpret_cast<uintptr_t>(mLargeUploads.back().get());
        return mLargeUploads.back().get() + (AlignUp(base, kUploadAlignment) - base);
    }
    while (true) {
        if (mUploadBlock == mUploadBlocks.size()) {
            mUploadBlocks.push_back({std::make_unique<uint8[]>(kUploadBlockSize + kUploadAlignment), kUploadBlockSize + kUploadAlignment, 0});
        }
        Block& block         = mUploadBlocks[mUploadBlock];
        const uintptr_t base = reinterpret_cast<uintptr_t>(block.mData.get());
        const size_t offset  = AlignUp(base + block.mUsed, kUploadAlignment) - base;
        if (offset + size <= block.mCapacity) {
            block.mUsed = offset + size;
            return block.mData.get() + offset;
        }
        ++mUploadBlock;
    }
}

void CommandBuffer::Reset() {
    for (Block& block : mCommandBlocks) {
        block.mUsed = 0;
    }
    for (Block& block : mUploadBlocks) {
        block.mUsed = 0;
    }
    if (mUploadBlocks.size() > kKeptUploadBlocks) {
        mUploadBlocks.resize(kKeptUploadBlocks);
    }
    mLargeUploads.clear();
    mCommandBlock    = 0;
    mCurrentCommands = mCommandBlocks.empty() ? nullptr : mCommandBlocks.data();
    mUploadBlock     = 0;
    mCommandCount    = 0;
    mCommandBytes    = 0;
    mUploadBytes     = 0;
    mSentBlock       = 0;
    mSentUsed        = 0;
}

} // namespace rhi
