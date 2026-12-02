#pragma once
#include "graphics/rhi/ConstantStream.h"
#include "graphics/rhi/Device.h"
#include "graphics/scene3d/MaterialDesc.h"
#include "graphics/scene3d/MaterialSlot.h"
#include "graphics/scene3d/StaticMeshArena.h"
#include "math/Rect.h"

#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

class CanvasImageSource;
class Matrix;

// Матрица 4x4 по строкам, трансляция в четвёртой строке
struct RenderMatrix {
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};

namespace scene3d {

// Формат вершин динамической отрисовки
enum class VertexFormat : uint8 {
    // Позиция float3, цвет BGRA, один набор UV (0x142), 24 б
    PositionColorUv,
    // Позиция float3, нормаль float3, один набор UV (0x112), 32 б; освещённое
    Lit1,
    // Позиция float3, цвет BGRA, два набора UV (0x242), 32 б
    Color2,
    // Позиция float3, нормаль float3, два набора UV (0x212), 40 б; освещённое
    Lit2,
    // Позиция float3, нормаль float3, три набора UV (0x312), 48 б; освещённое
    Lit3,
};

inline bool FormatLit(VertexFormat format) {
    return format == VertexFormat::Lit1 || format == VertexFormat::Lit2 || format == VertexFormat::Lit3;
}

// Вершины в кольце кадра: одна заливка на кадр для всех отрисовок кадра во всех
// видах. После перехода кольца через начало кусок не годен (D3D11 отбрасывает
// содержимое буфера) - заливается заново
struct FrameVertices {
    VertexFormat mFormat {};
    uint32 mBaseVertex {};
    uint32 mCount {};
    // Кадр и круг кольца заливки; кадр 0 - не залит
    uint32 mFrame {};
    uint32 mLap {};
};

// Веер first, first + 1, ... -> треугольники (first, first + i, first + i + 1)
// в порядке развёртки веера без индексов; возвращает число записанных индексов
inline uint32 AppendFanIndices(uint16 first, uint32 vertexCount, uint16* out) {
    uint32 written = 0;
    for (uint32 i = 1; i + 1 < vertexCount; ++i) {
        out[written++] = first;
        out[written++] = static_cast<uint16>(first + i);
        out[written++] = static_cast<uint16>(first + i + 1);
    }
    return written;
}

enum class CullOverride : uint8 {
    // Отсечение вида
    Inherit,
    None,
    // Обратное отсечению вида
    Reverse,
};

// Постоянные индексные буферы Scene3D
enum class IndexPattern : uint8 {
    // Квады по 4 вершины: (0, 1, 2, 0, 2, 3) + 4k, kPatternQuads квадов
    Quads,
    // Сетка тени 6 столбцов x 36 строк: клетки от строки 1 и столбца 1, по два
    // треугольника; меньшая сетка - начало узора
    ShadowGrid,
    Count,
};

constexpr uint32 kPatternQuads = 16383;

// Отрисовка вершин из памяти процесса: вершины и индексы из памяти пишутся в
// кольца кадра
struct DynamicDraw {
    VertexFormat mFormat {VertexFormat::PositionColorUv};
    rhi::Topology mTopology {rhi::Topology::Triangles};
    const void* mVertices {};
    uint32 mVertexCount {};
    // Кусок кольца кадра под mVertices: заливается первой отрисовкой кадра,
    // следующие берут вершины из него; nullptr - заливка на каждую отрисовку
    FrameVertices* mSource {};
    // Индексы от первой вершины отрисовки: из памяти или постоянный буфер
    // (GetIndexPattern) с mFirstIndex; без них - без индексов
    const uint16* mIndices {};
    rhi::Buffer mIndexBuffer;
    uint32 mFirstIndex {};
    uint32 mIndexCount {};
    // Наборы UV, которые видит освещённая отрисовка и Color2 (остальные нулевые)
    uint8 mUvCount {1};
    CullOverride mCull {CullOverride::Inherit};
    // Прозрачное с записью глубины, которое в отложенном освещении пишет глубину в
    // G-проход на своём месте в порядке отрисовки, как в forward: отрисовки после
    // него за ним закрыты, цвет смешивается с тем, что нарисовано раньше
    bool mDepthInOrder {};
    // Листва (Color2, один видимый набор UV): в G-буфер - освещаемое без
    // освещаемого материала, цвет вершины - тон альбедо, набор UV 1 - нормаль
    // октаэдром в [0, 1]
    bool mFoliage {};
};

// gObjectFlags.x G-прохода и отложенного прозрачного (SceneDeferred.slang)
enum : int32 {
    kGObjectLinearTextures = 0x1,
    kGObjectLit            = 0x2,
    kGObjectSpecular       = 0x4,
    kGObjectEmissive       = 0x8,
    kGObjectFoliage        = 0x10,
    // Вода моря и полоса горизонта (DynamicDraw::mDepthInOrder) в отложенном прозрачном
    kGObjectWater = 0x20,
    // Мокрое (MaterialDesc::mEnvReflect при отражениях окружения): номер стадии
    // окружения - с kGObjectEnvStageShift
    kGObjectWet = 0x40,
    // Вода с кубом окружения (MaterialDesc::mWaterReflect при отражениях окружения):
    // номер стадии окружения - с kGObjectEnvStageShift
    kGObjectWaterEnv      = 0x80,
    kGObjectLightSetShift = 8,
    kGObjectEnvStageShift = 16,
};

// Отрисовка статического меша из арены модуля
struct StaticDraw {
    rhi::Buffer mVertexBuffer;
    // Пусто - без индексов
    rhi::Buffer mIndexBuffer;
    MeshLayout mLayout {};
    uint32 mBaseVertex {};
    uint32 mVertexCount {};
    uint32 mFirstIndex {};
    uint32 mIndexCount {};
    // Наборы UV, которые видит отрисовка (остальные нулевые)
    uint8 mUvCount {};
    // У вершин есть второй цвет (нулевой): без освещения он идёт в блик
    bool mVertexSpecular {};
    // Постоянный блок материала; nullptr - блок на отрисовку
    MaterialSlot* mSlot {};
    // Цвет палитры и прозрачность материала: блок, собранный с другими, устарел
    uint32 mColor {};
    float mTransparency {};
    // Прозрачность объекта 0..255 (BlockLodFade) и альфа материала без неё
    uint8 mFade {0xFF};
    float mOpaqueAlpha {};
    // Анимация координат текстур; nullptr - без неё
    const UvAnimation* mUvAnimation {};
    CullOverride mCull {CullOverride::Inherit};
    // Сфера меша в пространстве мировой матрицы: центр и радиус, радиус 0 - неизвестна
    float mBounds[4] {};
};

// Отложенное освещение в главном виде: G-фаза пишет непрозрачное в G-буфер, а
// прозрачное копит в отложенный список; Late - проигрывание списка в цель света
// после прохода освещения
enum class DeferredPhase : uint8 {
    Off,
    GBuffer,
    Late,
};

// Камера вида G-фазы: последняя установка камеры рендерером
struct ViewBase {
    RenderMatrix mView {};
    RenderMatrix mProjection {};
    // Вьюпорт в координатах кадра
    Rect mViewport {};
    bool mValid {};
};

class LateDrawList;
struct LateState;

// Ключ сэмплера стадии: адрес, фильтры увеличения и уменьшения, мипы
struct SamplerKey {
    bool mClampU {};
    bool mClampV {};
    bool mMagLinear {};
    bool mMinLinear {};
    bool mMipLinear {};
    bool mMipNone {};
};

} // namespace scene3d

