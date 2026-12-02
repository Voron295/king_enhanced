#pragma once
#include "core/config/Section.h"

// Место отражений - параметры ревербератора (EAX-пресет): уровни линейные, времена в секундах
struct SpacePresetSettings : config::Section<SpacePresetSettings> {
    CONFIG_FIELD(float, gain, 0.3162f, {.min = 0.0, .max = 1.0, .label = "Уровень отражений", .tooltip = "Уровень всех отражений", .format = "%.3f"})
    CONFIG_FIELD(float, gainHf, 0.3981f, {.min = 0.0, .max = 1.0, .label = "Уровень на высоких", .tooltip = "Уровень отражений на 5 кГц относительно средних частот", .format = "%.3f"})
    CONFIG_FIELD(float, decay, 3.42f, {.min = 0.1, .max = 10.0, .label = "Спад, с", .tooltip = "Время спада хвоста на 60 дБ на средних частотах", .format = "%.2f"})
    CONFIG_FIELD(float, decayHfRatio, 0.94f, {.min = 0.1, .max = 2.0, .label = "Спад на высоких", .tooltip = "Время спада на 5 кГц к времени на средних частотах", .format = "%.2f"})
    CONFIG_FIELD(float, reflectionsGain, 0.7079f, {.min = 0.0, .max = 3.0, .label = "Ранние отражения", .tooltip = "Уровень ранних отражений", .format = "%.3f"})
    CONFIG_FIELD(float, reflectionsDelay, 0.051f, {.min = 0.0, .max = 0.3, .label = "Задержка ранних, с", .tooltip = "Задержка ранних отражений после звука", .format = "%.3f"})
    CONFIG_FIELD(float, lateGain, 0.7079f, {.min = 0.0, .max = 3.0, .label = "Поздний хвост", .tooltip = "Уровень позднего хвоста", .format = "%.3f"})
    CONFIG_FIELD(float, lateDelay, 0.047f, {.min = 0.0, .max = 0.1, .label = "Задержка хвоста, с", .tooltip = "Задержка позднего хвоста после ранних отражений", .format = "%.3f"})
};

// Определение места по лучам: пороги, по которым доли лучей становятся долями тоннеля и
// полуоткрытого места
struct EnclosureSettings : config::Section<EnclosureSettings> {
    CONFIG_FIELD(float, fullShare, 0.6f, {.min = 0.1, .max = 1.0, .label = "Доля лучей для полной крыши или стены", .tooltip = "Доля лучей, с которой крыша или сторона считаются полными: один луч в шов не роняет оценку посреди тоннеля", .format = "%.2f"})
    CONFIG_FIELD(float, nearWall, 8.0f, {.min = 1.0, .max = 20.0, .label = "Близкая стена, м", .tooltip = "Стена ближе - полный вес стороны", .format = "%.1f"})
    CONFIG_FIELD(float, farWall, 20.0f, {.min = 2.0, .max = 40.0, .label = "Далёкая стена, м", .tooltip = "Стена дальше - нулевой вес стороны (дальше дальности луча её не видно)", .format = "%.1f"})
    CONFIG_FIELD(float, weakSide, 0.7f, {.min = 0.0, .max = 1.0, .label = "Вес слабой стороны", .tooltip = "Улица: вес слабой стороны в оценке полуоткрытого места", .format = "%.2f"})
    CONFIG_FIELD(float, strongSide, 0.3f, {.min = 0.0, .max = 1.0, .label = "Вес сильной стороны", .tooltip = "Улица: вес сильной стороны; одна стена у дороги значит мало", .format = "%.2f"})
    CONFIG_FIELD(float, longRoof, 15.0f, {.min = 5.0, .max = 30.0, .label = "Длинная крыша, м", .tooltip = "Крыша и на таком расстоянии впереди и позади - крытый проезд, тоннель и без стен в досягаемости", .format = "%.1f"})
};

// Звук: файл config/dev/audio.json
struct AudioDevSettings : config::Section<AudioDevSettings> {
    CONFIG_FIELD(EnclosureSettings, enclosure, {}, {.label = "Место по лучам"})
    CONFIG_FIELD(SpacePresetSettings, tunnel, {}, {.label = "Тоннель"})
    CONFIG_FIELD(SpacePresetSettings, open, DefaultOpen(), {.label = "Полуоткрытое место"})
    CONFIG_FIELD(float, tapEnergy, 3.16f, {.min = 1.0, .max = 10.0, .label = "Энергия ранних отражений", .tooltip = "Общая энергия пяти отводов ранних отражений относительно входа", .format = "%.2f"})
    CONFIG_FIELD(float, spaceSmoothing, 0.15f, {.min = 0.01, .max = 2.0, .label = "Сглаживание мест, с", .tooltip = "Постоянная времени сглаживания долей отражений", .format = "%.2f"})
    CONFIG_FIELD(float, dopplerSmoothing, 0.1f, {.min = 0.01, .max = 2.0, .label = "Сглаживание Доплера, с", .tooltip = "Постоянная времени сглаживания высоты голоса чужой машины", .format = "%.2f"})
    CONFIG_FIELD(float, hornClaimWindow, 0.25f, {.min = 0.05, .max = 2.0, .label = "Окно заявки гудка, с", .tooltip = "Сколько секунд заявка машины на общий гудок класса считается живой", .format = "%.2f"})

    static SpacePresetSettings DefaultOpen() {
        SpacePresetSettings s;
        s.gain             = 0.3162f;
        s.gainHf           = 0.7079f;
        s.decay            = 1.0f;
        s.decayHfRatio     = 1.12f;
        s.reflectionsGain  = 0.2818f;
        s.reflectionsDelay = 0.046f;
        s.lateGain         = 0.1995f;
        s.lateDelay        = 0.028f;
        return s;
    }
};

inline AudioDevSettings gAudioDevSettings;
