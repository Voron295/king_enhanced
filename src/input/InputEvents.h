#pragma once
#include "core/common.h"

struct ControllerData;

// 0x5ACAF0 - положить оконное событие в кольцо ввода. Возврат 1 - кольцо полно, событие потеряно
int32 PushInputEvent(const ControllerData* event);
// 0x5ACA20 - снять одно оконное событие с кольца ввода. Возврат 1 - кольцо пусто и out не тронут, 0 - событие
// скопировано
int32 PopInputEvent(ControllerData* out);