// Трёхмерная сцена поверх rhi::Device: блоки констант по частоте смены (вид,
// окружение, материал, объект), кэш конвейеров и сэмплеров, отрисовка по
// MaterialDesc. Вид, проекция, мировая матрица, вьюпорт, отсечение вида и
// окружение - текущие значения: действуют до следующей записи, кто бы её ни сделал
class Scene3D {
public:
    Scene3D();
    ~Scene3D();

    bool Init(rhi::Device* device, CanvasImageSource* images);
    void Shutdown();
    rhi::Device* GetDevice() const { return mDevice; }
    // Вызов из потока, который вызывает устройство
    bool IsDeviceThread() const;

    // --- состояние вида и окружения
    void SetWorld(const RenderMatrix& world);
    // Аффинные матрицы игры дополняются столбцом (0, 0, 0, 1)
    void SetWorld(const Matrix& world);
    void SetView(const Matrix& view);
    void SetProjection(const RenderMatrix& projection);
    // nullptr - вьюпорт на всю цель вида
    void SetViewport(const Rect* viewport);
    void SetCull(rhi::CullMode cull) { mCull = cull; }
    // Цвета ARGB: 8 бит на канал
    void SetAmbient(uint32 argb);
    // Набор ламп поддерева следующих освещаемых отрисовок G-прохода
    void SetLightSet(uint32 set) { mLightSet = set; }
    // Слой отражения окружения мокрой дороги заменяет проход отражений: такие
    // материалы идут в G-буфер мокрыми
    void SetWetReflections(bool enabled) { mWetReflections = enabled; }
    // Слой окружения воды - куб окружения в G-проходе и отложенном прозрачном
    void SetWaterReflections(bool enabled) { mWaterReflections = enabled; }
    // Мокрое G-прохода рисуется вариантом с лужами (маска луж в G-буфере)
    void SetPuddles(bool enabled) { mPuddles = enabled; }
    // gObjectFlags.x освещаемого: свет, блик и набор ламп
    int32 GLitFlags() const { return scene3d::kGObjectLit | scene3d::kGObjectSpecular | static_cast<int32>(mLightSet << scene3d::kGObjectLightSetShift); }
    // gObjectFlags.x листвы: свет без блика и набор ламп
    int32 GFoliageFlags() const { return scene3d::kGObjectLit | scene3d::kGObjectFoliage | static_cast<int32>(mLightSet << scene3d::kGObjectLightSetShift); }
    void SetFogColor(uint32 argb);
    void SetFogRange(float start, float end);
    // Источники света шейдера, не больше rhi::kSceneMaxLights
    void SetLights(const rhi::LightConstants* lights, uint32 count);
    // Источники мира в осях вида (spot[2] = 1), которые идут после собственных источников
    // в свободные места; вне вида из кабины - пусто. Оси вида - оси глаза: вид из кабины (глаз в начале координат,
    // поворот головы в матрице) и главный вид - одна камера, поэтому координаты источников в них совпадают
    // (шейдер источники с spot[2] = 1 на матрицу вида не умножает)
    void SetCarriedLights(const rhi::LightConstants* lights, uint32 count);
    // Затемнение вида из кабины: доля собственного света кабины (цвет вершин, эмиссия, фоновый
    // свет) и доля потолка освещённого цвета; cabView - вид из кабины со светом мира: блик не выше потолка даже без
    // затемнения (0, 0, false - как в оригинале)
    void SetCabDimming(float own, float ceiling, bool cabView);
    // Подсветка приборов вида из кабины: tint - оттенок и сила (w = 0 - подсветки нет), params - слабое
    // ровное свечение поля циферблата (x), усиление печати (y) и усиление стрелок (z); w - добивка до float4
    void SetBacklight(const float (&tint)[4], const float (&params)[4]);
    // Развёртка окружения: полная матрица движка (12 чисел: right, front, up, pos)
    // и камера в пространстве объекта
    void SetEnvironmentTransform(const float* matrix, const float* camera);
    // Время игры для анимации в шейдере (блок кадра)
    void SetTime(float time) {
        if (mFrame.mCurrent.time[0] != time) {
            Edit(mFrame, rhi::kSceneBlockFrame).time[0] = time;
        }
    }

