#pragma once
#include "core/common.h"
#include "math/Matrix.h"

#include <cstdint>

namespace rhi {
class Device;
}

// Отладочный слой поверх кадра: меню инструментов (клавиша ~) и их отрисовка
// в координатах окна

// window - SDL_Window* окна, куда выводит device
void DebugUiInit(void* window, rhi::Device& device);
void DebugUiShutdown();
// Рисует слой в текущую цель отрисовки; зовётся перед показом кадра
void DebugUiRender();
// Действия, запрошенные из меню слоя: зовётся между кадрами, вне обхода задач игры
void DebugUiRunRequests();
// event - SDL_Event; true - событие забрал отладочный слой
bool DebugUiHandleEvent(const void* event);
// Открыто меню слоя: курсор системы прячет и рисует сам слой
bool DebugUiDrawsCursor();

// Камера кадра для DebugProject: из всех камер кадра остаётся та, у которой
// окно вывода шире (основной вид среди зеркал)
void DebugCaptureCamera(const Matrix& viewProj, int32 x, int32 y, int32 halfWidth, int32 halfHeight);
// Камера кадра: вид x - вправо, y - вглубь, z - вверх, кадр - |x| и |z| не больше y;
// false - камеры в этом кадре нет
bool DebugGetCamera(Matrix& viewProj);
// Точка мира в координаты окна; false - точка позади камеры либо камеры нет
bool DebugProject(const Vector3& world, float& x, float& y);
// Отрезок мира; не рисуется, если хотя бы один конец позади камеры
void DebugDrawLine(const Vector3& from, const Vector3& to, uint32 abgr);
// Окружность в плоскости единичных взаимно перпендикулярных осей u, v
void DebugDrawCircle(const Vector3& center, const Vector3& u, const Vector3& v, float radius, uint32 abgr);
// Три окружности в плоскостях осей мира
void DebugDrawSphere(const Vector3& center, float radius, uint32 abgr);
// Строки текста (разделитель - перевод строки) над точкой мира
void DebugDrawText(const Vector3& at, uint32 abgr, const char* text);
