#pragma once
#include "core/common.h"

class Material;

// Таблицы материалов эффектов. Наполнитель идёт, пока GetMaterialByName находит
// следующее имя; первый ненайденный материал кладётся в таблицу как NULL и служит терминатором.
// Ёмкость (25) не проверяется: 25 подряд идущих материалов в .res дадут запись за границу таблицы

const int32 kEffectMaterialTableCapacity = 25;
typedef Material* EffectMaterialTable[kEffectMaterialTableCapacity];

// Счётчик - число найденных материалов (индекс терминирующего NULL)
inline EffectMaterialTable gMsmokeMaterials = {}; // 0x695C10
inline EffectMaterialTable gMvaporMaterials = {}; // 0x695C78
inline EffectMaterialTable gCrPartMaterials = {}; // 0x695928
inline EffectMaterialTable gDustMaterials   = {}; // 0x694A20
inline EffectMaterialTable gBurnMaterials   = {}; // 0x6949B8
inline EffectMaterialTable gLeaveMaterials  = {}; // 0x6961AC

inline int32 gMsmokeMaterialsCount = 0;           // 0x696228
inline int32 gMvaporMaterialsCount = 0;           // 0x69622C
inline int32 gBurnMaterialsCount   = 0;           // 0x696230
inline int32 gCrPartMaterialsCount = 0;           // 0x696234
inline int32 gDustMaterialsCount   = 0;           // 0x696238
inline int32 gLeaveMaterialsCount  = 0;           // 0x69623C

// "noise" - шесть отдельных материалов огней тягача из ModuleTrucks:
// фары (head), задний ход (rvrs), стоп (stop)
inline Material* gMatLNoiseHead = nullptr; // 0x695CDC
inline Material* gMatLgHead     = nullptr; // 0x695CE0
inline Material* gMatLgRvrs     = nullptr; // 0x695CE4
inline Material* gMatLgStop     = nullptr; // 0x695CE8
inline Material* gMatLNoiseStop = nullptr; // 0x695CEC
inline Material* gMatLNoiseRvrs = nullptr; // 0x695CF0

// Материалы тени эффектов: "effect_Shadow" из ModuleTrucks и "shadtree0" из ModuleCommon
inline Material* gEffectShadowMaterial = nullptr; // 0x694854
inline Material* gShadTree0            = nullptr; // 0x694858

void InitMsmokeMaterials();
void InitMvaporMaterials();
void InitCrPartMaterials();
void InitDustMaterials();
void InitBurnMaterials();
void InitLeaveMaterials();
void InitNoiseMaterials();
void InitEffectShadowMaterials();
