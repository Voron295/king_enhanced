#pragma once
#include "core/common.h"

// Хендл парковки: индекс записи в gParkings (имя типа - из строк самой игры).
// Устроен как VehicleId/NodeId, а не как PlayerId (тот - итератор списка).
// Сентинел -1.
struct ParkingId {
    int32 mId;

    ParkingId() { mId = -1; }
    explicit ParkingId(int32 id) { mId = id; }

    // Свободный выход в int (как у VehicleId и NodeId): индексирование gParkings
    // и запись в сейв идут через него.
    operator int() const { return mId; }
};
