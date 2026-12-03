#pragma once

#include <span>

// Вкладки "Геймплей" и "Звук" окна при запуске и окна настроек: значения полей вкладок - копия,
// которую окно правит, пока игрок не принял выбор. Новое поле вкладки - член здесь и строка в
// GameplayRows() или AudioRows()
struct GameplayValues {
    double chaseSmoothing   = 0.0;
    double chaseRotateSpeed = 0.0;
    bool highCabinEye       = true;
    bool cabZoom            = true;
    bool earlyTraffic       = true;
    bool trailerFraming     = true;
    double trafficDensity   = 1.0;
    bool licenceMovieOnce   = true;
    bool tyreSmoke          = true;
    bool softPan            = true;
    bool doppler            = false;
    bool engineLoad         = true;
    double ambience         = 0.5;
    bool sirenPerCar        = true;
    double sirenFade        = 1.0;
    bool reverb             = true;
    double hornTail         = 1.2;

    // Копия текущих настроек игры
    static GameplayValues Current();
    // Значения становятся настройками игры
    void Apply() const;
};

// Строка вкладки: ползунок (number) или флажок (flag). Член копии, настройка игры, по которой
// он заполняется и применяется, подпись и подсказка по-русски и без кириллицы
struct GameplayRow {
    double GameplayValues::*number;
    bool GameplayValues::*flag;
    double* (*liveNumber)();
    bool* (*liveFlag)();
    const char* label;
    const char* tip;
    const char* labelEn;
    const char* tipEn;
    // Края ползунка
    float low;
    float high;
};

// Строки вкладки в порядке показа
std::span<const GameplayRow> GameplayRows();
// Строки вкладки "Звук"
std::span<const GameplayRow> AudioRows();
