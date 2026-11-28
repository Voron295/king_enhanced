#include "platform/sdl/SdlKeyboard.h"

#include "platform/Events.h"

namespace platform {

namespace {

// Юникод символов 0x80..0xFF кодовой страницы 1251; 0 - позиция пуста
const uint16 kCp1251High[128] = {
    0x0402,
    0x0403,
    0x201A,
    0x0453,
    0x201E,
    0x2026,
    0x2020,
    0x2021,
    0x20AC,
    0x2030,
    0x0409,
    0x2039,
    0x040A,
    0x040C,
    0x040B,
    0x040F,
    0x0452,
    0x2018,
    0x2019,
    0x201C,
    0x201D,
    0x2022,
    0x2013,
    0x2014,
    0x0000,
    0x2122,
    0x0459,
    0x203A,
    0x045A,
    0x045C,
    0x045B,
    0x045F,
    0x00A0,
    0x040E,
    0x045E,
    0x0408,
    0x00A4,
    0x0490,
    0x00A6,
    0x00A7,
    0x0401,
    0x00A9,
    0x0404,
    0x00AB,
    0x00AC,
    0x00AD,
    0x00AE,
    0x0407,
    0x00B0,
    0x00B1,
    0x0406,
    0x0456,
    0x0491,
    0x00B5,
    0x00B6,
    0x00B7,
    0x0451,
    0x2116,
    0x0454,
    0x00BB,
    0x0458,
    0x0405,
    0x0455,
    0x0457,
    0x0410,
    0x0411,
    0x0412,
    0x0413,
    0x0414,
    0x0415,
    0x0416,
    0x0417,
    0x0418,
    0x0419,
    0x041A,
    0x041B,
    0x041C,
    0x041D,
    0x041E,
    0x041F,
    0x0420,
    0x0421,
    0x0422,
    0x0423,
    0x0424,
    0x0425,
    0x0426,
    0x0427,
    0x0428,
    0x0429,
    0x042A,
    0x042B,
    0x042C,
    0x042D,
    0x042E,
    0x042F,
    0x0430,
    0x0431,
    0x0432,
    0x0433,
    0x0434,
    0x0435,
    0x0436,
    0x0437,
    0x0438,
    0x0439,
    0x043A,
    0x043B,
    0x043C,
    0x043D,
    0x043E,
    0x043F,
    0x0440,
    0x0441,
    0x0442,
    0x0443,
    0x0444,
    0x0445,
    0x0446,
    0x0447,
    0x0448,
    0x0449,
    0x044A,
    0x044B,
    0x044C,
    0x044D,
    0x044E,
    0x044F,
};

int16 EncodeCp1251(uint32 codePoint) {
    if (codePoint < 0x80) {
        return codePoint >= 0x20 && codePoint != 0x7F ? static_cast<int16>(codePoint) : -1;
    }
    for (uint32 i = 0; i < 128; ++i) {
        if (kCp1251High[i] == codePoint) {
            return static_cast<int16>(0x80 + i);
        }
    }
    return -1;
}

// Цифровой блок без NumLock работает как клавиши управления курсором
int16 KeypadKey(SDL_Scancode scancode, bool numLock) {
    switch (scancode) {
        case SDL_SCANCODE_KP_0:
            return numLock ? kKeyNumpad0 : kKeyInsert;
        case SDL_SCANCODE_KP_1:
            return numLock ? kKeyNumpad1 : kKeyEnd;
        case SDL_SCANCODE_KP_2:
            return numLock ? kKeyNumpad2 : kKeyDown;
        case SDL_SCANCODE_KP_3:
            return numLock ? kKeyNumpad3 : kKeyPageDown;
        case SDL_SCANCODE_KP_4:
            return numLock ? kKeyNumpad4 : kKeyLeft;
        case SDL_SCANCODE_KP_5:
            return numLock ? kKeyNumpad5 : kKeyClear;
        case SDL_SCANCODE_KP_6:
            return numLock ? kKeyNumpad6 : kKeyRight;
        case SDL_SCANCODE_KP_7:
            return numLock ? kKeyNumpad7 : kKeyHome;
        case SDL_SCANCODE_KP_8:
            return numLock ? kKeyNumpad8 : kKeyUp;
        case SDL_SCANCODE_KP_9:
            return numLock ? kKeyNumpad9 : kKeyPageUp;
        case SDL_SCANCODE_KP_PERIOD:
            return numLock ? kKeyDecimal : kKeyDelete;
        default:
            return 0;
    }
}

} // namespace

int16 SdlKeyToVirtualKey(const SDL_KeyboardEvent& event) {
    // Буквы - по раскладке, как VK Windows; у нелатинских раскладок SDL отдаёт
    // латинскую букву той же клавиши
    if (event.key >= SDLK_A && event.key <= SDLK_Z) {
        return static_cast<int16>('A' + (event.key - SDLK_A));
    }
    const SDL_Scancode scancode = event.scancode;
    if (scancode >= SDL_SCANCODE_A && scancode <= SDL_SCANCODE_Z) {
        return static_cast<int16>('A' + (scancode - SDL_SCANCODE_A));
    }
    if (scancode >= SDL_SCANCODE_1 && scancode <= SDL_SCANCODE_9) {
        return static_cast<int16>('1' + (scancode - SDL_SCANCODE_1));
    }
    if (scancode >= SDL_SCANCODE_F1 && scancode <= SDL_SCANCODE_F12) {
        return static_cast<int16>(kKeyF1 + (scancode - SDL_SCANCODE_F1));
    }
    const int16 keypad = KeypadKey(scancode, (event.mod & SDL_KMOD_NUM) != 0);
    if (keypad) {
        return keypad;
    }
    switch (scancode) {
        case SDL_SCANCODE_0:
            return '0';
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_KP_ENTER:
            return kKeyReturn;
        case SDL_SCANCODE_ESCAPE:
#ifdef __ANDROID__
        case SDL_SCANCODE_AC_BACK:
#endif
            return kKeyEscape;
        case SDL_SCANCODE_BACKSPACE:
            return kKeyBack;
        case SDL_SCANCODE_TAB:
            return kKeyTab;
        case SDL_SCANCODE_SPACE:
            return kKeySpace;
        case SDL_SCANCODE_MINUS:
            return kKeyMinus;
        case SDL_SCANCODE_EQUALS:
            return kKeyPlus;
        case SDL_SCANCODE_LEFTBRACKET:
            return kKeyLBracket;
        case SDL_SCANCODE_RIGHTBRACKET:
            return kKeyRBracket;
        case SDL_SCANCODE_BACKSLASH:
        case SDL_SCANCODE_NONUSHASH:
            return kKeyBackslash;
        case SDL_SCANCODE_SEMICOLON:
            return kKeySemicolon;
        case SDL_SCANCODE_APOSTROPHE:
            return kKeyQuote;
        case SDL_SCANCODE_GRAVE:
            return kKeyGrave;
        case SDL_SCANCODE_COMMA:
            return kKeyComma;
        case SDL_SCANCODE_PERIOD:
            return kKeyPeriod;
        case SDL_SCANCODE_SLASH:
            return kKeySlash;
        case SDL_SCANCODE_NONUSBACKSLASH:
            return kKeyOem102;
        case SDL_SCANCODE_CAPSLOCK:
            return kKeyCapsLock;
        case SDL_SCANCODE_PRINTSCREEN:
            return kKeySnapshot;
        case SDL_SCANCODE_SCROLLLOCK:
            return kKeyScroll;
        case SDL_SCANCODE_PAUSE:
            return kKeyPause;
        case SDL_SCANCODE_INSERT:
            return kKeyInsert;
        case SDL_SCANCODE_HOME:
            return kKeyHome;
        case SDL_SCANCODE_PAGEUP:
            return kKeyPageUp;
        case SDL_SCANCODE_DELETE:
            return kKeyDelete;
        case SDL_SCANCODE_END:
            return kKeyEnd;
        case SDL_SCANCODE_PAGEDOWN:
            return kKeyPageDown;
        case SDL_SCANCODE_RIGHT:
            return kKeyRight;
        case SDL_SCANCODE_LEFT:
            return kKeyLeft;
        case SDL_SCANCODE_DOWN:
            return kKeyDown;
        case SDL_SCANCODE_UP:
            return kKeyUp;
        case SDL_SCANCODE_NUMLOCKCLEAR:
            return kKeyNumLock;
        case SDL_SCANCODE_KP_DIVIDE:
            return kKeyDivide;
        case SDL_SCANCODE_KP_MULTIPLY:
            return kKeyMultiply;
        case SDL_SCANCODE_KP_MINUS:
            return kKeySubtract;
        case SDL_SCANCODE_KP_PLUS:
            return kKeyAdd;
        case SDL_SCANCODE_APPLICATION:
            return kKeyApps;
        case SDL_SCANCODE_LCTRL:
        case SDL_SCANCODE_RCTRL:
            return kKeyControl;
        case SDL_SCANCODE_LSHIFT:
        case SDL_SCANCODE_RSHIFT:
            return kKeyShift;
        case SDL_SCANCODE_LALT:
        case SDL_SCANCODE_RALT:
            return kKeyAlt;
        case SDL_SCANCODE_LGUI:
            return kKeyLWin;
        case SDL_SCANCODE_RGUI:
            return kKeyRWin;
        default:
            return 0;
    }
}

// В момент нажатия Alt модификатор уже взведён, в момент отпускания - снят
bool IsSystemKey(const SDL_KeyboardEvent& event, int16 virtualKey) {
    if (event.mod & SDL_KMOD_CTRL) {
        return false;
    }
    return virtualKey == kKeyF10 || virtualKey == kKeyAlt || (event.mod & SDL_KMOD_ALT) != 0;
}

int16 SdlKeyToControlChar(const SDL_KeyboardEvent& event, int16 virtualKey) {
    const bool ctrl = (event.mod & SDL_KMOD_CTRL) != 0;
    switch (virtualKey) {
        case kKeyReturn:
            return ctrl ? 0x0A : 0x0D;
        case kKeyEscape:
            return 0x1B;
        case kKeyBack:
            return ctrl ? 0x7F : 0x08;
        case kKeyTab:
            return ctrl ? 0 : 0x09;
        default:
            break;
    }
    if (ctrl && virtualKey >= 'A' && virtualKey <= 'Z') {
        return static_cast<int16>(virtualKey - 'A' + 1);
    }
    return 0;
}

uint32 Utf8ToCp1251(const char* text, uint8* out, uint32 capacity) {
    uint32 count        = 0;
    const uint8* cursor = reinterpret_cast<const uint8*>(text);
    while (*cursor && count < capacity) {
        uint32 codePoint = *cursor++;
        uint32 tail      = 0;
        if (codePoint >= 0xF0) {
            codePoint &= 0x07;
            tail = 3;
        } else if (codePoint >= 0xE0) {
            codePoint &= 0x0F;
            tail = 2;
        } else if (codePoint >= 0xC0) {
            codePoint &= 0x1F;
            tail = 1;
        } else if (codePoint >= 0x80) {
            continue;
        }
        for (; tail > 0 && (*cursor & 0xC0) == 0x80; --tail) {
            codePoint = (codePoint << 6) | (*cursor++ & 0x3F);
        }
        if (tail > 0) {
            continue;
        }
        const int16 byte = EncodeCp1251(codePoint);
        if (byte >= 0) {
            out[count++] = static_cast<uint8>(byte);
        }
    }
    return count;
}

} // namespace platform
