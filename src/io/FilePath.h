#pragma once
#include "core/common.h"

#include <cstdio>
#include <string>
#include <vector>

// Пути и доступ к файлам. Игра пишет пути в CP1251, с '\' или '/' и в
// произвольном регистре; на файловых системах с учётом регистра каждый
// компонент пути ищется в каталоге без учёта регистра (ASCII и кириллица).
// Результат ResolvePath - в кодировке ОС: на Windows CP1251, на POSIX UTF-8.

struct FileEntry {
    std::string mName; // CP1251
    bool mIsDirectory = false;
};

namespace FilePath {

// Поиск без учёта регистра и на Windows - для проверки в тестах
extern bool gForceCaseResolve;

// Разделители '\' и '/' -> родной разделитель ОС, повторы и сегменты "."
// убираются, ".." остаётся как есть
std::string NormalizePath(const char* path);

// Путь с регистром имён как на диске. Ненайденный компонент и всё после него
// остаются как заданы - так собирается путь для создаваемого файла.
std::string ResolvePath(const char* path);

// CP1251 <-> UTF-8 для имён на POSIX; непредставимые в CP1251 символы -> '?'
std::string GameToUtf8(const std::string& text);
std::string Utf8ToGame(const std::string& text);

FILE* OpenFile(const char* path, const char* mode);
bool FileExists(const char* path);
// При отказе выходы не трогаются; любой из указателей может быть nullptr
bool GetFileInfo(const char* path, int64* size, int64* modifyTime);
bool RemoveFile(const char* path);
// Существующий to заменяется
bool RenameFile(const char* from, const char* to);
bool MakeDirectory(const char* path);
// Снять атрибут "только чтение"; отказ молча игнорируется
void ClearReadOnly(const char* path);

// Файлы и подкаталоги directory ("" - текущий каталог), чьё имя подходит под
// wildcard ('*' и '?' без учёта регистра). На Windows - FindFirstFileA как
// есть. При поиске без учёта регистра порядок как у NTFS: имена, приведённые к
// верхнему регистру, по возрастанию кодов UTF-16; короткие имена 8.3 под
// wildcard не подставляются.
std::vector<FileEntry> ListFiles(const char* directory, const char* wildcard);

// Сброс кэша каталогов после создания, удаления или переименования файла в
// обход этого модуля
void InvalidateCache();

} // namespace FilePath
