#include "graphics/scene3d/Scene3D.h"

#include "graphics/CpuSurface.h"
#include "graphics/DisplayState.h"
#include "graphics/Material.h"
#include "graphics/canvas/Canvas.h"
#include "graphics/canvas/CanvasImageSource.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/ShadowMaps.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/LateDrawList.h"
#include "math/Matrix.h"
#include "platform/Platform.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstring>
#include <iterator>
#include <vector>

Scene3D gScene3D;

using scene3d::DeferredPhase;
using scene3d::MaterialDesc;
using scene3d::StageDesc;
using scene3d::StageKind;

namespace {

// Объём констант кадра: блоки объектов на каждую отрисовку, по участку на блок
constexpr uint32 kConstantBytesPerFrame = 4 * 1024 * 1024;
constexpr uint32 kVertexBytesPerFrame   = 4 * 1024 * 1024;
constexpr uint32 kIndexBytesPerFrame    = 512 * 1024;
constexpr uint32 kMaterialStoreBytes    = 1024 * 1024;
// Постоянно отображённое кольцо пишется, пока видеокарта читает два прошлых кадра
constexpr uint32 kPersistentRingFrames = 3;
// Пакет: индексы uint16 от первой вершины пакета
constexpr uint32 kBatchMaxVertices = 16384;
constexpr uint32 kBatchMaxIndices  = 3 * kBatchMaxVertices;
// Номер варианта смещения глубины - старшие 6 бит состояния в ключе конвейера
constexpr uint32 kRasterVariantShift = 26;
constexpr uint32 kMaxRasterVariants  = 63;
// Порог альфа-теста смешиваемых текстур с записью глубины: отсекается только альфа 0 (полшага 8 бит)
constexpr float kTransparentAlpha = 0.5f / 255.0f;

struct BlockRef {
    void* mCurrent;
    void* mUploaded;
    uint32* mOffset;
    bool* mValid;
    uint32 mSize;
};

template <typename T>
BlockRef Ref(T& block) {
    return {&block.mCurrent, &block.mUploaded, &block.mOffset, &block.mValid, sizeof(block.mCurrent)};
}

rhi::VertexAttrib Attrib(rhi::VertexSemantic semantic, rhi::AttribFormat format, uint16 offset) {
    rhi::VertexAttrib attrib;
    attrib.mSemantic = semantic;
    attrib.mFormat   = format;
    attrib.mOffset   = offset;
    return attrib;
}

rhi::VertexLayout PositionColorUvLayout() {
    rhi::VertexLayout layout;
    layout.mStride     = 24;
    layout.mCount      = 3;
    layout.mAttribs[0] = Attrib(rhi::VertexSemantic::Position, rhi::AttribFormat::Float3, 0);
    layout.mAttribs[1] = Attrib(rhi::VertexSemantic::Color, rhi::AttribFormat::UByte4NormBgra, 12);
    layout.mAttribs[2] = Attrib(rhi::VertexSemantic::TexCoord, rhi::AttribFormat::Float2, 16);
    return layout;
}

const rhi::VertexLayout& PositionColorUvDesc() {
    static const rhi::VertexLayout layout = PositionColorUvLayout();
    return layout;
}

// Номер раскладки в ключе конвейера
constexpr uint32 kLayoutPositionColorUv = 1;
constexpr uint32 kLayoutMeshFirst       = 2;
constexpr uint32 kLayoutLit1            = kLayoutMeshFirst + scene3d::kMeshLayoutCount;
constexpr uint32 kLayoutLit3            = kLayoutLit1 + 1;

constexpr uint32 kShadowGridColumns = 6;
constexpr uint32 kShadowGridRows    = 36;

// Наборы UV 2 и 3 двухнаборной раскладки читают байты наборов 0 и 1
rhi::VertexLayout MeshVertexLayout(scene3d::MeshLayout kind) {
    const bool lit      = scene3d::MeshLayoutLit(kind);
    const bool fourUv   = kind == scene3d::MeshLayout::Lit4 || kind == scene3d::MeshLayout::Color4;
    const uint16 uvBase = lit ? 24 : 16;
    rhi::VertexLayout layout;
    layout.mStride     = static_cast<uint16>(scene3d::MeshLayoutStride(kind));
    layout.mCount      = 6;
    layout.mAttribs[0] = Attrib(rhi::VertexSemantic::Position, rhi::AttribFormat::Float3, 0);
    layout.mAttribs[1] = lit ? Attrib(rhi::VertexSemantic::Normal, rhi::AttribFormat::Float3, 12) : Attrib(rhi::VertexSemantic::Color, rhi::AttribFormat::UByte4NormBgra, 12);
    for (uint32 set = 0; set < 4; ++set) {
        const uint16 offset                     = static_cast<uint16>(uvBase + 8 * (fourUv ? set : set & 1));
        layout.mAttribs[2 + set]                = Attrib(rhi::VertexSemantic::TexCoord, rhi::AttribFormat::Float2, offset);
        layout.mAttribs[2 + set].mSemanticIndex = static_cast<uint8>(set);
    }
    return layout;
}

const rhi::VertexLayout& MeshLayoutDesc(scene3d::MeshLayout kind) {
    static const rhi::VertexLayout layouts[scene3d::kMeshLayoutCount] = {MeshVertexLayout(scene3d::MeshLayout::Lit2), MeshVertexLayout(scene3d::MeshLayout::Lit4), MeshVertexLayout(scene3d::MeshLayout::Color2), MeshVertexLayout(scene3d::MeshLayout::Color4)};
    return layouts[static_cast<uint32>(kind)];
}

// Позиция, нормаль, один набор UV; наборы 1..3 читают байты набора 0
rhi::VertexLayout Lit1Layout() {
    rhi::VertexLayout layout;
    layout.mStride     = 32;
    layout.mCount      = 6;
    layout.mAttribs[0] = Attrib(rhi::VertexSemantic::Position, rhi::AttribFormat::Float3, 0);
    layout.mAttribs[1] = Attrib(rhi::VertexSemantic::Normal, rhi::AttribFormat::Float3, 12);
    for (uint32 set = 0; set < 4; ++set) {
        layout.mAttribs[2 + set]                = Attrib(rhi::VertexSemantic::TexCoord, rhi::AttribFormat::Float2, 24);
        layout.mAttribs[2 + set].mSemanticIndex = static_cast<uint8>(set);
    }
    return layout;
}

// Позиция, нормаль, три набора UV; набор 3 читает байты набора 0
rhi::VertexLayout Lit3Layout() {
    rhi::VertexLayout layout;
    layout.mStride     = 48;
    layout.mCount      = 6;
    layout.mAttribs[0] = Attrib(rhi::VertexSemantic::Position, rhi::AttribFormat::Float3, 0);
    layout.mAttribs[1] = Attrib(rhi::VertexSemantic::Normal, rhi::AttribFormat::Float3, 12);
    for (uint32 set = 0; set < 4; ++set) {
        layout.mAttribs[2 + set]                = Attrib(rhi::VertexSemantic::TexCoord, rhi::AttribFormat::Float2, static_cast<uint16>(24 + 8 * (set % 3)));
        layout.mAttribs[2 + set].mSemanticIndex = static_cast<uint8>(set);
    }
    return layout;
}

// Раскладка формата динамической отрисовки и её номер в ключе конвейера
const rhi::VertexLayout& FormatLayout(scene3d::VertexFormat format, uint32* layoutId) {
    static const rhi::VertexLayout lit1 = Lit1Layout();
    static const rhi::VertexLayout lit3 = Lit3Layout();
    switch (format) {
        case scene3d::VertexFormat::PositionColorUv:
            break;
        case scene3d::VertexFormat::Lit1:
            *layoutId = kLayoutLit1;
            return lit1;
        case scene3d::VertexFormat::Color2:
            *layoutId = kLayoutMeshFirst + static_cast<uint32>(scene3d::MeshLayout::Color2);
            return MeshLayoutDesc(scene3d::MeshLayout::Color2);
        case scene3d::VertexFormat::Lit2:
            *layoutId = kLayoutMeshFirst + static_cast<uint32>(scene3d::MeshLayout::Lit2);
            return MeshLayoutDesc(scene3d::MeshLayout::Lit2);
        case scene3d::VertexFormat::Lit3:
            *layoutId = kLayoutLit3;
            return lit3;
    }
    *layoutId = kLayoutPositionColorUv;
    return PositionColorUvDesc();
}

std::vector<uint16> QuadIndices() {
    std::vector<uint16> indices(scene3d::kPatternQuads * 6);
    for (uint32 quad = 0; quad < scene3d::kPatternQuads; ++quad) {
        const uint16 base = static_cast<uint16>(4 * quad);
        uint16* const out = &indices[6 * quad];
        out[0]            = base;
        out[1]            = static_cast<uint16>(base + 1);
        out[2]            = static_cast<uint16>(base + 2);
        out[3]            = base;
        out[4]            = static_cast<uint16>(base + 2);
        out[5]            = static_cast<uint16>(base + 3);
    }
    return indices;
}

// Клетка задаётся правым нижним углом: левый верхний - на строку выше и столбец левее
std::vector<uint16> ShadowGridIndices() {
    std::vector<uint16> indices;
    for (uint32 row = 1; row < kShadowGridRows; ++row) {
        for (uint32 column = 1; column < kShadowGridColumns; ++column) {
            const uint16 corner = static_cast<uint16>(kShadowGridColumns * row + column);
            const uint16 above  = static_cast<uint16>(corner - kShadowGridColumns);
            indices.insert(indices.end(), {static_cast<uint16>(above - 1), corner, above, static_cast<uint16>(above - 1), static_cast<uint16>(corner - 1), corner});
        }
    }
    return indices;
}

RenderMatrix ToRenderMatrix(const Matrix& m) {
    return {m.right.x, m.right.y, m.right.z, 0.0f, m.front.x, m.front.y, m.front.z, 0.0f, m.up.x, m.up.y, m.up.z, 0.0f, m.pos.x, m.pos.y, m.pos.z, 1.0f};
}

rhi::CullMode ResolveCull(scene3d::CullOverride drawCull, rhi::CullMode viewCull) {
    switch (drawCull) {
        case scene3d::CullOverride::None:
            return rhi::CullMode::None;
        case scene3d::CullOverride::Reverse:
            if (viewCull == rhi::CullMode::Front) {
                return rhi::CullMode::Back;
            }
            if (viewCull == rhi::CullMode::Back) {
                return rhi::CullMode::Front;
            }
            return viewCull;
        default:
            return viewCull;
    }
}

void SetColorArgb(float* out, uint32 argb) {
    out[0] = ((argb >> 16) & 0xFF) / 255.0f;
    out[1] = ((argb >> 8) & 0xFF) / 255.0f;
    out[2] = (argb & 0xFF) / 255.0f;
    out[3] = ((argb >> 24) & 0xFF) / 255.0f;
}

void SetColor(float* out, const RenderColor& color) {
    out[0] = color.mR;
    out[1] = color.mG;
    out[2] = color.mB;
    out[3] = color.mA;
}

// Туман (бит 0) и блик (бит 1) в ключе программы меша
uint32 AreaKeyFlags(uint32 area) {
    return ((area & 1) ? rhi::kSceneFog : 0u) | ((area & 2) ? rhi::kSceneSpecular : 0u);
}

rhi::BlendState AlphaBlend() {
    rhi::BlendState blend;
    blend.mEnable   = true;
    blend.mSrcColor = rhi::BlendFactor::SrcAlpha;
    blend.mDstColor = rhi::BlendFactor::InvSrcAlpha;
    blend.mSrcAlpha = rhi::BlendFactor::One;
    blend.mDstAlpha = rhi::BlendFactor::One;
    return blend;
}

rhi::BlendState AdditiveBlend() {
    rhi::BlendState blend;
    blend.mEnable   = true;
    blend.mSrcColor = rhi::BlendFactor::SrcAlpha;
    blend.mDstColor = rhi::BlendFactor::One;
    blend.mSrcAlpha = rhi::BlendFactor::Zero;
    blend.mDstAlpha = rhi::BlendFactor::One;
    return blend;
}

// Сфера вершин: центр рамки и наибольшее расстояние до него. Позиция - первые
// три числа вершины
bool VertexSphere(const void* vertices, uint32 count, uint32 stride, float* sphere) {
    if (count == 0) {
        return false;
    }
    const uint8* const bytes = static_cast<const uint8*>(vertices);
    float low[3];
    float high[3];
    memcpy(low, bytes, sizeof(low));
    memcpy(high, bytes, sizeof(high));
    for (uint32 i = 1; i < count; ++i) {
        float p[3];
        memcpy(p, bytes + i * stride, sizeof(p));
        for (uint32 axis = 0; axis < 3; ++axis) {
            low[axis]  = std::min(low[axis], p[axis]);
            high[axis] = std::max(high[axis], p[axis]);
        }
    }
    float radius2 = 0.0f;
    for (uint32 axis = 0; axis < 3; ++axis) {
        sphere[axis] = (low[axis] + high[axis]) * 0.5f;
    }
    for (uint32 i = 0; i < count; ++i) {
        float p[3];
        memcpy(p, bytes + i * stride, sizeof(p));
        const float dx = p[0] - sphere[0];
        const float dy = p[1] - sphere[1];
        const float dz = p[2] - sphere[2];
        radius2        = std::max(radius2, dx * dx + dy * dy + dz * dz);
    }
    sphere[3] = sqrtf(radius2);
    return true;
}

// Сфера объекта в мир: центр по матрице, радиус - на наибольший масштаб осей
void SphereToWorld(const RenderMatrix& m, const float* local, float* world) {
    world[0]          = local[0] * m._11 + local[1] * m._21 + local[2] * m._31 + m._41;
    world[1]          = local[0] * m._12 + local[1] * m._22 + local[2] * m._32 + m._42;
    world[2]          = local[0] * m._13 + local[1] * m._23 + local[2] * m._33 + m._43;
    const float scale = sqrtf(std::max({m._11 * m._11 + m._12 * m._12 + m._13 * m._13, m._21 * m._21 + m._22 * m._22 + m._23 * m._23, m._31 * m._31 + m._32 * m._32 + m._33 * m._33}));
    world[3]          = local[3] * scale;
}

} // namespace

