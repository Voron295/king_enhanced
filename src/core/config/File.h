#pragma once
#include "core/config/Value.h"

#include <string>

namespace config {

// Один файл JSON (UTF-8): корень - объект разделов. Запись - через файл .tmp и
// переименование; ключи, которых игра не знает, переживают перезапись
class File {
public:
    explicit File(std::string path)
        : mPath(std::move(path)) {}

    const std::string& GetPath() const { return mPath; }
    bool Exists() const;
    // Файла нет - пустой корень и true; ошибка разбора - пустой корень, false, строка в
    // журнал, а файл переименовывается в <имя>.bad. Файл, который есть, но не открылся
    // или не переименовался, - тоже false, и запись в него до следующей загрузки
    // отклоняется: иначе она стёрла бы его содержимое
    bool Load();
    // Каталог файла создаётся при необходимости
    bool Save() const;

    Value& Root() { return mRoot; }
    const Value& Root() const { return mRoot; }

private:
    std::string mPath;
    Value mRoot {Value::MakeObject()};
    bool mWriteBlocked {};
};

} // namespace config
