#pragma once
#include "core/IntTypes.h"

// Геймпад: отклик стиков и курков и раскладка по умолчанию. Все настройки -
// в GamepadLayout.cpp.

// Стик после мёртвой зоны и кривой отклика, -1..1
float ApplyStickResponse(float value);
// Курок после мёртвых зон, 0..1
float ApplyTriggerResponse(float value);
// Стик или курок как кнопка: отклонение после отклика за этим порогом
bool IsPadAxisPressed(float response);

// Альтернативные привязки (коды устройства) 47 действий для геймпада без
// сохранённого профиля
void FillGamepadDefaultBindings(int32* bindingsAlt, int32 count);