Scene3D::Scene3D()
    : mLate(std::make_unique<scene3d::LateDrawList>()) {
    static const RenderMatrix identity = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
    mWorld                             = identity;
    memcpy(mView.mCurrent.view, &identity, sizeof(identity));
    memcpy(mView.mCurrent.proj, &identity, sizeof(identity));
}

struct Scene3D::SavedState {
    scene3d::LateState mState;
    rhi::SceneViewConstants mView {};
    rhi::SceneEnvironmentConstants mEnvironment {};
    DeferredPhase mPhase {};
    // Источники света своей сцены и несомые: вид внутри сохранения их заменяет, а публикация собирает окружение из них
    rhi::LightConstants mOwnLights[rhi::kSceneMaxLights] {};
    rhi::LightConstants mCarriedLights[rhi::kSceneMaxLights] {};
    uint32 mOwnLightCount     = 0;
    uint32 mCarriedLightCount = 0;
};

Scene3D::~Scene3D() = default;

void Scene3D::SaveState() {
    FlushBatch();
    mSaved                 = std::make_unique<SavedState>();
    scene3d::LateState& st = mSaved->mState;
    st.mWorld              = mWorld;
    st.mTime               = mFrame.mCurrent.time[0];
    memcpy(st.mEnvMatrix, mObject.mCurrent.envMatrix, sizeof(st.mEnvMatrix));
    memcpy(st.mEnvCamera, mObject.mCurrent.envCamera, sizeof(st.mEnvCamera));
    st.mViewport         = mViewport;
    st.mViewportSet      = mViewportSet;
    st.mCull             = mCull;
    mSaved->mView        = mView.mCurrent;
    mSaved->mEnvironment = mEnvironment.mCurrent;
    mSaved->mPhase       = mDeferredPhase;
    std::copy_n(mOwnLights, rhi::kSceneMaxLights, mSaved->mOwnLights);
    std::copy_n(mCarriedLights, rhi::kSceneMaxLights, mSaved->mCarriedLights);
    mSaved->mOwnLightCount     = mOwnLightCount;
    mSaved->mCarriedLightCount = mCarriedLightCount;
    mDeferredPhase             = DeferredPhase::Off;
}

void Scene3D::RestoreSavedState() {
    if (!mSaved) {
        return;
    }
    FlushBatch();
    RestoreState(mSaved->mState, mSaved->mView, mSaved->mEnvironment);
    mDeferredPhase = mSaved->mPhase;
    std::copy_n(mSaved->mOwnLights, rhi::kSceneMaxLights, mOwnLights);
    std::copy_n(mSaved->mCarriedLights, rhi::kSceneMaxLights, mCarriedLights);
    mOwnLightCount     = mSaved->mOwnLightCount;
    mCarriedLightCount = mSaved->mCarriedLightCount;
    mSaved.reset();
}

// Вид, окружение, мир, вьюпорт и отсечение могли быть записаны до создания
// устройства: Init их не сбрасывает
bool Scene3D::Init(rhi::Device* device, CanvasImageSource* images) {
    mDevice             = device;
    mImages             = images;
    mView.mValid        = false;
    mEnvironment.mValid = false;
    mMaterial           = {};
    mObject             = {};
    mFrame              = {};
    mLights             = {};
    mDirty              = (1u << rhi::kSceneBlockCount) - 1;
    mPipelines.clear();
    for (rhi::Sampler& sampler : mSamplers) {
        sampler = {};
    }
    mProgramKey             = {};
    mProgram                = {};
    const uint32 ringFrames = device->HasPersistentBuffers() ? kPersistentRingFrames : 1;
    mVertexCapacity         = kVertexBytesPerFrame * ringFrames;
    mVertexOffset           = 0;
    ++mVertexLap;
    mIndexCapacity = kIndexBytesPerFrame * ringFrames;
    mIndexOffset   = 0;
    rhi::BufferDesc buffer;
    buffer.mSize  = mVertexCapacity;
    buffer.mBind  = rhi::BufferBind::Vertex;
    buffer.mUsage = rhi::BufferUsage::Dynamic;
    mVertexBuffer = device->CreateBuffer(buffer, nullptr);
    buffer.mSize  = mIndexCapacity;
    buffer.mBind  = rhi::BufferBind::Index;
    mIndexBuffer  = device->CreateBuffer(buffer, nullptr);

    const std::vector<uint16> patterns[] = {QuadIndices(), ShadowGridIndices()};
    static_assert(std::size(patterns) == static_cast<uint32>(scene3d::IndexPattern::Count));
    for (uint32 i = 0; i < std::size(patterns); ++i) {
        rhi::BufferDesc desc;
        desc.mSize   = static_cast<uint32>(patterns[i].size() * sizeof(uint16));
        desc.mBind   = rhi::BufferBind::Index;
        desc.mUsage  = rhi::BufferUsage::Static;
        mPatterns[i] = device->CreateBuffer(desc, patterns[i].data());
        if (!mPatterns[i].IsValid()) {
            return false;
        }
    }
    mDeviceThread = platform::CurrentThreadId();
    mStoreLap     = 0;
    return mVertexBuffer.IsValid() && mIndexBuffer.IsValid() && mConstants.Init(device, kConstantBytesPerFrame) && mMaterialStore.Init(device, kMaterialStoreBytes);
}

void Scene3D::Shutdown() {
    {
        const std::lock_guard<std::mutex> lock(mArenaMutex);
        for (StaticMeshArena* arena : mArenas) {
            for (uint32 chunk = 0; arena->IsUploaded() && mDevice && chunk < arena->GetChunkCount(); ++chunk) {
                mDevice->DestroyBuffer(arena->GetVertexBuffer(chunk));
                mDevice->DestroyBuffer(arena->GetIndexBuffer(chunk));
            }
            arena->DropBuffers();
        }
    }
    ReleaseDeferred();
    mConstants.Shutdown();
    mMaterialStore.Shutdown();
    const auto destroy = [this](rhi::Buffer& buffer) {
        if (mDevice && buffer.IsValid()) {
            mDevice->DestroyBuffer(buffer);
        }
        buffer = {};
    };
    mBatch.mVertices.clear();
    mBatch.mIndices.clear();
    mBatch.mVertexCount = 0;
    mLate->Clear();
    mDeferredPhase = DeferredPhase::Off;
    destroy(mVertexBuffer);
    destroy(mIndexBuffer);
    for (rhi::Buffer& pattern : mPatterns) {
        destroy(pattern);
    }
    mPipelines.clear();
    for (rhi::Sampler& sampler : mSamplers) {
        sampler = {};
    }
    mProgram = {};
    mDevice  = nullptr;
    mImages  = nullptr;
}

