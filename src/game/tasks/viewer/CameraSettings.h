#pragma once
#include "core/config/Section.h"

// Камеры: группа camera файла config/settings.json
struct CameraSettings : config::Section<CameraSettings, config::Scope::User> {
    // Значения оригинала
    static constexpr double kOriginalChaseSmoothing   = 0.85;
    static constexpr double kOriginalChaseRotateSpeed = 1.0471975511965976;

    // Доля прошлой позы внешней камеры, остающаяся за 0.1 с; 1 и выше замораживает камеру
    CONFIG_FIELD(double, chaseSmoothing, 0.65, {.min = 0.0, .max = 0.99, .label = "Отставание внешней камеры", .tooltip = "Насколько внешняя камера отстаёт от машины: 0 - жёстко за машиной, больше - плавнее и дальше отстаёт. В оригинале 0.85", .format = "%.2f"})
    // Скорость поворота внешней камеры клавишами, рад/с
    CONFIG_FIELD(double, chaseRotateSpeed, 0.7, {.min = 0.0, .max = 10.0, .label = "Поворот внешней камеры, рад/с", .tooltip = "Скорость поворота внешней камеры клавишами. В оригинале 1.05 (60 градусов в секунду)", .format = "%.2f", .sliderMax = 3.0})
    // Глаз водителя высокой кабины - в точке наблюдателя из техданных; выключено - опущен
    // до 1 м ниже вместе с базовой матрицей зеркал
    // Зум клавишами в кабине меняет и обзор модели кабины, пределы - config/dev/cabview.json;
    // выключено - только мир за стеклом, пределы оригинала
    CONFIG_FIELD(bool, cabZoom, true, {.label = "Зум в кабине приближает и саму кабину", .tooltip = "Клавиши зума в кабине (Home и End) приближают и отдаляют кабину вместе с миром за стеклом, пределы шире. Выключено - как в оригинале: зум меняет только мир за стеклом"})
    CONFIG_FIELD(bool, highCabinEye, true, {.label = "Глаз в высокой кабине на месте водителя", .tooltip = "У высоких кабин вид из кабины - с высоты водителя из техданных машины. Выключено - как в оригинале: глаз опущен до 1 м ниже, вид слишком низкий"})
};

extern CameraSettings& gCameraSettings;
