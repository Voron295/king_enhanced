#pragma once
#include "core/common.h"

struct ImFont;

// Цвет подложки окна (фон окна imgui тёмной темы): фон окна в паузе и заливка
// кадра под главным меню, пока открыто подменю "Графика"
inline constexpr uint8 kSettingsBackColor[3] = {15, 15, 15};

// Окно настроек графики на imgui: вместо подменю "Графика" главного меню и
// справа от меню паузы заезда. Рисуется слоем отладки, ввод делит с ним же

// Окно показывается: открыто подменю "Графика" или меню паузы
bool GraphicsSettingsWindowVisible();
// Кадр окна; font - шрифт с кириллицей, nullptr - подписи по-английски
void DrawGraphicsSettingsWindow(ImFont* font);
// Применить выбор игрока; зовётся вне кадра, до его логики: смена видеорежима
// пересоздаёт поверхности и меню заезда
void ApplyGraphicsSettingsChanges();
