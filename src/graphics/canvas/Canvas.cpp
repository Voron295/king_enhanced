#include "graphics/canvas/Canvas.h"

#include "graphics/CpuSurface.h"
#include "graphics/DrawTransformScope.h"
#include "graphics/rhi/FrameCounters.h"

#include <cmath>
#include <cstring>

Canvas gCanvas;

namespace {

rhi::VertexAttrib Attrib(rhi::VertexSemantic semantic, uint8 index, rhi::AttribFormat format, uint16 offset) {
    rhi::VertexAttrib attrib;
    attrib.mSemantic      = semantic;
    attrib.mSemanticIndex = index;
    attrib.mFormat        = format;
    attrib.mOffset        = offset;
    return attrib;
}

rhi::BlendState AlphaBlend(rhi::BlendFactor src) {
    rhi::BlendState blend;
    blend.mEnable   = true;
    blend.mSrcColor = src;
    blend.mDstColor = rhi::BlendFactor::InvSrcAlpha;
    blend.mSrcAlpha = rhi::BlendFactor::One;
    blend.mDstAlpha = rhi::BlendFactor::One;
    return blend;
}

// Запас квада отрезка под сглаженный край; на цели мельче кадра пиксель больше пикселя кадра
const float kLineEdgeMargin = 2.0f;

// Прямоугольник dst без части выше границы вывода; srcTop - верх источника, сдвинутый так же.
// false - выше границы весь прямоугольник
bool ClipToDrawTop(RectF& dst, float& srcTop, float srcBottom) {
    const float clip = static_cast<float>(DrawClipTop());
    if (clip <= 0.0f || dst.top >= clip) {
        return true;
    }
    if (dst.bottom <= clip) {
        return false;
    }
    srcTop += (srcBottom - srcTop) * (clip - dst.top) / (dst.bottom - dst.top);
    dst.top = clip;
    return true;
}

} // namespace

bool Canvas::Init(rhi::Device* device, CanvasHost* host, CanvasImageSource* images) {
    mDevice = device;
    mHost   = host;
    mImages = images;

    mLayout.mStride     = sizeof(CanvasVertex);
    mLayout.mCount      = 4;
    mLayout.mAttribs[0] = Attrib(rhi::VertexSemantic::Position, 0, rhi::AttribFormat::Float2, 0);
    mLayout.mAttribs[1] = Attrib(rhi::VertexSemantic::TexCoord, 0, rhi::AttribFormat::Float2, 8);
    mLayout.mAttribs[2] = Attrib(rhi::VertexSemantic::Color, 0, rhi::AttribFormat::Float4, 16);
    mLayout.mAttribs[3] = Attrib(rhi::VertexSemantic::TexCoord, 1, rhi::AttribFormat::Float4, 32);

    mSpriteProgram = mDevice->CreateProgram(rhi::ProgramId::Sprite2D);
    mColorProgram  = mDevice->CreateProgram(rhi::ProgramId::Color2D);
    mLineProgram   = mDevice->CreateProgram(rhi::ProgramId::Line2D);

    rhi::SamplerDesc sampler;
    sampler.mAddressU = rhi::Address::Clamp;
    sampler.mAddressV = rhi::Address::Clamp;
    mSamplerLinear    = mDevice->CreateSampler(sampler);
    sampler.mMin      = rhi::Filter::Point;
    sampler.mMag      = rhi::Filter::Point;
    sampler.mMip      = rhi::Filter::Point;
    mSamplerPoint     = mDevice->CreateSampler(sampler);

    mVertexCapacity = kMaxVertices * (mDevice->HasPersistentBuffers() ? kPersistentRingFrames : 1);
    mVertexOffset   = 0;
    rhi::BufferDesc buffer;
    buffer.mBind  = rhi::BufferBind::Vertex;
    buffer.mUsage = rhi::BufferUsage::Dynamic;
    buffer.mSize  = mVertexCapacity * sizeof(CanvasVertex);
    mVertexBuffer = mDevice->CreateBuffer(buffer, nullptr);

    // Квад - вершины левая верхняя, правая верхняя, левая нижняя, правая нижняя;
    // треугольники те же, что у шести вершин на квад
    std::vector<uint16> indices(static_cast<size_t>(kMaxQuads) * 6);
    for (uint32 quad = 0; quad < kMaxQuads; ++quad) {
        const uint16 first = static_cast<uint16>(quad * 4);
        uint16* const out  = indices.data() + static_cast<size_t>(quad) * 6;
        out[0]             = first;
        out[1]             = static_cast<uint16>(first + 1);
        out[2]             = static_cast<uint16>(first + 2);
        out[3]             = static_cast<uint16>(first + 1);
        out[4]             = static_cast<uint16>(first + 3);
        out[5]             = static_cast<uint16>(first + 2);
    }
    buffer.mBind  = rhi::BufferBind::Index;
    buffer.mUsage = rhi::BufferUsage::Static;
    buffer.mSize  = static_cast<uint32>(indices.size() * sizeof(uint16));
    mQuadIndices  = mDevice->CreateBuffer(buffer, indices.data());

    mVertices.reserve(kMaxVertices);
    return mSpriteProgram.IsValid() && mColorProgram.IsValid() && mLineProgram.IsValid() && mSamplerLinear.IsValid() && mSamplerPoint.IsValid() && mVertexBuffer.IsValid() && mQuadIndices.IsValid();
}

