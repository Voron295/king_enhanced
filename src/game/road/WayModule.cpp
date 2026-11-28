#include "game/road/WayModule.h"

#include "core/StringHelpers.h"

WayModule::WayModule(const char* name) {
    AssignCString(mName, name);
    mLength = 0.0;
}
