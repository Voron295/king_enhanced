// Таблицы имён кодов ввода и управляющих действий для меню "Управление" и kmjin.ini
#include "InputManager.h"

#include <cstdio>
#include <cstring>

namespace {

struct NameRow {
    int32 mIndex;
    const char* mName;
};

// Записи с повтором индекса (VK_KANA/VK_HANGEUL/VK_HANGUL, VK_HANJA/VK_KANJI)
// перезаписывают друг друга по порядку: остаётся последняя
const NameRow kKeyNamesHead[] = {
    {1, "VK_LBUTTON   "},
    {2, "VK_RBUTTON   "},
    {3, "VK_CANCEL    "},
    {4, "VK_MBUTTON   "},
    {8, "VK_BACK      "},
    {9, "VK_TAB       "},
    {12, "VK_CLEAR     "},
    {13, "VK_RETURN    "},
    {16, "VK_SHIFT     "},
    {17, "VK_CONTROL   "},
    {18, "VK_MENU      "},
    {19, "VK_PAUSE     "},
    {20, "VK_CAPITAL   "},
    {21, "VK_KANA      "},
    {21, "VK_HANGEUL   "},
    {21, "VK_HANGUL    "},
    {23, "VK_JUNJA     "},
    {24, "VK_FINAL     "},
    {25, "VK_HANJA     "},
    {25, "VK_KANJI     "},
    {27, "VK_ESCAPE    "},
    {28, "VK_CONVERT   "},
    {29, "VK_NONCONVERT"},
    {30, "VK_ACCEPT    "},
    {31, "VK_MODECHANGE"},
    {32, "VK_SPACE     "},
    {33, "VK_PRIOR     "},
    {34, "VK_NEXT      "},
    {35, "VK_END       "},
    {36, "VK_HOME      "},
    {37, "VK_LEFT      "},
    {38, "VK_UP        "},
    {39, "VK_RIGHT     "},
    {40, "VK_DOWN      "},
    {41, "VK_SELECT    "},
    {42, "VK_PRINT     "},
    {43, "VK_EXECUTE   "},
    {44, "VK_SNAPSHOT  "},
    {45, "VK_INSERT    "},
    {46, "VK_DELETE    "},
    {47, "VK_HELP      "},
};

const NameRow kKeyNamesTail[] = {
    {91, "VK_LWIN      "},
    {92, "VK_RWIN      "},
    {93, "VK_APPS      "},
    {96, "VK_NUMPAD0   "},
    {97, "VK_NUMPAD1   "},
    {98, "VK_NUMPAD2   "},
    {99, "VK_NUMPAD3   "},
    {100, "VK_NUMPAD4   "},
    {101, "VK_NUMPAD5   "},
    {102, "VK_NUMPAD6   "},
    {103, "VK_NUMPAD7   "},
    {104, "VK_NUMPAD8   "},
    {105, "VK_NUMPAD9   "},
    {106, "VK_MULTIPLY  "},
    {107, "VK_ADD       "},
    {108, "VK_SEPARATOR "},
    {109, "VK_SUBTRACT  "},
    {110, "VK_DECIMAL   "},
    {111, "VK_DIVIDE    "},
    {112, "VK_F1        "},
    {113, "VK_F2        "},
    {114, "VK_F3        "},
    {115, "VK_F4        "},
    {116, "VK_F5        "},
    {117, "VK_F6        "},
    {118, "VK_F7        "},
    {119, "VK_F8        "},
    {120, "VK_F9        "},
    {121, "VK_F10       "},
    {122, "VK_F11       "},
    {123, "VK_F12       "},
    {124, "VK_F13       "},
    {125, "VK_F14       "},
    {126, "VK_F15       "},
    {127, "VK_F16       "},
    {128, "VK_F17       "},
    {129, "VK_F18       "},
    {130, "VK_F19       "},
    {131, "VK_F20       "},
    {132, "VK_F21       "},
    {133, "VK_F22       "},
    {134, "VK_F23       "},
    {135, "VK_F24       "},
    {144, "VK_NUMLOCK   "},
    {145, "VK_SCROLL    "},
    {256, "VK_LMBUTTON"},
    {257, "VK_MMBUTTON"},
    {258, "VK_RMBUTTON"},
};

const NameRow kActionNameRows[] = {
    {0, "VVK_CARV_ACCEL            "},
    {1, "VVK_CARV_LEFT             "},
    {2, "VVK_CARV_RIGHT            "},
    {3, "VVK_CARV_BRAKE            "},
    {4, "VVK_CARV_ACCEL2           "},
    {5, "VVK_CARV_GEARUP           "},
    {6, "VVK_CARV_GEARDOWN         "},
    {7, "VVK_CARV_GEARR            "},
    {8, "VVK_CARV_GEAR1            "},
    {9, "VVK_CARV_GEAR2            "},
    {10, "VVK_CARV_GEAR3            "},
    {11, "VVK_CARV_GEAR4            "},
    {12, "VVK_CARV_GEAR5            "},
    {13, "VVK_CARV_GEAR6            "},
    {14, "VVK_CARV_GEAR7            "},
    {15, "VVK_CARV_GEAR8            "},
    {16, "VVK_CARV_GEAR9            "},
    {17, "VVK_CARV_GEARN            "},
    {18, "VVK_VIEWER_LEFT           "},
    {19, "VVK_VIEWER_RIGHT          "},
    {20, "VVK_VIEWER_OUTSIDEVIEWMODE"},
    {21, "VVK_HORN                  "},
    {22, "VVK_CARV_HANDBRAKE        "},
    {23, "VVK_BEAMS                 "},
    {24, "VVK_CAM_NEAR              "},
    {25, "VVK_CAM_FAR               "},
    {26, "VVK_CAM_LEFT              "},
    {27, "VVK_CAM_RIGHT             "},
    {28, "VVK_TV                    "},
    {29, "VVK_QSAVE                 "},
    {30, "VVK_QLOAD                 "},
    {31, "VVK_TV_BACK               "},
    {32, "VVK_TV_NEXT_CAR           "},
    {33, "VVK_BUY                   "},
    {34, "VVK_SELL                  "},
    {35, "VVK_MAP                   "},
    {36, "VVK_SCORE                 "},
    {37, "VVK_STATE                 "},
    {38, "VVK_WIPER                 "},
    {39, "VVK_HELP                  "},
    {40, "VVK_ATTACH_SEMITRAILER    "},
    {41, "VVK_START_ENGINE          "},
    {42, "VVK_REPAIR                "},
    {43, "VVK_PAGER_NEXT            "},
    {44, "VVK_MCOMP                 "},
};

const int32 kJoyButtonFirst = 259;
const int32 kJoyButtonCount = 32;
const int32 kJoyPovFirst    = 291;
const int32 kJoyPovCount    = 4;
const int32 kJoyAxisFirst   = 300;
const int32 kJoyAxisCount   = 8;

} // namespace

