#include "graphics/scene3d/StaticMeshArena.h"

#include "graphics/scene3d/SceneResources.h"

#include <cstring>

namespace {

// Память загрузок ThreadedDevice сбрасывается при 32 МБ
constexpr uint32 kChunkVertexBytes = 4 * 1024 * 1024;

} // namespace

namespace scene3d {

uint32 MeshLayoutStride(MeshLayout layout) {
    switch (layout) {
        case MeshLayout::Lit2:
            return 40;
        case MeshLayout::Lit4:
            return 56;
        case MeshLayout::Color2:
            return 32;
        case MeshLayout::Color4:
            return 48;
    }
    return 0;
}

} // namespace scene3d

StaticMeshArena::StaticMeshArena() {
    gSceneResources.RegisterArena(this);
}

StaticMeshArena::~StaticMeshArena() {
    gSceneResources.UnregisterArena(this);
    for (Chunk& chunk : mChunks) {
        gSceneResources.ReleaseBuffer(chunk.mVertexBuffer);
        gSceneResources.ReleaseBuffer(chunk.mIndexBuffer);
    }
}

void StaticMeshArena::BeginMesh(uint32 vertexBytes) {
    if (mChunks.empty() || (!mChunks.back().mVertices.empty() && mChunks.back().mVertices.size() + vertexBytes > kChunkVertexBytes)) {
        mChunks.emplace_back();
    }
}

StaticMeshRange StaticMeshArena::AddVertices(scene3d::MeshLayout layout, const void* data, uint32 count) {
    if (mChunks.empty()) {
        mChunks.emplace_back();
    }
    Chunk& chunk        = mChunks.back();
    const uint32 stride = scene3d::MeshLayoutStride(layout);
    // Начало меша - целое число вершин его раскладки от начала буфера
    const size_t start = (chunk.mVertices.size() + stride - 1) / stride * stride;
    chunk.mVertices.resize(start + static_cast<size_t>(count) * stride);
    memcpy(chunk.mVertices.data() + start, data, static_cast<size_t>(count) * stride);
    StaticMeshRange range;
    range.mArena       = this;
    range.mChunk       = static_cast<uint32>(mChunks.size() - 1);
    range.mLayout      = layout;
    range.mBaseVertex  = static_cast<uint32>(start / stride);
    range.mVertexCount = count;
    return range;
}

uint32 StaticMeshArena::AddIndices(uint32 chunk, const uint16* indices, uint32 count) {
    std::vector<uint16>& list = mChunks[chunk].mIndices;
    const uint32 first        = static_cast<uint32>(list.size());
    list.insert(list.end(), indices, indices + count);
    return first;
}

void StaticMeshArena::Upload() {
    if (mUploaded) {
        return;
    }
    rhi::Device* const device = gSceneResources.GetDevice();
    if (!device) {
        return;
    }
    mUploaded = true;
    for (Chunk& chunk : mChunks) {
        rhi::BufferDesc desc;
        desc.mUsage = rhi::BufferUsage::Static;
        if (!chunk.mVertices.empty()) {
            desc.mBind          = rhi::BufferBind::Vertex;
            desc.mSize          = static_cast<uint32>(chunk.mVertices.size());
            chunk.mVertexBuffer = device->CreateBuffer(desc, chunk.mVertices.data());
            mVertexBytes += desc.mSize;
        }
        if (!chunk.mIndices.empty()) {
            desc.mBind         = rhi::BufferBind::Index;
            desc.mSize         = static_cast<uint32>(chunk.mIndices.size() * sizeof(uint16));
            chunk.mIndexBuffer = device->CreateBuffer(desc, chunk.mIndices.data());
            mIndexBytes += desc.mSize;
        }
        std::vector<uint8>().swap(chunk.mVertices);
        std::vector<uint16>().swap(chunk.mIndices);
    }
    mCopiesPending = true;
}

bool StaticMeshArena::TakeCopiesPending() {
    const bool pending = mCopiesPending;
    mCopiesPending     = false;
    return pending;
}

void StaticMeshArena::ReleaseCopies() const {
    if (mCopiesRelease) {
        mCopiesRelease();
    }
}

void StaticMeshArena::DropBuffers() {
    for (Chunk& chunk : mChunks) {
        chunk.mVertexBuffer = {};
        chunk.mIndexBuffer  = {};
    }
}
