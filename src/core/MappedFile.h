#pragma once
#include "core/common.h"
#include "platform/FileMapping.h"

struct MappedFile {
    platform::FileMapping mMapping;
    int32 mSize {};
    char* mMappedData {};
    int32 mPos {};

    // Создать файл size байт, отобразить в память и занулить; повторное открытие игнорируется
    void Open(const char* fileName, int32 size);

    // 0x4018B0 - дописать строку без NUL, пока есть место
    void WriteString(const char* str) {
        if (!mMappedData || !str[0]) {
            return;
        }
        while (mPos < mSize) {
            mMappedData[mPos] = *str++;
            ++mPos;
            if (!*str) {
                break;
            }
        }
    }
};