void Scene3D::SetWorld(const RenderMatrix& world) {
    ++rhi::gFrameCounters.mTransformCalls;
    mWorld = world;
}

void Scene3D::SetWorld(const Matrix& world) {
    SetWorld(ToRenderMatrix(world));
}

void Scene3D::SetView(const Matrix& view) {
    const RenderMatrix matrix = ToRenderMatrix(view);
    if (memcmp(mView.mCurrent.view, &matrix, sizeof(matrix)) != 0) {
        memcpy(Edit(mView, rhi::kSceneBlockView).view, &matrix, sizeof(matrix));
    }
}

void Scene3D::SetProjection(const RenderMatrix& projection) {
    if (memcmp(mView.mCurrent.proj, &projection, sizeof(projection)) != 0) {
        memcpy(Edit(mView, rhi::kSceneBlockView).proj, &projection, sizeof(projection));
    }
}

void Scene3D::SetAmbient(uint32 argb) {
    float color[4];
    SetColorArgb(color, argb);
    if (memcmp(mEnvironment.mCurrent.ambient, color, sizeof(color)) != 0) {
        memcpy(Edit(mEnvironment, rhi::kSceneBlockEnvironment).ambient, color, sizeof(color));
    }
}

void Scene3D::SetFogColor(uint32 argb) {
    float color[4];
    SetColorArgb(color, argb);
    if (memcmp(mEnvironment.mCurrent.fogColor, color, sizeof(color)) != 0) {
        memcpy(Edit(mEnvironment, rhi::kSceneBlockEnvironment).fogColor, color, sizeof(color));
    }
}

void Scene3D::SetFogRange(float start, float end) {
    const rhi::SceneEnvironmentConstants& current = mEnvironment.mCurrent;
    if (memcmp(&current.fogRange[0], &start, sizeof(start)) != 0 || memcmp(&current.fogRange[1], &end, sizeof(end)) != 0) {
        rhi::SceneEnvironmentConstants& edit = Edit(mEnvironment, rhi::kSceneBlockEnvironment);
        edit.fogRange[0]                     = start;
        edit.fogRange[1]                     = end;
    }
}

void Scene3D::SetLights(const rhi::LightConstants* lights, uint32 count) {
    assert(count <= rhi::kSceneMaxLights);
    std::copy_n(lights, count, mOwnLights);
    mOwnLightCount = count;
    PublishLights();
}

void Scene3D::SetCarriedLights(const rhi::LightConstants* lights, uint32 count) {
    assert(count <= rhi::kSceneMaxLights);
    std::copy_n(lights, count, mCarriedLights);
    mCarriedLightCount = count;
    PublishLights();
}

void Scene3D::PublishLights() {
    rhi::LightConstants all[rhi::kSceneMaxLights] {};
    memcpy(all, mOwnLights, mOwnLightCount * sizeof(rhi::LightConstants));
    const uint32 carried = std::min(mCarriedLightCount, rhi::kSceneMaxLights - mOwnLightCount);
    memcpy(all + mOwnLightCount, mCarriedLights, carried * sizeof(rhi::LightConstants));
    const uint32 count                            = mOwnLightCount + carried;
    const rhi::SceneEnvironmentConstants& current = mEnvironment.mCurrent;
    if (current.lightCount[0] != static_cast<int32>(count) || memcmp(current.lights, all, sizeof(all)) != 0) {
        rhi::SceneEnvironmentConstants& edit = Edit(mEnvironment, rhi::kSceneBlockEnvironment);
        memcpy(edit.lights, all, sizeof(all));
        edit.lightCount[0] = static_cast<int32>(count);
    }
}

void Scene3D::SetCabDimming(float own, float ceiling, bool cabView) {
    const rhi::SceneEnvironmentConstants& current = mEnvironment.mCurrent;
    const float view                              = cabView ? 1.0f : 0.0f;
    if (current.cabDimming[0] != own || current.cabDimming[1] != ceiling || current.cabDimming[2] != view) {
        rhi::SceneEnvironmentConstants& edit = Edit(mEnvironment, rhi::kSceneBlockEnvironment);
        edit.cabDimming[0]                   = own;
        edit.cabDimming[1]                   = ceiling;
        edit.cabDimming[2]                   = view;
    }
}

void Scene3D::SetBacklight(const float (&tint)[4], const float (&params)[4]) {
    const rhi::SceneEnvironmentConstants& current = mEnvironment.mCurrent;
    if (memcmp(current.dialTint, tint, sizeof(tint)) != 0 || memcmp(current.dialParams, params, sizeof(params)) != 0) {
        rhi::SceneEnvironmentConstants& edit = Edit(mEnvironment, rhi::kSceneBlockEnvironment);
        memcpy(edit.dialTint, tint, sizeof(tint));
        memcpy(edit.dialParams, params, sizeof(params));
    }
}

void Scene3D::SetViewport(const Rect* viewport) {
    mViewportSet = viewport != nullptr;
    if (viewport) {
        mViewport = *viewport;
    }
}

void Scene3D::SetEnvironmentTransform(const float* matrix, const float* camera) {
    rhi::SceneObjectConstants& object = mObject.mCurrent;
    float rows[4][4] {};
    for (uint32 row = 0; row < 4; ++row) {
        memcpy(rows[row], matrix + 3 * row, 3 * sizeof(float));
    }
    const float eye[4] = {camera[0], camera[1], camera[2], 0.0f};
    if (memcmp(object.envMatrix, rows, sizeof(rows)) != 0 || memcmp(object.envCamera, eye, sizeof(eye)) != 0) {
        rhi::SceneObjectConstants& edit = Edit(mObject, rhi::kSceneBlockObject);
        memcpy(edit.envMatrix, rows, sizeof(rows));
        memcpy(edit.envCamera, eye, sizeof(eye));
    }
}

bool Scene3D::IsDeviceThread() const {
    return platform::CurrentThreadId() == mDeviceThread;
}

void Scene3D::WriteObject(const RenderMatrix& world, bool normal, int32 uvCount, int32 meshFlags, int32 gbufferFlags) {
    const rhi::SceneObjectConstants& object = mObject.mCurrent;
    const int32 flags[4]                    = {gbufferFlags, normal ? 1 : 0, uvCount, meshFlags};
    if (memcmp(object.world, &world, sizeof(world)) != 0 || memcmp(object.flags, flags, sizeof(flags)) != 0) {
        rhi::SceneObjectConstants& edit = Edit(mObject, rhi::kSceneBlockObject);
        memcpy(edit.world, &world, sizeof(world));
        memcpy(edit.flags, flags, sizeof(flags));
    }
}

rhi::Sampler Scene3D::GetSampler(const scene3d::SamplerKey& key) {
    const uint32 index    = (key.mClampU ? 1u : 0u) | (key.mMagLinear ? 2u : 0u) | (key.mMinLinear ? 4u : 0u) | (key.mMipLinear ? 8u : 0u) | (key.mMipNone ? 16u : 0u) | (key.mClampV ? 32u : 0u);
    rhi::Sampler& sampler = mSamplers[index];
    if (!sampler.IsValid()) {
        rhi::SamplerDesc desc;
        desc.mMin      = key.mMinLinear ? rhi::Filter::Linear : rhi::Filter::Point;
        desc.mMag      = key.mMagLinear ? rhi::Filter::Linear : rhi::Filter::Point;
        desc.mMip      = key.mMipLinear ? rhi::Filter::Linear : rhi::Filter::Point;
        desc.mMipmaps  = !key.mMipNone;
        desc.mAddressU = key.mClampU ? rhi::Address::Clamp : rhi::Address::Wrap;
        desc.mAddressV = key.mClampV ? rhi::Address::Clamp : rhi::Address::Wrap;
        if (key.mMagLinear && key.mMinLinear && !key.mMipNone) {
            desc.mMaxAnisotropy = 16;
        }
        sampler = mDevice->CreateSampler(desc);
    }
    return sampler;
}

rhi::Pipeline Scene3D::GetPipeline(rhi::Program program, const rhi::VertexLayout& layout, uint32 layoutId, BlendMode blend, bool depthTest, bool depthWrite, rhi::CompareFunc func, rhi::CullMode cull, rhi::Topology topology) {
    // Прибавляемое светящееся не закрывает глубиной то, что рисуется после него
    if (blend == BlendMode::Add) {
        depthWrite = false;
    }
    const uint32 states = (blend == BlendMode::Alpha ? 1u << 3 : 0u) | (depthTest ? 1u << 4 : 0u) | (depthWrite ? 1u << 5 : 0u) | (static_cast<uint32>(func) << 6) | (static_cast<uint32>(cull) << 9) |
                          (static_cast<uint32>(topology) << 11) | (layoutId << 14) | (mDepthOnly ? 1u << 24 : 0u) | (blend == BlendMode::Add ? 1u << 25 : 0u) | (mRasterVariant << kRasterVariantShift);
    const uint64 key = states | (static_cast<uint64>(program.mId) << 32);
    auto found       = mPipelines.find(key);
    if (found != mPipelines.end()) {
        return found->second;
    }
    rhi::PipelineDesc desc;
    desc.mProgram = program;
    desc.mLayout  = layout;
    if (blend == BlendMode::Alpha) {
        desc.mBlend = AlphaBlend();
    } else if (blend == BlendMode::Add) {
        desc.mBlend = AdditiveBlend();
    }
    if (mDepthOnly) {
        desc.mBlend.mWriteMask = 0;
    }
    if (mRasterVariant != 0) {
        desc.mRaster = mRasterVariants[mRasterVariant];
    }
    desc.mDepth.mTest            = depthTest;
    desc.mDepth.mWrite           = depthWrite;
    desc.mDepth.mFunc            = func;
    desc.mRaster.mCull           = cull;
    desc.mTopology               = topology;
    const rhi::Pipeline pipeline = mDevice->CreatePipeline(desc);
    mPipelines[key]              = pipeline;
    return pipeline;
}

void Scene3D::ResetShadowRaster() {
    mRasterVariant  = 0;
    mShadowTwoSided = false;
}

