#include "io/CfbName.h"

namespace {

// 0x80..0xBF; 0xC0..0xFF - сплошной блок U+0410..U+044F
// clang-format off
const char16_t kCp1251High[64] = {
    0x0402, 0x0403, 0x201A, 0x0453, 0x201E, 0x2026, 0x2020, 0x2021, 0x20AC, 0x2030, 0x0409, 0x2039, 0x040A, 0x040C, 0x040B, 0x040F,
    0x0452, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014, 0x0098, 0x2122, 0x0459, 0x203A, 0x045A, 0x045C, 0x045B, 0x045F,
    0x00A0, 0x040E, 0x045E, 0x0408, 0x00A4, 0x0490, 0x00A6, 0x00A7, 0x0401, 0x00A9, 0x0404, 0x00AB, 0x00AC, 0x00AD, 0x00AE, 0x0407,
    0x00B0, 0x00B1, 0x0406, 0x0456, 0x0491, 0x00B5, 0x00B6, 0x00B7, 0x0451, 0x2116, 0x0454, 0x00BB, 0x0458, 0x0405, 0x0455, 0x0457,
};
// clang-format on

char16_t AnsiToWide(uint8 c) {
    if (c < 0x80) {
        return c;
    }
    if (c >= 0xC0) {
        return static_cast<char16_t>(0x0410 + (c - 0xC0));
    }
    return kCp1251High[c - 0x80];
}

char WideToAnsi(char16_t w) {
    if (w < 0x80) {
        return static_cast<char>(w);
    }
    if (w >= 0x0410 && w <= 0x044F) {
        return static_cast<char>(0xC0 + (w - 0x0410));
    }
    for (uint32 i = 0; i < 64; i++) {
        if (kCp1251High[i] == w) {
            return static_cast<char>(0x80 + i);
        }
    }
    return '?';
}

// Ключ сравнения символов выше ASCII: отрезки first..last с шагом step, к коду
// прибавляется delta. Таблица снята с COM перебором всех символов BMP. В
// основном это заглавная буква по CharUpperW, но без пар из поздних версий
// Unicode; у U+023A, U+023E, U+1FCC, U+1FFC ключ - парная строчная, у U+03C2 - U+03A3.
struct KeyRun {
    uint16 mFirst;
    uint16 mLast;
    uint8 mStep;
    int32 mDelta;
};

const KeyRun kKeyRuns[] = {
    {0x00E0, 0x00F6, 1, -32},
    {0x00F8, 0x00FE, 1, -32},
    {0x00FF, 0x00FF, 1, 121},
    {0x0101, 0x012F, 2, -1},
    {0x0133, 0x0137, 2, -1},
    {0x013A, 0x0148, 2, -1},
    {0x014B, 0x0177, 2, -1},
    {0x017A, 0x017E, 2, -1},
    {0x0180, 0x0180, 1, 195},
    {0x0183, 0x0185, 2, -1},
    {0x0188, 0x0188, 1, -1},
    {0x018C, 0x018C, 1, -1},
    {0x0192, 0x0192, 1, -1},
    {0x0195, 0x0195, 1, 97},
    {0x0199, 0x0199, 1, -1},
    {0x019A, 0x019A, 1, 163},
    {0x019E, 0x019E, 1, 130},
    {0x01A1, 0x01A5, 2, -1},
    {0x01A8, 0x01A8, 1, -1},
    {0x01AD, 0x01AD, 1, -1},
    {0x01B0, 0x01B0, 1, -1},
    {0x01B4, 0x01B6, 2, -1},
    {0x01B9, 0x01B9, 1, -1},
    {0x01BD, 0x01BD, 1, -1},
    {0x01BF, 0x01BF, 1, 56},
    {0x01C6, 0x01C6, 1, -2},
    {0x01C9, 0x01C9, 1, -2},
    {0x01CC, 0x01CC, 1, -2},
    {0x01CE, 0x01DC, 2, -1},
    {0x01DD, 0x01DD, 1, -79},
    {0x01DF, 0x01EF, 2, -1},
    {0x01F3, 0x01F3, 1, -2},
    {0x01F5, 0x01F5, 1, -1},
    {0x01F9, 0x021F, 2, -1},
    {0x0223, 0x0233, 2, -1},
    {0x023A, 0x023A, 1, 10795},
    {0x023C, 0x023C, 1, -1},
    {0x023E, 0x023E, 1, 10792},
    {0x0242, 0x0242, 1, -1},
    {0x0247, 0x024F, 2, -1},
    {0x0253, 0x0253, 1, -210},
    {0x0254, 0x0254, 1, -206},
    {0x0256, 0x0257, 1, -205},
    {0x0259, 0x0259, 1, -202},
    {0x025B, 0x025B, 1, -203},
    {0x0260, 0x0260, 1, -205},
    {0x0263, 0x0263, 1, -207},
    {0x0268, 0x0268, 1, -209},
    {0x0269, 0x0269, 1, -211},
    {0x026B, 0x026B, 1, 10743},
    {0x026F, 0x026F, 1, -211},
    {0x0272, 0x0272, 1, -213},
    {0x0275, 0x0275, 1, -214},
    {0x027D, 0x027D, 1, 10727},
    {0x0280, 0x0280, 1, -218},
    {0x0283, 0x0283, 1, -218},
    {0x0288, 0x0288, 1, -218},
    {0x0289, 0x0289, 1, -69},
    {0x028A, 0x028B, 1, -217},
    {0x028C, 0x028C, 1, -71},
    {0x0292, 0x0292, 1, -219},
    {0x037B, 0x037D, 1, 130},
    {0x03AC, 0x03AC, 1, -38},
    {0x03AD, 0x03AF, 1, -37},
    {0x03B1, 0x03C1, 1, -32},
    {0x03C2, 0x03C2, 1, -31},
    {0x03C3, 0x03CB, 1, -32},
    {0x03CC, 0x03CC, 1, -64},
    {0x03CD, 0x03CE, 1, -63},
    {0x03D9, 0x03EF, 2, -1},
    {0x03F2, 0x03F2, 1, 7},
    {0x03F8, 0x03F8, 1, -1},
    {0x03FB, 0x03FB, 1, -1},
    {0x0430, 0x044F, 1, -32},
    {0x0450, 0x045F, 1, -80},
    {0x0461, 0x0481, 2, -1},
    {0x048B, 0x04BF, 2, -1},
    {0x04C2, 0x04CE, 2, -1},
    {0x04CF, 0x04CF, 1, -15},
    {0x04D1, 0x0513, 2, -1},
    {0x0561, 0x0586, 1, -48},
    {0x1D7D, 0x1D7D, 1, 3814},
    {0x1E01, 0x1E95, 2, -1},
    {0x1EA1, 0x1EF9, 2, -1},
    {0x1F00, 0x1F07, 1, 8},
    {0x1F10, 0x1F15, 1, 8},
    {0x1F20, 0x1F27, 1, 8},
    {0x1F30, 0x1F37, 1, 8},
    {0x1F40, 0x1F45, 1, 8},
    {0x1F51, 0x1F57, 2, 8},
    {0x1F60, 0x1F67, 1, 8},
    {0x1F70, 0x1F71, 1, 74},
    {0x1F72, 0x1F75, 1, 86},
    {0x1F76, 0x1F77, 1, 100},
    {0x1F78, 0x1F79, 1, 128},
    {0x1F7A, 0x1F7B, 1, 112},
    {0x1F7C, 0x1F7D, 1, 126},
    {0x1F80, 0x1F87, 1, 8},
    {0x1F90, 0x1F97, 1, 8},
    {0x1FA0, 0x1FA7, 1, 8},
    {0x1FB0, 0x1FB1, 1, 8},
    {0x1FB3, 0x1FB3, 1, 9},
    {0x1FCC, 0x1FCC, 1, -9},
    {0x1FD0, 0x1FD1, 1, 8},
    {0x1FE0, 0x1FE1, 1, 8},
    {0x1FE5, 0x1FE5, 1, 7},
    {0x1FFC, 0x1FFC, 1, -9},
    {0x214E, 0x214E, 1, -28},
    {0x2170, 0x217F, 1, -16},
    {0x2184, 0x2184, 1, -1},
    {0x24D0, 0x24E9, 1, -26},
    {0x2C30, 0x2C5E, 1, -48},
    {0x2C61, 0x2C61, 1, -1},
    {0x2C68, 0x2C6C, 2, -1},
    {0x2C76, 0x2C76, 1, -1},
    {0x2C81, 0x2CE3, 2, -1},
    {0x2D00, 0x2D25, 1, -7264},
    {0xFF41, 0xFF5A, 1, -32},
};

char16_t CompareKey(char16_t c) {
    if (c < 0x80) {
        return (c >= 'a' && c <= 'z') ? static_cast<char16_t>(c - 0x20) : c;
    }
    if (c >= 0x0430 && c <= 0x044F) {
        return static_cast<char16_t>(c - 0x20);
    }
    for (const KeyRun& run : kKeyRuns) {
        if (run.mFirst > c) {
            break;
        }
        if (c <= run.mLast && (c - run.mFirst) % run.mStep == 0) {
            return static_cast<char16_t>(c + run.mDelta);
        }
    }
    return c;
}

} // namespace

std::u16string CfbNameFromAnsi(const char* name) {
    std::u16string out;
    if (!name) {
        return out;
    }
    for (const char* p = name; *p; p++) {
        out.push_back(AnsiToWide(static_cast<uint8>(*p)));
    }
    return out;
}

std::string CfbNameToAnsi(const std::u16string& name) {
    std::string out;
    out.reserve(name.size());
    for (char16_t w : name) {
        out.push_back(WideToAnsi(w));
    }
    return out;
}

int32 CfbCompareNames(const std::u16string& a, const std::u16string& b) {
    if (a.size() != b.size()) {
        return a.size() < b.size() ? -1 : 1;
    }
    for (size_t i = 0; i < a.size(); i++) {
        char16_t ua = CompareKey(a[i]);
        char16_t ub = CompareKey(b[i]);
        if (ua != ub) {
            return ua < ub ? -1 : 1;
        }
    }
    return 0;
}

bool CfbIsValidName(const std::u16string& name) {
    if (name.empty() || name.size() > 31) {
        return false;
    }
    for (char16_t c : name) {
        if (c == '/' || c == '\\' || c == ':' || c == '!') {
            return false;
        }
    }
    return true;
}
