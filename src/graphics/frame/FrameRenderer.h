#pragma once
#include "graphics/canvas/Canvas.h"
#include "graphics/rhi/Device.h"
#include "graphics/scene3d/SceneHost.h"
#include "math/Rect.h"

namespace scene3d {
struct CabLight;
}

// Настройка render.scale: доля размера кадра, в которой рисуется трёхмерная
// сцена. 2D и чтение кадра остаются в полном размере
inline float gRenderScale = 1.0f;
// Настройка render.debugDiscard: содержимое цели, объявленное ненужным, заливается
// пурпурным цветом и нулевой глубиной - ошибка в действиях прохода видна на любой видеокарте
inline bool gPassDebugFill = false;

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

// Вид вне кадра: участок своей цели, в который сжимается кадр
struct OffscreenView {
    enum class Clear : uint8 {
        // Цвет (чёрный) и глубина (1) всей цели
        All,
        // Глубина участка (1)
        Region,
        None,
        // Цвет цели перезаписывается целиком: прежний не нужен
        Overwrite,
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
    // Следом идёт вид в ту же цель: проход остаётся открытым, закрывает его ClosePass
    bool mKeepPass {};

    bool IsRegion() const {
        return mRegion.right > mRegion.left && mRegion.bottom > mRegion.top &&
               (mRegion.left > 0 || mRegion.top > 0 || mRegion.right < static_cast<int32>(mWidth) || mRegion.bottom < static_cast<int32>(mHeight));
    }
    // Участок вида в пикселях цели
    Rect GetArea() const { return IsRegion() ? mRegion : Rect {0, 0, static_cast<int32>(mWidth), static_cast<int32>(mHeight)}; }
    // Вся цель width x height с очисткой цвета и глубины, трёхмерное - на всю цель
    static OffscreenView Whole(rhi::RenderTarget target, uint32 width, uint32 height) {
        OffscreenView view;
        view.mTarget = target;
        view.mWidth  = width;
        view.mHeight = height;
        view.mFill   = true;
        return view;
    }
};

// Трёхмерный вид кадра игры
struct FrameViewDesc {
    // Вид рисует в свою цель, покрывающую кадр от угла до правого нижнего края
    // mArea, с чистыми цветом и глубиной; кадр получает mArea из неё позже через
    // GetOwnTargetTexture
    bool mOwnTarget {};
    Rect mArea {};
    // Главный вид кадра: в нём рисуется общее на кадр, при отложенном освещении
    // он освещается
    bool mPrimary {};
    // Глубину цели сцены, оставшуюся от прежних видов, дальше никто не читает, а
    // после копии сцены вид рисует без глубины: очистка глубины в виде чистит всю
    // цель, копия сцены закрывает проход без сохранения глубины
    bool mDepthExpendable {};
    // Подпись вида для отладки
    uint8 mLabel {};
};

// Владелец кадра: цели сцены и кадра, проходы, очистки, растяжение уменьшенной
// сцены, копии и чтения кадра, вывод в окно.
// Кадр игры: BeginGameFrame -> виды сцены -> EndScene -> 2D -> вывод. До EndScene
// всё рисуется в цель сцены (при render.scale < 1 уменьшенную), EndScene один раз
// растягивает её в кадр, дальше всё рисуется в кадр. Кадр без BeginGameFrame - только 2D.
// Прошлый кадр цел до первой записи в текущий: его читают снимки паузы, сделанные до
// начала рисования
class FrameRenderer final : public CanvasHost, public SceneHost {
public:
    bool Init(rhi::Device* device);
    void Shutdown();
    // Размер кадра; цели сцены создаются, если их нет.
    // У палитрового кадра меню уменьшенной сцены нет
    void Resize(uint32 width, uint32 height, uint32 bytesPerPixel);
    void ReleaseTargets();

    bool HasScene() const override { return mSceneTexture.IsValid(); }
    uint32 GetWidth() const { return mWidth; }
    uint32 GetHeight() const { return mHeight; }
    FramePhase GetPhase() const { return mPhase; }
    // Прямоугольник кадра, который покрывает цель текущего рисования
    Rect GetViewArea() const;
    // Нарисованное видом со своей целью - в тот же участок кадра, через очередь 2D
    void DrawOwnTarget(const Rect& area);
    // Свет мира для отрисовок кабины до EndCabLight. shadowBlend - доля нового значения тени
    // салона поверх прошлого кадра
    void BeginCabLight(float radius, const scene3d::CabLight& light, float shadowBlend);
    void EndCabLight();

