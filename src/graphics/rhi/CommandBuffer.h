#pragma once
#include "core/common.h"

#include <memory>
#include <new>
#include <vector>

namespace rhi {

// Команды кадра подряд в линейной памяти: заголовок, POD-нагрузка и её переменная
// часть, всё с выравниванием 8. Крупные данные команд лежат отдельно, в памяти
// загрузок. Память не двигается до Reset
class CommandBuffer {
public:
    struct alignas(8) Header {
        uint16 mType;
        // Вместе с заголовком
        uint16 mSize;
    };

    static constexpr uint32 kMaxCommandSize = 0xFFF8;

    static constexpr size_t kDefaultUploadBlock = 4 * 1024 * 1024;

    explicit CommandBuffer(size_t uploadBlockSize = kDefaultUploadBlock)
        : mUploadBlockSize(uploadBlockSize) {}
    CommandBuffer(const CommandBuffer&)            = delete;
    CommandBuffer& operator=(const CommandBuffer&) = delete;

    // extraBytes - переменная часть сразу за T
    template <typename T>
    T* Push(uint32 extraBytes = 0) {
        return new (Allocate(static_cast<uint16>(T::kType), sizeof(T) + extraBytes)) T {};
    }
    uint8* AllocUpload(size_t size);
    void Reset();

    bool IsEmpty() const { return mCommandCount == 0; }
    uint32 GetCommandCount() const { return mCommandCount; }
    size_t GetCommandBytes() const { return mCommandBytes; }
    size_t GetUploadBytes() const { return mUploadBytes; }

    // visit(const Header&, const void* payload) по командам участка из TakeUnsent
    template <typename F>
    static void ForEachIn(const uint8* at, const uint8* end, F&& visit) {
        while (at < end) {
            const Header* const header = reinterpret_cast<const Header*>(at);
            visit(*header, at + sizeof(Header));
            at += header->mSize;
        }
    }

    // emit(begin, end) по участку на блок для команд, записанных после прошлого
    // вызова. Отданные команды больше не меняются и до Reset лежат на месте
    template <typename F>
    void TakeUnsent(F&& emit) {
        if (!mCurrentCommands) {
            return;
        }
        for (size_t i = mSentBlock; i <= mCommandBlock; ++i) {
            const Block& block      = mCommandBlocks[i];
            const size_t from       = i == mSentBlock ? mSentUsed : 0;
            const uint8* const data = block.mData.get();
            if (block.mUsed > from) {
                emit(data + from, data + block.mUsed);
            }
        }
        mSentBlock = mCommandBlock;
        mSentUsed  = mCurrentCommands->mUsed;
    }

private:
    struct Block {
        std::unique_ptr<uint8[]> mData;
        size_t mCapacity {};
        size_t mUsed {};
    };

    void* Allocate(uint16 type, uint32 payloadSize);
    Block* NextCommandBlock();

    size_t mUploadBlockSize;
    std::vector<Block> mCommandBlocks;
    size_t mCommandBlock {};
    // mCommandBlocks[mCommandBlock]; nullptr - блоков ещё нет
    Block* mCurrentCommands {};
    std::vector<Block> mUploadBlocks;
    size_t mUploadBlock {};
    // Загрузки крупнее блока, каждая своим куском
    std::vector<std::unique_ptr<uint8[]>> mLargeUploads;
    uint32 mCommandCount {};
    size_t mCommandBytes {};
    size_t mUploadBytes {};
    // Граница отданного TakeUnsent
    size_t mSentBlock {};
    size_t mSentUsed {};
};

} // namespace rhi
