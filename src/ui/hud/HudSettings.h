#pragma once
#include "core/config/Section.h"

// Интерфейс заезда: группа hud файла config/settings.json
struct HudSettings : config::Section<HudSettings, config::Scope::User> {
    // Мельче шрифты строки на кадрах ниже 1200 не читаются; при наибольшем масштабе на 1080p
    // самая узкая раскладка строки занимает всю ширину кадра
    static constexpr double kTopBarScaleMin = 0.75;
    static constexpr double kTopBarScaleMax = 3.0;

    CONFIG_FIELD(double, topBarScale, 1.0, {.min = kTopBarScaleMin, .max = kTopBarScaleMax, .label = "Масштаб верхней строки", .tooltip = "Размер верхней строки приборов относительно автоматического: на кадрах выше 1200 строка растёт с высотой кадра. 3D-вид начинается под строкой. Строка, которой не хватает ширины кадра, складывается, как в оригинале на малых разрешениях", .format = "%.2f"})

    // 1 - кадр оригинала под строкой заполняет высоту кадра: мельче внизу
    // осталось бы пустое место. Наибольший предел - у набора 1600x1200, на кадре предел
    // свой
    static constexpr double kSideScaleMin = 1.0;
    static constexpr double kSideScaleMax = 2.65;

    CONFIG_FIELD(double, sideScale, 1.0, {.min = kSideScaleMin, .max = kSideScaleMax, .label = "Масштаб боковых панелей", .tooltip = "Размер боковых панелей, панелей F1-F3 и меню заезда относительно автоматического: кадр оригинала для набора графики интерфейса по высоте кадра под верхней строкой. Крупнее - панели по середине кадра под строкой, верх и низ их фона за краем. Предел по кадру: видно не меньше, чем на 640x480", .format = "%.2f"})

    // 1 - строка во всю ширину кадра шире 1600, на остальных - как в оригинале.
    // Наибольший предел - у кадров шириной от 1600, на более узких он меньше
    static constexpr double kBottomScaleMin = 1.0;
    static constexpr double kBottomScaleMax = 2.5;

    CONFIG_FIELD(double, bottomScale, 1.0, {.min = kBottomScaleMin, .max = kBottomScaleMax, .label = "Масштаб строки сообщений", .tooltip = "Размер строки сообщений внизу кадра относительно автоматического: на кадрах шире 1600 строка во всю ширину кадра. Крупнее - строка у нижнего края по центру, края её фона за кадром. Предел по кадру: видно не меньше, чем на 640x480", .format = "%.2f"})
};

extern HudSettings& gHudSettings;
