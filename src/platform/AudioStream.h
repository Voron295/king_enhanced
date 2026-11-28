#pragma once

#include "core/IntTypes.h"

namespace platform {

// Потоковый голос: очередь PCM, которую игра пополняет сама (звук роликов).
// Подкачка в устройство идёт на стороне бэкенда; при пустой очереди звучит
// тишина. Push и QueuedBytes можно звать с любого одного потока.
class AudioStream {
public:
    virtual ~AudioStream() = default;

    virtual void Play() = 0;
    virtual void Stop() = 0;

    // Добавить PCM в формате потока. Возврат - сколько байт принято (очередь
    // ограничена размером, заданным при создании).
    virtual uint32 Push(const void* pcm, uint32 bytes) = 0;
    // Сколько байт ещё не отыграно (очередь плюс уже отданное устройству).
    virtual uint32 QueuedBytes() = 0;
};

} // namespace platform
