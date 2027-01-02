#include "graphics/rhi/ConstantStream.h"

namespace rhi {

namespace {

constexpr uint32 kPersistentRingFrames = 3;

} // namespace

bool ConstantStream::Init(Device* device, CommandContext* commands, uint32 capacity) {
    mDevice    = device;
    mCommands  = commands;
    mAlignment = device->GetConstantAlignment();
    mCapacity  = capacity * (device->HasPersistentBuffers() ? kPersistentRingFrames : 1);
    mOffset    = 0;
    BufferDesc desc;
    desc.mSize  = mCapacity;
    desc.mBind  = BufferBind::ConstantStream;
    desc.mUsage = BufferUsage::Dynamic;
    mBuffer     = device->CreateBuffer(desc, nullptr);
    return mBuffer.IsValid();
}

void ConstantStream::Shutdown() {
    if (mDevice && mBuffer.IsValid()) {
        mDevice->DestroyBuffer(mBuffer);
    }
    Detach();
}

Buffer ConstantStream::Detach() {
    const Buffer buffer = mBuffer;
    mBuffer             = {};
    mDevice             = nullptr;
    mCommands           = nullptr;
    return buffer;
}

uint8* ConstantStream::Map(uint32 size, uint32* offset) {
    const uint32 aligned = Align(size);
    if (aligned > mCapacity) {
        return nullptr;
    }
    if (mOffset + aligned > mCapacity) {
        mOffset = 0;
    }
    uint8* const data = static_cast<uint8*>(mCommands->MapBuffer(mBuffer, mOffset, aligned, mOffset == 0 ? MapMode::Discard : MapMode::NoOverwrite));
    if (!data) {
        return nullptr;
    }
    *offset = mOffset;
    mOffset += aligned;
    return data;
}

void ConstantStream::Unmap() {
    mCommands->UnmapBuffer(mBuffer);
}

} // namespace rhi
