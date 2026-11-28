#pragma once
#include "graphics/canvas/Canvas.h"
#include "graphics/rhi/Device.h"
#include "math/Rect.h"

// Ключ [RENDER] scale (0.5..1): доля размера кадра, в которой рисуется трёхмерная
// сцена. 2D и чтение кадра остаются в полном размере
inline float gRenderScale = 1.0f;

// Что очищает Clear
enum : uint32 {
    CLEAR_TARGET  = 1,
    CLEAR_ZBUFFER = 2,
};

enum class FramePhase : uint8 {
    // Кадр не начат или в нём только 2D (меню, загрузка, пауза, ролик)
    Idle,
    // Трёхмерные виды кадра игры и 2D внутри них
    Scene,
    // 2D поверх сцены
    Overlay,
};

// Заявка на копию сцены для преломления в стекле кабины: квадратная цель стекла,
// сетка источника, таблица искажения и такт (шейдер обновляет полстрок за такт).
// Клетка сетки [i][j] - доля цели [i / n, (i + 1) / n] x [j / n, (j + 1) / n]; её
// углы (i, j), (i + 1, j), (i, j + 1), (i + 1, j + 1) - точки кадра в пикселях
struct GlassCapture {
    static constexpr uint32 kGridSize = 16;

    rhi::RenderTarget mTarget;
    rhi::Texture mTexture;
    uint32 mSize {};
    bool mMipmapped {};
    float mGridX[kGridSize][kGridSize][4] {};
    float mGridY[kGridSize][kGridSize][4] {};
    const int32* mWobble {};
    int32 mTick {};

    // Сетка по прямоугольнику кадра
    void SetSourceRect(float x, float y, float width, float height);
};

// Вид вне кадра: участок своей цели, в который сжимается кадр
struct OffscreenView {
    enum class Clear : uint8 {
        // Цвет (чёрный) и глубина (1) всей цели
        All,
        // Глубина участка (1)
        Region,
        None,
    };
    rhi::RenderTarget mTarget;
    // Размер цели
    uint32 mWidth {};
    uint32 mHeight {};
    // Участок в пикселях цели; пустой - вся цель
    Rect mRegion {};
    Clear mClear {Clear::All};
    // Трёхмерное занимает весь участок, вьюпорт рендерера (окно 3D кадра) не
    // учитывается: грань куба, отладочный вид
    bool mFill {};
};

// Трёхмерные виды кадра игры в порядке рисования
enum class FrameView : uint8 {
    Main,
    MirrorSide,
    Cab,
    MirrorTop,
};

// Владелец кадра: цели сцены и кадра, проходы, очистки, растяжение уменьшенной
// сцены, копии и чтения кадра, вывод в окно.
// Кадр игры: BeginGameFrame -> виды сцены -> EndScene -> 2D -> вывод. До EndScene
// всё рисуется в цель сцены (при [RENDER] scale < 1 уменьшенную), EndScene один раз
// растягивает её в кадр, дальше всё рисуется в кадр. Кадр без BeginGameFrame - только 2D.
// Прошлый кадр цел до первой записи в текущий: его читают снимки паузы, сделанные до
// начала рисования
class FrameRenderer final : public CanvasHost {
public:
    bool Init(rhi::Device* device);
    void Shutdown();
    // Размер кадра; цели сцены создаются, если их нет.
    // У палитрового кадра меню уменьшенной сцены нет
    void Resize(uint32 width, uint32 height, uint32 bytesPerPixel);
    void ReleaseTargets();

    bool HasScene() const { return mSceneTexture.IsValid(); }
    uint32 GetWidth() const { return mWidth; }
    uint32 GetHeight() const { return mHeight; }
    FramePhase GetPhase() const { return mPhase; }
    // Прямоугольник кадра, который покрывает цель текущего рисования
    Rect GetViewArea() const;
    rhi::Texture GetMirrorTexture() const { return mMirrorColor; }
    uint32 GetMirrorWidth() const { return mMirrorWidth; }
    uint32 GetMirrorHeight() const { return mMirrorHeight; }

