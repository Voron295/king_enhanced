#include "game/road/dRoom.h"

#include "core/StringHelpers.h"

dRoom::dRoom(const char* name) {
    AssignCString(mName, name);
}
