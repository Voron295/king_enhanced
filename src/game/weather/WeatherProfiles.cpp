#include "WeatherProfiles.h"

#include "io/ConfigHelpers.h"
#include "io/GameFile.h"
#include "io/Ini.h"
#include "io/IniDocument.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

// Ближайший double к 1/255; до float округляется один раз.
static const double kInv255 = 0.0039215686274509804;

// Размер буфера ответа ini: влияет на усечение длинных значений
static const uint32 kIniValueSize = 0x46;

// 0x5A8870 - "R G B" -> три float'а, поделённых на 255. Токенайзер мутирует буфер на месте.
// При нехватке токенов GameStrtok отдаёт nullptr, и atoi его разыменовывает; умолчание
// "0 0 0" даёт три токена всегда, так что сработать может только на битом ini.
static int32 ParseWeatherRgb(float* dest, char* text) {
    char* cur = text;

    char* tok = GameStrtok(&cur);
    dest[0]   = (float)((double)atoi(tok) * kInv255);

    tok     = GameStrtok(&cur);
    dest[1] = (float)((double)atoi(tok) * kInv255);

    tok        = GameStrtok(&cur);
    int32 blue = atoi(tok);
    dest[2]    = (float)((double)blue * kInv255);
    return blue; // возврат - последний atoi; вызыватель его не читает
}

// Порядок ключей: семь цветовых групп по восемь слотов, затем три скалярных группы по четыре,
// затем три флага.

struct WeatherRgbGroup {
    WeatherRgbTable* table;
    const char* keys[kWeatherSlotCount];
};

static const WeatherRgbGroup kRgbGroups[] = {
    {&gWeatherFog, {"fog_badnight", "fog_badsrise", "fog_badday", "fog_badsset", "fog_goodnight", "fog_goodsrise", "fog_goodday", "fog_goodsset"}},
    {&gWeatherSunEnv, {"sunenv_badnight", "sunenv_badsrise", "sunenv_badday", "sunenv_badsset", "sunenv_goodnight", "sunenv_goodsrise", "sunenv_goodday", "sunenv_goodsset"}},
    {&gWeatherSunSky, {"sunsky_badnight", "sunsky_badsrise", "sunsky_badday", "sunsky_badsset", "sunsky_goodnight", "sunsky_goodsrise", "sunsky_goodday", "sunsky_goodsset"}},
    {&gWeatherSunCld, {"suncld_badnight", "suncld_badsrise", "suncld_badday", "suncld_badsset", "suncld_goodnight", "suncld_goodsrise", "suncld_goodday", "suncld_goodsset"}},
    {&gWeatherSkyAmb, {"skyamb_badnight", "skyamb_badsrise", "skyamb_badday", "skyamb_badsset", "skyamb_goodnight", "skyamb_goodsrise", "skyamb_goodday", "skyamb_goodsset"}},
    {&gWeatherEnvAmb, {"envamb_badnight", "envamb_badsrise", "envamb_badday", "envamb_badsset", "envamb_goodnight", "envamb_goodsrise", "envamb_goodday", "envamb_goodsset"}},
    {&gWeatherMoon, {"moon_badnight", "moon_badsrise", "moon_badday", "moon_badsset", "moon_goodnight", "moon_goodsrise", "moon_goodday", "moon_goodsset"}},
};

struct WeatherScalarGroup {
    WeatherScalarTable* table;
    const char* keys[kWeatherScalarSlotCount];
    double defaults[kWeatherScalarSlotCount];
};

static const WeatherScalarGroup kScalarGroups[] = {
    {&gWeatherFrpl,
        {"frpl_badnight", "frpl_badday", "frpl_goodnight", "frpl_goodday"},
        {1.0, 1.0, 1.0, 1.0}},
    {&gWeatherFogNear,
        {"fogn_badnight", "fogn_badday", "fogn_goodnight", "fogn_goodday"},
        {20.0, 50.0, 500.0, 800.0}},
    {&gWeatherFogFar,
        {"fogf_badnight", "fogf_badday", "fogf_goodnight", "fogf_goodday"},
        {100.0, 250.0, 800.0, 1300.0}},
};

struct WeatherFlagKey {
    const char* key;
    int32 bit;
};

// Ключ среднего бита именно "sun", не "snow"
static const WeatherFlagKey kFlagKeys[] = {
    {"rain", kWeatherFlagRain},
    {"sun", kWeatherFlagSun},
    {"thund", kWeatherFlagThund},
};