// Варианты копятся, пока ползунки смещений двигаются; переполненная таблица
// сбрасывается вместе с кэшем конвейеров: устройство отдаёт прежние объекты по
// тем же описаниям
void Scene3D::SetShadowRaster(int32 depthBias, float slopeBias, bool depthClip, bool twoSided) {
    mShadowTwoSided = twoSided;
    rhi::RasterState raster;
    raster.mDepthBias = depthBias;
    raster.mSlopeBias = slopeBias;
    raster.mDepthClip = depthClip;
    if (raster.mDepthBias == 0 && raster.mSlopeBias == 0.0f && raster.mDepthClip) {
        mRasterVariant = 0;
        return;
    }
    if (mRasterVariants.empty()) {
        mRasterVariants.emplace_back();
    }
    for (uint32 i = 1; i < mRasterVariants.size(); ++i) {
        const rhi::RasterState& known = mRasterVariants[i];
        if (known.mDepthBias == raster.mDepthBias && known.mSlopeBias == raster.mSlopeBias && known.mDepthClip == raster.mDepthClip) {
            mRasterVariant = i;
            return;
        }
    }
    if (mRasterVariants.size() > kMaxRasterVariants) {
        FlushBatch();
        mRasterVariants.resize(1);
        mPipelines.clear();
    }
    mRasterVariants.push_back(raster);
    mRasterVariant = static_cast<uint32>(mRasterVariants.size() - 1);
}

bool Scene3D::GetCurrentView(RenderMatrix& view, RenderMatrix& projection, Rect& viewport) const {
    memcpy(&view, mView.mCurrent.view, sizeof(view));
    memcpy(&projection, mView.mCurrent.proj, sizeof(projection));
    viewport = mViewport;
    return mViewportSet;
}

rhi::Program Scene3D::GetProgram(const rhi::SceneShaderKey& key) {
    if (!mProgram.IsValid() || !(key == mProgramKey)) {
        mProgramKey = key;
        mProgram    = mDevice->CreateSceneProgram(key);
    }
    return mProgram;
}

bool Scene3D::BindConstants(rhi::Buffer materialBuffer, uint32 materialOffset) {
    const BlockRef blocks[rhi::kSceneBlockCount + 1] = {Ref(mView), Ref(mEnvironment), Ref(mMaterial), Ref(mObject), Ref(mFrame), Ref(mLights)};
    const uint32 blockCount                          = mDeferredPhase == DeferredPhase::Late ? rhi::kSceneBlockCount + 1 : rhi::kSceneBlockCount;
    // Блок материала из хранилища: в кольцо не идёт, следующая отрисовка из
    // кольца заливает свой
    const uint32 ringBlocks = materialBuffer.IsValid() ? ~(1u << rhi::kSceneBlockMaterial) : ~0u;
    if (materialBuffer.IsValid()) {
        mMaterial.mValid = false;
    }
    uint32 changed = 0;
    uint32 bytes   = 0;
    for (uint32 i = 0; i < blockCount; ++i) {
        const BlockRef& block = blocks[i];
        // Недействительный блок заливается и без грязного бита: его прежний
        // участок мог уйти с прошлым кругом кольца
        if (!(ringBlocks & (1u << i)) || (!(mDirty & (1u << i)) && *block.mValid)) {
            continue;
        }
        if (*block.mValid && memcmp(block.mCurrent, block.mUploaded, block.mSize) == 0) {
            ++rhi::gFrameCounters.mConstantSkips;
            continue;
        }
        changed |= 1u << i;
        bytes += mConstants.Align(block.mSize);
    }
    mDirty &= ~ringBlocks;
    // Новый круг кольца сбрасывает прежние участки: заливаются все блоки
    if (changed != 0 && mConstants.WillRestart(bytes)) {
        bytes = 0;
        for (uint32 i = 0; i < blockCount; ++i) {
            if (ringBlocks & (1u << i)) {
                changed |= 1u << i;
                bytes += mConstants.Align(blocks[i].mSize);
            } else {
                mMaterial.mValid = false;
            }
        }
    }
    if (changed != 0) {
        uint32 offset     = 0;
        uint8* const data = mConstants.Map(bytes, &offset);
        if (!data) {
            mDirty = changed;
            return false;
        }
        uint32 position = 0;
        for (uint32 i = 0; i < blockCount; ++i) {
            const BlockRef& block = blocks[i];
            if (!(changed & (1u << i))) {
                continue;
            }
            memcpy(data + position, block.mCurrent, block.mSize);
            memcpy(block.mUploaded, block.mCurrent, block.mSize);
            *block.mOffset = offset + position;
            *block.mValid  = true;
            position += mConstants.Align(block.mSize);
            ++rhi::gFrameCounters.mConstantUploads;
            rhi::gFrameCounters.mConstantBytes += block.mSize;
        }
        mConstants.Unmap();
    }
    for (uint32 i = 0; i < blockCount; ++i) {
        if (ringBlocks & (1u << i)) {
            mDevice->SetConstantBuffer(rhi::kStageVertex | rhi::kStagePixel, i, mConstants.GetBuffer(), *blocks[i].mOffset, blocks[i].mSize);
        } else {
            mDevice->SetConstantBuffer(rhi::kStageVertex | rhi::kStagePixel, i, materialBuffer, materialOffset, blocks[i].mSize);
        }
    }
    return true;
}

// Стадии сверх эмулируемых четырёх не рисуются; за последней описанной - выключенные
void Scene3D::FillMaterial(const MaterialDesc& desc, const uint8* present, bool areaInBlock, rhi::SceneMaterialConstants& c) {
    c = {};
    if (desc.mHasTextureFactor) {
        const uint32 factor = desc.mTextureFactor;
        c.textureFactor[0]  = ((factor >> 16) & 0xFF) / 255.0f;
        c.textureFactor[1]  = ((factor >> 8) & 0xFF) / 255.0f;
        c.textureFactor[2]  = (factor & 0xFF) / 255.0f;
        c.textureFactor[3]  = ((factor >> 24) & 0xFF) / 255.0f;
    }
    for (uint32 stage = 0; stage < rhi::kSceneStages; ++stage) {
        StageDesc st;
        if (stage < desc.mStageCount && desc.mStages[stage].mKind == StageKind::Texture) {
            st = desc.mStages[stage];
        }
        c.stageOp[stage][0]  = st.mColorOp;
        c.stageOp[stage][1]  = st.mColorArg1;
        c.stageOp[stage][2]  = st.mColorArg2;
        c.stageOp[stage][3]  = st.mAlphaOp;
        c.stageArg[stage][0] = st.mAlphaArg1;
        c.stageArg[stage][1] = st.mAlphaArg2;
        c.stageArg[stage][2] = st.mTexCoord;
        c.stageArg[stage][3] = present[stage];
        memcpy(c.stageBump[stage], st.mBump, sizeof(st.mBump));
    }
    SetColor(c.diffuse, desc.mMaterial.mDiffuse);
    SetColor(c.ambient, desc.mMaterial.mAmbient);
    SetColor(c.specular, desc.mMaterial.mSpecular);
    SetColor(c.emissive, desc.mMaterial.mEmissive);
    c.params[0] = desc.mMaterial.mPower;
    if (areaInBlock) {
        c.params[1] = desc.mFog == scene3d::FogMode::On ? 1.0f : 0.0f;
        c.flags[1]  = 1;
    }
    c.sources[0] = desc.mLit ? MATSRC_MATERIAL : MATSRC_COLOR1;
    c.sources[1] = MATSRC_MATERIAL;
    c.sources[2] = desc.mLit ? MATSRC_MATERIAL : MATSRC_COLOR1;
    c.sources[3] = MATSRC_MATERIAL;
    c.flags[0]   = 1;
    if (desc.mDialMask) {
        c.flags[3] |= rhi::kSceneMaterialDial;
    }
    // Смешиваемая текстура с записью глубины: полностью прозрачные точки (дым, края вывесок)
    // не пишут глубину и не закрывают то, что рисуется за ними позже. Цвет не меняется: при
    // смешивании по альфе такая точка ничего не добавляет
    bool textured = false;
    for (uint32 stage = 0; stage < rhi::kSceneStages; ++stage) {
        textured = textured || present[stage] != 0;
    }
    if (textured && desc.mBlend && !desc.mBlendLayerOnly && desc.mDepth == scene3d::DepthMode::TestWrite) {
        c.flags[2]    = 1;
        c.alphaRef[0] = kTransparentAlpha;
    }
}

// G-проход берёт текстуры видом sRGB; если вида нет хотя бы у одной стадии
// (кроме карты смещений, она не переводится), все стадии читаются без вида
bool Scene3D::PrepareStages(const MaterialDesc& material, rhi::Texture* textures, rhi::Sampler* samplers, uint8* present, int32* gbufferFlags) {
    rhi::Texture views[rhi::kSceneStages] {};
    bool allViews = true;
    for (uint32 stage = 0; stage < rhi::kSceneStages; ++stage) {
        scene3d::SamplerKey sampler;
        if (stage < material.mStageCount && material.mStages[stage].mKind == StageKind::Texture) {
            const StageDesc& st = material.mStages[stage];
            if (CpuSurface* const surface = static_cast<CpuSurface*>(st.mTexture)) {
                if (mImages->PrepareCanvasImage(*surface)) {
                    textures[stage] = surface->mImage.GetTexture();
                    present[stage]  = surface->mHasColorKey ? 2 : 1;
                    views[stage]    = st.mColorOp == TEXOP_BUMPENVMAP ? textures[stage] : surface->mImage.GetSrgbView();
                    allViews        = allViews && views[stage].IsValid();
                } else if (surface->mWidth != 0 && surface->mHeight != 0) {
                    return false;
                }
            }
            sampler.mClampU    = st.mClampU;
            sampler.mClampV    = st.mClampV;
            sampler.mMagLinear = st.mLinear;
            sampler.mMinLinear = st.mLinear;
            sampler.mMipLinear = st.mMipLinear;
        }
        samplers[stage] = GetSampler(sampler);
    }
    if (gbufferFlags) {
        if (allViews) {
            for (uint32 stage = 0; stage < rhi::kSceneStages; ++stage) {
                textures[stage] = views[stage];
            }
        } else {
            *gbufferFlags |= scene3d::kGObjectLinearTextures;
        }
    }
    return true;
}

void Scene3D::ResolveDepth(scene3d::DepthMode mode, bool* test, bool* write, rhi::CompareFunc* func) {
    switch (mode) {
        case scene3d::DepthMode::TestWrite:
            *test  = true;
            *write = true;
            *func  = rhi::CompareFunc::LessEqual;
            break;
        case scene3d::DepthMode::TestNoWrite:
            *test  = true;
            *write = false;
            *func  = rhi::CompareFunc::LessEqual;
            break;
        case scene3d::DepthMode::Off:
            *test  = false;
            *write = false;
            *func  = rhi::CompareFunc::Always;
            break;
    }
}