    // Отрисовка материала текущим видом, окружением и мировой матрицей
    void DrawDynamic(const scene3d::MaterialDesc& material, const scene3d::DynamicDraw& draw);
    void DrawStatic(const scene3d::MaterialDesc& material, const scene3d::StaticDraw& draw);
    // Треугольники PositionColorUv или Color2 с индексами из памяти: подряд идущие
    // отрисовки с тем же материалом, конвейером, текстурами, мировой матрицей и
    // вьюпортом сливаются в одну. Пакет рисуется перед любой другой отрисовкой,
    // очередью 2D, сменой блоков вида, окружения и кадра и на границах вида
    void DrawBatched(const scene3d::MaterialDesc& material, const scene3d::DynamicDraw& draw);
    // Очередь 2D с более поздними отрисовками рисуется вслед за пакетом
    void FlushBatch();
    // Пакет с этой текстурой выводится до её изменения или уничтожения
    void FlushBatchUsing(rhi::Texture texture);
    bool HasBatch() const { return mBatch.mVertexCount != 0; }
    bool IsFlushingBatch() const { return mBatchFlushing; }
    rhi::Buffer GetIndexPattern(scene3d::IndexPattern pattern) const { return mPatterns[static_cast<uint32>(pattern)]; }
    // Кусок залит в этом кадре и с тех пор кольцо не проходило через начало
    bool IsFrameCurrent(const scene3d::FrameVertices& vertices) const { return vertices.mFrame == mFrameSerial && vertices.mLap == mVertexLap; }
    // Конец кадра: куски кольца прошлого кадра не годны
    void EndFrame() { ++mFrameSerial; }
    // Номер кадра: растёт в конце каждого кадра
    uint32 GetFrameSerial() const { return mFrameSerial; }

