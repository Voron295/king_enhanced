#pragma once

class Viewer;

// Подсветка приборов: при включённых фарах шкалы и цифры циферблатов кабины игрока светятся, как лампы
// за приборами настоящей машины. Светит пиксельная стадия Scene3D по текстурам циферблатов
// (scene3d::DialMaskSurface); здесь считаются сила и оттенок кадра
namespace dashbacklight {

// Перед видом кабины: сила подсветки кадра. sunLight - сила солнца мира (0 - нет, около 1 - ясный полдень)
void Begin(const Viewer& viewer, float sunLight, double sunHeight);
// После вида кабины: остальные виды без подсветки
void End();

} // namespace dashbacklight
