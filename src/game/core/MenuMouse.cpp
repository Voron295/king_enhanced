#include "game/core/MenuMouse.h"

#include "game/world/NamedResourceStorage.h"
#include "graphics/Mask.h"

MenuMouse::MenuMouse(const char* pointerMask) {
    mask = NamedResourceStorage::GetByName<Mask>(pointerMask);
}
