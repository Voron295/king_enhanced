#pragma once
#include "core/common.h"

class Mask;

struct MenuMouse {
    Mask* mask {};
    int x {};
    int y {};

    MenuMouse(const char* pointerMask);
};