    // --- арены статических мешей; из любого потока
    void RegisterArena(StaticMeshArena* arena);
    void UnregisterArena(StaticMeshArena* arena);
    // Буфер уничтожается сразу в потоке устройства, иначе на следующем выводе кадра
    void ReleaseBuffer(rhi::Buffer buffer);
    // Поток устройства: уничтожение буферов, отданных из других потоков
    void ReleaseDeferred();
    // Арены, чьи копии данных отрисовки ждут освобождения (залиты с отрисовки);
    // visit зовётся под замком реестра: модуль не удаляется, пока его обходят
    void VisitArenasWithPendingCopies(void (*visit)(StaticMeshArena& arena));
    // Материалы изменились на ходу: постоянные блоки собираются заново
    void InvalidateMaterials() { ++mMaterialGeneration; }

    // --- отложенное освещение
    void SetDeferredPhase(scene3d::DeferredPhase phase) { mDeferredPhase = phase; }
    scene3d::DeferredPhase GetDeferredPhase() const { return mDeferredPhase; }
    // Отрисовка материала сейчас пишет в G-буфер: G-фаза, непрозрачное с записью глубины
    bool WritesGBuffer(const scene3d::MaterialDesc& material) const;
    // Рендерер поставил камеру: в G-фазе запоминается вид для прохода света
    void CaptureViewBase();
    const scene3d::ViewBase& GetViewBase() const { return mViewBase; }
    void ResetViewBase() { mViewBase.mValid = false; }
    // Отложенный список G-фазы рисуется текущей целью (цель света) в фазе Late;
    // текущее состояние Scene3D после проигрывания прежнее
    void ReplayLate();