// Очередь 2D в G-фазе ждёт приведения света: она рисуется поверх кадра
bool Scene3D::BeginDraw(const MaterialDesc& material, rhi::Texture* textures, rhi::Sampler* samplers, uint8* present, int32* gbufferFlags) {
    if (gCanvas.HasPending() && mDeferredPhase == DeferredPhase::Off) {
        gCanvas.Flush();
    }
    return PrepareStages(material, textures, samplers, present, gbufferFlags);
}

rhi::CullMode Scene3D::DrawCull(scene3d::CullOverride drawCull) const {
    return mShadowTwoSided ? rhi::CullMode::None : ResolveCull(drawCull, mCull);
}

bool Scene3D::SkipDepthOnly(const MaterialDesc& material) const {
    return mDepthOnly && (material.mDepth != scene3d::DepthMode::TestWrite || (material.mBlend && !material.mBlendLayerOnly));
}

// Непрозрачное с записью глубины - в G-буфер, прочее - в отложенный список
Scene3D::DrawClass Scene3D::Classify(const MaterialDesc& material, bool lit) const {
    if (mDeferredPhase == DeferredPhase::Late) {
        return DrawClass::LateHdr;
    }
    if (mDeferredPhase != DeferredPhase::GBuffer) {
        return DrawClass::Forward;
    }
    if (material.mDepth != scene3d::DepthMode::TestWrite || (material.mBlend && !material.mBlendLayerOnly)) {
        return DrawClass::Late;
    }
    return material.mLit && lit ? DrawClass::GLit : DrawClass::GUnlit;
}

Scene3D::DrawClass Scene3D::ClassifyDynamic(const MaterialDesc& material, const scene3d::DynamicDraw& draw, bool lit) const {
    const DrawClass drawClass = Classify(material, lit);
    return drawClass == DrawClass::GUnlit && draw.mFoliage ? DrawClass::GLit : drawClass;
}

bool Scene3D::WritesGBuffer(const MaterialDesc& material) const {
    const DrawClass drawClass = Classify(material, false);
    return drawClass == DrawClass::GLit || drawClass == DrawClass::GUnlit;
}

int32 Scene3D::DrawFlags(DrawClass drawClass, const MaterialDesc& material, bool lit, bool foliage) const {
    if (drawClass == DrawClass::GLit) {
        if (foliage) {
            return GFoliageFlags();
        }
        const int32 wet = material.mEnvReflect && mWetReflections ? scene3d::kGObjectWet | (material.mEnvStage << scene3d::kGObjectEnvStageShift) : 0;
        return GLitFlags() | wet | WaterFlags(material);
    }
    if (drawClass == DrawClass::GUnlit) {
        return WaterFlags(material);
    }
    if (drawClass == DrawClass::LateHdr) {
        return LateHdrFlags(material, lit) | (material.mEmissive ? 0 : WaterFlags(material));
    }
    return 0;
}

int32 Scene3D::WaterFlags(const MaterialDesc& material) const {
    return material.mWaterReflect && mWaterReflections ? scene3d::kGObjectWaterEnv | (material.mEnvStage << scene3d::kGObjectEnvStageShift) : 0;
}

uint32 Scene3D::SurfaceKeyFlags(int32 gbufferFlags, bool gbuffer, bool hdr) const {
    if ((gbuffer || hdr) && (gbufferFlags & scene3d::kGObjectWaterEnv) != 0) {
        return rhi::kSceneWater;
    }
    if (gbuffer && mPuddles && (gbufferFlags & scene3d::kGObjectWet) != 0) {
        return rhi::kScenePuddles;
    }
    return 0;
}

// Светящееся прибавляется к свету сцены
Scene3D::BlendMode Scene3D::ResolveBlend(const MaterialDesc& material, DrawClass drawClass) {
    switch (drawClass) {
        case DrawClass::GLit:
        case DrawClass::GUnlit:
            return BlendMode::Off;
        case DrawClass::LateHdr:
            if (material.mEmissive) {
                return BlendMode::Add;
            }
            break;
        case DrawClass::Forward:
        case DrawClass::Late:
            break;
    }
    return material.mBlend ? BlendMode::Alpha : BlendMode::Off;
}

int32 Scene3D::LateHdrFlags(const MaterialDesc& material, bool lit) {
    if (material.mEmissive) {
        return scene3d::kGObjectEmissive;
    }
    return material.mLit && lit ? scene3d::kGObjectLit | scene3d::kGObjectSpecular : 0;
}

void Scene3D::CountClass(DrawClass drawClass) {
    rhi::DeferredCounters& counters = rhi::gFrameCounters.mDeferred;
    switch (drawClass) {
        case DrawClass::GLit:
            ++counters.mGLit;
            break;
        case DrawClass::GUnlit:
            ++counters.mGUnlit;
            break;
        case DrawClass::Late:
            ++counters.mLate;
            break;
        case DrawClass::Forward:
        case DrawClass::LateHdr:
            break;
    }
}

uint32 Scene3D::AreaFlags(const MaterialDesc& material) {
    return (material.mFog == scene3d::FogMode::On ? 1u : 0u) | 2u;
}

bool Scene3D::WriteRing(rhi::Buffer buffer, uint32 capacity, uint32* cursor, uint32* laps, uint32 align, const void* data, uint32 bytes, uint32* offset, uint32* counter) {
    if (bytes > capacity) {
        return false;
    }
    uint32 start = (*cursor + align - 1) / align * align;
    if (start + bytes > capacity) {
        start = 0;
        ++rhi::gFrameCounters.mSceneRingWraps;
        if (laps) {
            ++*laps;
        }
    }
    void* const mapped = mDevice->MapBuffer(buffer, start, bytes, start == 0 ? rhi::MapMode::Discard : rhi::MapMode::NoOverwrite);
    if (!mapped) {
        return false;
    }
    memcpy(mapped, data, bytes);
    mDevice->UnmapBuffer(buffer);
    *cursor = start + bytes;
    *offset = start;
    *counter += bytes;
    return true;
}

void Scene3D::SubmitDraw(const Submit& submit, const rhi::Texture* textures, const rhi::Sampler* samplers) {
    rhi::SwitchSection(rhi::kSectionBind);
    if (!gFrameRenderer.Bind3D(submit.mViewport)) {
        return;
    }
    mDevice->SetPipeline(submit.mPipeline);
    mDevice->SetVertexBuffer(submit.mVertexBuffer, submit.mStride);
    if (submit.mIndexCount != 0) {
        mDevice->SetIndexBuffer(submit.mIndexBuffer);
    }
    rhi::SwitchSection(rhi::kSectionUpload);
    if (!BindConstants(submit.mMaterialBuffer, submit.mMaterialOffset)) {
        return;
    }
    rhi::SwitchSection(rhi::kSectionBind);
    mDevice->SetTextures(0, rhi::kSceneStages, textures);
    mDevice->SetSamplers(0, rhi::kSceneStages, samplers);
    if ((mObject.mCurrent.flags[0] & scene3d::kGObjectWaterEnv) != 0) {
        gDeferredRenderer.BindWaterReflections();
    } else if (mPuddles && mDeferredPhase == DeferredPhase::GBuffer && (mObject.mCurrent.flags[0] & scene3d::kGObjectWet) != 0) {
        gDeferredRenderer.BindPuddles();
    }
    rhi::SwitchSection(rhi::kSectionDraw);
    ++rhi::gFrameCounters.mDraws3D;
    rhi::gFrameCounters.mVertices3D += submit.mVertexCount;
    if (submit.mIndexCount == 0) {
        mDevice->Draw(submit.mVertexCount, submit.mBaseVertex);
    } else {
        rhi::gFrameCounters.mIndices3D += submit.mIndexCount;
        mDevice->DrawIndexed(submit.mIndexCount, submit.mFirstIndex, static_cast<int32>(submit.mBaseVertex), submit.mVertexCount);
    }
}

void Scene3D::DrawDynamic(const MaterialDesc& material, const scene3d::DynamicDraw& draw) {
    FlushBatch();
    const bool lit = scene3d::FormatLit(draw.mFormat);
    if (!mDevice || draw.mVertexCount == 0 || (material.mLit && !lit) || !gFrameRenderer.HasScene()) {
        return;
    }
    const DrawClass drawClass = ClassifyDynamic(material, draw, lit);
    CountClass(drawClass);
    if (drawClass == DrawClass::Late) {
        RecordLate(material, &draw, nullptr, false, lit);
        // Глубина без цвета той же вершинной стадией, что у проигрывания: оно
        // проходит LessEqual по своей же глубине
        if (draw.mDepthInOrder && !mDepthOnly && material.mDepth == scene3d::DepthMode::TestWrite) {
            mDepthOnly = true;
            SubmitDynamic(material, draw, DrawClass::GUnlit, lit);
            mDepthOnly = false;
        }
        return;
    }
    if (SkipDepthOnly(material)) {
        return;
    }
    SubmitDynamic(material, draw, drawClass, lit);
}