void Canvas::Shutdown() {
    mVertices.clear();
    mBatches.clear();
    ++mEpoch;
    mDevice        = nullptr;
    mHost          = nullptr;
    mImages        = nullptr;
    mSpriteProgram = {};
    mColorProgram  = {};
    mLineProgram   = {};
    for (auto& target : mPipelines) {
        for (auto& row : target) {
            for (rhi::Pipeline& pipeline : row) {
                pipeline = {};
            }
        }
    }
    mSamplerPoint   = {};
    mSamplerLinear  = {};
    mVertexBuffer   = {};
    mQuadIndices    = {};
    mVertexCapacity = 0;
    mVertexOffset   = 0;
}

void Canvas::FillRect(const RectF& area, uint32 argb, bool blend) {
    rhi::DeviceTimeScope timeScope;
    RectF rect   = area;
    float unused = 0.0f;
    if (!ClipToDrawTop(rect, unused, 0.0f)) {
        return;
    }
    CanvasVertex* const out = Append(Kind::Colored, blend ? Blend::Alpha : Blend::Opaque, false, {}, 4);
    if (!out) {
        return;
    }
    out[0] = MakeVertex(rect.left, rect.top, 0.0f, 0.0f, argb);
    out[1] = MakeVertex(rect.right, rect.top, 0.0f, 0.0f, argb);
    out[2] = MakeVertex(rect.left, rect.bottom, 0.0f, 0.0f, argb);
    out[3] = MakeVertex(rect.right, rect.bottom, 0.0f, 0.0f, argb);
}

void Canvas::DrawImage(RenderSurface* image, const RectF& area, const Rect& src, bool keyed, uint32 argb) {
    rhi::DeviceTimeScope timeScope;
    if (!image || !mHost || !mImages) {
        return;
    }
    RectF dst    = area;
    float srcTop = static_cast<float>(src.top);
    if (!ClipToDrawTop(dst, srcTop, static_cast<float>(src.bottom))) {
        return;
    }
    CpuSurface& surface = *static_cast<CpuSurface*>(image);
    if (!mImages->PrepareCanvasImage(surface)) {
        return;
    }
    // Ключевые тексели - прозрачный чёрный, поэтому сглаженный край уже умножен на
    // альфу; у 4444 и BGRA альфа не умножена
    Blend blend = Blend::Opaque;
    if (surface.mFormat == SURFACE_ARGB) {
        blend = Blend::Premultiplied;
    } else if (keyed && surface.mHasColorKey) {
        blend = HasStraightAlpha(surface.mFormat) ? Blend::Alpha : Blend::Premultiplied;
    }
    const bool scaled       = mHost->IsCanvasScaled() || area.right - area.left != static_cast<float>(src.right - src.left) || area.bottom - area.top != static_cast<float>(src.bottom - src.top);
    CanvasVertex* const out = Append(Kind::Textured, blend, scaled, surface.mImage.GetTexture(), 4);
    if (!out) {
        return;
    }
    surface.mImage.SetCanvasEpoch(mEpoch);
    PutTexturedQuad(out, dst, src, srcTop, static_cast<float>(surface.mWidth), static_cast<float>(surface.mHeight), argb, scaled);
}

