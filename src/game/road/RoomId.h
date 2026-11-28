#pragma once
#include "core/common.h"

// Идентификатор комнаты дорожного мира - позиция в реестре комнат gRooms.
struct RoomId {
    int mId;

    // Сентинел -1.
    RoomId() { mId = -1; }
    explicit RoomId(int id) { mId = id; }

    bool operator==(const RoomId& other) const { return mId == other.mId; }
    bool operator!=(const RoomId& other) const { return mId != other.mId; }

    // Свободный выход в int: индексирование gRooms.
    operator int() const { return mId; }
};
