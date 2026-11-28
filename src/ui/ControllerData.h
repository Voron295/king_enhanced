#pragma once
#include "core/common.h"

// Оконный input-пакет, приходящий в ProcessInput/ProcessEvents.
// id - код события platform::kEv* (числа WM_* Windows): клавиатура, символ,
// движение и кнопки мыши.
struct ControllerData {
    int16 id;
    int16 x;          // курсор X (мышиные сообщения)
    int16 y;          // курсор Y
    int16 keyPressed; // код клавиши/символа (клавиатурные сообщения)
};