void Scene3D::SubmitDynamic(const MaterialDesc& material, const scene3d::DynamicDraw& draw, DrawClass drawClass, bool lit) {
    const bool gbuffer = drawClass == DrawClass::GLit || drawClass == DrawClass::GUnlit;
    const bool hdr     = drawClass == DrawClass::LateHdr;
    rhi::DeviceTimeScope timeScope(rhi::kSectionPrepare);
    rhi::Texture textures[rhi::kSceneStages] {};
    rhi::Sampler samplers[rhi::kSceneStages] {};
    uint8 present[rhi::kSceneStages] {};
    int32 gbufferFlags = DrawFlags(drawClass, material, lit, draw.mFoliage);
    if (hdr && draw.mDepthInOrder) {
        gbufferFlags |= scene3d::kGObjectWater;
    }
    if (!BeginDraw(material, textures, samplers, present, gbuffer || hdr ? &gbufferFlags : nullptr)) {
        return;
    }

    rhi::SceneShaderKey key;
    if (draw.mFormat == scene3d::VertexFormat::PositionColorUv) {
        FillMaterial(material, present, true, EditMaterial());
        PrepareObject(false, 0, 0, gbufferFlags);
        key = rhi::MakeSceneShaderKey(mMaterial.mCurrent, false);
        key.mFlags |= rhi::kSceneVertexColor;
    } else {
        const uint32 area = AreaFlags(material);
        FillMaterial(material, present, false, EditMaterial());
        PrepareObject(lit, draw.mUvCount, static_cast<int32>(area), gbufferFlags);
        key = rhi::MakeSceneShaderKey(mMaterial.mCurrent, false);
        key.mFlags |= (lit ? rhi::kSceneVertexMesh : rhi::kSceneVertexMeshColor) | AreaKeyFlags(area);
    }
    if (gbuffer) {
        key.mFlags |= rhi::kSceneGBuffer;
    } else if (hdr) {
        key.mFlags |= rhi::kSceneForwardHdr;
    }
    key.mFlags |= SurfaceKeyFlags(gbufferFlags, gbuffer, hdr);
    const rhi::Program program = GetProgram(key);
    if (!program.IsValid()) {
        return;
    }
    bool depthTest      = false;
    bool depthWrite     = false;
    rhi::CompareFunc fn = rhi::CompareFunc::Always;
    ResolveDepth(material.mDepth, &depthTest, &depthWrite, &fn);
    uint32 layoutId                 = 0;
    const rhi::VertexLayout& layout = FormatLayout(draw.mFormat, &layoutId);
    const rhi::CullMode cull        = DrawCull(draw.mCull);

    Submit submit;
    submit.mPipeline     = GetPipeline(program, layout, layoutId, ResolveBlend(material, drawClass), depthTest, depthWrite, fn, cull, draw.mTopology);
    submit.mVertexBuffer = mVertexBuffer;
    submit.mStride       = layout.mStride;
    submit.mVertexCount  = draw.mVertexCount;
    submit.mIndexCount   = draw.mIndexCount;
    submit.mViewport     = GetViewport();

    rhi::SwitchSection(rhi::kSectionUpload);
    uint32 offset = 0;
    if (draw.mSource) {
        if (!PrepareFrameVertices(draw, layout.mStride)) {
            return;
        }
        submit.mBaseVertex = draw.mSource->mBaseVertex;
    } else {
        if (!WriteRing(mVertexBuffer, mVertexCapacity, &mVertexOffset, &mVertexLap, layout.mStride, draw.mVertices, draw.mVertexCount * layout.mStride, &offset, &rhi::gFrameCounters.mSceneVertexBytes)) {
            return;
        }
        submit.mBaseVertex = offset / layout.mStride;
    }
    if (draw.mIndexCount != 0 && draw.mIndices) {
        if (!WriteRing(mIndexBuffer, mIndexCapacity, &mIndexOffset, nullptr, sizeof(uint16), draw.mIndices, draw.mIndexCount * sizeof(uint16), &offset, &rhi::gFrameCounters.mSceneIndexBytes)) {
            return;
        }
        submit.mIndexBuffer = mIndexBuffer;
        submit.mFirstIndex  = offset / sizeof(uint16);
    } else if (draw.mIndexCount != 0) {
        if (!draw.mIndexBuffer.IsValid()) {
            return;
        }
        submit.mIndexBuffer = draw.mIndexBuffer;
        submit.mFirstIndex  = draw.mFirstIndex;
    }
    assert(!draw.mSource || IsFrameCurrent(*draw.mSource));
    SubmitDraw(submit, textures, samplers);
}

bool Scene3D::PrepareFrameVertices(const scene3d::DynamicDraw& draw, uint32 stride) {
    scene3d::FrameVertices& chunk = *draw.mSource;
    if (IsFrameCurrent(chunk) && chunk.mFormat == draw.mFormat && chunk.mCount == draw.mVertexCount) {
        return true;
    }
    chunk.mFrame  = 0;
    uint32 offset = 0;
    if (!WriteRing(mVertexBuffer, mVertexCapacity, &mVertexOffset, &mVertexLap, stride, draw.mVertices, draw.mVertexCount * stride, &offset, &rhi::gFrameCounters.mSceneVertexBytes)) {
        return false;
    }
    chunk.mFormat     = draw.mFormat;
    chunk.mBaseVertex = offset / stride;
    chunk.mCount      = draw.mVertexCount;
    chunk.mFrame      = mFrameSerial;
    chunk.mLap        = mVertexLap;
    return true;
}

void Scene3D::DrawStatic(const MaterialDesc& material, const scene3d::StaticDraw& draw) {
    FlushBatch();
    if (!mDevice || draw.mVertexCount == 0 || !gFrameRenderer.HasScene()) {
        return;
    }
    const bool lit            = scene3d::MeshLayoutLit(draw.mLayout);
    const DrawClass drawClass = Classify(material, lit);
    CountClass(drawClass);
    if (drawClass == DrawClass::Late) {
        RecordLate(material, nullptr, &draw, false, lit);
        return;
    }
    const bool gbuffer = drawClass == DrawClass::GLit || drawClass == DrawClass::GUnlit;
    const bool hdr     = drawClass == DrawClass::LateHdr;
    if (SkipDepthOnly(material)) {
        return;
    }
    rhi::DeviceTimeScope timeScope(rhi::kSectionPrepare);
    rhi::Texture textures[rhi::kSceneStages] {};
    rhi::Sampler samplers[rhi::kSceneStages] {};
    uint8 present[rhi::kSceneStages] {};
    int32 gbufferFlags = DrawFlags(drawClass, material, lit, false);
    if (!BeginDraw(material, textures, samplers, present, gbuffer || hdr ? &gbufferFlags : nullptr)) {
        return;
    }
    const uint32 area = AreaFlags(material);
    const uint32 fade = draw.mFade != 0xFF ? 4u | (static_cast<uint32>(draw.mFade) << 8) : 0u;
    PrepareObject(lit, draw.mUvCount, static_cast<int32>(area | fade), gbufferFlags);

    Submit submit;
    rhi::Program program;
    if (draw.mSlot && !hdr && PrepareSlot(material, present, draw)) {
        scene3d::MaterialSlot& slot = *draw.mSlot;
        const uint32 surface        = SurfaceKeyFlags(gbufferFlags, gbuffer, false);
        const uint32 variant        = area | (gbuffer ? 4u : 0u) | (surface == rhi::kScenePuddles ? 8u : 0u) | (surface == rhi::kSceneWater ? 16u : 0u);
        if (!slot.mPrograms[variant].IsValid()) {
            rhi::SceneShaderKey key = slot.mKey;
            key.mFlags |= AreaKeyFlags(area) | (gbuffer ? rhi::kSceneGBuffer : 0u) | surface;
            slot.mPrograms[variant] = GetProgram(key);
        }
        program                = slot.mPrograms[variant];
        submit.mMaterialBuffer = mMaterialStore.GetBuffer();
        submit.mMaterialOffset = slot.mOffset;
    } else {
        FillStaticMaterial(material, present, draw, EditMaterial());
        rhi::SceneShaderKey key = rhi::MakeSceneShaderKey(mMaterial.mCurrent, draw.mVertexSpecular);
        key.mFlags |= (lit ? rhi::kSceneVertexMesh : rhi::kSceneVertexMeshColor) | (draw.mUvAnimation ? rhi::kSceneUvAnimated : 0u) | AreaKeyFlags(area) | (gbuffer ? rhi::kSceneGBuffer : 0u) | (hdr ? rhi::kSceneForwardHdr : 0u) | SurfaceKeyFlags(gbufferFlags, gbuffer, hdr);
        program = GetProgram(key);
    }
    if (!program.IsValid()) {
        return;
    }
    bool depthTest      = false;
    bool depthWrite     = false;
    rhi::CompareFunc fn = rhi::CompareFunc::Always;
    ResolveDepth(material.mDepth, &depthTest, &depthWrite, &fn);
    const rhi::VertexLayout& layout = MeshLayoutDesc(draw.mLayout);
    const rhi::CullMode cull        = DrawCull(draw.mCull);
    submit.mPipeline                = GetPipeline(program, layout, kLayoutMeshFirst + static_cast<uint32>(draw.mLayout), ResolveBlend(material, drawClass), depthTest, depthWrite, fn, cull, rhi::Topology::Triangles);
    submit.mVertexBuffer            = draw.mVertexBuffer;
    submit.mStride                  = layout.mStride;
    submit.mIndexBuffer             = draw.mIndexBuffer;
    submit.mBaseVertex              = draw.mBaseVertex;
    submit.mVertexCount             = draw.mVertexCount;
    submit.mFirstIndex              = draw.mFirstIndex;
    submit.mIndexCount              = draw.mIndexCount;
    submit.mViewport                = GetViewport();
    SubmitDraw(submit, textures, samplers);
}

bool Scene3D::SameBatchState(const rhi::SceneMaterialConstants& material, rhi::Pipeline pipeline, const rhi::Texture* textures, const rhi::Sampler* samplers) const {
    if (pipeline.mId != mBatch.mPipeline.mId || mViewportSet != mBatch.mViewportSet || (mViewportSet && memcmp(&mViewport, &mBatch.mViewport, sizeof(mViewport)) != 0)) {
        return false;
    }
    for (uint32 stage = 0; stage < rhi::kSceneStages; ++stage) {
        if (textures[stage].mId != mBatch.mTextures[stage].mId || samplers[stage].mId != mBatch.mSamplers[stage].mId) {
            return false;
        }
    }
    return memcmp(&material, &mBatch.mMaterial, sizeof(material)) == 0 && memcmp(&mWorld, &mBatch.mWorld, sizeof(mWorld)) == 0;
}