    // --- проходы вне кадра (тени, грани кубов, отладочный вид)
    // Только глубина: смешиваемое и без записи глубины не рисуется, цвет не пишется
    void SetDepthOnly(bool depthOnly) { mDepthOnly = depthOnly; }
    // Смещение и зажим глубины следующих отрисовок (карты теней) - rhi::RasterState;
    // twoSided - без отсечения граней
    void SetShadowRaster(int32 depthBias, float slopeBias, bool depthClip, bool twoSided);
    void ResetShadowRaster();
    // Текущие вид и проекция; viewport - вьюпорт в координатах кадра, false - вся цель вида
    bool GetCurrentView(RenderMatrix& view, RenderMatrix& projection, Rect& viewport) const;
    // Текущее состояние (вид, окружение, мир, вьюпорт, отсечение) и фаза
    // отложенного освещения на время вложенного прохода; без вложения
    void SaveState();
    void RestoreSavedState();

private:
    // Собственные источники, за ними источники мира - в блок окружения
    void PublishLights();

    template <typename T>
    struct BlockState {
        T mCurrent {};
        T mUploaded {};
        uint32 mOffset {};
        bool mValid {};
    };

    // Блоки материала и объекта пакет возвращает себе сам
    template <typename T>
    T& Edit(BlockState<T>& block, uint32 index) {
        if (index != rhi::kSceneBlockMaterial && index != rhi::kSceneBlockObject && HasBatch()) {
            FlushBatch();
        }
        mDirty |= 1u << index;
        return block.mCurrent;
    }

    // Буферы и счётчики отрисовки после подготовки материала и конвейера
    struct Submit {
        rhi::Pipeline mPipeline;
        rhi::Buffer mVertexBuffer;
        uint32 mStride {};
        rhi::Buffer mIndexBuffer;
        // Постоянный блок материала; пусто - блок из кольца
        rhi::Buffer mMaterialBuffer;
        uint32 mMaterialOffset {};
        uint32 mBaseVertex {};
        uint32 mVertexCount {};
        uint32 mFirstIndex {};
        uint32 mIndexCount {};
        // nullptr - вьюпорт на всю цель вида
        const Rect* mViewport {};
    };

    // Состояние, с которым собран пакет: блок материала, мировая матрица,
    // конвейер, текстуры и вьюпорт - по значению
    struct Batch {
        rhi::SceneMaterialConstants mMaterial {};
        RenderMatrix mWorld {};
        rhi::Pipeline mPipeline;
        rhi::Texture mTextures[rhi::kSceneStages] {};
        rhi::Sampler mSamplers[rhi::kSceneStages] {};
        Rect mViewport {};
        bool mViewportSet {};
        std::vector<uint8> mVertices;
        std::vector<uint16> mIndices;
        uint32 mVertexCount {};
        scene3d::VertexFormat mFormat {};
        // Флаги блока объекта: G-прохода, видимые наборы UV и флаги меша
        int32 mGBufferFlags {};
        int32 mUvCount {};
        int32 mMeshFlags {};
    };

    rhi::SceneMaterialConstants& EditMaterial() { return Edit(mMaterial, rhi::kSceneBlockMaterial); }
    // Класс отрисовки в главном виде при отложенном освещении; LateHdr -
    // проигрывание отложенного списка в цель света
    enum class DrawClass : uint8 {
        Forward,
        GLit,
        GUnlit,
        Late,
        LateHdr,
    };
    enum class BlendMode : uint8 {
        Off,
        Alpha,
        // Прибавление по альфе: светящееся отложенное
        Add,
    };

