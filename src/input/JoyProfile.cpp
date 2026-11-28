#include "JoyProfile.h"

#include "core/GameApp.h"
#include "core/Log.h"
#include "game/vehicle/tech/TechDataLoader.h" // IniGetIntArray
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "io/Ini.h"
#include "platform/Platform.h"

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static ListItem* gJoyProfileHead = nullptr; // 0x6D20FC

static const char* const kJoyIni = ".\\kmjin.ini";
static const char* const kUnset  = "$$$.$$$";

JoyProfile::JoyProfile()
    : SelfListItem(&gJoyProfileHead) {
}

// Построчное чтение до 299 символов, перевод строки извлекается и не хранится. false - поток упёрся в конец файла
static bool ReadIniLine(FILE* file, char* line) {
    int32 count = 0;
    bool eof    = false;
    while (count < 299) {
        const int32 c = getc(file);
        if (c == EOF) {
            eof = true;
            break;
        }
        if (c == '\n') {
            break;
        }
        line[count++] = static_cast<char>(c);
    }
    line[count] = '\0';
    return !eof;
}

// 0x52FA10 - имена секций ini подряд через '\0' с завершающим пустым именем. defaultValue не читается: файл не
// открылся - dest не трогается. Строка, на которой поток упёрся в конец файла, не разбирается
static void ReadIniSectionNames(const char* /*defaultValue*/, char* dest, int32 size, const char* fileName) {
    FILE* const file = FilePath::OpenFile(fileName, "rt");
    if (!file) {
        return;
    }

    char line[300];
    int32 pos = 0;
    while (ReadIniLine(file, line)) {
        int32 open = 0;
        int32 i    = 0;
        while (line[i] != '[' && line[i] != '\0') {
            ++i;
        }
        if (line[i] == '[') {
            open = i;
        }
        while (line[i] != ']' && line[i] != '\0') {
            ++i;
        }
        if (line[i] != ']' || i == 0) {
            continue;
        }
        const int32 close = i;
        if ((close - open) + pos + 1 >= size) {
            break;
        }
        const int32 first = open + 1;
        if (first < close) {
            memcpy(dest + pos, line + first, close - first);
            pos += close - first;
        }
        dest[pos++] = '\0';
    }
    dest[pos] = '\0';
    fclose(file);
}

