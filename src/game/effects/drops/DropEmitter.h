#pragma once
#include "core/common.h"
#include "math/Vector3.h"

class BlockParticleBatch;
class TheGame;

// Частица капель. Живёт в одном большом массиве (mParticles), прошитом в free-список;
// узлы кочуют между free- и активным списком
struct DropParticle {
    DropParticle* mNext {};
    Vector3 mPos;
    // Снимок mSizeBase в момент спавна; потом не меняется, поэтому
    // проверка "mSize < mMaxSize" в Advance всегда истинна
    float mSize {};
    // Фаза жизни: у трёх наследников растёт от 0 со скоростью mPhaseRate,
    // у снежного убывает от 1.0 (mPhaseRate = -1)
    float mPhase {};
};

// 0x64C72C - база четырёх узлов-эмиттеров TaskDrops (брызги и капли осадков по поверхностям).
// Кадр: SetEnabled -> Update(dt) -> Render(batch); Update гоняет симуляцию, Render сливает геометрию в батч
class DropEmitter {
public:
    // 0x4C2B70
    DropEmitter(TheGame* game);
    virtual ~DropEmitter();

    // 0x4C2C60 - кадровый тик: состарить активные, вернуть мёртвых в free-список,
    // доспавнить по бюджету времени
    virtual void Update(float dt);

    // Продвинуть частицу; 0 = умерла
    virtual int Advance(DropParticle* p, float dt);

    // Заселить частицу из free-списка; 0 = точки спавна не нашлось
    virtual int Spawn(DropParticle* p);

    // Подготовка кадра (пересчёт mColor из палитры и подкачка зон спавна);
    // Update зовёт его в начале кадра, даже когда активных частиц нет
    virtual void PrepareFrame();

    // Вызывателя нет
    virtual void Unused4();

    // 0x4C2D60 - слить геометрию в батч (3 вершины на частицу), всегда возвращает 0.
    // Снежный узел им не пользуется - у него свой Publish
    virtual int Render(BlockParticleBatch* batch);

    // 0x4C31D0 - все наследники переопределяют слот, дописывая очистку своих зон спавна
    virtual void SetEnabled(int on);

    TheGame* mGame;
    int32 mCapacity {1000};        // ёмкость пула частиц
    float mSpawnInterval {0.001f}; // период спавна; перезаписывает TaskDrops::OnPrepareFrame
    float mSpawnAccum {};          // остаток времени до следующего спавна
    // Читателя нет
    uint32 mUnused14 {};
    float mMaxSize {5.5f};     // верхний порог размера в тесте жизни
    float mSizeBase {0.25f};   // размер частицы при спавне
    float mPhaseLimit {0.15f}; // порог фазы в тесте жизни; в Render - ещё и порог LOD
    float mPhaseRate {1.0f};   // скорость фазы (dt * this)
    int32 mEnabled {};
    int32 mLiveCount {};       // живых за кадр; статистика, никто не читает
    DropParticle* mFreeHead {};
    DropParticle* mActiveHead {};
    DropParticle* mParticles {}; // база выделенного массива (для delete[])
    uint32 mColor {};            // ARGB; ставит ctor наследника

protected:
    // Пересчёт mColor из палитры кадра через HSL; узлы различаются добавкой яркости.
    // Снежный узел красится от фазы суток внутри своего Publish
    void UpdateColorFromPalette(float lightnessBias);

    // Общий хвост ctor наследников: выделить пул и прошить free-список
    void AllocPool();
};
