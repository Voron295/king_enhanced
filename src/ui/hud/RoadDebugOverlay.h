#pragma once
#include "core/common.h"

class GfxSurface;

// 0x4D2BB0 - отладочный оверлей дорожной сети: полоски-индикаторы и крестик цели поверх
// кадра, плюс 3D-ленты дорог комнаты привязанной машины. Гейт - gRoadViewEnabled (ini
// EFFECTS/roadview, dev-переключатель Viewer).
void DrawRoadDebugOverlay(GfxSurface* surface);