    // Блок объекта: текущая мировая матрица и флаги отрисовки
    void PrepareObject(bool normal, int32 uvCount = 0, int32 meshFlags = 0, int32 gbufferFlags = 0) { WriteObject(mWorld, normal, uvCount, meshFlags, gbufferFlags); }
    const Rect* GetViewport() const { return mViewportSet ? &mViewport : nullptr; }
    rhi::Sampler GetSampler(const scene3d::SamplerKey& key);
    // Программа варианта; повторный запрос того же ключа не идёт в устройство
    rhi::Program GetProgram(const rhi::SceneShaderKey& key);
    rhi::Pipeline GetPipeline(rhi::Program program, const rhi::VertexLayout& layout, uint32 layoutId, BlendMode blend, bool depthTest, bool depthWrite, rhi::CompareFunc func, rhi::CullMode cull, rhi::Topology topology);
    // Изменённые блоки - одной записью в кольцо, привязка всех блоков к обеим
    // стадиям. false - бэкенд отказал в записи
    bool BindConstants(rhi::Buffer materialBuffer = {}, uint32 materialOffset = 0);
    // Сброс Canvas, текстуры стадий. false - текстура стадии не готова.
    // gbufferFlags - G-проход: текстуры видом sRGB, иначе бит перевода в шейдере
    bool BeginDraw(const scene3d::MaterialDesc& material, rhi::Texture* textures, rhi::Sampler* samplers, uint8* present, int32* gbufferFlags = nullptr);
    DrawClass Classify(const scene3d::MaterialDesc& material, bool lit) const;
    // Листва в G-буфер идёт освещаемой
    DrawClass ClassifyDynamic(const scene3d::MaterialDesc& material, const scene3d::DynamicDraw& draw, bool lit) const;
    // gObjectFlags.x отрисовки класса drawClass
    int32 DrawFlags(DrawClass drawClass, const scene3d::MaterialDesc& material, bool lit, bool foliage) const;
    static BlendMode ResolveBlend(const scene3d::MaterialDesc& material, DrawClass drawClass);
    // gObjectFlags.x отложенного: освещаемое с бликом (биты 1, 2) или светящееся (бит 3)
    static int32 LateHdrFlags(const scene3d::MaterialDesc& material, bool lit);
    // Биты воды с кубом и стадии окружения; 0 - слой воды как в данных
    int32 WaterFlags(const scene3d::MaterialDesc& material) const;
    // Вариант поверхности в ключе программы по gObjectFlags.x отрисовки
    uint32 SurfaceKeyFlags(int32 gbufferFlags, bool gbuffer, bool hdr) const;
    bool SkipDepthOnly(const scene3d::MaterialDesc& material) const;
    rhi::CullMode DrawCull(scene3d::CullOverride drawCull) const;
    void CountClass(DrawClass drawClass);
    void SubmitDynamic(const scene3d::MaterialDesc& material, const scene3d::DynamicDraw& draw, DrawClass drawClass, bool lit);
    // Отрисовка в отложенный список с текущим состоянием; lit - у вершин есть нормали
    void RecordLate(const scene3d::MaterialDesc& material, const scene3d::DynamicDraw* dynamic, const scene3d::StaticDraw* staticDraw, bool batched, bool lit);
    // Состояние вида, окружения, мира, вьюпорта и отсечения из списка
    void RestoreState(const scene3d::LateState& state, const rhi::SceneViewConstants& view, const rhi::SceneEnvironmentConstants& environment);
    void SubmitDraw(const Submit& submit, const rhi::Texture* textures, const rhi::Sampler* samplers);
    // Туман (бит 0) и блик (бит 1) мешей: в блоке объекта и в ключе программы
    static uint32 AreaFlags(const scene3d::MaterialDesc& material);
    // Запись в кольцо кадра с началом, кратным align; laps (если задан) растёт при
    // переходе через начало. false - не влезает или отказ бэкенда
    bool WriteRing(rhi::Buffer buffer, uint32 capacity, uint32* cursor, uint32* laps, uint32 align, const void* data, uint32 bytes, uint32* offset, uint32* counter);
    // Вершины отрисовки с куском кадра: заливка, если кусок не этого кадра и круга
    // кольца или залит в другом формате и числе вершин
    bool PrepareFrameVertices(const scene3d::DynamicDraw& draw, uint32 stride);
    // areaInBlock - туман и блик в блоке (иначе - во флагах объекта)
    static void FillMaterial(const scene3d::MaterialDesc& desc, const uint8* present, bool areaInBlock, rhi::SceneMaterialConstants& c);
    // Блок статической отрисовки: альфа материала без прозрачности объекта
    static void FillStaticMaterial(const scene3d::MaterialDesc& desc, const uint8* present, const scene3d::StaticDraw& draw, rhi::SceneMaterialConstants& c);
    // Постоянный блок материала: смещение в хранилище, ключ программы без тумана и блика
    bool PrepareSlot(const scene3d::MaterialDesc& desc, const uint8* present, const scene3d::StaticDraw& draw);
    // Текстуры и сэмплеры стадий материала. false - текстура есть, но не готова
    bool PrepareStages(const scene3d::MaterialDesc& material, rhi::Texture* textures, rhi::Sampler* samplers, uint8* present, int32* gbufferFlags);
    static void ResolveDepth(scene3d::DepthMode mode, bool* test, bool* write, rhi::CompareFunc* func);
    void WriteObject(const RenderMatrix& world, bool normal, int32 uvCount, int32 meshFlags, int32 gbufferFlags);
    bool SameBatchState(const rhi::SceneMaterialConstants& material, rhi::Pipeline pipeline, const rhi::Texture* textures, const rhi::Sampler* samplers) const;

