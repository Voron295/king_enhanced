#pragma once
#include "core/common.h"

class Renderer;
class BlockGenerator;
class Vector3;

// Ресурс "$$WeldingSparkles" - сварочный пост: раз в шаг сцены с вероятностью 40% выбрасывает
// одну искру из точки в заданном направлении. В данных встречается только в bb.b3d,
// блоки "weldingL" и "weldingR"

// 0x4CC020 - GeneratorRenderCallback, renderFlags не используется. Отмечает пост видимым
// в главном виде; искры для отмеченных постов выпускает шаг сцены
int WeldingSparklesResourceCallback(int renderFlags, Renderer* renderer, BlockGenerator* block);

// Искры постов, отмеченных с прошлого шага. У каждого игрока свои, в сеть не уходят
void StepWeldingSparkles();

// 0x4BA290 - эмиссия искр в gTaskParticles. broadcastToMp: 1 - событие своё, уходит
// и в сеть; 0 - пришло по сети, только локальная эмиссия
void EmitSparks(Vector3* pos, Vector3* velocity, int32 broadcastToMp);

// 0x4BA370 - близнец EmitSparks со своим гейтом gSparks2Enabled и net-типом 2:
// искры от попадания пули
void EmitSparksType2(Vector3* pos, Vector3* velocity, int32 broadcastToMp);