    void BeginGameFrame() { mPhase = FramePhase::Scene; }
    // Отложенное освещение главного вида (DeferredRenderer); задаётся до Init
    void SetDeferredLighting(bool enabled) { mDeferredLighting = enabled; }
    bool IsDeferredLighting() const { return mDeferredLighting; }
    // Идёт G-фаза главного вида: непрозрачное пишется в G-буфер
    bool InGBufferPhase() const;
    // Главный вид открыт, и G-фаза в нём ещё не начата: BeginLitScene её начнёт
    bool CanLightScene() const;
    // Кадр сцены идёт, и главный вид осветится отложенно: подготовка видов вне кадра до
    // его начала
    bool WillLightScene() const { return mDeferredLighting && mPhase == FramePhase::Scene && mSceneTexture.IsValid(); }
    // Начало G-фазы главного вида: нарисованное до неё (фон) переносится в цель
    // света, дальше непрозрачное идёт в G-буфер. Конец - EndView главного вида:
    // свет, отложенное прозрачное и очередь 2D G-фазы в цель света
    void BeginLitScene();
    // Сцена освещена и до EndScene остаётся в цели света: виды и 2D поверх главного
    // вида рисуются туда же, к экранным цветам её приводит EndScene
    bool InLitScene() const { return mLitScene; }
    // Вид сцены. Виды не вкладываются; вне вида рисование идёт в цель сцены
    void BeginView(const FrameViewDesc& view);
    bool InPrimaryView() const override { return mViewOpen && mView.mPrimary && !InOffscreenView(); }
    // Рисование идёт в побочный вид: вид кадра, кроме главного, или вид вне кадра
    bool InSecondaryView() const { return InOffscreenView() || (mViewOpen && !mView.mPrimary); }
    uint8 GetViewLabel() const { return mViewOpen ? mView.mLabel : 0; }
    void EndView();
    // Копия цели сцены для стадии Scene3D с подложкой: снимается перед первой
    // такой отрисовкой вида, в ней всё нарисованное до неё. В своей цели вида, в
    // виде вне кадра и в фазах отложенного освещения копии нет
    rhi::Texture UpdateSceneBackdrop() override;
    // Отрисовка с проверкой глубины. В виде с mDepthExpendable после копии сцены
    // глубины уже нет: копия закрывает проход без неё, чтобы тайловая видеокарта
    // не выгружала и не загружала глубину всего кадра
    void NoteDepthDraw() override;
    // Проход вида вне кадра внутри любого вида кадра: рисует вызывающий, прямо в
    // устройство. Номер вида кадра и состояние Scene3D не меняются. Не вкладывается
    void BeginOffscreenView(const OffscreenView& view);
    void EndOffscreenView();
    // Вид вне кадра, записанный в свой список команд (ViewRecorder)
    void DrawRecordedView(const OffscreenView& view, rhi::CommandList& commands);
    bool InOffscreenView() const { return mOffscreenTarget.IsValid(); }
    // Текстура в прямоугольник кадра поверх него (отладочные виды)
    void DrawImage(rhi::Texture texture, const Rect& rect);
    void EndScene();
    // Буферы просмотра G-буфера (gGBufferViewMask), нарисованного в этом кадре; 0 - не рисовался
    uint32 GetGBufferViewDrawn() const { return mGBufferViewDrawn; }

    // count == 0 или rects == nullptr - весь кадр; флаги CLEAR_*
    void Clear(uint32 count, const Rect* rects, uint32 flags, uint32 color, float z);
    bool Bind3D(const Rect* viewport) override;
    bool FlushCanvas() override;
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
    // Закрыть проход, если он открыт по этой цели
    void ClosePass(rhi::RenderTarget target);
    void DestroyTarget(rhi::RenderTarget* target);

    bool BindCanvas() override;
    void BeforeCanvasFlush() override;
    void BeforeImageChange(rhi::Texture texture) override;
    Rect GetCanvasArea() const override { return GetViewArea(); }
    bool IsCanvasScaled() const override { return InScaledScene(); }
    bool IsCanvasLinear() const override { return mLitScene && !IsCanvasHeld() && !InOwnTarget(); }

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

