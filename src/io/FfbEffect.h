#pragma once
#include "core/common.h"
#include "platform/ForceFeedback.h"

// Эффекты force feedback руля (cFFBEF_*): обёртка над эффектом устройства с
// запомненным последним параметром - эффект перезаливается в устройство, только
// когда параметр ушёл дальше порога. Создаёт InputManager::CreateJoystickEffects,
// успешно созданный эффект вписывается в gFfbEffectList, освобождает их
// ReleaseJoystickEffects через delete без деструктора - деструкторы должны
// оставаться тривиальными. Без FF-устройства mEffect пуст, и все команды эффекта
// ничего не делают.
class FfbEffect {
public:
    // 0x5772C0 - остановить эффект.
    void Stop();
    // 0x5772E0 - параметры эффекта для лога; без эффекта - значения по умолчанию.
    int32 GetReport(platform::FfbEffectReport* report);
    // 0x577310 - статус эффекта; без эффекта или при ошибке *status = 0.
    int32 GetStatus(uint32* status);

    int32 IsStarted() const { return mStarted; }
    platform::FfbEffectId GetEffect() const { return mEffect; }

protected:
    // Устройство выбрано и с FFB
    static bool DeviceReady();
    void StartIfStopped();

    int32 mStarted {};   // запущен бесконечным Start
    platform::FfbEffectId mEffect {};
    int32 mLastValue {}; // последний залитый параметр (гейн/сила)
};