    void BeginGameFrame() { mPhase = FramePhase::Scene; }
    // Отложенное освещение главного вида (DeferredRenderer); задаётся до Init
    void SetDeferredLighting(bool enabled) { mDeferredLighting = enabled; }
    bool IsDeferredLighting() const { return mDeferredLighting; }
    // Идёт G-фаза главного вида: непрозрачное пишется в G-буфер
    bool InGBufferPhase() const;
    // Начало G-фазы вида Main: нарисованное до неё (фон) переносится в цель
    // света, дальше непрозрачное идёт в G-буфер. Конец - EndView вида Main:
    // свет, копия для стекла, отложенное прозрачное в цель света, приведение в
    // цель сцены, очередь 2D G-фазы
    void BeginLitScene();
    // Вид сцены; вне явного вида рисование идёт в вид Main. Очистка глубины в виде
    // Cab чистит всю цель: глубина вне его прямоугольника дальше не читается.
    // MirrorTop рисует в свою цель, покрывающую кадр от угла до правого нижнего края
    // area, с чистыми цветом и глубиной; кадр получает area из неё позже через
    // GetMirrorTexture
    void BeginView(FrameView view, const Rect* area = nullptr);
    FrameView GetView() const { return mView; }
    // Номер вида: меняется на каждой границе вида, в том числе при возврате в Main.
    // Поставленное за вид с другим номером этому виду уже не принадлежит
    uint32 GetViewSerial() const { return mViewSerial; }
    // Конец вида Main исполняет заявку на копию для стекла: стекло кабины берёт
    // сцену этого же кадра без кабины. При отложенном освещении копия снимается
    // с цели света до отложенного прозрачного
    void EndView();
    void RequestGlassCapture(const GlassCapture& request);
    // Вид вне кадра (тени, грани кубов окружения, отладочный вид) внутри любого
    // вида кадра: участок своей цели, вьюпорт рендерера в координатах кадра
    // сжимается до него. Номер вида кадра не меняется, отрисовки вида не идут в
    // счёт заявки стекла, состояние Scene3D после вида прежнее. Не вкладывается
    void BeginOffscreenView(const OffscreenView& view);
    // Вся цель width x height с очисткой цвета и глубины, трёхмерное - на всю цель
    void BeginOffscreenView(rhi::RenderTarget target, uint32 width, uint32 height);
    // Глубина всей цели вида вне кадра (вида на всю цель)
    void ClearOffscreenDepth(float z);
    void EndOffscreenView();
    bool InOffscreenView() const { return mOffscreenTarget.IsValid(); }
    // Текстура в прямоугольник кадра поверх него (отладочные виды)
    void DrawImage(rhi::Texture texture, const Rect& rect);
    void EndScene();
    // Буферы просмотра G-буфера (gGBufferViewMask), нарисованного в этом кадре; 0 - не рисовался
    uint32 GetGBufferViewDrawn() const { return mGBufferViewDrawn; }

    // count == 0 или rects == nullptr - весь кадр; флаги CLEAR_*
    void Clear(uint32 count, const Rect* rects, uint32 flags, uint32 color, float z);
    // Проход трёхмерного рисования открыт; вьюпорт игры в координатах кадра,
    // nullptr - вся цель
    bool Bind3D(const Rect* viewport);
    // Текстура размера кадра поверх кадра, без смешивания
    void DrawFrameImage(rhi::Texture texture);

    // Копия кадра в текстуру того же размера. Кадр должен быть либо ещё не начат
    // (тогда это прошлый кадр), либо дорисован
    void CopyFrame(rhi::Texture dst);
    // Кадр в BGRA8 для процессора; синхронно ждёт видеокарту
    bool MapFrame(rhi::MappedData* mapped);
    void UnmapFrame();

