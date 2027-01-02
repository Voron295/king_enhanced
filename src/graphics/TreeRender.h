#pragma once
#include "core/common.h"
#include "game/blocks/collision/ShapeParams.h"

class RenderCollector;
class Renderer;
class BlockGenerator;
class GameModule;

// Биты ShapeParams::mFlags генератора деревьев
enum : int32 {
    kTreeHasCrown     = 0x1,
    kTreeSharp        = 0x2, // коллизия ствола "sharpTerrainTree"
    kTreeVariantShift = 4,   // биты 4-7 - вариант материалов
    kTreeTypeShift    = 8,
    kTreeTypeMask     = 0xF,
};

// Тип дерева (биты 8-11): геометрия ствола и кроны
enum : int32 {
    kTreeCrossBillboard  = 0, // один скрещённый билборд на всю высоту
    kTreeTrunkBHighCrown = 1, // ствол-B, крона от второй точки
    kTreeTrunkBMidCrown  = 2, // ствол-B, крона от середины первого сегмента
    kTreeTrunkAWideCrown = 3, // ствол-A и широкий билборд
    kTreeWideBillboard   = 4, // без ствола, широкий билборд
    kTreeThickTrunkA     = 5, // толстый ствол-A из двух сегментов
    kTreeVeryThickTrunk  = 6,
};

// Значений ShapeParams у построенного дерева: первые восемь - ветер
constexpr int32 kTreeLiveValues = 12;

// Сбитое дерево (TreeBox): без ветра
inline bool IsTreeBroken(const ShapeParams& params) {
    return params.mValueCount == 2 && params.mParam == 1;
}

// Процедурный движок деревьев ($$TreeGenerator1).
namespace TreeRender {
// 0x5C8AA0 - render-callback блока-генератора деревьев; регистрирует его
// TheGame::InitInternalTasks как ресурс "$$TreeGenerator1".
int TreeGeneratorCallback1(int renderFlags, Renderer* renderer, BlockGenerator* gen);
// Живой инстанс дерева из спеки (ShapeParams 10 -> 12): материалы, тень, коллизия
// ствола "sharpTerrainTree"
void BuildTree(BlockGenerator* gen);
// Построить деревья модуля при загрузке, чтобы коллизия деревьев не зависела от
// того, какие из них успела увидеть камера. Без сессии движка деревьев (до
// AEffectsInit) ничего не делает
void BuildModuleTrees(GameModule* module);
// Снять генератор со списка построенных деревьев (деструктор генератора)
void ForgetTree(BlockGenerator* gen);
// Шаг кадра (TheGame::StepScene): ветер всех построенных деревьев, время качания крон, начало
// их построения и смена списка фонарей подсветки. Отрисовка в любом виде только читает их
void PrepareFrame(float dt);
// Отметить дерево, крону которого нарисует вид сборщика; зовётся из заданий сбора
void RequestCrown(BlockGenerator* gen, const RenderCollector& collector);
// Начать построение крон деревьев, которых не было в прошлом кадре: после сбора всех видов
// кадра. Отрисовка первой кроны дождётся его сама
void StartNewCrowns();
// Дождаться построения: расчёт меняет ветер и сами деревья, поэтому до него оно закончено
void WaitCrowns();
// Очистить список фонарей подсветки перед видом, который рисуется без StepScene
void ResetLamps();
} // namespace TreeRender

class BlockGenerator;
class BlockShadow;
class Vector3;
class Material;
class Vector4; // math/Vector4.h - именно class

// --- Приёмники движка деревьев: пишет AEffectsInit через сеттеры, читает движок ---
typedef BlockShadow* (*TreeShadowEmitFn)(BlockGenerator* gen, Material* mat, const Vector3* pos, float size);

// 0x70EC08 - callback эмита тени дерева.
extern TreeShadowEmitFn gTreeShadowEmit;
// 0x70EC0C - парный callback raycast'а земли под тенью.
extern void* gTreeShadowRaycast;
// 0x70EC14 - тени деревьев включены. Ставит 1 AEffectsInit
extern int32 gTreeShadowsEnabled;

// 0x5C63C0 - сессия движка деревьев: билдер кроны gCrownBuilder, материалы тени, индексы
// кроны, список фонарей gTreeLampGrid
void TreeEngineInit(Material* shadTree1, Material* shadTree0);
// 0x5C64B0 - парное освобождение
void TreeEngineShutdown();