    void ReleaseSceneBackdrop();
    void FinishLitScene();
    // Цель света в цель сцены: экспозиция, tone mapping
    void ResolveLitScene();
    // Очередь 2D ждёт конца освещения главного вида
    bool IsCanvasHeld() const { return InGBufferPhase() || mReplayingLate; }
    // Просмотр G-буфера после всех видов сцены, до 2D поверх неё
    void DrawGBufferView();
    // Размер цели трёхмерной сцены
    uint32 SceneWidth() const { return IsSceneScaled() ? mScene3DWidth : mWidth; }
    uint32 SceneHeight() const { return IsSceneScaled() ? mScene3DHeight : mHeight; }
    // Цель размера трёхмерной сцены: сцена и цели отложенного освещения
    bool IsSceneSized(rhi::RenderTarget target) const;
    bool BindTarget(rhi::RenderTarget target, const Rect* viewport);
    bool IsSceneScaled() const { return mScene3D.IsValid(); }
    bool InOwnTarget() const { return mViewOpen && mView.mOwnTarget; }
    // Рисование идёт в уменьшенную цель сцены
    bool InScaledScene() const { return mPhase == FramePhase::Scene && IsSceneScaled() && !InOwnTarget(); }
    // Цель текущего рисования: вид вне кадра, своя цель вида, цель сцены или кадр
    rhi::RenderTarget CurrentTarget() const;
    // Открыть цель текущего рисования; вьюпорт игры в координатах кадра, nullptr - вся цель
    bool BindCurrent(const Rect* viewport);
    void PrepareOwnTarget(uint32 width, uint32 height);
    void ReleaseOwnTarget();
    rhi::Texture SceneColor() const { return IsSceneScaled() ? mScene3D : mSceneTexture; }
    // Что нужно от прежнего содержимого цели, если проход по ней ещё не открыт.
    // Clear при открытом проходе исполняется командой очистки
    struct PassLoad {
        rhi::LoadAction mColor {rhi::LoadAction::Load};
        rhi::LoadAction mDepth {rhi::LoadAction::Load};
    };
    // fillColor - первое за кадр открытие цели сразу заливает её этим цветом
    bool UsePass(rhi::RenderTarget target, const float* fillColor = nullptr, const PassLoad* load = nullptr);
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
    rhi::Pipeline GetFramePipeline(bool sharp);

    rhi::Device* mDevice {};
    rhi::Program mFrameProgram;
    rhi::Program mFrameSharpProgram;
    rhi::Program mColorProgram;
    rhi::VertexLayout mLayout2D;
    rhi::Pipeline mDepthClearPipeline;
    rhi::Pipeline mFramePipeline;
    rhi::Pipeline mFrameSharpPipeline;
    rhi::Sampler mSamplerLinear;
    rhi::Sampler mSamplerPoint;
    rhi::Buffer mVertexBuffer2D;
    uint32 mVertexCapacity2D {};
    uint32 mVertexOffset2D {};

    uint32 mWidth {};
    uint32 mHeight {};
    // Кадр в полном размере, читается процессором; при scale 1 в нём же и сцена
    rhi::Texture mSceneTexture;
    // Глубина трёхмерной сцены, в её размере
    rhi::Texture mSceneDepth;
    // Трёхмерная сцена при render.scale < 1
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
    FrameViewDesc mView;
    bool mViewOpen {};
    uint32 mViewSerial {};
    // Своя цель вида: цвет и глубина от угла кадра
    rhi::Texture mOwnColor;
    rhi::Texture mOwnDepth;
    rhi::RenderTarget mOwnTarget;
    uint32 mOwnWidth {};
    uint32 mOwnHeight {};
    bool mOwnTargetFresh {};
    rhi::Texture mSceneBackdrop;
    // Только при отложенном освещении: копия - приведённая цель света
    rhi::RenderTarget mSceneBackdropTarget;
    uint32 mSceneBackdropWidth {};
    uint32 mSceneBackdropHeight {};
    // Вид, для которого снята копия
    uint32 mSceneBackdropSerial {};
    // Глубина цели сцены не сохранена: следующее открытие её очищает
    bool mDepthDropped {};
    // Вид, глубина которого сброшена копией сцены
    uint32 mDepthDropView {~0u};
    bool mDepthDropLogged {};
    // Трёхмерное после EndScene при уменьшенной сцене уже залогировано
    bool mLate3DLogged {};
    bool mDeferredLighting {};
    // В кадре был проход света: G-буфер и цель света - этого кадра
    bool mLitSceneDrawn {};
    bool mLitScene {};
    bool mReplayingLate {};
    uint32 mGBufferViewDrawn {};
    rhi::RenderTarget mOffscreenTarget;
    // Участок цели вида вне кадра в её пикселях
    bool mOffscreenKeepPass {};
    // Глубина открытого прохода не сохраняется
    bool mPassDepthDiscarded {};
    // Сброс очереди 2D в G-фазе уже залогирован
    bool mCanvasLostLogged {};
};

extern FrameRenderer gFrameRenderer;
