#pragma once
#include "core/config/Section.h"

// Параметры фиксированного шага расчёта: файл config/dev/simulation.json
struct SimulationTuning : config::Section<SimulationTuning, config::Scope::Dev> {
    static constexpr double kDegToRad = 0.017453292519943295;

    CONFIG_FIELD(int32, rate, 60, {.min = 30, .max = 240, .label = "Шагов расчёта в секунду", .tooltip = "Частота расчёта мира при включённом постоянном шаге. Игрок её не меняет: флажок на вкладке Геймплей только включает постоянный шаг"})
    CONFIG_FIELD(double, maxCatchUp, 0.1, {.min = 0.02, .max = 1.0, .label = "Догон за кадр, с", .tooltip = "Сколько времени расчёта кадр догоняет, если кадры долгие: сверх этого игра замедляется, а не догоняет лавиной проходов", .format = "%.2f"})
    CONFIG_FIELD(double, stallLimit, 0.25, {.min = 0.05, .max = 5.0, .label = "Предел долгого кадра, с", .tooltip = "Кадр дольше (загрузка, перетаскивание окна, отладчик) даёт один проход без долга", .format = "%.2f"})
    CONFIG_FIELD(double, passTolerance, 0.0001, {.min = 0.0, .max = 0.002, .label = "Допуск прохода, с", .tooltip = "Проход, до которого не хватает меньше этого, идёт в этом кадре: при частоте кадров, кратной частоте шага, остатки часов не переносят проход в соседний кадр", .format = "%.5f"})
    CONFIG_FIELD(float, cutDistance, 25.0f, {.min = 1.0, .max = 1000.0, .label = "Скачок: сдвиг, м", .tooltip = "Сдвиг пространства или камеры за шаг больше этого - телепорт, а не движение: его не сглаживают", .format = "%.1f"})
    CONFIG_FIELD(float, cutAngle, 120.0f, {.min = 10.0, .max = 180.0, .label = "Скачок: поворот, градусы", .tooltip = "Поворот жёсткого пространства за шаг больше этого не сглаживается", .format = "%.0f"})
    CONFIG_FIELD(float, rigidTolerance, 0.001f, {.min = 0.00001, .max = 0.1, .label = "Допуск жёсткости", .tooltip = "Отклонение длины оси матрицы от 1, при котором поворот ещё считается жёстким и сглаживается как поворот", .format = "%.5f"})
    CONFIG_FIELD(int32, glowGraceTicks, 3, {.min = 1, .max = 30, .label = "Жизнь ореола, тиков", .tooltip = "Ореол огня, который перестали ставить, гаснет через столько тиков задач"})

    double StepSeconds() const { return 1.0 / static_cast<double>(rate); }
    double CutAngleRadians() const { return static_cast<double>(cutAngle) * kDegToRad; }
};

inline SimulationTuning gSimulationTuning;
