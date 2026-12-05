#pragma once
#include "core/common.h"

// Фазы расчёта кадра, в которых работают задачи. Порядок битов - порядок исполнения; между
// фазами кадр игры исполняет логику своих стадий: шаг времени, обновление вида, подгрузку мира,
// подготовку кадра и сетевой насос.
namespace TaskPhase {
enum : uint32 {
    // Задача без обработчиков: планировщик только владеет ею
    kNone       = 0,
    kFrameStart = BIT(0),
    // Машины и движущиеся предметы
    kPhysics     = BIT(1),
    kPostPhysics = BIT(2),
    // Погода, светофоры, подбираемые предметы, спрайтовые эффекты
    kWorld  = BIT(3),
    kCamera = BIT(4),
    // Частицы, осадки, капли, пыль
    kEffects        = BIT(5),
    kPreBackground  = BIT(6),
    kRoom           = BIT(7),
    kPostRoom       = BIT(8),
    kPreForeground  = BIT(9),
    kPostForeground = BIT(10),
    kPreLate        = BIT(11),
    // Мир AI, взрывы, огонь, море, огни светофоров
    kLate = BIT(12),
};
inline constexpr uint32 kCount = 13;
} // namespace TaskPhase
