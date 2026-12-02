#pragma once
#include "graphics/frame/LightClusters.h"
#include "graphics/rhi/Device.h"

#include <array>
#include <vector>

struct RenderLight;
struct RenderMatrix;
struct VehicleLight;

// Настройка render.exposure: множитель света перед тонмаппингом отложенного освещения
inline float gDeferredExposure = 1.0f;
// Настройка render.globalLamps: лампа поддерева светит всем пикселям в своей
// дальности; выключена - только своему поддереву, как в forward
inline bool gDeferredGlobalLamps = true;
// Настройка render.offscreenLamps: при глобальных лампах неподвижные лампы комнат
// светят и тогда, когда обход главного вида до их блока не дошёл
inline bool gDeferredOffscreenLamps = true;
// Настройка render.glowGain: множитель светящегося отложенного (ореолы, свечения,
// блики), которое прибавляется к свету сцены
inline float gDeferredGlowGain = 2.0f;
// Просмотр G-буфера (отладочная панель): бит на rhi::GBufferView, 0 - выключен
inline uint32 gGBufferViewMask = 0;
// Уровень мипа плиток "Куб окружения" и "Зеркальный шар" просмотра G-буфера
inline float gEnvDebugMip = 0.0f;
// Настройка render.headlightCones: фары машин - лучи от фар с профилем ближнего и
// дальнего света, стоп-сигналы и задний ход - слабые источники (параметры -
// gHeadlightSettings); прожекторы фар модели в список вида не идут. Выключена -
// прожекторы над пятном, как в forward
inline bool gDeferredHeadlightCones = true;

// Доли света мира в кабине: солнце и луна, свои фары, фонари и лампы, фары чужих машин
struct CabLightShares {
    float directional = 1.0f;
    float ownBeam     = 1.0f;
    float lamp        = 1.0f;
    float otherBeam   = 1.0f;
};

// Сетка плиток просмотра G-буфера в долях кадра сцены: плитки квадратные в
// долях, то есть с пропорциями кадра, сетка по центру
struct GBufferViewLayout {
    float mX {};
    float mY {};
    float mTile {};
    uint32 mColumns {};
    uint32 mCount {};
    rhi::GBufferView mViews[rhi::kGBufferViewCount] {};
};

// Отложенное освещение главного вида (graphics.quality.lighting): G-буфер в
// размере трёхмерной сцены, список источников вида, кластеры и полноэкранные проходы.
// Кадр вида: фон рисуется как в прямом пути и переносится в цель света, G-фаза
// пишет непрозрачное в G-буфер, проход света добавляет источники кластера пикселя и туман,
// копия цели света с глубиной уходит в источник отражений по экрану, резкий проход SSR
// шероховатых пишет попадания для размытия, проход отражений добавляет куб и SSR,
// стекло кабины снимает копию цели света, отложенное прозрачное
// рисуется в цель света, приведение переводит её в кадр сцены. Порядок проходов
// ведёт FrameRenderer
class DeferredRenderer {
public:
    bool Init(rhi::Device* device);
    void Shutdown();
    bool IsReady() const { return mDevice != nullptr; }

    // Цели в размере сцены
    bool PrepareTargets(uint32 width, uint32 height);
    void ReleaseTargets();
    // Альбедо, нормаль, туман, цель света и глубина
    rhi::RenderTarget GetGBufferTarget() const { return mGBufferTarget; }
    // Только цель света
    rhi::RenderTarget GetLightTarget() const { return mLightTarget; }
    // Цель света с глубиной G-буфера: отложенное прозрачное
    rhi::RenderTarget GetLateTarget() const { return mLateTarget; }
    // Цель света (RGBA16F, линейный цвет до экспозиции)
    rhi::Texture GetLightTexture() const { return mLight; }