// 0x5A7AD0 - перечитать все восемь профилей. Возврат - номер последнего разобранного профиля (8).
int32 LoadWeatherProfiles(const char* fileName) {
    int32 profile = 0;
    char section[20];
    char value[80];

    do {
        // Секции нумеруются с единицы, индексом в таблицы служит сам profile
        sprintf(section, "WEATHER%d", profile + 1);

        for (int32 g = 0; g < (int32)ARRAY_SIZE(kRgbGroups); ++g) {
            for (int32 s = 0; s < kWeatherSlotCount; ++s) {
                IniReadString(section, kRgbGroups[g].keys[s], "0 0 0", value, kIniValueSize, fileName);
                ParseWeatherRgb((*kRgbGroups[g].table)[profile][s], value);
            }
        }

        for (int32 g = 0; g < (int32)ARRAY_SIZE(kScalarGroups); ++g) {
            for (int32 s = 0; s < kWeatherScalarSlotCount; ++s) {
                double parsed;
                GetPrivateProfileFloat(section, kScalarGroups[g].keys[s], kScalarGroups[g].defaults[s], &parsed, fileName);
                (*kScalarGroups[g].table)[profile][s] = (float)parsed;
            }
        }

        // Маска явлений собирается после скаляров и начинается с нуля.
        gWeatherFlags[profile] = 0;
        for (const WeatherFlagKey& flag : kFlagKeys) {
            IniReadString(section, flag.key, "on", value, kIniValueSize, fileName);
            if (strcmp(value, "on") == 0) {
                gWeatherFlags[profile] |= flag.bit;
            }
        }

        ++profile;
    } while (profile < kWeatherProfileCount);

    return profile;
}

// Запись профилей. Значение в файле сравнивается с таблицей так, как его разобрал бы
// загрузчик; в тексте значения меняются только числа и слова, которые разошлись, пробелы и
// хвосты вида ";46 92 115" остаются

namespace {

bool IsBlank(char c) {
    return c == ' ' || c == '\t';
}

// Значение глазами IniReadString: без пробелов по краям и парных кавычек, не
// длиннее буфера загрузчика
std::string ReaderValue(const std::string& raw) {
    const size_t a = raw.find_first_not_of(" \t");
    if (a == std::string::npos) {
        return std::string();
    }
    std::string s = raw.substr(a, raw.find_last_not_of(" \t") - a + 1);
    if (s.size() >= 2 && (s.front() == '"' || s.front() == '\'') && s.back() == s.front()) {
        s = s.substr(1, s.size() - 2);
    }
    if (s.size() > kIniValueSize - 1) {
        s.resize(kIniValueSize - 1);
    }
    return s;
}

// Границы непробельной части raw; пустое значение - обе на конце строки
void TrimmedSpan(const std::string& raw, size_t& begin, size_t& end) {
    begin = raw.find_first_not_of(" \t");
    if (begin == std::string::npos) {
        begin = raw.size();
        end   = raw.size();
        return;
    }
    end = raw.find_last_not_of(" \t") + 1;
}

void ReplaceTrimmed(std::string& raw, const std::string& text) {
    size_t begin;
    size_t end;
    TrimmedSpan(raw, begin, end);
    raw.replace(begin, end - begin, text);
}

int32 ToByteValue(float channel) {
    return static_cast<int32>(std::lround(static_cast<double>(channel) * 255.0));
}

// Три числа "R G B" как их видит ParseWeatherRgb; недостающие - нули
void ReadRgb(const std::string& value, int32* rgb) {
    char text[kIniValueSize];
    snprintf(text, sizeof(text), "%s", value.c_str());
    char* cur = text;
    for (int32 i = 0; i < 3; ++i) {
        const char* const tok = GameStrtok(&cur);
        rgb[i]                = tok ? atoi(tok) : 0;
    }
}

// Правит в raw числа каналов, которые разошлись с rgb: цифры в начале токена
// заменяются, остальное в токене и между токенами не трогается
void WriteRgb(std::string& raw, const int32* fileRgb, const int32* rgb) {
    size_t pos = 0;
    for (int32 i = 0; i < 3; ++i) {
        while (pos < raw.size() && IsBlank(raw[pos])) {
            ++pos;
        }
        const std::string number = std::to_string(rgb[i]);
        if (pos >= raw.size()) {
            raw += (raw.empty() || IsBlank(raw.back()) ? "" : " ") + number;
            pos = raw.size();
            continue;
        }
        size_t digits = pos;
        if (raw[digits] == '-' || raw[digits] == '+') {
            ++digits;
        }
        while (digits < raw.size() && raw[digits] >= '0' && raw[digits] <= '9') {
            ++digits;
        }
        if (fileRgb[i] != rgb[i]) {
            raw.replace(pos, digits - pos, number);
            digits = pos + number.size();
        }
        pos = digits;
        while (pos < raw.size() && static_cast<uint8>(raw[pos]) > ' ') {
            ++pos;
        }
    }
}

// Кратчайшая запись без экспоненты, которая читается обратно в тот же float
std::string FormatScalar(float value) {
    char text[64];
    for (int32 decimals = 0; decimals <= 9; ++decimals) {
        snprintf(text, sizeof(text), "%.*f", decimals, static_cast<double>(value));
        if (static_cast<float>(atof(text)) == value) {
            return text;
        }
    }
    snprintf(text, sizeof(text), "%.9g", static_cast<double>(value));
    return text;
}

// Значение глазами GetPrivateProfileFloat
float ReadScalar(const std::string& value, double def) {
    if (value.empty() || value[0] == 'N') {
        return static_cast<float>(def);
    }
    return static_cast<float>(atof(value.c_str()));
}

// Число в начале значения заменяется, хвост за ним остаётся
void WriteScalar(std::string& raw, float value) {
    const std::string number = FormatScalar(value);
    size_t begin;
    size_t end;
    TrimmedSpan(raw, begin, end);
    if (begin == end || raw[begin] == 'N') {
        raw.replace(begin, end - begin, number);
        return;
    }
    const char* const start = raw.c_str() + begin;
    char* stop              = nullptr;
    strtod(start, &stop);
    raw.replace(begin, static_cast<size_t>(stop - start), number);
}

} // namespace

