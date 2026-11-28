#pragma once
#include "core/common.h"

#include <string>
#include <vector>

// Ini-файл целиком в памяти для правки значений на месте: строки, комментарии,
// переводы строк и байты вне правленых значений сохраняются как в файле.
// Поиск - по правилам IniReadString: имена без учёта регистра, первая секция
// и первый ключ с этим именем
class IniDocument {
public:
    // false - файл не открылся, документ пуст
    bool Load(const char* fileName);
    bool Save(const char* fileName) const;

    // Текст после '=' как в файле, без обрезки пробелов; false - ключа нет
    bool FindValue(const char* section, const char* key, std::string& value) const;
    // Заменяет текст после '='. Нового ключа строка встаёт за последним ключом
    // секции, новой секции - в конец файла
    void SetValue(const char* section, const char* key, const std::string& value);

private:
    struct Line {
        std::string mText; // без перевода строки
        std::string mEol;
        std::string mName; // секция или ключ, обрезанное
        bool mIsSection {};
        bool mIsKey {};
        size_t mValueStart {};
    };

    static Line ParseLine(std::string text, std::string eol, bool first);
    // Строки [head, end) секции; head == mLines.size() - секции нет
    void FindSection(const char* section, size_t& head, size_t& end) const;

    std::vector<Line> mLines;
    std::string mEol {"\r\n"};
};
