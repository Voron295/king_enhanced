#include "io/Ini.h"

#include "io/FilePath.h"

// Нужен только CSimpleIniA, а его байты копируются без перекодировки на всех
// платформах: широкие варианты с ConvertUTF не собираются
#define SI_NO_CONVERSION
#include "third_party/simpleini/SimpleIni.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace {

struct IniFile {
    CSimpleIniA mIni {false, true, false};
    bool mExists      = false;
    int64 mModifyTime = -1;
    int64 mSize       = -1;
};

// Через функции и без разрушения: ini читаются из статических конструкторов
// (gGameApp) и могут писаться из деструкторов, а порядок инициализации и
// разрушения глобалов разных файлов не определён
std::mutex& IniMutex() {
    static std::mutex* mutex = new std::mutex;
    return *mutex;
}

std::map<std::string, std::unique_ptr<IniFile>>& IniFiles() {
    static auto* files = new std::map<std::string, std::unique_ptr<IniFile>>;
    return *files;
}

std::string CacheKey(const char* fileName) {
    std::string key = fileName;
    for (char& c : key) {
        c = c == '/' ? '\\' : static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return key;
}

// Префикс имени повторной секции: Windows читает только первое вхождение
// секции, поэтому повторы прячутся от поиска, но сохраняются в файле
constexpr char kDuplicateMark = '\x01';

std::string TrimName(const char* name) {
    std::string s  = name;
    const size_t a = s.find_first_not_of(" \t");
    if (a == std::string::npos) {
        return std::string();
    }
    const size_t b = s.find_last_not_of(" \t");
    return s.substr(a, b - a + 1);
}

std::string LowerName(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

std::string HideDuplicateSections(const std::string& data) {
    std::string out;
    out.reserve(data.size());
    std::vector<std::string> seen;
    int32 counter = 0;
    size_t pos    = 0;
    while (pos < data.size()) {
        size_t end       = data.find('\n', pos);
        end              = end == std::string::npos ? data.size() : end + 1;
        std::string line = data.substr(pos, end - pos);
        pos              = end;
        const size_t a   = line.find_first_not_of(" \t");
        const size_t b   = a == std::string::npos ? std::string::npos : line.find(']', a);
        if (a != std::string::npos && line[a] == '[' && b != std::string::npos) {
            const std::string name = LowerName(TrimName(line.substr(a + 1, b - a - 1).c_str()));
            if (std::find(seen.begin(), seen.end(), name) != seen.end()) {
                line.insert(a + 1, std::string(1, kDuplicateMark) + std::to_string(++counter) + kDuplicateMark);
            } else {
                seen.push_back(name);
            }
        }
        out += line;
    }
    return out;
}

void LoadIni(IniFile& file, const char* fileName) {
    file.mIni.Reset();
    file.mExists = false;
    FILE* f      = FilePath::OpenFile(fileName, "rb");
    if (!f) {
        return;
    }
    std::string data;
    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0) {
        data.append(buf, n);
    }
    fclose(f);
    file.mIni.LoadData(HideDuplicateSections(data));
    file.mExists = true;
}

// Кэшированный файл, перечитанный при изменении на диске; под IniMutex
IniFile& GetIni(const char* fileName) {
    std::unique_ptr<IniFile>& slot = IniFiles()[CacheKey(fileName)];
    if (!slot) {
        slot = std::make_unique<IniFile>();
    }
    int64 modifyTime = -1;
    int64 size       = -1;
    if (!FilePath::GetFileInfo(fileName, &size, &modifyTime)) {
        modifyTime = -1;
        size       = -1;
    }
    if (modifyTime != slot->mModifyTime || size != slot->mSize) {
        LoadIni(*slot, fileName);
        slot->mModifyTime = modifyTime;
        slot->mSize       = size;
    }
    return *slot;
}

// Значение как у GetPrivateProfileString: парные кавычки по краям снимаются
std::string StripQuotes(const char* value) {
    std::string s = value;
    if (s.size() >= 2 && (s.front() == '"' || s.front() == '\'') && s.back() == s.front()) {
        s = s.substr(1, s.size() - 2);
    }
    return s;
}

// Целое как у GetPrivateProfileInt: знак, десятичные цифры либо "0x" (строчная x),
// разбор до первого неподходящего символа, переполнение заворачивается
int32 ParseProfileInt(const std::string& s) {
    size_t i      = 0;
    bool negative = false;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) {
        negative = s[i] == '-';
        ++i;
    }
    uint32 value = 0;
    if (i + 1 < s.size() && s[i] == '0' && s[i + 1] == 'x') {
        for (i += 2; i < s.size(); ++i) {
            const char c = s[i];
            int32 digit;
            if (c >= '0' && c <= '9') {
                digit = c - '0';
            } else if (c >= 'a' && c <= 'f') {
                digit = c - 'a' + 10;
            } else if (c >= 'A' && c <= 'F') {
                digit = c - 'A' + 10;
            } else {
                break;
            }
            value = value * 16 + static_cast<uint32>(digit);
        }
    } else {
        for (; i < s.size() && s[i] >= '0' && s[i] <= '9'; ++i) {
            value = value * 10 + static_cast<uint32>(s[i] - '0');
        }
    }
    return static_cast<int32>(negative ? 0u - value : value);
}