void Scene3D::DrawBatched(const MaterialDesc& material, const scene3d::DynamicDraw& draw) {
    const bool meshColor = draw.mFormat == scene3d::VertexFormat::Color2;
    assert((draw.mFormat == scene3d::VertexFormat::PositionColorUv || meshColor) && draw.mTopology == rhi::Topology::Triangles && draw.mIndices);
    if (!mDevice || draw.mVertexCount == 0 || draw.mIndexCount == 0 || material.mLit || !gFrameRenderer.HasScene()) {
        return;
    }
    if (draw.mVertexCount > kBatchMaxVertices || draw.mIndexCount > kBatchMaxIndices) {
        DrawDynamic(material, draw);
        return;
    }
    const DrawClass drawClass = ClassifyDynamic(material, draw, false);
    CountClass(drawClass);
    if (drawClass == DrawClass::Late) {
        RecordLate(material, &draw, nullptr, true, false);
        return;
    }
    const bool gbuffer = drawClass == DrawClass::GLit || drawClass == DrawClass::GUnlit;
    const bool hdr     = drawClass == DrawClass::LateHdr;
    if (SkipDepthOnly(material)) {
        return;
    }
    rhi::DeviceTimeScope timeScope(rhi::kSectionPrepare);
    rhi::Texture textures[rhi::kSceneStages] {};
    rhi::Sampler samplers[rhi::kSceneStages] {};
    uint8 present[rhi::kSceneStages] {};
    int32 gbufferFlags = DrawFlags(drawClass, material, false, draw.mFoliage);
    if (!BeginDraw(material, textures, samplers, present, gbuffer || hdr ? &gbufferFlags : nullptr)) {
        return;
    }
    // Вершины с двумя наборами UV берут туман и блик из блока объекта, как меши
    const uint32 area = meshColor ? AreaFlags(material) : 0u;
    rhi::SceneMaterialConstants constants;
    FillMaterial(material, present, !meshColor, constants);
    // Вершинная программа цвета не читает цвета, степень блика и источники
    // материала: соседние частицы с разной прозрачностью сливаются
    memset(constants.diffuse, 0, sizeof(constants.diffuse));
    memset(constants.ambient, 0, sizeof(constants.ambient));
    memset(constants.specular, 0, sizeof(constants.specular));
    memset(constants.emissive, 0, sizeof(constants.emissive));
    memset(constants.sources, 0, sizeof(constants.sources));
    constants.params[0]     = 0.0f;
    constants.params[2]     = 0.0f;
    constants.params[3]     = 0.0f;
    rhi::SceneShaderKey key = rhi::MakeSceneShaderKey(constants, false);
    key.mFlags |= (meshColor ? rhi::kSceneVertexMeshColor | AreaKeyFlags(area) : rhi::kSceneVertexColor) | (gbuffer ? rhi::kSceneGBuffer : 0u) | (hdr ? rhi::kSceneForwardHdr : 0u) | SurfaceKeyFlags(gbufferFlags, gbuffer, hdr);
    const rhi::Program program = GetProgram(key);
    if (!program.IsValid()) {
        return;
    }
    bool depthTest      = false;
    bool depthWrite     = false;
    rhi::CompareFunc fn = rhi::CompareFunc::Always;
    ResolveDepth(material.mDepth, &depthTest, &depthWrite, &fn);
    uint32 layoutId                 = 0;
    const rhi::VertexLayout& layout = FormatLayout(draw.mFormat, &layoutId);
    const rhi::CullMode cull        = DrawCull(draw.mCull);
    const rhi::Pipeline pipeline    = GetPipeline(program, layout, layoutId, ResolveBlend(material, drawClass), depthTest, depthWrite, fn, cull, rhi::Topology::Triangles);
    const int32 uvCount             = meshColor ? draw.mUvCount : 0;
    const int32 meshFlags           = static_cast<int32>(area);
    if (HasBatch() && (mBatch.mVertexCount + draw.mVertexCount > kBatchMaxVertices || mBatch.mIndices.size() + draw.mIndexCount > kBatchMaxIndices ||
                          !SameBatchState(constants, pipeline, textures, samplers) || mBatch.mGBufferFlags != gbufferFlags || mBatch.mUvCount != uvCount || mBatch.mMeshFlags != meshFlags)) {
        FlushBatch();
    }
    if (!HasBatch()) {
        mBatch.mFormat       = draw.mFormat;
        mBatch.mGBufferFlags = gbufferFlags;
        mBatch.mUvCount      = uvCount;
        mBatch.mMeshFlags    = meshFlags;
        mBatch.mMaterial     = constants;
        mBatch.mWorld        = mWorld;
        mBatch.mPipeline     = pipeline;
        mBatch.mViewport     = mViewport;
        mBatch.mViewportSet  = mViewportSet;
        for (uint32 stage = 0; stage < rhi::kSceneStages; ++stage) {
            mBatch.mTextures[stage] = textures[stage];
            mBatch.mSamplers[stage] = samplers[stage];
        }
    }
    const uint8* const vertices = static_cast<const uint8*>(draw.mVertices);
    mBatch.mVertices.insert(mBatch.mVertices.end(), vertices, vertices + draw.mVertexCount * layout.mStride);
    const uint16 base = static_cast<uint16>(mBatch.mVertexCount);
    for (uint32 i = 0; i < draw.mIndexCount; ++i) {
        mBatch.mIndices.push_back(static_cast<uint16>(base + draw.mIndices[i]));
    }
    mBatch.mVertexCount += draw.mVertexCount;
}

void Scene3D::FlushBatchUsing(rhi::Texture texture) {
    // Фоновая загрузка модулей заливает только новые поверхности, у которых ещё нет текстуры
    if (!texture.IsValid()) {
        return;
    }
    if (!IsDeviceThread()) {
        assert(mDeviceThread == 0);
        return;
    }
    if (!HasBatch()) {
        return;
    }
    for (const rhi::Texture& stage : mBatch.mTextures) {
        if (stage == texture) {
            FlushBatch();
            return;
        }
    }
}

void Scene3D::FlushBatch() {
    if (!HasBatch() || mBatchFlushing) {
        return;
    }
    if (gCanvas.HasPending() && !gCanvas.IsFlushing() && mDeferredPhase == DeferredPhase::Off) {
        gCanvas.Flush();
        return;
    }
    mBatchFlushing = true;
    rhi::DeviceTimeScope timeScope(rhi::kSectionPrepare);
    if (memcmp(&mMaterial.mCurrent, &mBatch.mMaterial, sizeof(mBatch.mMaterial)) != 0) {
        EditMaterial() = mBatch.mMaterial;
    }
    WriteObject(mBatch.mWorld, false, mBatch.mUvCount, mBatch.mMeshFlags, mBatch.mGBufferFlags);

    uint32 layoutId     = 0;
    const uint32 stride = FormatLayout(mBatch.mFormat, &layoutId).mStride;
    Submit submit;
    submit.mPipeline     = mBatch.mPipeline;
    submit.mVertexBuffer = mVertexBuffer;
    submit.mStride       = stride;
    submit.mVertexCount  = mBatch.mVertexCount;
    submit.mIndexBuffer  = mIndexBuffer;
    submit.mIndexCount   = static_cast<uint32>(mBatch.mIndices.size());
    submit.mViewport     = mBatch.mViewportSet ? &mBatch.mViewport : nullptr;
    rhi::SwitchSection(rhi::kSectionUpload);
    uint32 offset = 0;
    if (WriteRing(mVertexBuffer, mVertexCapacity, &mVertexOffset, &mVertexLap, stride, mBatch.mVertices.data(), static_cast<uint32>(mBatch.mVertices.size()), &offset, &rhi::gFrameCounters.mSceneVertexBytes)) {
        submit.mBaseVertex = offset / stride;
        if (WriteRing(mIndexBuffer, mIndexCapacity, &mIndexOffset, nullptr, sizeof(uint16), mBatch.mIndices.data(), submit.mIndexCount * sizeof(uint16), &offset, &rhi::gFrameCounters.mSceneIndexBytes)) {
            submit.mFirstIndex = offset / sizeof(uint16);
            SubmitDraw(submit, mBatch.mTextures, mBatch.mSamplers);
        }
    }
    mBatch.mVertices.clear();
    mBatch.mIndices.clear();
    mBatch.mVertexCount = 0;
    mBatchFlushing      = false;
}

void Scene3D::FillStaticMaterial(const MaterialDesc& desc, const uint8* present, const scene3d::StaticDraw& draw, rhi::SceneMaterialConstants& c) {
    FillMaterial(desc, present, false, c);
    // Поворот bump-матрицы от времени считает шейдер: cos/sin(9t) * 0.04
    for (uint32 stage = 0; stage < rhi::kSceneStages && stage < desc.mStageCount; ++stage) {
        if (desc.mStages[stage].mKind == StageKind::Texture && desc.mStages[stage].mColorOp == TEXOP_BUMPENVMAP) {
            c.stageBump[stage][0] = 0.04f;
            c.stageBump[stage][1] = 9.0f;
            c.stageBump[stage][2] = 0.0f;
            c.stageBump[stage][3] = 0.0f;
            c.flags[3] |= 1 << stage;
        }
    }
    if (draw.mUvAnimation) {
        memcpy(c.uvMode, draw.mUvAnimation->mMode, sizeof(c.uvMode));
        memcpy(c.uvMove, draw.mUvAnimation->mMove, sizeof(c.uvMove));
        memcpy(c.uvParams, draw.mUvAnimation->mParams, sizeof(c.uvParams));
    }
    c.diffuse[3] = draw.mOpaqueAlpha;
    if (desc.mLit) {
        c.ambient[3] = draw.mOpaqueAlpha;
    }
    c.params[2] = 1.0f - draw.mTransparency;
}

// Блок записан при тех же данных - годен; иначе пишется заново в хранилище.
// Переполненное хранилище заменяется новым буфером: все блоки пишутся заново
bool Scene3D::PrepareSlot(const MaterialDesc& desc, const uint8* present, const scene3d::StaticDraw& draw) {
    scene3d::MaterialSlot& slot = *draw.mSlot;
    uint32 presentBits          = 0;
    for (uint32 stage = 0; stage < rhi::kSceneStages; ++stage) {
        presentBits |= static_cast<uint32>(present[stage]) << (2 * stage);
    }
    const bool alphaMirror = (gRenderStateFlags & kRenderAlphaMirror) != 0;
    if (mStoreLap != 0 && slot.mLap == mStoreLap && slot.mGeneration == mMaterialGeneration && slot.mColor == draw.mColor && slot.mTransparency == draw.mTransparency && slot.mTextureFactor == desc.mTextureFactor && slot.mPresent == presentBits &&
        slot.mAlphaMirror == alphaMirror) {
        return true;
    }
    rhi::SceneMaterialConstants block;
    FillStaticMaterial(desc, present, draw, block);
    if (mStoreLap != 0 && mMaterialStore.WillRestart(sizeof(block))) {
        mMaterialStore.Shutdown();
        if (!mMaterialStore.Init(mDevice, kMaterialStoreBytes)) {
            return false;
        }
    }
    if (mMaterialStore.WillRestart(sizeof(block))) {
        ++mStoreLap;
    }
    uint32 offset     = 0;
    uint8* const data = mMaterialStore.Map(sizeof(block), &offset);
    if (!data) {
        return false;
    }
    memcpy(data, &block, sizeof(block));
    mMaterialStore.Unmap();
    ++rhi::gFrameCounters.mConstantUploads;
    rhi::gFrameCounters.mConstantBytes += sizeof(block);
    slot.mOffset        = offset;
    slot.mLap           = mStoreLap;
    slot.mGeneration    = mMaterialGeneration;
    slot.mColor         = draw.mColor;
    slot.mTransparency  = draw.mTransparency;
    slot.mTextureFactor = desc.mTextureFactor;
    slot.mPresent       = presentBits;
    slot.mAlphaMirror   = alphaMirror;
    slot.mKey           = rhi::MakeSceneShaderKey(block, draw.mVertexSpecular);
    slot.mKey.mFlags |= (scene3d::MeshLayoutLit(draw.mLayout) ? rhi::kSceneVertexMesh : rhi::kSceneVertexMeshColor) | (draw.mUvAnimation ? rhi::kSceneUvAnimated : 0u);
    for (rhi::Program& program : slot.mPrograms) {
        program = {};
    }
    return true;
}