    rhi::Device* mDevice {};
    CanvasImageSource* mImages {};
    rhi::ConstantStream mConstants;
    BlockState<rhi::SceneViewConstants> mView;
    BlockState<rhi::SceneEnvironmentConstants> mEnvironment;
    // Собственные источники (SetLights) и источники мира (SetCarriedLights)
    rhi::LightConstants mOwnLights[rhi::kSceneMaxLights] {};
    uint32 mOwnLightCount {};
    rhi::LightConstants mCarriedLights[rhi::kSceneMaxLights] {};
    uint32 mCarriedLightCount {};
    BlockState<rhi::SceneMaterialConstants> mMaterial;
    BlockState<rhi::SceneObjectConstants> mObject;
    BlockState<rhi::SceneFrameConstants> mFrame;
    // Привязывается только в фазе Late
    BlockState<rhi::SceneLightsConstants> mLights;
    uint32 mDirty {};
    uint32 mLightSet {};
    bool mWetReflections {};
    bool mWaterReflections {};
    bool mPuddles {};

    RenderMatrix mWorld {};
    Rect mViewport {};
    bool mViewportSet {};
    rhi::CullMode mCull {rhi::CullMode::Back};

    std::unordered_map<uint64, rhi::Pipeline> mPipelines;
    rhi::Sampler mSamplers[64];
    rhi::SceneShaderKey mProgramKey;
    rhi::Program mProgram;

    rhi::Buffer mVertexBuffer;
    uint32 mVertexCapacity {};
    uint32 mVertexOffset {};
    // Круги кольца вершин; растёт и при пересоздании кольца
    uint32 mVertexLap {};
    uint32 mFrameSerial {1};
    rhi::Buffer mIndexBuffer;
    uint32 mIndexCapacity {};
    uint32 mIndexOffset {};
    rhi::Buffer mPatterns[static_cast<uint32>(scene3d::IndexPattern::Count)];

    Batch mBatch;
    bool mBatchFlushing {};

    // Хранилище постоянных блоков материалов: дописывается, переполненное
    // заменяется новым буфером (прежний дочитывают уже записанные отрисовки)
    rhi::ConstantStream mMaterialStore;
    uint32 mStoreLap {};
    uint32 mMaterialGeneration {1};

    scene3d::DeferredPhase mDeferredPhase {};
    bool mDepthOnly {};
    // Смещение и зажим глубины конвейеров: номер в ключе конвейера, 0 - без смещения
    std::vector<rhi::RasterState> mRasterVariants;
    uint32 mRasterVariant {};
    bool mShadowTwoSided {};
    struct SavedState;
    std::unique_ptr<SavedState> mSaved;
    scene3d::ViewBase mViewBase;
    std::unique_ptr<scene3d::LateDrawList> mLate;

    uint32 mDeviceThread {};
    std::mutex mArenaMutex;
    std::vector<StaticMeshArena*> mArenas;
    std::vector<rhi::Buffer> mDeferredBuffers;
};

extern Scene3D gScene3D;
