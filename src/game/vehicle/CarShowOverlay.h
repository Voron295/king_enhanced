#pragma once

class Vehicle;
struct RenderView;

// 0x4CE820 - отладочная отрисовка ввода и AI-решений машины, включается
// truck.ini [EFFECTS] carshow=on: столбики сцепления (5) и газа (7) справа,
// затем гудок / стоп-параметр либо лесенка AI-шагов с маской занятых полос. Рисуется
// сразу при обходе вида view рендерером главного вида; виды теней и проб - без оверлея
void DrawCarShowOverlay(Vehicle* veh, const RenderView& view);
