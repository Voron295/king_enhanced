#pragma once
#include "graphics/rhi/Device.h"

// Команды записи устройства: POD-нагрузка после заголовка CommandBuffer. Хэндлы -
// номера обёртки, бэкенду они переводятся при проигрывании. Указатели на данные
// ведут в память загрузок того же буфера команд
namespace rhi {

enum class CommandType : uint16 {
    CreateBuffer,
    CreateTexture,
    CreateSampler,
    CreateSceneProgram,
    CreatePipeline,
    CreateRenderTarget,
    CreateSrgbView,
    DestroyBuffer,
    DestroyTexture,
    DestroyRenderTarget,
    WriteBuffer,
    SetRingOffset,
    UpdateTexture,
    UpdateTextureRegion,
    WriteTexture,
    GenerateMips,
    CopyTexture,
    BeginPass,
    EndPass,
    SetPassStore,
    ClearColor,
    ClearColorTarget,
    ClearDepth,
    SetViewport,
    SetPipeline,
    SetVertexBuffer,
    SetIndexBuffer,
    SetConstantBuffer,
    SetTextures,
    SetSamplers,
    Draw,
    DrawIndexed,
    Present,
    InvalidateState,
    RunNative,
};

struct CmdCreateBuffer {
    static constexpr CommandType kType = CommandType::CreateBuffer;
    uint32 mId {};
    BufferDesc mDesc;
    const uint8* mData {};
};

struct CmdCreateTexture {
    static constexpr CommandType kType = CommandType::CreateTexture;
    uint32 mId {};
    TextureDesc mDesc;
};

struct CmdCreateSampler {
    static constexpr CommandType kType = CommandType::CreateSampler;
    uint32 mId {};
    SamplerDesc mDesc;
};

struct CmdCreateSceneProgram {
    static constexpr CommandType kType = CommandType::CreateSceneProgram;
    uint32 mId {};
    SceneShaderKey mKey;
};

struct CmdCreatePipeline {
    static constexpr CommandType kType = CommandType::CreatePipeline;
    uint32 mId {};
    PipelineDesc mDesc;
};

struct CmdCreateRenderTarget {
    static constexpr CommandType kType = CommandType::CreateRenderTarget;
    uint32 mId {};
    RenderTargetDesc mDesc;
};

struct CmdCreateSrgbView {
    static constexpr CommandType kType = CommandType::CreateSrgbView;
    uint32 mId;
    uint32 mSource;
};

struct CmdDestroyBuffer {
    static constexpr CommandType kType = CommandType::DestroyBuffer;
    uint32 mId;
};

struct CmdDestroyTexture {
    static constexpr CommandType kType = CommandType::DestroyTexture;
    uint32 mId;
};

struct CmdDestroyRenderTarget {
    static constexpr CommandType kType = CommandType::DestroyRenderTarget;
    uint32 mId;
};

// Кусок данных записи в буфер в памяти загрузок, данные - сразу за заголовком
struct alignas(16) BufferPiece {
    BufferPiece* mNext;
    uint32 mSize;

