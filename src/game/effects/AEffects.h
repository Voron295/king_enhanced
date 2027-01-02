#pragma once
#include "core/common.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockGenerator.h"
#include "game/effects/TaskDelayEff.h"
#include "game/effects/ThatSortNode.h"
#include "game/tasks/Task.h"
#include "math/Vector3.h"

class BlockEffectGroup;
class GameModule;
class Material;
class Renderer;
class TheGame;

// Сессионный жизненный цикл эффектов: AEffectsInit - старт сессии,
// AEffectsRestart - конец сессии, AEffectsShutdown - выгрузка уровня

// 0x696250 - контейнер "afterThis", к которому цепляются TraceManager и BlockPeople
extern BlockEffectGroup* gAfterThisContainer;
// 0x69624C и 0x6F6A88 - один и тот же объект "__ThatSortNode" в двух глобалах.
// Shutdown зануляет только первый - второй остаётся висячим
extern class ThatSortNode* gThatSortNode;
extern ThatSortNode* gThatSortNodeAlias;
// 0x6F63F0 / 0x696274 - блоки тени и отражения
extern class BlockShadowObj* gBlockShadowObj;
extern class BlockReflection* gBlockReflection;
// 0x696220 / 0x696224 - кэш модулей "common" и "trucks"
extern GameModule* gModuleCommon;
extern GameModule* gModuleTrucks;
// 0x696214 / 0x696254 / 0x696258 - per-session задачи кластера
extern class TaskDelayEff* gTaskDelayEff;
// 0x6F66C8 - объект сносит teardown менеджера задач
extern class TaskParticles* gTaskParticles;
extern Task* gTaskDrops;
extern class TaskWindDebris* gTaskWindDebris;
// 0x671700 - конфиг из блока-ссылки "GeometryKey" карты: потолок числа живых пылинок
// (limit * min(1/dt, 20) * 0.05)
extern int32 gGeometryKeyLimit;

class SoundRef;
// 0x696724 - звуковые хэндлы: blowgazstation0..3, blowkapot0..3, burning0..1
extern SoundRef* gAEffectsSounds[10];

// 0x6F33E0 - эффекты заморожены: TaskDrops пропускает все Update и публикации,
// но сброс счётчиков вершин идёт как обычно
extern int32 gEffectsFrozen;

// 0x4B96D0 - старт сессии. Возврат - имя первой неразрешённой ссылки от ProcessLink либо nullptr
const char* AEffectsInit(TheGame* game);

// 0x695FD0 / 0x695348 / 0x695E50 - цветовая рампа огненных ламп, 32 узла
extern float gFireLightColorR[32];
extern float gFireLightColorG[32];
extern float gFireLightColorB[32];

// 0x4B9CF0 - конец сессии: сброс висячих указателей прошлой сессии и пересоздание per-session задач
void AEffectsRestart(TheGame* game);

// 0x4BAD60 - выгрузка уровня
void AEffectsShutdown();

// Начало расчёта кадра: тени и отражения прошлого кадра снимаются
void AEffectsBeginFrame();
// Начало отрисовки главного вида: снимается то, что собирает сам обход сцены
void AEffectsBeginRender();

// Камера вида, который рисует эффект. Главный вид - позиция и курс камеры игры,
// прочие (зеркала) - камера своего рендерера. Курс - поворот вокруг Z, при
// котором мировой front смотрит по горизонтали туда же, куда вид
struct EffectViewCamera {
    Vector3 mPos;
    double mYaw {};
};
EffectViewCamera GetEffectViewCamera(const Renderer* renderer);
