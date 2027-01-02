#pragma once

class Renderer;
class Vehicle;

// 0x4CE820 - отладочная отрисовка ввода и AI-решений машины, включается
// truck.ini [EFFECTS] carshow=on: столбики сцепления (5) и газа (7) справа,
// затем гудок / стоп-параметр либо лесенка AI-шагов с маской занятых полос. Виды теней
// и проб - без оверлея
void DrawCarShowOverlay(Vehicle* veh, Renderer* renderer);
// Ключ carshow включён; читается один раз
bool IsCarShowEnabled();