void JoyProfile::ReadAll() {
    char value[200];
    char key[200];
    char section[200];
    char currentDir[204];
    char message[300];
    char sections[1300];
    char keys[4700];
    // Проверка "nums пуст" ниже смотрит nums[4] вместо nums[3]: слот за массивом никто не пишет
    int32 nums[5];

    if (gJoyProfileHead) {
        JoyProfile* node = static_cast<JoyProfile*>(gJoyProfileHead);
        while (node) {
            JoyProfile* const current = node;
            node                      = static_cast<JoyProfile*>(current->mNext);
            delete current;
        }
    }
    gJoyProfileHead = nullptr;

    JoyProfile* profile = new JoyProfile();
    profile->mRecord    = gInputDeviceRecords[0];

    profile                            = new JoyProfile();
    profile->mRecord                   = gInputDeviceRecords[0];
    profile->mRecord.mAxisBind[0]      = &gAxisEntries[0];
    profile->mRecord.mAxisBind[1]      = nullptr;
    profile->mRecord.mAxisBind[2]      = nullptr;
    profile->mRecord.mInputFromDevice1 = 0;
    profile->mRecord.mInputFromDevice2 = 1;
    profile->mNumAxes                  = 1;
    strcpy(profile->mRecord.mName, gGameApp.mLanguage == GameApp::kLangFrench ? "Manette axe unique" : "One Axis Joystick");

    profile                            = new JoyProfile();
    profile->mRecord                   = gInputDeviceRecords[0];
    profile->mRecord.mAxisBind[0]      = &gAxisEntries[0];
    profile->mRecord.mAxisBind[1]      = &gAxisEntries[1];
    profile->mRecord.mAxisBind[2]      = &gAxisEntries[1];
    profile->mRecord.mInputFromDevice1 = 1;
    profile->mRecord.mInputFromDevice2 = 1;
    profile->mNumAxes                  = 2;
    strcpy(profile->mRecord.mName, gGameApp.mLanguage == GameApp::kLangFrench ? "Manette deux axes" : "Two Axes Joystick");

    FILE* const file = FilePath::OpenFile(kJoyIni, "rt");
    if (!file) {
        platform::CurrentDirectory(currentDir, 200);
        sprintf(message, "\"%s\" was not found in %s", kJoyIni, currentDir);
        WriteLogError(message); // не возвращается
    }
    fclose(file);

    ReadIniSectionNames(kUnset, sections, sizeof(sections), kJoyIni);
    if (strcmp(kUnset, sections) == 0) {
        return;
    }

    int32 sectionOffset = 0;
    for (int32 s = 0; s < 13; ++s) {
        if (sections[sectionOffset] == '\0') {
            break;
        }
        strcpy(section, &sections[sectionOffset]);

        profile                   = new JoyProfile();
        profile->mRecord          = gInputDeviceRecords[0];
        InputDeviceRecord& record = profile->mRecord;
        strcpy(record.mName, section);

        IniReadString(section, "type", kUnset, value, 20, kJoyIni);
        if (strcmp(value, kUnset) == 0) {
            WriteLogError("read_defFile_kmjIn(): #1");
        }
        char* end      = nullptr;
        profile->mType = strtol(value, &end, 0);

        IniGetIntArray(section, "nums", 0, nums, kJoyIni, 4);
        if (!nums[0] && !nums[1] && !nums[2] && !nums[3]) {
            WriteLogError("read_defFile_kmjIn(): #2");
        }
        profile->mNumAxes    = nums[0];
        profile->mNumButtons = nums[1];
        profile->mNumPovs    = nums[2];
        profile->mNumSliders = nums[3];
        if (nums[0] > 1) {
            record.mInputFromDevice1 = 1;
            record.mAxisBind[1]      = &gAxisEntries[1];
            record.mAxisBind[2]      = &gAxisEntries[1];
        }
        if (nums[0] > 0) {
            record.mAxisBind[0]      = &gAxisEntries[0];
            record.mInputFromDevice2 = 1;
        }

        IniReadString(section, nullptr, kUnset, keys, sizeof(keys), kJoyIni);
        // С kUnset сверяется список секций, а не только что прочитанный список ключей: проверка всегда проходит
        if (strcmp(kUnset, sections) != 0) {
            int32 keyOffset = 0;
            for (int32 k = 0; k < 47; ++k) {
                if (keys[keyOffset] == '\0') {
                    break;
                }
                strcpy(key, &keys[keyOffset]);
                IniReadString(section, key, kUnset, value, 100, kJoyIni);
                if (strcmp(value, kUnset) == 0) {
                    sprintf(value, "read_defFile_kmjIn: undefined [%s]%s ", section, key);
                    WriteLogError(value);
                }

                const size_t length = strlen(key);
                auto isAction       = [&](int32 action) {
                    const char* const name = gActionNames[action];
                    return strncmp(name, key, length) == 0 && (name[length] == ' ' || name[length] == '\0');
                };
                // Вариант 0..3 оси axis, чьё имя совпало со значением, иначе -1
                auto axisVariant = [&](int32 axis) {
                    for (int32 variant = 0; variant < 4; ++variant) {
                        if (strcmp(gInputCodeNames[300 + 4 * axis + variant], value) == 0) {
                            return variant;
                        }
                    }
                    return -1;
                };

                // Кнопки и POV (коды 259..294) - в альтернативную привязку действия
                bool bound = false;
                for (int32 action = 0; action < 47 && !bound; ++action) {
                    if (!isAction(action)) {
                        continue;
                    }
                    for (int32 code = 259; code < 295; ++code) {
                        if (strcmp(gInputCodeNames[code], value) == 0) {
                            record.mKeyBindAlt[action] = &gKeyEntries[code];
                            bound                      = true;
                            break;
                        }
                    }
                }

                // Оси - только первым четырём действиям; перебор не прерывается,
                // при нескольких совпадениях побеждает последняя ось
                if (!bound) {
                    if (isAction(0)) {
                        for (int32 axis = 0; axis < 8; ++axis) {
                            const int32 variant = axisVariant(axis);
                            if (variant < 0) {
                                continue;
                            }
                            record.mAxisBind[2]     = &gAxisEntries[axis];
                            record.mAxisInverted[2] = (variant & 1) ? 0 : 1;
                            if (record.mAxisBind[2] != record.mAxisBind[1] && record.mAxisBind[1]) {
                                record.mSteerAxesDiffer = 1;
                            }
                            record.mInputFromDevice1 = 1;
                        }
                    } else if (isAction(1)) {
                        for (int32 axis = 0; axis < 8; ++axis) {
                            const int32 variant = axisVariant(axis);
                            if (variant < 0) {
                                continue;
                            }
                            record.mAxisBind[0]      = &gAxisEntries[axis];
                            record.mAxisInverted[0]  = (variant & 1) ? 1 : 0;
                            record.mInputFromDevice2 = 1;
                        }
                    } else if (isAction(2)) {
                        for (int32 axis = 0; axis < 8; ++axis) {
                            const int32 variant = axisVariant(axis);
                            if (variant < 0) {
                                continue;
                            }
                            record.mAxisBind[0]      = &gAxisEntries[axis];
                            record.mAxisInverted[0]  = (variant & 1) ? 0 : 1;
                            record.mInputFromDevice2 = 1;
                        }
                    } else if (isAction(3)) {
                        for (int32 axis = 0; axis < 8; ++axis) {
                            const int32 variant = axisVariant(axis);
                            if (variant < 0) {
                                continue;
                            }
                            record.mAxisBind[1]     = &gAxisEntries[axis];
                            record.mAxisInverted[1] = (variant & 1) ? 1 : 0;
                            // Условие несимметрично ветке действия 0: здесь на ноль
                            // проверяется mAxisBind[2]
                            if (record.mAxisBind[2] != record.mAxisBind[1] && record.mAxisBind[2]) {
                                record.mSteerAxesDiffer = 1;
                            }
                            record.mInputFromDevice1 = 1;
                        }
                    }
                }

                keyOffset += static_cast<int32>(strlen(key)) + 1;
            }
        }

        sectionOffset += static_cast<int32>(strlen(section)) + 1;
    }
}

int32 JoyProfile::Find(const char* name, int32 numAxes, int32 /*numButtons*/, int32 numPovs, int32 numSliders, JoyProfile** out) {
    if (numAxes == 0 || !gJoyProfileHead) {
        return 0;
    }
    JoyProfile* const first = static_cast<JoyProfile*>(gJoyProfileHead);

    for (JoyProfile* p = first; p; p = static_cast<JoyProfile*>(p->mNext)) {
        if (p->mNumAxes == numAxes && p->mNumSliders == numSliders && p->mNumPovs == numPovs && strcmp(p->mRecord.mName, name) == 0) {
            *out = p;
            return 1;
        }
    }

    const int32 fallbackAxes = (numAxes == 1) ? 1 : 2;
    for (JoyProfile* p = first; p; p = static_cast<JoyProfile*>(p->mNext)) {
        if (p->mNumButtons == 0 && p->mNumAxes == fallbackAxes && p->mNumSliders == 0 && p->mNumPovs == 0) {
            *out = p;
            return 2;
        }
    }
    return 0;
}
