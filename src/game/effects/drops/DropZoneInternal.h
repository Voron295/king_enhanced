#pragma once
#include "core/common.h"
#include "math/Vector3.h"

class BlockRoom;
class TheGame;

// Разлёт точки спавна вокруг записи кольца: одно деление 15/32767,
// произведение на kKingRandScale дало бы другой младший бит
const float kJitterScale = 15.0f / 32767.0f;

void SampleViewConePoint(Vector3* outBase, Vector3* outPoint);
void BuildProbeSegment(const Vector3& point, Vector3* outTop, Vector3* outBottom);
BlockRoom* QueryRoomRoot(TheGame* game);