    uint8* GetData() { return reinterpret_cast<uint8*>(this + 1); }
    const uint8* GetData() const { return reinterpret_cast<const uint8*>(this + 1); }
};

// MapBuffer + копия кусков подряд + UnmapBuffer. Куски - записи одного участка
// без Discard между ними: команда стоит на месте первой
struct CmdWriteBuffer {
    static constexpr CommandType kType = CommandType::WriteBuffer;
    uint32 mId;
    uint32 mOffset;
    uint32 mSize;
    MapMode mMode;
    const BufferPiece* mPieces;
};

struct CmdSetRingOffset {
    static constexpr CommandType kType = CommandType::SetRingOffset;
    uint32 mId;
    uint32 mOffset;
};

struct CmdUpdateTexture {
    static constexpr CommandType kType = CommandType::UpdateTexture;
    uint32 mId;
    uint32 mPitch;
    uint32 mHeight;
    const uint8* mData;
};

// Строки прямоугольника подряд, mPitch - байт на строку данных
struct CmdUpdateTextureRegion {
    static constexpr CommandType kType = CommandType::UpdateTextureRegion;
    uint32 mId;
    uint32 mX;
    uint32 mY;
    uint32 mWidth;
    uint32 mHeight;
    uint32 mPitch;
    const uint8* mData;
};

// MapTexture + копия строк + UnmapTexture: потоковую текстуру D3D11 нельзя
// заливать через UpdateTexture
struct CmdWriteTexture {
    static constexpr CommandType kType = CommandType::WriteTexture;
    uint32 mId;
    uint32 mPitch;
    uint32 mHeight;
    const uint8* mData;
};

struct CmdGenerateMips {
    static constexpr CommandType kType = CommandType::GenerateMips;
    uint32 mId;
};

struct CmdCopyTexture {
    static constexpr CommandType kType = CommandType::CopyTexture;
    uint32 mDst;
    uint32 mSrc;
};

struct CmdBeginPass {
    static constexpr CommandType kType = CommandType::BeginPass;
    uint32 mTarget {};
    PassActions mActions;
};

struct CmdEndPass {
    static constexpr CommandType kType = CommandType::EndPass;
};

struct CmdSetPassStore {
    static constexpr CommandType kType = CommandType::SetPassStore;
    StoreAction mColor;
    StoreAction mDepth;
};

struct CmdClearColor {
    static constexpr CommandType kType = CommandType::ClearColor;
    float mRgba[4];
};

struct CmdClearColorTarget {
    static constexpr CommandType kType = CommandType::ClearColorTarget;
    uint32 mIndex;
    float mRgba[4];
};

struct CmdClearDepth {
    static constexpr CommandType kType = CommandType::ClearDepth;
    float mZ;
};

struct CmdSetViewport {
    static constexpr CommandType kType = CommandType::SetViewport;
    Viewport mViewport;
};

struct CmdSetPipeline {
    static constexpr CommandType kType = CommandType::SetPipeline;
    uint32 mId;
};

struct CmdSetVertexBuffer {
    static constexpr CommandType kType = CommandType::SetVertexBuffer;
    uint32 mId;
    uint32 mStride;
};

struct CmdSetIndexBuffer {
    static constexpr CommandType kType = CommandType::SetIndexBuffer;
    uint32 mId;
    IndexFormat mFormat;
};

struct CmdSetConstantBuffer {
    static constexpr CommandType kType = CommandType::SetConstantBuffer;
    uint32 mStages;
    uint32 mSlot;
    uint32 mId;
    uint32 mOffset;
    uint32 mSize;
};

// За заголовком mCount номеров
struct CmdSetTextures {
    static constexpr CommandType kType = CommandType::SetTextures;
    uint32 mFirst;
    uint32 mCount;
};

// За заголовком mCount номеров
struct CmdSetSamplers {
    static constexpr CommandType kType = CommandType::SetSamplers;
    uint32 mFirst;
    uint32 mCount;
};

struct CmdDraw {
    static constexpr CommandType kType = CommandType::Draw;
    uint32 mVertexCount;
    uint32 mFirstVertex;
};

struct CmdDrawIndexed {
    static constexpr CommandType kType = CommandType::DrawIndexed;
    uint32 mIndexCount;
    uint32 mFirstIndex;
    int32 mBaseVertex;
    uint32 mVertexCount;
};

struct CmdPresent {
    static constexpr CommandType kType = CommandType::Present;
    bool mVsync;
};

struct CmdInvalidateState {
    static constexpr CommandType kType = CommandType::InvalidateState;
};

struct CmdRunNative {
    static constexpr CommandType kType = CommandType::RunNative;
    Device::NativeCallback mCallback;
    void* mContext;
};

} // namespace rhi