void Scene3D::RecordLate(const MaterialDesc& material, const scene3d::DynamicDraw* dynamic, const scene3d::StaticDraw* staticDraw, bool batched, bool lit) {
    scene3d::LateDraw& late = mLate->Add();
    late.mKind              = batched ? scene3d::LateKind::Batched : (dynamic ? scene3d::LateKind::Dynamic : scene3d::LateKind::Static);
    late.mMaterial          = material;
    scene3d::LateState& st  = late.mState;
    st.mWorld               = mWorld;
    st.mView                = mLate->AddView(mView.mCurrent);
    st.mEnvironment         = mLate->AddEnvironment(mEnvironment.mCurrent);
    st.mTime                = mFrame.mCurrent.time[0];
    memcpy(st.mEnvMatrix, mObject.mCurrent.envMatrix, sizeof(st.mEnvMatrix));
    memcpy(st.mEnvCamera, mObject.mCurrent.envCamera, sizeof(st.mEnvCamera));
    st.mViewport    = mViewport;
    st.mViewportSet = mViewportSet;
    st.mCull        = mCull;
    st.mLit         = material.mLit && lit && !material.mEmissive;
    st.mLightSet    = mLightSet;
    if (st.mLit) {
        float local[4] {};
        bool known = false;
        if (dynamic) {
            uint32 layoutId = 0;
            known           = VertexSphere(dynamic->mVertices, dynamic->mVertexCount, FormatLayout(dynamic->mFormat, &layoutId).mStride, local);
        } else if (staticDraw->mBounds[3] > 0.0f) {
            memcpy(local, staticDraw->mBounds, sizeof(local));
            known = true;
        }
        SphereToWorld(mWorld, local, st.mBounds);
        if (!known) {
            st.mBounds[3] = -1.0f;
        }
    }
    const uint32 bytesBefore = mLate->GetByteCount();
    if (dynamic) {
        uint32 layoutId     = 0;
        const uint32 stride = FormatLayout(dynamic->mFormat, &layoutId).mStride;
        late.mDynamic       = *dynamic;
        late.mVertices      = mLate->AddBytes(dynamic->mVertices, dynamic->mVertexCount * stride);
        if (dynamic->mIndices && dynamic->mIndexCount != 0) {
            late.mIndices = mLate->AddBytes(dynamic->mIndices, dynamic->mIndexCount * sizeof(uint16));
        }
        late.mDynamic.mVertices = nullptr;
        late.mDynamic.mIndices  = nullptr;
        late.mDynamic.mSource   = nullptr;
    } else {
        late.mStatic       = *staticDraw;
        late.mStatic.mSlot = nullptr;
        if (staticDraw->mUvAnimation) {
            late.mUvAnimation = *staticDraw->mUvAnimation;
        }
    }
    rhi::gFrameCounters.mDeferred.mLateBytes += mLate->GetByteCount() - bytesBefore;
}

void Scene3D::RestoreState(const scene3d::LateState& state, const rhi::SceneViewConstants& view, const rhi::SceneEnvironmentConstants& environment) {
    if (memcmp(&mView.mCurrent, &view, sizeof(view)) != 0) {
        Edit(mView, rhi::kSceneBlockView) = view;
    }
    if (memcmp(&mEnvironment.mCurrent, &environment, sizeof(environment)) != 0) {
        Edit(mEnvironment, rhi::kSceneBlockEnvironment) = environment;
    }
    SetTime(state.mTime);
    if (memcmp(mObject.mCurrent.envMatrix, state.mEnvMatrix, sizeof(state.mEnvMatrix)) != 0 || memcmp(mObject.mCurrent.envCamera, state.mEnvCamera, sizeof(state.mEnvCamera)) != 0) {
        rhi::SceneObjectConstants& edit = Edit(mObject, rhi::kSceneBlockObject);
        memcpy(edit.envMatrix, state.mEnvMatrix, sizeof(state.mEnvMatrix));
        memcpy(edit.envCamera, state.mEnvCamera, sizeof(state.mEnvCamera));
    }
    mWorld       = state.mWorld;
    mViewport    = state.mViewport;
    mViewportSet = state.mViewportSet;
    mCull        = state.mCull;
}

// Вершины отрисовок списка заливаются в кольца кадра при проигрывании: записи
// G-фазы в кольца на них не ссылаются. Блок источников вне фазы Late не
// заливается, его прежний участок кольца мог уйти
void Scene3D::ReplayLate() {
    if (mLate->IsEmpty()) {
        return;
    }
    FlushBatch();
    mLights.mValid = false;
    rhi::SceneLightsConstants lights {};
    lights.params[0]                = gDeferredGlowGain;
    lights.params[1]                = gShadowSettings.waterSkyShadow;
    rhi::DeferredCounters& counters = rhi::gFrameCounters.mDeferred;
    scene3d::LateState saved;
    saved.mWorld = mWorld;
    saved.mTime  = mFrame.mCurrent.time[0];
    memcpy(saved.mEnvMatrix, mObject.mCurrent.envMatrix, sizeof(saved.mEnvMatrix));
    memcpy(saved.mEnvCamera, mObject.mCurrent.envCamera, sizeof(saved.mEnvCamera));
    saved.mViewport                                       = mViewport;
    saved.mViewportSet                                    = mViewportSet;
    saved.mCull                                           = mCull;
    const rhi::SceneViewConstants savedView               = mView.mCurrent;
    const rhi::SceneEnvironmentConstants savedEnvironment = mEnvironment.mCurrent;

    for (const scene3d::LateDraw& late : mLate->GetDraws()) {
        const rhi::SceneViewConstants& view = mLate->GetView(late.mState.mView);
        RestoreState(late.mState, view, mLate->GetEnvironment(late.mState.mEnvironment));
        if (late.mState.mLit) {
            ++counters.mLateLit;
            RenderMatrix viewMatrix;
            memcpy(&viewMatrix, view.view, sizeof(viewMatrix));
            if (!gDeferredRenderer.SelectObjectLights(late.mState.mBounds, late.mState.mLightSet, viewMatrix, lights)) {
                ++counters.mLateLightsOver;
            }
        } else if (late.mMaterial.mEmissive) {
            ++counters.mLateEmissive;
        } else {
            ++counters.mLateAlpha;
        }
        if (memcmp(&mLights.mCurrent, &lights, sizeof(lights)) != 0) {
            Edit(mLights, rhi::kSceneBlockLights) = lights;
        }
        if (late.mKind == scene3d::LateKind::Static) {
            scene3d::StaticDraw draw = late.mStatic;
            if (draw.mUvAnimation) {
                draw.mUvAnimation = &late.mUvAnimation;
            }
            DrawStatic(late.mMaterial, draw);
            continue;
        }
        scene3d::DynamicDraw draw = late.mDynamic;
        draw.mVertices            = mLate->GetBytes(late.mVertices);
        if (late.mIndices != ~0u) {
            draw.mIndices = static_cast<const uint16*>(mLate->GetBytes(late.mIndices));
        }
        if (late.mKind == scene3d::LateKind::Batched) {
            DrawBatched(late.mMaterial, draw);
        } else {
            DrawDynamic(late.mMaterial, draw);
        }
    }
    FlushBatch();
    RestoreState(saved, savedView, savedEnvironment);
    mLate->Clear();
}

// Камера G-фазы - последняя перспективная: перед установкой камеры комнаты
// рендерер ставит единичные матрицы
void Scene3D::CaptureViewBase() {
    if (mDeferredPhase != DeferredPhase::GBuffer) {
        return;
    }
    const float* const proj = mView.mCurrent.proj;
    if (proj[11] != 1.0f || proj[14] == 0.0f || proj[0] == 0.0f || proj[5] == 0.0f) {
        return;
    }
    memcpy(&mViewBase.mView, mView.mCurrent.view, sizeof(mViewBase.mView));
    memcpy(&mViewBase.mProjection, proj, sizeof(mViewBase.mProjection));
    mViewBase.mViewport = mViewportSet ? mViewport : Rect {};
    mViewBase.mValid    = true;
}

void Scene3D::RegisterArena(StaticMeshArena* arena) {
    const std::lock_guard<std::mutex> lock(mArenaMutex);
    mArenas.push_back(arena);
}

void Scene3D::UnregisterArena(StaticMeshArena* arena) {
    const std::lock_guard<std::mutex> lock(mArenaMutex);
    mArenas.erase(std::remove(mArenas.begin(), mArenas.end(), arena), mArenas.end());
}

void Scene3D::ReleaseBuffer(rhi::Buffer buffer) {
    if (!buffer.IsValid()) {
        return;
    }
    if (IsDeviceThread()) {
        if (mDevice) {
            mDevice->DestroyBuffer(buffer);
        }
        return;
    }
    const std::lock_guard<std::mutex> lock(mArenaMutex);
    mDeferredBuffers.push_back(buffer);
}

void Scene3D::VisitArenasWithPendingCopies(void (*visit)(StaticMeshArena& arena)) {
    const std::lock_guard<std::mutex> lock(mArenaMutex);
    for (StaticMeshArena* arena : mArenas) {
        if (arena->TakeCopiesPending()) {
            visit(*arena);
        }
    }
}

void Scene3D::ReleaseDeferred() {
    std::vector<rhi::Buffer> buffers;
    {
        const std::lock_guard<std::mutex> lock(mArenaMutex);
        buffers.swap(mDeferredBuffers);
    }
    for (const rhi::Buffer buffer : buffers) {
        if (mDevice) {
            mDevice->DestroyBuffer(buffer);
        }
    }
}
