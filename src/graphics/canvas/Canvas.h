#pragma once
#include "graphics/canvas/CanvasHost.h"
#include "graphics/canvas/CanvasImageSource.h"
#include "graphics/rhi/Device.h"
#include "math/Rect.h"

#include <span>
#include <vector>

class GpuImage;
struct RenderSurface;

// Вершина 2D: позиция в координатах устройства, текстурные координаты, цвет и
// границы выборки из текстуры. У толстого отрезка в mU, mV - точка от его середины, в
// mMinU, mMinV - половина длины и радиус
struct CanvasVertex {
    float mX {};
    float mY {};
    float mU {};
    float mV {};
    float mR {};
    float mG {};
    float mB {};
    float mA {};
    float mMinU {};
    float mMinV {};
    float mMaxU {1.0f};
    float mMaxV {1.0f};
};

// Конец отрезка в пикселях кадра
struct CanvasPoint {
    float mX {};
    float mY {};
};

// Очередь 2D-рисования. Подряд идущие элементы с одним состоянием уходят одной
// отрисовкой; порядок элементов не меняется, поэтому перекрытия и смешивание те
// же, что при рисовании по одному. Владелец кадра сбрасывает очередь перед любой
// своей работой с видеокартой. Граница вывода
// DrawClipTop действует на FillRect, DrawImage и DrawLines, но не на DrawThickLines
class Canvas {
public:
    bool Init(rhi::Device* device, CanvasHost* host, CanvasImageSource* images);
    void Shutdown();

    // Прямоугольник цветом; правая и нижняя границы не включаются. blend -
    // смешивание по альфе цвета
    void FillRect(const RectF& rect, uint32 argb, bool blend = false);
    // Кусок src поверхности в dst кадра. keyed - тексели ключевого цвета
    // поверхности прозрачны; у SURFACE_ARGB прозрачность всегда своя. При размере
    // dst, отличном от src, тексели сглаживаются только на швах. argb - множитель
    // текселя, у полупрозрачного цвет уже умножен на альфу
    void DrawImage(RenderSurface* image, const RectF& dst, const Rect& src, bool keyed, uint32 argb = 0xFFFFFFFFu);
    // Кусок src готовой текстуры width x height в dst кадра, без смешивания
    void DrawTexture(rhi::Texture texture, uint32 width, uint32 height, const RectF& dst, const Rect& src);
    // Отрезки по парам концов; концы - центры пикселей, оба включаются
    void DrawLines(std::span<const CanvasPoint> ends, uint32 argb, bool blend);
    // Отрезки по парам концов толщиной width пикселей, концы круглые, край сглажен
    void DrawThickLines(std::span<const CanvasPoint> ends, float width, uint32 argb);

    void Flush();
    bool HasPending() const { return !mBatches.empty(); }
    bool IsFlushing() const { return mFlushing; }
    // Перед изменением или уничтожением текстуры картинки: всё, что уже её рисует,
    // выводится со старыми пикселями
    void BeforeImageChange(const GpuImage& image);

private:
    enum class Kind : uint8 {
        Textured,
        Colored,
        Lines,
        ThickLines,
    };

    enum class Blend : uint8 {
        Opaque,
        // Цвет уже умножен на альфу: ключевые тексели - прозрачный чёрный
        Premultiplied,
        Alpha,
    };

    static constexpr uint32 kKindCount  = 4;
    static constexpr uint32 kBlendCount = 3;
    // Вершин в очереди между сбросами; квадов - вчетверо меньше
    static constexpr uint32 kMaxVertices = 16384;
    static constexpr uint32 kMaxQuads    = kMaxVertices / 4;
    // Постоянно отображённое кольцо пишется, пока видеокарта читает два прошлых кадра
    static constexpr uint32 kPersistentRingFrames = 3;

    struct Batch {
        Kind mKind {};
        Blend mBlend {};
        bool mSmooth {};
        rhi::Texture mTexture;
        uint32 mFirstVertex {};
        uint32 mVertexCount {};
    };

    CanvasVertex MakeVertex(float x, float y, float u, float v, uint32 argb) const;
    // Квад текстуры width x height; srcTop - верх куска с учётом обрезки по границе вывода. При
    // scaled выборка не выходит за полтекселя внутрь края куска
    void PutTexturedQuad(CanvasVertex* out, const RectF& dst, const Rect& src, float srcTop, float width, float height, uint32 argb, bool scaled) const;
    // Место под count вершин в пакете с этим состоянием
    CanvasVertex* Append(Kind kind, Blend blend, bool smooth, rhi::Texture texture, uint32 count);
    rhi::Pipeline GetPipeline(Kind kind, Blend blend, bool linear);
    static rhi::ProgramId LinearProgram(Kind kind, Blend blend);
    bool Upload(uint32* baseVertex);

    rhi::Device* mDevice {};
    CanvasHost* mHost {};
    CanvasImageSource* mImages {};
    rhi::Program mSpriteProgram;
    rhi::Program mColorProgram;
    rhi::Program mLineProgram;
    rhi::VertexLayout mLayout;
    // По линейности цели: программы линейной создаются с первым обращением
    rhi::Pipeline mPipelines[2][kKindCount][kBlendCount] {};
    rhi::Sampler mSamplerPoint;
    rhi::Sampler mSamplerLinear;
    rhi::Buffer mVertexBuffer;
    rhi::Buffer mQuadIndices;
    uint32 mVertexCapacity {};
    uint32 mVertexOffset {};
    std::vector<CanvasVertex> mVertices;
    std::vector<Batch> mBatches;
    // Номер очереди; растёт на каждом сбросе
    uint32 mEpoch {1};
    bool mFlushing {};
};

extern Canvas gCanvas;