    void MarkComplete() { mFrameComplete = true; }
    // Очереди 3D и 2D дорисовываются перед работой с видеокартой мимо них
    void FlushQueues();
    bool IsFrameStarted() const { return !mSceneTargetFresh || !mFullFrameTargetFresh; }

    // Кадр в окно в прямоугольник gFrameView*; проход окна остаётся открытым
    void DrawToWindow(bool sharp);
    // Окно чёрным; false - цели окна нет
    bool ClearWindow();
    // Кадр дорисован, до вывода в окно
    void FinishFrame();
    // После вывода: следующее открытие целей кадра их очищает
    void EndFrame();
    void ClosePass();
    void DestroyTarget(rhi::RenderTarget* target);

    bool BindCanvas() override;
    void BeforeCanvasFlush() override;
    void BeforeImageChange(rhi::Texture texture) override;
    Rect GetCanvasArea() const override { return GetViewArea(); }
    bool IsCanvasScaled() const override { return InScaledScene(); }

#ifdef KING_TEST_HARNESS
    // Изображение кадра в BGRA8, которое уйдёт в окно
    struct OutputFrame {
        const uint8* mData {};
        uint32 mWidth {};
        uint32 mHeight {};
        uint32 mPitch {};
    };
    bool MapOutputFrame(OutputFrame* frame);
    void UnmapOutputFrame() { UnmapFrame(); }
    // Открыть проход в кадр игры поверх готового кадра: слой imgui попадает в снимки харнесса
    bool BeginFrameOverlay();
#endif

private:
    static constexpr uint32 kMaxVertices2D        = 4096;
    static constexpr uint32 kPersistentRingFrames = 3;

    // Уменьшенная искажённая копия сцены в цель стекла; fromLight - из цели
    // света отложенного освещения
    void CaptureGlass(const GlassCapture& capture, bool fromLight);
    void FinishLitScene();
    // Просмотр G-буфера после всех видов сцены, до 2D поверх неё
    void DrawGBufferView();
    // Размер цели трёхмерной сцены
    uint32 SceneWidth() const { return IsSceneScaled() ? mScene3DWidth : mWidth; }
    uint32 SceneHeight() const { return IsSceneScaled() ? mScene3DHeight : mHeight; }
    // Цель размера трёхмерной сцены: сцена и цели отложенного освещения
    bool IsSceneSized(rhi::RenderTarget target) const;
    bool BindTarget(rhi::RenderTarget target, const Rect* viewport);
    bool IsSceneScaled() const { return mScene3D.IsValid(); }
    bool InMirrorTarget() const { return mView == FrameView::MirrorTop; }
    // Рисование идёт в уменьшенную цель сцены
    bool InScaledScene() const { return mPhase == FramePhase::Scene && IsSceneScaled() && !InMirrorTarget(); }
    // Цель текущего рисования: зеркало, цель сцены или кадр
    rhi::RenderTarget CurrentTarget() const;
    // Открыть цель текущего рисования; вьюпорт игры в координатах кадра, nullptr - вся цель
    bool BindCurrent(const Rect* viewport);
    void PrepareMirrorTarget(uint32 width, uint32 height);
    void ReleaseMirrorTarget();
    rhi::Texture SceneColor() const { return IsSceneScaled() ? mScene3D : mSceneTexture; }
    // fillColor - первое за кадр открытие цели сразу заливает её этим цветом
    bool UsePass(rhi::RenderTarget target, const float* fillColor = nullptr);
    // Признак "цель ещё не открывалась в кадре"; nullptr у окна
    bool* FreshFlag(rhi::RenderTarget target);
    bool IsFresh(rhi::RenderTarget target);
    // Глубина открытого прохода дальше не нужна
    void DiscardDepth(rhi::RenderTarget target);
    // Уменьшенная сцена в кадр
    void StretchScene();
    CanvasVertex MakeVertex(float px, float py) const;
    void MakeQuad(CanvasVertex* out, float left, float top, float right, float bottom) const;
    bool Upload2D(const CanvasVertex* vertices, uint32 count, uint32* baseVertex);
    void ClearDepthRect(const Rect& rect, float z, rhi::RenderTarget target);
    // Глубина вьюпорта цели вида вне кадра значением глубины вьюпорта
    void FillDepth(const rhi::Viewport& viewport);
    // Вьюпорт на всю цель сцены
    void SetSceneViewport();
    void DrawFullscreen(rhi::Texture texture, rhi::Sampler sampler, bool sharp = false);
    rhi::Pipeline GetDepthClearPipeline();
    rhi::Pipeline GetCapturePipeline(bool fromLight);
    rhi::Pipeline GetFramePipeline(bool sharp);