    // Источники главного вида: позиции и направления в мире, цвет как в данных.
    // range - дальность окна спада; subtree - лампа поддерева, limited - её
    // дальность урезана по сфере поддерева, keepScoped - лампа поддерева и при
    // gDeferredGlobalLamps. Возврат - номер лампы, которая светит только наборам
    // с ней, иначе -1
    void BeginView();
    // Растёт с каждым BeginView: номер списка источников вида
    uint32 GetViewSerial() const { return mViewSerial; }
    int32 AddLight(const RenderLight& light, float range, bool subtree, bool limited, bool keepScoped);
    // Светит всем; номер в списке вида или -1, если список полон
    int32 AddVehicleLight(const VehicleLight& light);
    // Тень источника index: номер вида атласа (ShadowMaps), сила 0..1, сдвиг точки
    // по нормали на метр расстояния до источника; у луча фары - действующее начало
    // света (отложенная отрисовка вне вида главной камеры тени не принимает и
    // берёт прежнее)
    void SetLightShadow(int32 index, int32 view, float strength, float normalOffset, float beamStart);
    size_t GetLightCount() const { return mLights.size(); }
    // Источник списка вида в мире
    const rhi::DeferredLightConstants& GetLight(uint32 index) const { return mLights[index]; }
    const LightClusterStats& GetClusterStats() const { return mClusters.GetStats(); }
    // Номер набора ламп поддерева по маске номеров из AddLight; набор 0 - пустой
    uint32 FindLightSet(const uint32* mask);
    // Источники отложенной освещаемой отрисовки в пространстве вида view:
    // направленные (не больше kLateMaxDirectional) и до kLateMaxLights прочих из
    // глобальных и ламп набора set, чья дальность задевает сферу объекта (центр в
    // мире и радиус; радиус < 0 - сфера неизвестна, отбор по центру). При избытке
    // берутся источники с наибольшим вкладом в ближайшей к источнику точке сферы.
    // Пишет число и источники out; false - кандидатов больше предела
    bool SelectObjectLights(const float* sphere, uint32 set, const RenderMatrix& view, rhi::SceneLightsConstants& out);
    // Источники мира для вида из кабины в осях вида главной камеры (spot[2] = 1), цвет в
    // гамме, как у источников D3D7: направленные с долей directional (солнце в тени),
    // затем глобальные, чья дальность задевает кабину у глаза, по убыванию вклада у глаза.
    // Лучи фар - конусы D3D7; фары внутри кабины - свои, с долей ownBeam,
    // чужие - otherBeam, остальные лампы - lamp; у источника с лучом - ещё его вид из глаза.
    // Пишет не больше capacity, возвращает число
    uint32 SelectCabLights(const CabLightShares& shares, rhi::LightConstants* out, uint32 capacity);

    // Проходы; цель открыта вызывающим, вьюпорт - вся цель
    void DrawImport(rhi::Texture sceneColor);
    // scaleX, scaleY - пиксели цели на пиксель кадра
    void DrawLighting(float scaleX, float scaleY);
    // Отражение по экрану: копия цели света после прохода света (rgb - свет, a -
    // глубина вида, мипы): проход отражений пишет в саму цель и читать её не может. Prepare - нужна ли копия в этом кадре (создаёт её цель);
    // Draw - в открытую цель копии, false - копия не нарисована; Finish - вне
    // прохода, мипы, только после нарисованной копии
    bool PrepareScreenReflections();
    rhi::RenderTarget GetScreenReflectionTarget() const { return mSsrTarget; }
    bool DrawScreenReflectionSource();
    void FinishScreenReflectionSource();
    // Резкий проход SSR шероховатых для размытия (цвет и уверенность, признак и путь
    // луча; в размере сцены или вдвое меньше, с мипами) - после снятой копии.
    // Prepare - нужен ли проход (создаёт цели); Draw - в открытую цель, вьюпорт ставит
    // сам, false - не нарисован; Finish - вне прохода, мипы, только после нарисованного
    bool PrepareScreenReflectionTrace();
    rhi::RenderTarget GetScreenReflectionTraceTarget() const { return mSsrTraceTarget; }
    bool DrawScreenReflectionTrace();
    void FinishScreenReflectionTrace();
    // Отражения куба окружения и по экрану в цель света после прохода света, тем же видом
    void DrawReflections();
    void DrawResolve();
    // Вода с кубом окружения в G-проходе и отложенном прозрачном: константы
    // заливаются при первой такой отрисовке фазы, затем куб, копия цели света и
    // константы привязываются к каждой. Проба кадра рисуется после обхода главного
    // вида, поэтому вода G-прохода берёт куб и точку съёмки прошлого круга,
    // отложенное прозрачное - уже этого кадра; копию цели
    // света G-проход берёт прошлого кадра с её видом, отложенное прозрачное - этого.
    // Без куба константы помечают это, и слой воды остаётся прежним. Begin - с
    // начала G-фазы (и для констант луж), Unbind - снять куб и копию
    void BeginWaterReflections();
    void BindWaterReflections();
    void UnbindWaterReflections();
    // Лужи на мокром G-прохода (вариант SceneSurface::Puddles): константы по
    // gPuddles заливаются при первой такой отрисовке кадра и привязываются к каждой
    void BindPuddles();
    // Атлас и константы теней для отложенного прозрачного: после прохода света (он
    // заливает константы кадра) и до проигрывания; bind false - снять атлас
    void BindLateShadows(bool bind);
    // Просмотр G-буфера текущего кадра поверх цели сцены; false - программы нет
    bool DrawDebugView(const GBufferViewLayout& layout);
    // Наибольшие плитки для буферов mask
    static GBufferViewLayout LayoutDebugView(uint32 mask);

private:
    rhi::Pipeline CreatePipeline(rhi::ProgramId id, bool additive);
    // Прибавление цвета без записи альфы
    rhi::Pipeline CreateReflectPipeline(rhi::ProgramId id);
    // count не больше kFullscreenTextures; samplers == nullptr - точечный у всех
    void DrawFullscreen(rhi::Pipeline pipeline, const rhi::Texture* textures, uint32 count, const rhi::Sampler* samplers = nullptr);
    rhi::DeferredLightConstants& NewLight();
    bool ReflectionsActive() const;
    // Копия цели света снята в кадре Scene3D с номером serial
    bool SsrCopyOf(uint32 serial) const { return mSsrFrame != 0 && mSsrFrame == serial && mSsrSource.IsValid(); }
    // Резкий проход SSR нарисован в кадре serial по его копии
    bool SsrTraceOf(uint32 serial) const { return SsrCopyOf(serial) && mSsrTraceFrame == serial && mSsrTrace.IsValid(); }
    // Константы прохода отражений (и копии для SSR) по последнему проходу света
    bool UploadReflectConstants();
    // Вид копии и параметры луча; available false - SSR без копии (только куб)
    void FillScreenReflection(rhi::SsrConstants& out, bool available) const;
    // Константы размытия SSR (DeferredReflectConstants::ssrBlur)
    void FillScreenReflectionBlur(float* out) const;
    // Куб, копия цели света (screen) и резкий проход SSR (blur) в их слоты
    void BindReflectionSources(bool bind, bool screen, bool blur);
    void ReleaseScreenReflections();
    void ReleaseScreenReflectionTrace();
    // Источники вида в текстуру, номера направленных в c; списки кластеров
    void UploadLights(const RenderMatrix& view, const RenderMatrix& projection, rhi::DeferredConstants& c);