void Canvas::DrawTexture(rhi::Texture texture, uint32 width, uint32 height, const RectF& dst, const Rect& src) {
    rhi::DeviceTimeScope timeScope;
    if (!texture.IsValid() || width == 0 || height == 0 || !mHost) {
        return;
    }
    const bool scaled       = mHost->IsCanvasScaled() || dst.right - dst.left != static_cast<float>(src.right - src.left) || dst.bottom - dst.top != static_cast<float>(src.bottom - src.top);
    CanvasVertex* const out = Append(Kind::Textured, Blend::Opaque, scaled, texture, 4);
    if (!out) {
        return;
    }
    PutTexturedQuad(out, dst, src, static_cast<float>(src.top), static_cast<float>(width), static_cast<float>(height), 0xFFFFFFFFu, scaled);
}

void Canvas::PutTexturedQuad(CanvasVertex* out, const RectF& dst, const Rect& src, float srcTop, float width, float height, uint32 argb, bool scaled) const {
    const float u0 = src.left / width;
    const float v0 = srcTop / height;
    const float u1 = src.right / width;
    const float v1 = src.bottom / height;
    out[0]         = MakeVertex(dst.left, dst.top, u0, v0, argb);
    out[1]         = MakeVertex(dst.right, dst.top, u1, v0, argb);
    out[2]         = MakeVertex(dst.left, dst.bottom, u0, v1, argb);
    out[3]         = MakeVertex(dst.right, dst.bottom, u1, v1, argb);
    if (scaled) {
        for (uint32 i = 0; i < 4; ++i) {
            out[i].mMinU = (static_cast<float>(src.left) + 0.5f) / width;
            out[i].mMinV = (static_cast<float>(src.top) + 0.5f) / height;
            out[i].mMaxU = (static_cast<float>(src.right) - 0.5f) / width;
            out[i].mMaxV = (static_cast<float>(src.bottom) - 0.5f) / height;
        }
    }
}

void Canvas::DrawLines(std::span<const CanvasPoint> ends, uint32 argb, bool blend) {
    rhi::DeviceTimeScope timeScope;
    const Blend mode = blend ? Blend::Alpha : Blend::Opaque;
    const float clip = static_cast<float>(DrawClipTop());
    for (size_t first = 0; first + 1 < ends.size(); first += 2) {
        CanvasPoint from = ends[first];
        CanvasPoint to   = ends[first + 1];
        if (clip > 0.0f && (from.mY < clip || to.mY < clip)) {
            if (from.mY < clip && to.mY < clip) {
                continue;
            }
            CanvasPoint& above       = from.mY < clip ? from : to;
            const CanvasPoint& below = from.mY < clip ? to : from;
            above.mX += (below.mX - above.mX) * (clip - above.mY) / (below.mY - above.mY);
            above.mY = clip;
        }
        CanvasVertex* const out = Append(Kind::Lines, mode, false, {}, 2);
        if (!out) {
            return;
        }
        // Концы - центры пикселей
        out[0] = MakeVertex(from.mX + 0.5f, from.mY + 0.5f, 0.0f, 0.0f, argb);
        out[1] = MakeVertex(to.mX + 0.5f, to.mY + 0.5f, 0.0f, 0.0f, argb);
    }
}

