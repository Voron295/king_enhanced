#pragma once
#include "core/common.h"
#include "math/Vector3.h"

class MarineNode;
class TheGame;
struct MarineGcEntry;
struct MarineRoamTriangle;

// Глобалы морского модуля

// Объект игры

// 0x725E38. Пишет MarineNode::MarineNode, читают MarineMesh::StepWater (время
// реплея) и MarineSurface::Draw (модули комнаты). Отдельный от gTheGame глобал с
// тем же значением
inline TheGame* gMarineTheGame = nullptr;

// 0x6F33D0 - синглтон блока моря. Создаёт PreLoadGame, зануляет
// TheGame_EndLevelCleanup. Кроме моря его читают WindDebris_EmitParticles (над
// морем листва не спавнится) и TaskDrops (снимок в ctor'е задачи)
inline MarineNode* gMarineNode = nullptr;

// Волна и ветер

// 2pi
inline const float gMarineTwoPiMesh = 6.28319979f; // 0x725DE4
inline const float gMarineTwoPiRoam = 6.28319979f; // 0x725EFC

// 0x725F00 - вектор ветра для MarineRoam::WaveInit
inline const Vector3 gMarineWind = {0.0f, 8.0f, 0.0f};

// 0x725F10 - upDir отражения и нормаль near-вершины в MarineSurface::EmitTriangle
inline const Vector3 gMarineUpNormal = {0.0f, 0.0f, 1.0f};

// 0x725FA8 - 2pi для угла и приращения угла частиц пены
inline const float gMarineFoamTwoPi = 6.28319979f;

// Конфиг модуля (пишет MarineConfig_Init)

inline uint32 gMarineRefineSteps   = 0xA;  // 0x725E58 - лимит шагов RefineStep
inline int32 gMarineFoamEnabled    = 1;    // 0x725E60 - гейт пены
inline int32 gMarineFoamCapacity   = 50;   // 0x725E68 - MarineFoam::mCapacity
inline int32 gMarineFoamDrawCount  = 120;  // 0x725E74 - число точек облака MarineFoam
inline int32 gMarineMaxLodDepth    = 11;   // 0x725E80 - GetMaxLodDepth
inline int32 gMarineBufferCapacity = 1500; // 0x725E84 - GetBufferCapacity
inline int32 gMarineSubdivBudget   = 1500; // 0x725E88 - множитель GetSubdivLevel

// 0x725E7C. Читает и временно подменяет на 10 только MarineRoam::Finalize; на
// глубину карвинга не влияет
inline uint32 gMarineLodCap = 0xB;

// cos(pi/4) - порог отсева в MarineSurface::TriWeight/EdgeWeight
inline const float gMarineWeightThreshold = 0.707105517f; // 0x725E90

// 0x685ABC - гейт refine; писателей нет
inline uint32 gMarineRefineEnabled = 1;

// Временное кольцо GC

// 0x725D80. Используется только внутри MarineRoam::GcNodes, между вызовами пусто
inline MarineGcEntry* gMarineGcHead = nullptr;
inline uint32 gMarineGcCount        = 0;

// Стек форсированного дробления

// 0x7241E8. Используется только внутри MarineRoam::SplitCell, между вызовами пуст.
// Индекс с единицы: вершина растёт перед записью, слот [0] не используется.
// Границы не проверяются: длинная цепочка mBaseNeighbor при засеве выходит за массив
inline uint32 gSplitStackTop               = 0;
inline MarineRoamTriangle* gSplitStack[57] = {};
