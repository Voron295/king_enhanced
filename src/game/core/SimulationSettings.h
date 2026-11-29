#pragma once
#include "core/config/Section.h"

// Расчёт мира: группа simulation файла config/settings.json. Числа шага - в SimulationTuning
struct SimulationSettings : config::Section<SimulationSettings, config::Scope::User> {
    // Мир считается шагами постоянной длины при любой частоте кадров; выключено - один шаг на
    // кадр длиной в кадр
    CONFIG_FIELD(bool, fixedStep, true, {.label = "Расчёт мира с постоянным шагом", .tooltip = "Машины, физика и события считаются с постоянной частотой при любой частоте кадров, картинка между шагами сглаживается. Выключено - как в оригинале: шаг расчёта равен кадру, и на 30 и на 144 кадрах в секунду грузовик едет по-разному. В сетевой игре, при записи и воспроизведении и при отладочной заморозке шага флажок не действует"})
};

extern SimulationSettings& gSimulationSettings;
