#pragma once
#include "core/common.h"

class Renderer;
class BlockGenerator;
class Vector3;

// Ресурс "$$WeldingSparkles" - сварочный пост: раз в кадр с вероятностью 40% выбрасывает
// одну искру из точки в заданном направлении. В данных встречается только в bb.b3d,
// блоки "weldingL" и "weldingR"

// 0x4CC020 - GeneratorRenderCallback, renderFlags не используется. Искры рождает
// только главный рендерер игры: зеркала и прочие виды того же кадра их не множат
int WeldingSparklesResourceCallback(int renderFlags, Renderer* renderer, BlockGenerator* block);

// 0x4BA290 - эмиссия искр в gTaskParticles. broadcastToMp: 1 - событие своё, уходит
// и в сеть; 0 - пришло по сети, только локальная эмиссия
void EmitSparks(Vector3* pos, Vector3* velocity, int32 broadcastToMp);

// 0x4BA370 - близнец EmitSparks со своим гейтом gSparks2Enabled и net-типом 2:
// искры от попадания пули
void EmitSparksType2(Vector3* pos, Vector3* velocity, int32 broadcastToMp);
