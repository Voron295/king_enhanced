#pragma once
#include "game/blocks/BlockGlow.h"

class Renderer;
class TheGame;
class BlockGenerator;

// 0x64C828 - элемент пула динамического свечения. Живёт один кадр: PoolAdd/PoolAddEx
// снимают Hidden и заполняют поля, Render рисует каждым видом кадра, не меняя узел,
// Hidden ставит и курсор обнуляет AEffectsBeginRender. Пул на 100 узлов
class GlowNode : public BlockGlow {
public:
    // Вид свечения: 0 - корона с вращающимися UV, 1 - блик со сдвигом по углу обзора.
    // При значениях >= 2 Render пропускает расчёт и рисует вырожденный квад
    int32 mKind;
    // phase = курс камеры * mPhaseMul + mPhaseBase
    float mPhaseBase;
    float mPhaseMul;
    // Дистанции интерполяции хранятся в квадрате
    float mFarDistSq;
    float mNearDistSq;
    // Размер билборда на дальней/ближней границе
    float mSizeFar;
    float mSizeNear;
    // Подтяг точки к камере вдоль луча взгляда (у BlockGlowPool_Add жёстко 0)
    float mPullNear; // "g1", у него же переключается список кадров в режиме kFlagThroughClouds
    float mPullFar;
    // Неподвижная опорная точка; Render рисует её копию, подтянутую к камере вида
    Vector3 mBasePos;

    GlowNode(); // 0x4C5190

    // 0x4C51C0
    int Render(int renderFlags, Renderer* renderer) override;

    // --- Пул узлов (100 штук) ---

    // 0x4C4F60 - создать пул (идемпотентно) и наполнить каждый узел квадом-билбордом,
    // прицепив его к контейнеру "__ThatSortNode"
    static void PoolCreate(TheGame* game);
    // 0x4C5850 - скрыть все 100 узлов
    static void PoolHideAll();
    // 0x4C5880 - отцепить узлы от дерева и снести пул
    static void PoolDestroy();

    // --- Наполнители пула ---
    // Занимают узел под курсором, заполняют его и снимают Hidden; 1 - успех, 0 - пул кончился.
    // Порядок аргументов near-first, а порядок полей far-first; дистанции хранятся в квадрате

    // 0x4C58D0 - mPullNear/mPullFar нулевые
    static int32 PoolAdd(int32 kind, const Vector3* pos, float phaseBase, float nearDist, float farDist, float sizeNear, float sizeFar, Material* material, float phaseMul);

    // 0x4C5AB0 - подтяг берётся из аргументов
    static int32 PoolAddEx(int32 kind, const Vector3* pos, float phaseBase, float nearDist, float farDist, float sizeNear, float sizeFar, Material* material, float pullNear, float pullFar, float phaseMul);
};

// 0x69626C - курсор пула свечения; обнуляет его AEffectsBeginRender
extern int32 gGlowPoolCursor;

// "$$DynamicGlow" - параметры свечения в b3d внутри ShapeParams. Запись пакованная
// и невыровненная: имя материала занимает ровно 6 байт посреди mValues, поэтому всё за ним
// читается со сдвигом 2, а размер записи = 4*mValueCount - 2. Под кэш материала в записи
// четыре байта (в файле ноль), сам кэш лежит в генераторе
#pragma pack(push, 1)

// Форма A - свечение с вращением короны. mValueCount 9 (без подтяга, типы 0-4)
// либо 11 (с подтягом, типы 5-9)
struct DynamicGlowParamsA {
    float mNearDist;
    float mFarDist;
    float mSizeNear;
    float mSizeFar;
    float mPhaseMul;
    float mPhaseBase;
    char mMaterialName[6]; // ровно 6 байт, отсюда весь перекос
    uint32 mMaterialSlot;  // место под кэш материала, не используется
    float mPullNear;       // только при mValueCount == 11
    float mPullFar;        // только при mValueCount == 11
};

// Форма B - без вращения (фаза 0, множитель 1). mValueCount 7 (тип 3) либо 9 (тип 8, с подтягом)
struct DynamicGlowParamsB {
    float mNearDist;
    float mFarDist;
    float mSizeNear;
    float mSizeFar;
    char mMaterialName[6];
    uint32 mMaterialSlot;
    float mPullNear; // только при mValueCount == 9
    float mPullFar;  // только при mValueCount == 9
};

#pragma pack(pop)

VALIDATE_SIZE(DynamicGlowParamsA, 0x2A); // 42 = 4*11 - 2
VALIDATE_SIZE(DynamicGlowParamsB, 0x22); // 34 = 4*9  - 2

// Тип свечения $$DynamicGlow (ShapeParams::mFlags): форма из базы, шлейфа и ядра;
// Ex-близнец добавляет подтяг (PoolAddEx)
enum : int32 {
    kGlowBaseTrailCore   = 0,
    kGlowBase            = 1,
    kGlowBaseTrail       = 2,
    kGlowCore            = 3,
    kGlowBaseCore        = 4,
    kGlowBaseTrailCoreEx = 5,
    kGlowBaseEx          = 6,
    kGlowBaseTrailEx     = 7,
    kGlowCoreEx          = 8,
    kGlowBaseCoreEx      = 9,
};

// Отрисовка "$$DynamicGlow": свечение рисует пул, грань куба окружения берёт его в огни куба.
// Всегда возвращает 0
int DynamicGlowResourceCallback(int renderFlags, Renderer* renderer, BlockGenerator* block);
// 0x4C5C90 - подготовка "$$DynamicGlow": разворачивает точку блока в мир и по типу
// свечения (mParams.mFlags) накидывает в пул от одного до восьми билбордов
int DynamicGlowPrepareCallback(int renderFlags, Renderer* renderer, BlockGenerator* block);