    static constexpr uint32 kFullscreenTextures = rhi::kShadowCascadeSlot + 1;
    // Проход отражений и копия для SSR: четыре буфера G-буфера
    static constexpr uint32 kReflectTextures = 4;
    // Уровней мипа копии цели света: размытие отражений шероховатого
    static constexpr uint32 kSsrMipLevels = 7;

    rhi::Device* mDevice {};
    rhi::Pipeline mImportPipeline;
    rhi::Pipeline mLightPipeline;
    rhi::Pipeline mResolvePipeline;
    rhi::Pipeline mDebugPipeline;
    rhi::Pipeline mReflectPipeline;
    rhi::Sampler mSampler;
    rhi::Buffer mConstants;
    rhi::Buffer mDebugConstants;
    rhi::Buffer mReflectConstants;
    rhi::Buffer mWaterConstants;
    // Константы воды залиты для фазы (G-прохода или отложенного прозрачного) и с
    // кубом или без
    bool mWaterUploaded {};
    bool mWaterUploadedLate {};
    bool mWaterUploadedCube {};
    rhi::Buffer mPuddleConstants;
    bool mPuddlesUploaded {};
    rhi::Pipeline mSsrPipeline;
    rhi::Texture mSsrSource;
    rhi::RenderTarget mSsrTarget;
    uint32 mSsrLevels {};
    // Цель копии не создалась: до смены размера целей не пробуется
    bool mSsrFailed {};
    // Номер кадра (Scene3D::GetFrameSerial) снятой копии, 0 - копии нет; mSsrView -
    // её вид (без параметров луча)
    uint32 mSsrFrame {};
    rhi::SsrConstants mSsrView {};
    // Резкий проход SSR: цвет на уверенность и уверенность, признак прослеженного и
    // путь луча; mSsrTraceStep - пикселей сцены на тексель (0 - целей нет)
    rhi::Pipeline mSsrTracePipeline;
    rhi::Texture mSsrTrace;
    rhi::Texture mSsrTraceInfo;
    rhi::RenderTarget mSsrTraceTarget;
    uint32 mSsrTraceLevels {};
    uint32 mSsrTraceStep {};
    uint32 mSsrTraceWidth {};
    uint32 mSsrTraceHeight {};
    uint32 mSsrTraceFrame {};
    // Цели резкого прохода не создались: до смены размера целей не пробуются
    bool mSsrTraceFailed {};
    // _33, _43 проекции вида последнего прохода света
    float mDepthParams[2] {0.0f, 1.0f};
    // _11, _22, _31, _32 проекции и вид в мир (строки направлений и камера) того же вида
    float mProjectionParams[4] {1.0f, 1.0f, 0.0f, 0.0f};
    float mViewToWorld[4][4] {};
    // Вьюпорт и кластеры последнего прохода света, как в rhi::DeferredConstants
    float mViewportParams[4] {};
    float mClusterParams[2] {1.0f, 1.0f};
    // Источники вида (RGBA32F, строка на источник) и наборы ламп (R32UI)
    rhi::Texture mLightTexture;
    rhi::Texture mLightSetTexture;
    LightClusters mClusters;

    uint32 mWidth {};
    uint32 mHeight {};
    rhi::Texture mAlbedo;
    rhi::Texture mNormal;
    rhi::Texture mFog;
    rhi::Texture mLight;
    rhi::Texture mDepth;
    rhi::RenderTarget mGBufferTarget;
    rhi::RenderTarget mLightTarget;
    rhi::RenderTarget mLateTarget;

    // Мировые позиции и направления; в пространство вида - при проходе света
    std::vector<rhi::DeferredLightConstants> mLights;
    std::vector<rhi::DeferredLightConstants> mViewLights;
    uint32 mViewSerial {};
    std::vector<std::array<uint32, rhi::kDeferredLightWords>> mLightSets;
    // Кандидаты SelectObjectLights: вклад и номер источника
    std::vector<std::pair<float, uint32>> mCandidates;
};

extern DeferredRenderer gDeferredRenderer;
