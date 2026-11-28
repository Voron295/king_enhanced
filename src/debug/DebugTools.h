#pragma once
#include "core/common.h"

#include <span>

// Инструмент отладочного слоя: флажок в меню и отрисовка каждый кадр, пока включён
struct DebugTool {
    const char* mName;
    bool mEnabled;
    void (*mDraw)();
};

std::span<DebugTool> GetDebugTools();

// Габариты физики машин, сетевая цель и подписи с владельцем
void DrawVehicleDebug();
// Окно состояния сетевой сессии
void DrawNetDebug();
