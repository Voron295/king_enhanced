#pragma once
#include "core/common.h"

#include <cstdio>
#include <string>

// FileManager - разрешение путей ресурсов: SetFolder запоминает текущую папку,
// OpenFile склеивает "папка + имя" в gLastOpenedFile и открывает файл

// 0x7217DC - текущая папка ресурсов
inline std::string gCurrentFolder;

// 0x72185C - полный путь последнего открытого файла. Читается загрузчиками масок и
// звуков сразу после OpenFile ради размера файла
inline std::string gLastOpenedFile;

class FileManager {
public:
    // 0x5E6D50 - запомнить папку ресурсов.
    static void SetFolder(const char* folder);

    // 0x5E6D80 - собрать полный путь в gLastOpenedFile и открыть файл. nullptr - файл
    // не открылся.
    static FILE* OpenFile(const char* name, const char* mode);
};
