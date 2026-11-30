#pragma once
#include "core/config/Section.h"

// Удары и поведение тел машин, параметры разработчика: файл config/dev/physics.json
struct PhysicsSettings : config::Section<PhysicsSettings> {
    CONFIG_FIELD(float, wheelStopRestitution, 0.1f, {.min = 0.0, .max = 1.0, .label = "Упругость упора колеса", .tooltip = "Доля нормальной скорости точки колеса, с которой тело отскакивает от упора подвески", .format = "%.2f"})
    CONFIG_FIELD(float, pairRestitution, 0.1f, {.min = 0.0, .max = 1.0, .label = "Упругость удара машин", .tooltip = "Доля скорости сближения точек контакта, с которой две машины отскакивают друг от друга", .format = "%.2f"})
    CONFIG_FIELD(float, pairSeparationSpeed, 0.3f, {.min = 0.0, .max = 5.0, .label = "Расхождение машин, м/с", .tooltip = "Наименьшая скорость расхождения точек контакта двух машин после удара: ниже неё пара не расцепляется", .format = "%.2f"})
    CONFIG_FIELD(float, pairFriction, 0.2f, {.min = 0.0, .max = 2.0, .label = "Трение удара машин", .tooltip = "Коэффициент трения между двумя машинами в ударе: доля импульса по нормали, которой гасится скольжение точек контакта", .format = "%.2f"})
    CONFIG_FIELD(float, pairPushMax, 0.15f, {.min = 0.01, .max = 2.0, .label = "Предел выталкивания из машины, м", .tooltip = "Наибольший сдвиг машины из перекрытия с другой машиной за под-шаг: без предела верхняя машина прыгает на метры", .format = "%.2f"})
};

inline PhysicsSettings gPhysicsSettings;
