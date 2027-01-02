#pragma once
#include "core/common.h"
#include "game/effects/traces/TraceGroundRef.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

class BlockContainer;
class BlockRoom;
class BlockTraceGroup;
class ColPoint;
class GameModule;
class Material;
class TheGame;
class TraceNode;

// Перо - состояние следа одного колеса: две последние точки полосы с привязками к земле
// и полуширинами, чтобы на каждом шаге выпустить четырёхугольник между ними
struct TraceSlot {
    Vector3 mDir0;    // направление в предыдущей точке
    Vector3 mDir1;    // направление в текущей
    Vector3 mPos0;    // предыдущая точка
    Vector3 mPos1;    // текущая
    float mWidth0 {}; // ширина следа в предыдущей точке
    float mWidth1 {}; // в текущей
    TraceGroundRef mGround0;
    TraceGroundRef mGround1;

    // 0x4BC980
    TraceSlot() = default;
    ~TraceSlot() {}
};

// Менеджер следов шин на земле; создаётся AEffectsInit / AEffectsRestart с ёмкостью 20 и
// префиксом материалов "trace". Vehicle::make_vehIn зовёт AddPoint на каждое колесо, автомат слота
// на каждом шаге выпускает EmitQuad (6 вершин в кольцевой буфер TraceNode); TraceNode::Render
// публикует буферы в BlockTraceGroup ("_TDTN"), тот рисует и обнуляет счётчики.
// mNodeIndex никогда не инкрементится: из кольца в 10 узлов живёт один, и весь бюджет следов -
// два буфера по 1200 вершин (200 квадов на слой); дальше новые сегменты затирают старые по кольцу
class TraceManager {
public:
    // Узлов в кольце (используется только нулевой)
    static const int32 kNodeCount = 10;
    // Слоёв следа - столько же, сколько материалов
    static const int32 kLayerCount = 2;

    // Состояние слота mState
    enum : int32 {
        kTraceNoPoint  = 0,
        kTraceOnePoint = 1,
        kTraceStrip    = 2, // полоса идёт
    };
    // Конечный автомат на слот
    int32* mState;
    // Номер кадра последнего обновления слота (разрыв -> сброс автомата)
    int32* mLastFrame;
    // Слоты-перья, по одному на колесо
    TraceSlot* mSlots;
    // Второй такой же массив: аллоцируется и разрушается, но никем не используется
    TraceSlot* mSlotsUnused;
    TheGame* mGame;
    // Ёмкость (оба сайта создания передают 20)
    int32 mCapacity;
    // Материалы двух слоёв следа ("<prefix>0" и "<prefix>1"); ctor ставит обоим флаг 0x40000
    // (z-тест без записи)
    Material* mMaterials[kLayerCount] {};
    // Модуль материалов следов: их номера текстур - в его массивах
    GameModule* mMaterialModule {};
    // Контейнер, к которому привязан блок ("afterthis")
    BlockContainer* mParent {};
    // Блок-агрегатор
    BlockTraceGroup* mBlock {};
    // Кольцо узлов с буферами вершин
    TraceNode* mNodes[kNodeCount] {};
    // Индекс в кольце mNodes; никогда не инкрементится
    int32 mNodeIndex {};

    // 0x4BC7F0
    TraceManager(const char* prefix, TheGame* game, int32 capacity);

    // 0x4BCD40
    ~TraceManager();

    // 0x4BCAB0 - привязать менеджер к контейнеру: найти в нём готовый блок "_TDTN" либо создать новый
    void AttachToContainer(BlockContainer* parent);

    // 0x4BCE60 - принять точку следа от колеса
    void AddPoint(const ColPoint* contact, float width, int32 slot, int32 layer);

    // 0x4BD960 - выпустить четырёхугольник полосы между двумя точками слота: 6 вершин в буфер узла
    void EmitQuad(int32 slotIndex, int32 layer);

    // 0x4BCDE0 - линейный поиск материала по имени в модуле; this не используется
    Material* FindMaterial(const char* name, GameModule* module);
};

// Синглтон подсистемы; создают AEffectsInit / AEffectsRestart, разрушает AEffectsShutdown
inline TraceManager* gTraceManager = nullptr; // 0x696218

// Порог разрыва следа - косинус предельного угла между соседними сегментами, cos(5.0).
// Аргумент в радианах: порог соответствует 5 радианам (~73.5 градуса), а не 5 градусам
inline float gTraceMinDirDot = 0.2836622f; // 0x695C74
