#pragma once
#include "core/config/Section.h"

// Удары и поведение тел машин, параметры разработчика: файл config/dev/physics.json
struct PhysicsSettings : config::Section<PhysicsSettings> {
    CONFIG_FIELD(float, wheelStopRestitution, 0.1f, {.min = 0.0, .max = 1.0, .label = "Упругость упора колеса", .tooltip = "Доля нормальной скорости точки колеса, с которой тело отскакивает от упора подвески", .format = "%.2f"})
};

inline PhysicsSettings gPhysicsSettings;
