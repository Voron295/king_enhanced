#include "ConfigHelpers.h"

#include "io/Ini.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

int GetPrivateProfileInt2(const char* lpAppName, const char* lpKeyName, int a3, int* a4, const char* lpFileName) {
    char Str[96];

    IniReadString(lpAppName, lpKeyName, "N", Str, 0x60u, lpFileName);
    if (!strlen(Str) || !strncmp(Str, "N", 1u)) {
        *a4 = a3;
        return 0;
    } else {
        *a4 = strtol(Str, 0, 0);
        return 0;
    }
}

// 0x603B40
void WritePrivateProfileInt(const char* section, const char* key, int value, const char* fileName) {
    char text[0x60];
    sprintf(text, "%d", value);
    IniWriteString(section, key, text, fileName);
}

void GetPrivateProfileFloat(const char* section, const char* key, double defValue, double* out, const char* fileName) {
    char buf[0x60];
    IniReadString(section, key, "N", buf, sizeof(buf), fileName);
    if (buf[0] == 0 || strncmp(buf, "N", 1) == 0) {
        *out = defValue;
        return;
    }
    *out = atof(buf);
}