bool SaveWeatherProfiles(const char* fileName, const char* templateFile) {
    IniDocument doc;
    if (!doc.Load(fileName) && templateFile) {
        doc.Load(templateFile);
    }

    char section[20];
    std::string raw;
    for (int32 profile = 0; profile < kWeatherProfileCount; ++profile) {
        snprintf(section, sizeof(section), "WEATHER%d", profile + 1);

        for (const WeatherRgbGroup& group : kRgbGroups) {
            for (int32 s = 0; s < kWeatherSlotCount; ++s) {
                const float* const color = (*group.table)[profile][s];
                const int32 rgb[3]       = {ToByteValue(color[0]), ToByteValue(color[1]), ToByteValue(color[2])};
                const bool found         = doc.FindValue(section, group.keys[s], raw);
                int32 fileRgb[3];
                ReadRgb(found ? ReaderValue(raw) : std::string("0 0 0"), fileRgb);
                if (fileRgb[0] == rgb[0] && fileRgb[1] == rgb[1] && fileRgb[2] == rgb[2]) {
                    continue;
                }
                if (!found) {
                    raw = std::to_string(rgb[0]) + " " + std::to_string(rgb[1]) + " " + std::to_string(rgb[2]);
                } else {
                    WriteRgb(raw, fileRgb, rgb);
                }
                doc.SetValue(section, group.keys[s], raw);
            }
        }

        for (const WeatherScalarGroup& group : kScalarGroups) {
            for (int32 s = 0; s < kWeatherScalarSlotCount; ++s) {
                const float value = (*group.table)[profile][s];
                const bool found  = doc.FindValue(section, group.keys[s], raw);
                if ((found ? ReadScalar(ReaderValue(raw), group.defaults[s]) : static_cast<float>(group.defaults[s])) == value) {
                    continue;
                }
                if (!found) {
                    raw.clear();
                }
                WriteScalar(raw, value);
                doc.SetValue(section, group.keys[s], raw);
            }
        }

        for (const WeatherFlagKey& flag : kFlagKeys) {
            const bool on    = (gWeatherFlags[profile] & flag.bit) != 0;
            const bool found = doc.FindValue(section, flag.key, raw);
            if ((!found || ReaderValue(raw) == "on") == on) {
                continue;
            }
            if (!found) {
                raw.clear();
            }
            ReplaceTrimmed(raw, on ? "on" : "off");
            doc.SetValue(section, flag.key, raw);
        }
    }
    return doc.Save(fileName);
}
