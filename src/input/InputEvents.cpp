#include "input/InputEvents.h"

#include "ui/ControllerData.h"

// Кольцо оконных событий: 100 записей ControllerData по 8 байт, индексы чтения
// и записи - отдельные глобалы. Пишет оконная процедура, читает PopInputEvent.
static ControllerData gInputEventRing[100] = {}; // 0x702680
static int32 gInputRingRead                = 0;  // 0x7029A4
static int32 gInputRingWrite               = 0;  // 0x7029A8

int32 PushInputEvent(const ControllerData* event) {
    const int32 next = (gInputRingWrite + 1) % 100;
    if (next == gInputRingRead) {
        return 1;
    }
    gInputEventRing[gInputRingWrite] = *event;
    gInputRingWrite                  = next;
    return 0;
}

// 0x5ACA20 - снять одно событие с кольца ввода. Возврат 1 = кольцо пусто (out не тронут), 0 = событие скопировано
int32 PopInputEvent(ControllerData* out) {
    const int32 readIdx = gInputRingRead;
    if (readIdx == gInputRingWrite) {
        return 1;
    }
    const ControllerData* src = &gInputEventRing[readIdx];
    out->id                   = src->id;
    out->x                    = src->x;
    out->y                    = src->y;
    out->keyPressed           = src->keyPressed;
    gInputRingRead            = (gInputRingRead + 1) % 100;
    return 0;
}
