#include "io/CfbStream.h"

namespace {
const uint32 kMaxStreamSize = 0x7FFFFFFF;
}

CfbStream::CfbStream(std::shared_ptr<CompoundFile> file, std::shared_ptr<CfbEntry> entry)
    : mFile(std::move(file)), mEntry(std::move(entry)) {
}

uint32 CfbStream::Read(void* buffer, uint32 size) {
    const std::vector<uint8>& data = mEntry->mData;
    if (mEntry->mDetached || !buffer || mPosition >= data.size()) {
        return 0;
    }
    uint32 count = static_cast<uint32>(data.size()) - mPosition;
    if (count > size) {
        count = size;
    }
    memcpy(buffer, data.data() + mPosition, count);
    mPosition += count;
    return count;
}

uint32 CfbStream::Write(const void* buffer, uint32 size) {
    if (mEntry->mDetached || !mFile->IsWritable() || !buffer) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    if (mPosition > kMaxStreamSize || size > kMaxStreamSize - mPosition) {
        return 0;
    }
    std::vector<uint8>& data = mEntry->mData;
    uint32 end               = mPosition + size;
    if (end > data.size()) {
        data.resize(end);
    }
    memcpy(data.data() + mPosition, buffer, size);
    mPosition = end;
    mFile->MarkDirty();
    return size;
}

uint32 CfbStream::Size() const {
    return static_cast<uint32>(mEntry->mData.size());
}
