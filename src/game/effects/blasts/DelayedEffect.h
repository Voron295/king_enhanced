#pragma once
#include "core/common.h"

// Записи очереди отложенных эффектов TaskDelayEff: OnPrepareFrame исполняет каждую запись
// и удаляет её через указатель на базу
class DelayedEffect {
public:
    virtual ~DelayedEffect() = default;
    virtual void Execute()   = 0;

protected:
    // Положить запись в очередь задачи (не больше 255 записей)
    static void Push(DelayedEffect* effect);

    enum : int32 {
        kDelayedReflection = 1,
        kDelayedNoise      = 2, // пылинки в луче фары
        kDelayedGlow       = 3, // ореол
    };
    int32 mKind {};
};
