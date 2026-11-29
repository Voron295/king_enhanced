#pragma once
#include "core/common.h"

struct ImFont;

// Окно отладки: список разделов слева, содержимое выбранного справа.
// font - шрифт подписей с кириллицей, nullptr - шрифт imgui по умолчанию
void DrawDebugPanel(bool* open, ImFont* font);

// Разделы панели
void DrawWeatherSection();
void DrawRenderSection();
void DrawToolsSection();
void DrawLightSection();
void DrawHeadlightSection();
void DrawShadowSection();
void DrawReflectionSection();
void DrawEffectsSection();
void DrawCameraSection();
void DrawSimulationSection();
void DrawUserSettingsSection();
void DrawPlayerVehicleSection();
// Действие раздела "Машина", запрошенное кнопкой: выполняется вне обхода задач и вне рисования кадра
void RunPlayerVehicleRequest();
// Подписи плиток просмотра G-буфера, нарисованного в этом кадре
void DrawGBufferViewLabels(ImFont* font);
