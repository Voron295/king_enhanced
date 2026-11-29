#pragma once
#include "core/common.h"

// Записи очереди отложенных эффектов TaskDelayEff: Process исполняет каждую запись
// и удаляет её через указатель на базу
class DelayedEffect {
public:
    virtual ~DelayedEffect() = default;
    virtual void Execute()   = 0;
    // Тик задач, в котором запись поставлена в очередь
    uint32 GetTick() const { return mTick; }

protected:
    // Положить запись в очередь задачи (не больше 255 записей)
    static void Push(DelayedEffect* effect);

    enum : int32 {
        kDelayedReflection = 1,
        kDelayedNoise      = 2, // пылинки в луче фары
        kDelayedGlow       = 3, // ореол
    };
    int32 mKind {};
    uint32 mTick {};
};
