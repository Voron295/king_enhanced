#include "FileManager.h"

#include "io/FilePath.h"

// 0x5E6D50
void FileManager::SetFolder(const char* folder) {
    gCurrentFolder = folder ? folder : "";
}

// 0x5E6D80
FILE* FileManager::OpenFile(const char* name, const char* mode) {
    gLastOpenedFile = gCurrentFolder + (name ? name : "");
    return FilePath::OpenFile(gLastOpenedFile.c_str(), mode);
}
