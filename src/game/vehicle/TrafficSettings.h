#pragma once
#include "core/config/Section.h"

// Трафик: группа traffic файла config/settings.json
struct TrafficSettings : config::Section<TrafficSettings, config::Scope::User> {
    // Граница входа машины трафика в подробный режим (полная физика и коллизия) и нижняя
    // граница выхода из него, м; запас между ними не даёт машине переключаться каждый кадр
    static constexpr double kOriginalEnterDistance = 80.0;
    static constexpr double kOriginalLeaveDistance = 100.0;
    static constexpr double kEarlyEnterDistance    = 150.0;
    static constexpr double kEarlyLeaveDistance    = 170.0;

    // Пределы плотности попутного трафика
    static constexpr double kMinDensity = 0.25;
    static constexpr double kMaxDensity = 4.0;

    // Машины трафика переходят в подробный режим дальше от игрока: переход не виден
    CONFIG_FIELD(bool, earlyDetail, true, {.label = "Подробное движение трафика с 150 м", .tooltip = "Машины трафика переходят на полную физику в 150 м от игрока, а не в 80 м: меньше дёргаются и реже едут задом на виду. Выключено - как в оригинале"})
    // Плотность попутного трафика: во сколько раз больше машин может быть рядом с игроком и во сколько раз
    // чаще они появляются; 1 - как в оригинале
    CONFIG_FIELD(double, density, 1.0, {.min = kMinDensity, .max = kMaxDensity, .label = "Плотность трафика", .tooltip = "Во сколько раз больше попутных машин может ездить вокруг игрока и во сколько раз чаще они появляются. 1 - как в оригинале. Частота появления меняется со следующей загрузки игры", .format = "%.2f"})

    double EnterDistance() const { return earlyDetail ? kEarlyEnterDistance : kOriginalEnterDistance; }
    double LeaveDistance() const { return earlyDetail ? kEarlyLeaveDistance : kOriginalLeaveDistance; }
    // В сетевой игре плотность - оригинала
    double DensityScale(bool multiplayer) const { return multiplayer ? 1.0 : density; }
};

extern TrafficSettings& gTrafficSettings;
