#pragma once
#include "core/common.h"
#include "platform/Platform.h"

#include <atomic>

namespace rhi {

// Доли времени устройства рендера по работе
enum FrameSection : uint32 {
    kSectionPrepare, // константы, текстуры стадий, поиск конвейера
    kSectionUpload,  // запись вершин, индексов и констант в буферы
    kSectionBind,    // привязки цели, конвейера, буферов, текстур
    kSectionDraw,    // сам вызов отрисовки
    kSectionCount,
};

// Пути отрисовки моделей b3d
enum MeshPath : uint32 {
    kMeshPathIndexed,  // индексный элемент: вершины меша, индексы элемента
    kMeshPathElement,  // элемент со склеенными гранями
    kMeshPathFace,     // грань, детальный путь
    kMeshPathFaceFlat, // грань, упрощённый путь
    kMeshPathCount,
};

struct MeshDrawCounters {
    uint32 mDraws[kMeshPathCount] {};
    // Отрисовки с анимацией координат текстур, с прозрачностью объекта, с
    // bump-слоем, гранями с обратным отсечением
    uint32 mAnimated {};
    uint32 mFaded {};
    uint32 mBump {};
    uint32 mCullCcw {};
    // Отрисовки из статических буферов
    uint32 mStatic {};
};

// Пути отрисовки эффектов
enum EffectPath : uint32 {
    kEffectGlow,        // свечения b3d: BlockGlow, TaskMotion, TaskEffectAnim
    kEffectDynamicGlow, // $$DynamicGlow (GlowNode)
    kEffectParticle,    // частицы AnimParticleNode и наследников
    kEffectTwin,        // двойники $$StaticGlow (TwinNode): модель b3d
    kEffectShadow,      // тени машин и TrashBox (ContactShadowMesh)
    kEffectReflection,  // блики фар на мокрой дороге (ReflectionItem)
    kEffectTrace,       // следы колёс (BlockTraceGroup)
    kEffectPeople,      // $$People (BlockPeople)
    kEffectSparks,      // искры TaskParticlesBlock, линии
    kEffectClods,       // комья ParticleCloud, точки
    kEffectTreeShadow,  // тень дерева (BlockShadow)
    kEffectWeather,     // дождь, снег, брызги, штрихи капель (BlockParticleBatch)
    kEffectTerrain,     // поверхность терраина (TerrainSurface)
    kEffectVegetation,  // растительность терраина (TerrainDetailChunkLayer)
    kEffectTree,        // деревья (TreeRender)
    kEffectWater,       // поверхность моря (MarineSurface)
    kEffectHorizon,     // горизонт моря (MarineNode)
    kEffectFoam,        // пена (MarineFoam)
    kEffectPathCount,
};

struct EffectDrawCounters {
    uint32 mDraws[kEffectPathCount] {};
    uint32 mVertices[kEffectPathCount] {};
    // Байты вершин в раскладке Scene3D и индексов кольца, которые займут эти отрисовки
    uint32 mRingBytes {};
};

// Источники света кадра во всех видах; источник считается один раз за кадр
struct LightCounters {
    // Поданные в менеджер света: всего и из них направленные (солнце, луна), фары
    // (приоритет 140..150) и лампы, светящие только своему поддереву
    uint32 mApplied {};
    uint32 mDirectional {};
    uint32 mHeadlights {};
    uint32 mSubtree {};
    // Хотя бы раз попавшие в первые 8 включённых слотов, которые видит шейдер
    uint32 mLit {};
    // Не принятые менеджером света: все 255 узлов заняты
    uint32 mManagerDropped {};
    // Наибольшие за кадр: источников в менеджере, включённых слотов, глубина стека света
    uint32 mPeakSources {};
    uint32 mPeakEnabled {};
    uint32 mPeakStack {};
};

// Отложенное освещение за кадр: отрисовки по классам, источники вида, проходы
struct DeferredCounters {
    // Отрисовки G-прохода с освещением и без, отложенные до конца освещения
    // (прозрачное, без записи глубины) и фон до G-фазы в главном виде
    uint32 mGLit {};
    uint32 mGUnlit {};
    uint32 mLate {};
    uint32 mBackground {};
    // Байты копий вершин и индексов отложенных отрисовок
    uint32 mLateBytes {};
    // Источники вида: всего, лампы поддерева (из них с урезанной дальностью) и
    // не вошедшие в предел прохода
    uint32 mLights {};
    uint32 mSubtree {};
    uint32 mLimited {};
    uint32 mDropped {};
    // Неподвижные лампы, поданные без обхода их блока
    uint32 mOffscreenLamps {};
    // Лампы, которых проход света не подал: в список вида их дописал обход отрисовки
    uint32 mLateLamps {};
    // Наборы ламп поддерева вида и пиксели, которым не хватило своего набора
    uint32 mLightSets {};
    uint32 mLightSetOverflow {};
    // Сбросы очереди 2D внутри G-фазы: нарисованное затрёт приведение
    uint32 mCanvasLost {};
    // Проигрывание отложенного: освещаемые, светящиеся и прочие отрисовки;
    // освещаемые, которым не хватило предела ламп объекта
    uint32 mLateLit {};
    uint32 mLateEmissive {};
    uint32 mLateAlpha {};
    uint32 mLateLightsOver {};
    // Фары, стоп-сигналы и задний ход машин среди источников вида
    uint32 mVehicleLights {};
    // Кластеры прохода света: с источниками, номера во всех списках, наибольший
    // список (за кадр), упёршиеся в предел и отброшенные попадания
    uint32 mClusterCells {};
    uint32 mClusterIndices {};
    uint32 mClusterPeak {};
    uint32 mClusterOverflow {};
    uint32 mClusterDropped {};
    // Кадры с проходом освещения
    uint32 mFrames {};
};

// Виды теней отложенного освещения за кадр: обходы, их трёхмерные отрисовки и
// время главного потока; наибольшее число занятых видов атласа (за кадр)
struct ShadowCounters {
    // Обходы видов теней и карты, оставленные с прошлых кадров
    uint32 mViews {};
    uint32 mReused {};
    uint32 mDraws {};
    uint64 mTicks {};
    uint32 mSlots {};
    // Каскады солнца и луны: обходы, отрисовки, время главного потока
    uint32 mCascadeViews {};
    uint32 mCascadeDraws {};
    uint64 mCascadeTicks {};
    // Кадры с видами теней
    uint32 mFrames {};
    // Пятна-тени оригинала в главном виде deferred: бледнее оригинала и не
    // нарисованные (ShadowSettings::BlobShadows)
    uint32 mBlobFaded {};
    uint32 mBlobHidden {};
    // Деревья, не попавшие в теневые виды: внутри пирамиды главной камеры, но не
    // нарисованные главным видом
    uint32 mTreesHidden {};
};

// Отражения окружения deferred: грани куба (обходы), их отрисовки, комнаты и время
// главного потока, обмены кубов (с ними - время префильтра куба чтения и
// заполнения дальнего куба), префильтры дальнего куба и их время, сбросы пробы,
// проходы отражений, отрисовки воды с кубом; отражение по экрану: копии цели
// света, резкие проходы для размытия, время главного потока на копию и резкий
// проход с мипами и проход отражений, отрисовки воды с SSR
struct EnvCounters {
    uint32 mFaces {};
    uint32 mDraws {};
    uint32 mRooms {};
    uint64 mTicks {};
    uint32 mSwaps {};
    uint64 mFilterTicks {};
    uint32 mFarFilters {};
    uint64 mFarFilterTicks {};
    uint32 mResets {};
    uint32 mPasses {};
    uint32 mWaterDraws {};
    uint32 mSsrCopies {};
    uint32 mSsrTraces {};
    uint64 mReflectTicks {};
    uint32 mSsrWaterDraws {};
    uint32 mPuddleDraws {};
    // Огни в кубе: пятен на гранях, источников-кандидатов граней, время сбора и
    // отбора на главном потоке
    uint32 mLights {};
    uint32 mLightSources {};
    uint64 mLightTicks {};
};

// Номер кадра для счёта "один раз за кадр"; растёт в конце каждого кадра
inline uint32 gCounterFrame = 1;

// Счётчики рисования за текущий кадр. Счёт идёт всегда, время - только
// при включённом gFrameTiming
struct FrameCounters {
    uint32 mDraws3D {};
    uint32 mDraws2D {};
    uint32 mVertices3D {};
    uint32 mIndices3D {};
    uint32 mConstantUploads {};
    uint32 mConstantSkips {};
    uint32 mConstantBytes {};
    uint32 mTransformCalls {};
    // Списки отрисовки видов: записи, контексты и корни, отсечённые при сборе
    uint32 mListRoots {};
    uint32 mListCulled {};
    uint32 mListContexts {};
    // Непрозрачные куски очередей и группы, которыми они нарисованы
    uint32 mListOpaque {};
    uint32 mListGroups {};
    // Переносы уменьшенной трёхмерной сцены в кадр полного размера и обратно
    uint32 mSceneStretches {};
    MeshDrawCounters mMesh {};
    EffectDrawCounters mEffects {};
    LightCounters mLights {};
    DeferredCounters mDeferred {};
    ShadowCounters mShadows {};
    EnvCounters mEnv {};
    // Кольца вершин и индексов Scene3D: записанные байты и переходы через начало
    uint32 mSceneVertexBytes {};
    uint32 mSceneIndexBytes {};
    uint32 mSceneRingWraps {};
    // Время внутри вызовов устройства рендера, кроме вывода кадра
    uint64 mDeviceTicks {};
    // Запись команд при render.thread != 0: проигрывание и ожидание потока
    // рендера внутри mDeviceTicks (остаток - время записи вместе с работой
    // вызывающих), команды и байты кадра, передачи буфера посреди кадра
    uint64 mDeviceReplayTicks {};
    uint32 mCommands {};
    uint32 mCommandBytes {};
    uint32 mUploadBytes {};
    uint32 mFlushes {};
    // Ожидание потока рендера главным: всё и та часть, что внутри mDeviceTicks
    uint64 mThrottleTicks {};
    uint64 mDeviceThrottleTicks {};
    // Записи в постоянно отображённые кольца, ждавшие видеокарту
    uint32 mRingWaits {};
    uint64 mSectionTicks[kSectionCount] {};
    uint32 mDeviceDepth {};
    // Текущий участок внешнего вызова устройства (kSectionCount - вне участков)
    // и момент его начала
    uint32 mSection {kSectionCount};
    uint64 mSectionStart {};
};

// Счётчики бэкенда за текущий кадр. Пишет только поток, исполняющий команды
// бэкенда; время ожидания - только при включённом gFrameTiming
struct BackendCounters {
    uint32 mPipelineChanges {};
    uint32 mTextureBinds {};
    // Привязки другой цели к конвейеру
    uint32 mTargetSwitches {};
    uint32 mPasses {};
    uint32 mBufferMaps {};
    uint32 mTextureUploads {};
    uint32 mTextureUploadBytes {};
    // Ожидание при выводе кадра: смена буферов и ожидание видеокарты
    uint64 mWaitTicks {};
    // Проигрывание записанных команд без вывода кадра
    uint64 mReplayTicks {};
    // Поток рендера ждёт команд
    uint64 mIdleTicks {};