uint32 CopyOut(const std::string& s, char* out, uint32 size) {
    if (size == 0) {
        return 0;
    }
    const uint32 n = static_cast<uint32>((std::min)(s.size(), static_cast<size_t>(size - 1)));
    memcpy(out, s.data(), n);
    out[n] = '\0';
    return n;
}

const char* FindValue(const IniFile& file, const char* section, const char* key) {
    if (!file.mExists) {
        return nullptr;
    }
    return file.mIni.GetValue(TrimName(section).c_str(), TrimName(key).c_str(), nullptr);
}

} // namespace

uint32 IniReadString(const char* section, const char* key, const char* def, char* out, uint32 size, const char* fileName) {
#ifdef KING_TEST_HARNESS
    fileName = harness::MapConfigFile(fileName);
#endif
    std::lock_guard<std::mutex> lock(IniMutex());
    IniFile& file = GetIni(fileName);

    if (!key) {
        // Список ключей секции в порядке файла, повторы ключей тоже
        std::string list;
        const CSimpleIniA::TKeyVal* keys = file.mExists ? file.mIni.GetSection(TrimName(section).c_str()) : nullptr;
        if (keys) {
            std::vector<CSimpleIniA::Entry> entries;
            for (const auto& kv : *keys) {
                entries.push_back(kv.first);
            }
            std::sort(entries.begin(), entries.end(), CSimpleIniA::Entry::LoadOrder());
            for (const CSimpleIniA::Entry& entry : entries) {
                list += entry.pItem;
                list += '\0';
            }
        }
        if (size == 0) {
            return 0;
        }
        if (list.empty()) {
            out[0] = '\0';
            return 0;
        }
        if (list.size() + 1 > size) {
            // Не влезло: size - 2 символа и два завершающих '\0'
            if (size < 2) {
                out[0] = '\0';
                return 0;
            }
            memcpy(out, list.data(), size - 2);
            out[size - 2] = '\0';
            out[size - 1] = '\0';
            return size - 2;
        }
        memcpy(out, list.data(), list.size());
        out[list.size()] = '\0';
        return static_cast<uint32>(list.size());
    }

    const char* value = FindValue(file, section, key);
    if (value) {
        return CopyOut(StripQuotes(value), out, size);
    }
    std::string fallback = def ? def : "";
    while (!fallback.empty() && fallback.back() == ' ') {
        fallback.pop_back();
    }
    return CopyOut(fallback, out, size);
}

int32 IniReadInt(const char* section, const char* key, int32 def, const char* fileName) {
#ifdef KING_TEST_HARNESS
    fileName = harness::MapConfigFile(fileName);
#endif
    std::lock_guard<std::mutex> lock(IniMutex());
    const char* value = FindValue(GetIni(fileName), section, key);
    if (!value) {
        return def;
    }
    const std::string text = StripQuotes(value);
    if (text.empty()) {
        return def;
    }
    return ParseProfileInt(text);
}