void InitKeyNameTables() {
    for (int32 i = 0; i < kInputCodeCount; ++i) {
        sprintf(gInputCodeNames[i], "%03d (VK_undefined)", i);
    }
    for (const NameRow& row : kKeyNamesHead) {
        strcpy(gInputCodeNames[row.mIndex], row.mName);
    }
    for (int32 c = '0'; c <= '9'; ++c) {
        sprintf(gInputCodeNames[c], "%c            ", c);
    }
    for (int32 c = 'A'; c <= 'Z'; ++c) {
        sprintf(gInputCodeNames[c], "%c            ", c);
    }
    for (const NameRow& row : kKeyNamesTail) {
        strcpy(gInputCodeNames[row.mIndex], row.mName);
    }
    for (int32 i = 0; i < kJoyButtonCount; ++i) {
        sprintf(gInputCodeNames[kJoyButtonFirst + i], "J B%d       (VK_JOYBUTTON_%02d)", i + 1, i);
    }
    for (int32 i = 0; i < kJoyPovCount; ++i) {
        sprintf(gInputCodeNames[kJoyPovFirst + i], "J povB%d    (VK_JOYPOVBUTTON_%02d)", i + 1, i);
    }
    for (int32 i = 0; i < kJoyAxisCount; ++i) {
        char(*const axis)[40] = &gInputCodeNames[kJoyAxisFirst + 4 * i];
        sprintf(axis[0], "J A%d+      (VA_JOYSTICK_%02d)", i + 1, i);
        sprintf(axis[1], "J A%d-      (VA_JOYSTICK_%02d)", i + 1, i);
        sprintf(axis[2], "J A%d+F     (VA_JOYSTICK_%02d)", i + 1, i);
        sprintf(axis[3], "J A%d-F     (VA_JOYSTICK_%02d)", i + 1, i);
    }

    for (int32 i = 0; i < kActionCount; ++i) {
        sprintf(gActionNames[i], "%d (VVK_undefined)", i);
    }
    for (const NameRow& row : kActionNameRows) {
        strcpy(gActionNames[row.mIndex], row.mName);
    }
}

namespace {
const struct KeyNameTablesInit {
    KeyNameTablesInit() { InitKeyNameTables(); }
} sKeyNameTablesInit;
} // namespace
