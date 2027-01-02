#pragma once
#include "core/config/Section.h"

// Отклик осей: группа axes файла config/settings.json. Мёртвые зоны - в долях хода, остаток хода растягивается до полного
struct AxisSettings : config::Section<AxisSettings, config::Scope::User> {
    // Поворот руля от отклонения оси, по возрастанию мягкости у центра
    enum class SteerResponse : uint8 {
        Linear,
        Original,
        Soft,
        Count,
    };

    static constexpr const char* kSteerResponseNames[] = {"linear", "original", "soft"};
    static constexpr double kDeadZoneMax               = 0.3;

    CONFIG_FIELD(SteerResponse, steerResponse, SteerResponse::Original, {.label = "Кривая руля", .tooltip = "Насколько резко машина поворачивает при небольшом отклонении стика или руля", .names = kSteerResponseNames})

    CONFIG_FIELD(double, stickDeadZone, 0.08, {.min = 0.0, .max = kDeadZoneMax, .label = "Стики геймпада", .tooltip = "Отклонение от центра, на которое стик не отвечает", .format = "%.2f"})
    CONFIG_FIELD(double, triggerDeadZone, 0.03, {.min = 0.0, .max = kDeadZoneMax, .label = "Курки геймпада", .tooltip = "Начало хода, на которое курок не отвечает", .format = "%.2f"})
    CONFIG_FIELD(double, wheelDeadZone, 0.0, {.min = 0.0, .max = kDeadZoneMax, .label = "Руль", .tooltip = "Поворот от центра, на который руль или джойстик не отвечает", .format = "%.2f"})
    CONFIG_FIELD(double, pedalDeadZone, 0.02, {.min = 0.0, .max = kDeadZoneMax, .label = "Педали", .tooltip = "Начало хода, на которое педаль не отвечает", .format = "%.2f"})

    // Поворот руля 0..1 при отклонении оси x, 0..1
    static double SteerCurve(SteerResponse response, double x) {
        switch (response) {
            case SteerResponse::Original:
                return x < 0.5 ? ((0.4 * x + 0.6) * x + 0.1) * x : ((-8.0 * x + 17.0) * x - 10.0) * x + 2.0;
            case SteerResponse::Soft:
                return x * x * x * x;
            default:
                return x;
        }
    }
};

extern AxisSettings& gAxisSettings;