namespace {

struct IniLine {
    std::string mText;         // без перевода строки
    bool mIsSection = false;
    std::string mName;         // имя секции или ключа, обрезанное
    std::string mEol = "\r\n"; // свой перевод строки; у последней строки файла может не быть
};

std::vector<IniLine> SplitLines(const std::string& data) {
    std::vector<IniLine> lines;
    size_t pos = 0;
    while (pos < data.size()) {
        size_t end       = data.find('\n', pos);
        const bool last  = end == std::string::npos;
        std::string text = data.substr(pos, last ? std::string::npos : end - pos);
        IniLine line;
        line.mEol = last ? "" : "\n";
        if (!text.empty() && text.back() == '\r') {
            text.pop_back();
            line.mEol = last ? "\r" : "\r\n";
        }
        line.mText     = text;
        const size_t a = text.find_first_not_of(" \t");
        if (a != std::string::npos && text[a] == '[') {
            const size_t b = text.find(']', a);
            if (b != std::string::npos) {
                line.mIsSection = true;
                line.mName      = TrimName(text.substr(a + 1, b - a - 1).c_str());
            }
        } else if (a != std::string::npos) {
            const size_t eq = text.find('=');
            if (eq != std::string::npos) {
                line.mName = TrimName(text.substr(0, eq).c_str());
            }
        }
        lines.push_back(line);
        pos = last ? data.size() : end + 1;
    }
    return lines;
}

bool IsKeyLine(const IniLine& line) {
    return !line.mIsSection && !line.mName.empty() && line.mText[line.mText.find_first_not_of(" \t")] != ';';
}

bool SameName(const std::string& a, const std::string& b) {
    return LowerName(a) == LowerName(b);
}

} // namespace

// Правка файла на месте, как у WritePrivateProfileString: меняется одна строка,
// остальное содержимое файла сохраняется байт в байт
bool IniWriteString(const char* section, const char* key, const char* value, const char* fileName) {
#ifdef KING_TEST_HARNESS
    fileName = harness::MapConfigFile(fileName);
#endif
    std::lock_guard<std::mutex> lock(IniMutex());
    std::string data;
    if (FILE* f = FilePath::OpenFile(fileName, "rb")) {
        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0) {
            data.append(buf, n);
        }
        fclose(f);
    }
    std::vector<IniLine> l        = SplitLines(data);
    const std::string sectionName = TrimName(section);

    size_t head = l.size();
    for (size_t i = 0; i < l.size(); ++i) {
        if (l[i].mIsSection && SameName(l[i].mName, sectionName)) {
            head = i;
            break;
        }
    }
    size_t end = head;
    if (head < l.size()) {
        end = head + 1;
        while (end < l.size() && !l[end].mIsSection) {
            ++end;
        }
    }

    if (!key) {
        if (head < l.size()) {
            l.erase(l.begin() + head, l.begin() + end);
        }
    } else if (head == l.size()) {
        if (!value) {
            return true;
        }
        l.push_back({"[" + sectionName + "]", true, sectionName});
        l.push_back({TrimName(key) + "=" + value, false, TrimName(key)});
    } else {
        const std::string keyName = TrimName(key);
        size_t found              = end;
        for (size_t i = head + 1; i < end; ++i) {
            if (IsKeyLine(l[i]) && SameName(l[i].mName, keyName)) {
                found = i;
                break;
            }
        }
        if (found < end) {
            if (value) {
                // Всё до '=' (имя с выравниванием) остаётся как в файле
                l[found].mText = l[found].mText.substr(0, l[found].mText.find('=') + 1) + value;
                if (l[found].mEol.empty() || l[found].mEol == "\r") {
                    l[found].mEol = "\r\n";
                }
            } else {
                l.erase(l.begin() + found);
            }
        } else if (value) {
            // Новый ключ встаёт за последней строкой "ключ=значение" секции
            size_t at = head + 1;
            for (size_t i = head + 1; i < end; ++i) {
                if (IsKeyLine(l[i])) {
                    at = i + 1;
                }
            }
            l.insert(l.begin() + at, {keyName + "=" + value, false, keyName});
        }
    }

    std::string out;
    for (size_t i = 0; i < l.size(); ++i) {
        out += l[i].mText;
        // Строке без перевода строки он нужен, если за ней что-то есть
        out += l[i].mEol.empty() && i + 1 < l.size() ? std::string("\r\n") : l[i].mEol;
    }
    FILE* f = FilePath::OpenFile(fileName, "wb");
    if (!f) {
        return false;
    }
    const bool ok = fwrite(out.data(), 1, out.size(), f) == out.size();
    fclose(f);
    IniFiles().erase(CacheKey(fileName));
    return ok;
}

void IniForgetFile(const char* fileName) {
#ifdef KING_TEST_HARNESS
    fileName = harness::MapConfigFile(fileName);
#endif
    std::lock_guard<std::mutex> lock(IniMutex());
    IniFiles().erase(CacheKey(fileName));
}