    rhi::Device* mDevice {};
    rhi::Program mFrameProgram;
    rhi::Program mFrameSharpProgram;
    rhi::Program mColorProgram;
    rhi::Program mCaptureProgram;
    rhi::Program mCaptureLightProgram;
    rhi::VertexLayout mLayout2D;
    rhi::Pipeline mDepthClearPipeline;
    rhi::Pipeline mCapturePipeline;
    rhi::Pipeline mCaptureLightPipeline;
    rhi::Pipeline mFramePipeline;
    rhi::Pipeline mFrameSharpPipeline;
    rhi::Sampler mSamplerLinear;
    rhi::Sampler mSamplerPoint;
    rhi::Buffer mVertexBuffer2D;
    rhi::Buffer mConstantsCapture;
    uint32 mVertexCapacity2D {};
    uint32 mVertexOffset2D {};

    uint32 mWidth {};
    uint32 mHeight {};
    // Кадр в полном размере, читается процессором; при scale 1 в нём же и сцена
    rhi::Texture mSceneTexture;
    // Глубина трёхмерной сцены, в её размере
    rhi::Texture mSceneDepth;
    // Трёхмерная сцена при [RENDER] scale < 1
    rhi::Texture mScene3D;
    uint32 mScene3DWidth {};
    uint32 mScene3DHeight {};
    // SceneColor() с глубиной
    rhi::RenderTarget mSceneTarget;
    // mSceneTexture без глубины, только при уменьшенной сцене
    rhi::RenderTarget mFullFrameTarget;
    bool mPassOpen {};
    rhi::RenderTarget mPassTarget;
    // Цель ещё не открывалась в этом кадре: первое открытие очищает её
    bool mSceneTargetFresh {true};
    bool mFullFrameTargetFresh {true};
    // Очистка глубины всего кадра ждёт первого открытия mSceneTarget
    bool mDepthClearPending {};
    float mDepthClearValue {1.0f};
    // Игра дорисовала текущий кадр: его снимок цел
    bool mFrameComplete {};
    FramePhase mPhase {};
    FrameView mView {};
    uint32 mViewSerial {};
    // Цель верхнего зеркала: цвет и глубина от угла кадра
    rhi::Texture mMirrorColor;
    rhi::Texture mMirrorDepth;
    rhi::RenderTarget mMirrorTarget;
    uint32 mMirrorWidth {};
    uint32 mMirrorHeight {};
    bool mMirrorTargetFresh {};
    GlassCapture mGlassCapture;
    bool mGlassCapturePending {};
    // Трёхмерных отрисовок на момент заявки: до её исполнения рисования быть не должно
    uint32 mGlassCaptureDraws {};
    // Трёхмерное после EndScene при уменьшенной сцене уже залогировано
    bool mLate3DLogged {};
    bool mDeferredLighting {};
    // В кадре был проход света: G-буфер и цель света - этого кадра
    bool mLitSceneDrawn {};
    uint32 mGBufferViewDrawn {};
    rhi::RenderTarget mOffscreenTarget;
    // Участок цели вида вне кадра в её пикселях
    Rect mOffscreenRegion {};
    bool mOffscreenFill {};
    uint32 mOffscreenDraws {};
    // Сброс очереди 2D в G-фазе уже залогирован
    bool mCanvasLostLogged {};
};

extern FrameRenderer gFrameRenderer;