    void Add(const BackendCounters& other);
};

inline FrameCounters gFrameCounters;
inline BackendCounters gBackendCounters;
// Читает и поток рендера
inline std::atomic<bool> gFrameTiming {};
// Поток, который ведёт gFrameCounters (вызывает устройство).
// Фоновая загрузка модулей тоже заливает поверхности, её вызовы не считаются
inline std::atomic<uint32> gFrameCountersThread {};

inline bool IsFrameCountersThread() {
    return platform::CurrentThreadId() == gFrameCountersThread.load(std::memory_order_relaxed);
}

// Конец кадра на стороне бэкенда: gBackendCounters уходят в снимок и обнуляются
void PublishBackendCounters();
// Накопленное в снимке с прошлого вызова; зовёт главный поток
BackendCounters TakeBackendCounters();

// ringIndices - индексы, которые отрисовка пишет в кольцо (постоянный узор не в счёт).
// Отрисовка из куска кольца кадра считает вершины, только когда заливает кусок
inline void CountEffectDraw(EffectPath path, uint32 vertices, uint32 ringIndices = 0) {
    static constexpr uint8 kVertexBytes[kEffectPathCount] = {24, 24, 24, 0, 32, 32, 32, 32, 24, 24, 24, 24, 40, 24, 24, 48, 32, 24};
    EffectDrawCounters& effects                           = gFrameCounters.mEffects;
    ++effects.mDraws[path];
    effects.mVertices[path] += vertices;
    effects.mRingBytes += vertices * kVertexBytes[path] + ringIndices * 2;
}

// Пятно-тень, прозрачность которого изменена (alpha < 1; 0 - не нарисовано)
inline void CountBlobShadow(float alpha) {
    ShadowCounters& counters = gFrameCounters.mShadows;
    if (alpha <= 0.0f) {
        ++counters.mBlobHidden;
    } else {
        ++counters.mBlobFaded;
    }
}

// Один замер часов на границу: время с прошлой границы уходит текущему участку
inline uint64 MarkSection(uint32 next) {
    const uint64 now = platform::PerfCounter();
    if (gFrameCounters.mSection < kSectionCount) {
        gFrameCounters.mSectionTicks[gFrameCounters.mSection] += now - gFrameCounters.mSectionStart;
    }
    gFrameCounters.mSection      = next;
    gFrameCounters.mSectionStart = now;
    return now;
}

// Время вызова устройства; вложенные вызовы не считаются дважды. Внешний вызов
// открывает участок section; часы читаются только при включённом gFrameTiming
class DeviceTimeScope {
public:
    explicit DeviceTimeScope(FrameSection section = kSectionCount) {
        if (!gFrameTiming || !IsFrameCountersThread()) {
            return;
        }
        mCounted = true;
        if (gFrameCounters.mDeviceDepth++ == 0) {
            mStart = MarkSection(section);
        }
    }
    ~DeviceTimeScope() {
        if (mStart != 0) {
            gFrameCounters.mDeviceTicks += MarkSection(kSectionCount) - mStart;
            gFrameCounters.mDeviceDepth = 0;
        } else if (mCounted && gFrameCounters.mDeviceDepth != 0) {
            --gFrameCounters.mDeviceDepth;
        }
    }
    DeviceTimeScope(const DeviceTimeScope&)            = delete;
    DeviceTimeScope& operator=(const DeviceTimeScope&) = delete;

private:
    uint64 mStart {};
    bool mCounted {};
};

// Смена участка внутри DeviceTimeScope: участок длится до следующей смены или
// до конца внешнего вызова
inline void SwitchSection(FrameSection section) {
    if (gFrameCounters.mDeviceDepth != 0 && IsFrameCountersThread()) {
        MarkSection(section);
    }
}

} // namespace rhi