void Canvas::DrawThickLines(std::span<const CanvasPoint> ends, float width, uint32 argb) {
    rhi::DeviceTimeScope timeScope;
    const float radius = width * 0.5f;
    const float margin = radius + kLineEdgeMargin;
    for (size_t first = 0; first + 1 < ends.size(); first += 2) {
        const CanvasPoint& from = ends[first];
        const CanvasPoint& to   = ends[first + 1];
        const float dx          = to.mX - from.mX;
        const float dy          = to.mY - from.mY;
        const float length      = std::sqrt(dx * dx + dy * dy);
        // Отрезок из одной точки - круг
        const float dirX    = length > 0.0f ? dx / length : 1.0f;
        const float dirY    = length > 0.0f ? dy / length : 0.0f;
        const float half    = length * 0.5f;
        const float middleX = (from.mX + to.mX) * 0.5f;
        const float middleY = (from.mY + to.mY) * 0.5f;

        CanvasVertex* const out = Append(Kind::ThickLines, Blend::Alpha, false, {}, 4);
        if (!out) {
            return;
        }
        for (uint32 i = 0; i < 4; ++i) {
            const float along  = (i & 1) ? half + margin : -half - margin;
            const float across = (i & 2) ? margin : -margin;
            out[i]             = MakeVertex(middleX + dirX * along - dirY * across, middleY + dirY * along + dirX * across, along, across, argb);
            out[i].mMinU       = half;
            out[i].mMinV       = radius;
        }
    }
}

void Canvas::Flush() {
    if (mBatches.empty() || mFlushing) {
        return;
    }
    rhi::DeviceTimeScope timeScope;
    mFlushing = true;
    if (mHost) {
        mHost->BeforeCanvasFlush();
    }
    rhi::SwitchSection(rhi::kSectionUpload);
    uint32 baseVertex = 0;
    if (mDevice && mHost && Upload(&baseVertex)) {
        const rhi::Texture none;
        mDevice->SetTextures(0, 1, &none);
        const bool bound  = mHost->BindCanvas();
        const bool linear = mHost->IsCanvasLinear();
        for (const Batch& batch : mBatches) {
            if (!bound) {
                break;
            }
            rhi::SwitchSection(rhi::kSectionBind);
            mDevice->SetPipeline(GetPipeline(batch.mKind, batch.mBlend, linear));
            mDevice->SetVertexBuffer(mVertexBuffer, sizeof(CanvasVertex));
            if (batch.mKind == Kind::Textured) {
                mDevice->SetTextures(0, 1, &batch.mTexture);
                mDevice->SetSamplers(0, 1, batch.mSmooth ? &mSamplerLinear : &mSamplerPoint);
            }
            rhi::SwitchSection(rhi::kSectionDraw);
            ++rhi::gFrameCounters.mDraws2D;
            if (batch.mKind == Kind::Lines) {
                mDevice->Draw(batch.mVertexCount, baseVertex + batch.mFirstVertex);
            } else {
                mDevice->SetIndexBuffer(mQuadIndices);
                mDevice->DrawIndexed(batch.mVertexCount / 4 * 6, 0, static_cast<int32>(baseVertex + batch.mFirstVertex), batch.mVertexCount);
            }
        }
    }
    mVertices.clear();
    mBatches.clear();
    ++mEpoch;
    mFlushing = false;
}

void Canvas::BeforeImageChange(const GpuImage& image) {
    if (mHost) {
        mHost->BeforeImageChange(image.GetTexture());
        if (image.GetSrgbView().IsValid()) {
            mHost->BeforeImageChange(image.GetSrgbView());
        }
    }
    if (image.GetCanvasEpoch() == mEpoch && HasPending()) {
        Flush();
    }
}

