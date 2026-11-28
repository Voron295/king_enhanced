#pragma once
#include "core/common.h"

// Настройки эффектов, декодированные из двух слайдеров графики (23 слота).
// Гейт включается, только если оба слайдера строго выше своих порогов: grf - первого, dtl - второго.
// Имена, кроме Rain/Snow/Drops, выведены по читателям

// --- Гейты 0/1 (пороги grf/dtl в скобках) ---

// (0.0/0.0) сварочные искры, тип net-сообщения 1
inline float gSparksEnabled = 0.0f; // 0x696050
// (0.0/0.0) близнец предыдущего, тип net-сообщения 2
inline float gSparks2Enabled = 0.0f; // 0x69606C
// (0.0/0.0) осколки при столкновении, тип 3 (TaskBlow)
inline float gCrashDebrisEnabled = 0.0f; // 0x696088
// (0.2/0.8) пыль, поднимаемая ветром
inline float gWindDustEnabled = 0.0f; // 0x696058
// (0.2/0.8) листва на ветру
inline float gWindLeavesEnabled = 0.0f; // 0x69609C
// (0.2/0.8) пыль из-под колёс
inline float gWheelDustEnabled = 0.0f; // 0x69605C
// (0.0/0.2) выхлопной пар
inline float gExhaustVaporEnabled = 0.0f; // 0x696074
// (0.5/0.5) блики мокрой дороги
inline float gWetRoadReflectionEnabled = 0.0f; // 0x696084
// (0.5/0.5) конусы фар чужих машин (у машины игрока рисуются всегда)
inline float gRemoteHeadlightsEnabled = 0.0f; // 0x696060
// (0.2/0.5) брызги из-под колёс по мокрой дороге
inline float gWheelSprayEnabled = 0.0f; // 0x6960A4
// (0.2/0.5) шлейф дыма на скорости
inline float gSmokePlumeEnabled = 0.0f; // 0x6960A8

// Гейты осадков: их читают AEffectsInit/AEffectsRestart при создании TaskRain/TaskSnow/TaskDrops
inline float gRainEnabled  = 0.0f; // 0x696080 - (0.5/0.5)
inline float gSnowEnabled  = 0.0f; // 0x6960A0 - (0.5/0.5)
inline float gDropsEnabled = 0.0f; // 0x696064 - (0.5/0.2)

// --- Шкалы (не гейты): пишутся сырым значением слайдера ---

// Четыре глобала получают одно и то же значение grf*0.01; читатель считает
// вероятность спавна частицы как "1.0 - шкала < rand*k + порог"
inline float gDamageSmokeDensity    = 0.0f; // 0x696068
inline float gBlastSmokeDensity     = 0.0f; // 0x69607C
inline float gExplosionSmokeDensity = 0.0f; // 0x696094
inline float gFireSmokeDensity      = 0.0f; // 0x696098

// Шкала от второго слайдера (dtl): читатель выдаёт уровень качества тени
// 3/2/1/0 по лестнице <=0.25 / >0.5 / >0.75
inline float gShadowDetail = 0.0f; // 0x69608C

// --- Слоты без читателей ---

inline float gUnusedGate696054 = 0.0f; // 0x696054 - (0.0/0.2)
inline float gUnusedGate696070 = 0.0f; // 0x696070 - (0.2/0.8)
inline float gUnusedGate696090 = 0.0f; // 0x696090 - (0.2/0.2)
// Не зависит от слайдеров: безусловная 1.0f
inline float gUnusedConst696078 = 0.0f; // 0x696078

// 0x4B9300 - пересчитать все 23 слота по слайдерам
void DecodeGraphicsEffectFlags();
