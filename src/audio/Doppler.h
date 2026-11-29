#pragma once
#include "math/Vector3.h"

#include <algorithm>

// Эффект Доплера: множитель частоты c / (c + v), v - скорость удаления источника от слушателя
// вдоль направления на него, м/с; пределы - сдвиг до 4 полутонов вниз и вверх
inline constexpr double kSpeedOfSound    = 343.3;
inline constexpr double kMinDopplerPitch = 0.8;
inline constexpr double kMaxDopplerPitch = 1.25;

// Скорость удаления источника в точке pos (в осях слушателя) со скоростью velocity относительно
// слушателя, м/с: проекция скорости на направление от слушателя; в самой точке слушателя 0
inline double DopplerAway(const Vector3& pos, const Vector3& velocity) {
    const double dist = pos.Length();
    return dist > 0.0 ? (velocity.x * pos.x + velocity.y * pos.y + velocity.z * pos.z) / dist : 0.0;
}

inline double DopplerPitch(double away) {
    return std::clamp(kSpeedOfSound / (kSpeedOfSound + away), kMinDopplerPitch, kMaxDopplerPitch);
}
