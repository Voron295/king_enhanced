#pragma once

#include "core/IntTypes.h"

namespace platform {

// Коды событий ввода игры. Числа совпадают с WM_* Windows: их сравнивает весь
// UI, и платформа обязана выдавать ровно эту семантику.
enum EventId : int16 {
    kEvKeyDown     = 0x100,
    kEvKeyUp       = 0x101,
    kEvChar        = 0x102, // символ в однобайтной кодировке раскладки (CP1251)
    kEvDeadChar    = 0x103,
    kEvSysKeyDown  = 0x104, // клавиша с зажатым Alt и F10; отпускание не приходит
    kEvSysKeyUp    = 0x105,
    kEvSysChar     = 0x106,
    kEvSysDeadChar = 0x107,

    kEvMouseFirst    = 0x200,
    kEvMouseMove     = 0x200,
    kEvLButtonDown   = 0x201,
    kEvLButtonUp     = 0x202,
    kEvLButtonDblClk = 0x203,
    kEvRButtonDown   = 0x204,
    kEvRButtonUp     = 0x205,
    kEvRButtonDblClk = 0x206,
    kEvMButtonDown   = 0x207,
    kEvMButtonUp     = 0x208,
    kEvMButtonDblClk = 0x209,
    kEvMouseWheel    = 0x20A,
    kEvXButtonDown   = 0x20B,
    kEvXButtonUp     = 0x20C,
    kEvXButtonDblClk = 0x20D,
    kEvMouseHWheel   = 0x20E,
    kEvMouseLast     = 0x20E,
};

// Коды клавиш; числа совпадают с VK_* Windows. Цифры и латинские буквы - их
// ASCII-коды ('0'..'9', 'A'..'Z').
enum KeyCode : int16 {
    kKeyBack      = 0x08,
    kKeyTab       = 0x09,
    kKeyClear     = 0x0C, // 5 цифрового блока без NumLock
    kKeyReturn    = 0x0D,
    kKeyShift     = 0x10,
    kKeyControl   = 0x11,
    kKeyAlt       = 0x12,
    kKeyPause     = 0x13,
    kKeyCapsLock  = 0x14,
    kKeyEscape    = 0x1B,
    kKeySpace     = 0x20,
    kKeyPageUp    = 0x21,
    kKeyPageDown  = 0x22,
    kKeyEnd       = 0x23,
    kKeyHome      = 0x24,
    kKeyLeft      = 0x25,
    kKeyUp        = 0x26,
    kKeyRight     = 0x27,
    kKeyDown      = 0x28,
    kKeySnapshot  = 0x2C,
    kKeyInsert    = 0x2D,
    kKeyDelete    = 0x2E,
    kKeyLWin      = 0x5B,
    kKeyRWin      = 0x5C,
    kKeyApps      = 0x5D,
    kKeyNumpad0   = 0x60,
    kKeyNumpad1   = 0x61,
    kKeyNumpad2   = 0x62,
    kKeyNumpad3   = 0x63,
    kKeyNumpad4   = 0x64,
    kKeyNumpad5   = 0x65,
    kKeyNumpad6   = 0x66,
    kKeyNumpad7   = 0x67,
    kKeyNumpad8   = 0x68,
    kKeyNumpad9   = 0x69,
    kKeyMultiply  = 0x6A,
    kKeyAdd       = 0x6B,
    kKeySeparator = 0x6C,
    kKeySubtract  = 0x6D,
    kKeyDecimal   = 0x6E,
    kKeyDivide    = 0x6F,
    kKeyF1        = 0x70,
    kKeyF2        = 0x71,
    kKeyF3        = 0x72,
    kKeyF4        = 0x73,
    kKeyF5        = 0x74,
    kKeyF6        = 0x75,
    kKeyF7        = 0x76,
    kKeyF8        = 0x77,
    kKeyF9        = 0x78,
    kKeyF10       = 0x79,
    kKeyF11       = 0x7A,
    kKeyF12       = 0x7B,
    kKeyNumLock   = 0x90,
    kKeyScroll    = 0x91,
    kKeySemicolon = 0xBA, // ;:
    kKeyPlus      = 0xBB, // =+
    kKeyComma     = 0xBC,
    kKeyMinus     = 0xBD,
    kKeyPeriod    = 0xBE,
    kKeySlash     = 0xBF, // /?
    kKeyGrave     = 0xC0, // `~
    kKeyLBracket  = 0xDB,
    kKeyBackslash = 0xDC,
    kKeyRBracket  = 0xDD,
    kKeyQuote     = 0xDE,
    kKeyOem102    = 0xE2, // <> между левым Shift и Z
};

} // namespace platform