CanvasVertex Canvas::MakeVertex(float x, float y, float u, float v, uint32 argb) const {
    CanvasVertex out;
    const Rect area = mHost->GetCanvasArea();
    out.mX          = (x - static_cast<float>(area.left)) / static_cast<float>(area.Width()) * 2.0f - 1.0f;
    out.mY          = 1.0f - (y - static_cast<float>(area.top)) / static_cast<float>(area.Height()) * 2.0f;
    out.mU          = u;
    out.mV          = v;
    out.mR          = ((argb >> 16) & 0xFF) / 255.0f;
    out.mG          = ((argb >> 8) & 0xFF) / 255.0f;
    out.mB          = (argb & 0xFF) / 255.0f;
    out.mA          = ((argb >> 24) & 0xFF) / 255.0f;
    return out;
}

CanvasVertex* Canvas::Append(Kind kind, Blend blend, bool smooth, rhi::Texture texture, uint32 count) {
    if (!mDevice || !mHost) {
        return nullptr;
    }
    if (mVertices.size() + count > kMaxVertices) {
        Flush();
    }
    Batch* last = mBatches.empty() ? nullptr : &mBatches.back();
    if (!last || last->mKind != kind || last->mBlend != blend || last->mSmooth != smooth || !(last->mTexture == texture)) {
        Batch batch;
        batch.mKind        = kind;
        batch.mBlend       = blend;
        batch.mSmooth      = smooth;
        batch.mTexture     = texture;
        batch.mFirstVertex = static_cast<uint32>(mVertices.size());
        mBatches.push_back(batch);
        last = &mBatches.back();
    }
    last->mVertexCount += count;
    const size_t first = mVertices.size();
    mVertices.resize(first + count);
    return mVertices.data() + first;
}

rhi::ProgramId Canvas::LinearProgram(Kind kind, Blend blend) {
    switch (kind) {
        case Kind::Textured:
            return blend == Blend::Premultiplied ? rhi::ProgramId::Sprite2DPremultipliedLinear : rhi::ProgramId::Sprite2DLinear;
        case Kind::ThickLines:
            return rhi::ProgramId::Line2DLinear;
        default:
            return rhi::ProgramId::Color2DLinear;
    }
}

rhi::Pipeline Canvas::GetPipeline(Kind kind, Blend blend, bool linear) {
    rhi::Pipeline& pipeline = mPipelines[linear ? 1 : 0][static_cast<uint32>(kind)][static_cast<uint32>(blend)];
    if (pipeline.IsValid()) {
        return pipeline;
    }
    rhi::PipelineDesc desc;
    switch (kind) {
        case Kind::Textured:
            desc.mProgram = mSpriteProgram;
            break;
        case Kind::ThickLines:
            desc.mProgram = mLineProgram;
            break;
        default:
            desc.mProgram = mColorProgram;
            break;
    }
    if (linear) {
        desc.mProgram = mDevice->CreateProgram(LinearProgram(kind, blend));
    }
    desc.mLayout = mLayout;
    if (blend == Blend::Premultiplied) {
        desc.mBlend = AlphaBlend(rhi::BlendFactor::One);
    } else if (blend == Blend::Alpha) {
        desc.mBlend = AlphaBlend(rhi::BlendFactor::SrcAlpha);
    }
    desc.mTopology = kind == Kind::Lines ? rhi::Topology::Lines : rhi::Topology::Triangles;
    pipeline       = mDevice->CreatePipeline(desc);
    return pipeline;
}

// Вся очередь одним куском кольца
bool Canvas::Upload(uint32* baseVertex) {
    const uint32 count = static_cast<uint32>(mVertices.size());
    if (count == 0 || count > mVertexCapacity) {
        return false;
    }
    if (mVertexOffset + count > mVertexCapacity) {
        mVertexOffset = 0;
    }
    void* const data = mDevice->MapBuffer(mVertexBuffer, mVertexOffset * sizeof(CanvasVertex), count * sizeof(CanvasVertex), mVertexOffset == 0 ? rhi::MapMode::Discard : rhi::MapMode::NoOverwrite);
    if (!data) {
        return false;
    }
    memcpy(data, mVertices.data(), count * sizeof(CanvasVertex));
    mDevice->UnmapBuffer(mVertexBuffer);
    *baseVertex = mVertexOffset;
    mVertexOffset += count;
    return true;
}
