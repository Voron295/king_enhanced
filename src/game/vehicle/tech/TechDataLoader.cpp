#include "game/vehicle/tech/TechDataLoader.h"

#include "core/GameApp.h"
#include "core/StringCompare.h"
#include "core/StringHelpers.h"
#include "core/TruckConfig.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "io/Ini.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "platform/Platform.h"

#include <cmath>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Глобалы

// Путь бинарного кэша.
static const char* const gTechCachePath = ".\\vehicle.tech"; // 0x674AE0

static int gTechAddCacheValid = 0;                           // 0x6CE390 - хвост (TechDataAdd) принят

// Дефолт ключа "fuelTimeEndurance".
static const float gTechFuelEnduranceDefault = 1200.0f; // 0x674AE4

// Масштаб ключа "fuelConsumption": значение из файла делится на него, а дефолт
// им же домножается.
static const float gTechFuelConsumptionScale = 10.0f; // 0x674AE8

static const int kTechClassCount = 7;

// Ёмкость таблицы: цикл чтения кэша останавливается по ней, а не по счётчику.
static const int kTechDataCapacity = 80;

// Ёмкость таблицы trash-box (в кэше пишутся/читаются все 35 записей разом).
static const int kTechDataAddCapacity = 0x23;

static TechData sTechData[kTechDataCapacity];
TechData* const gTechData = sTechData;          // 0x697888
static TechDataAdd sTechDataAdd[kTechDataAddCapacity];
TechDataAdd* const gTechDataAdd = sTechDataAdd; // 0x6C6B88

// INI-слой загрузчика .tch: значение ключа разбирается на слова, разделённые
// пробельными символами.

namespace {

// Курсор по буферу значения.
struct IniWordStream {
    const char* mCur;
};

// Возврат 0 - слово не извлечено (поток исчерпан); буфер out при этом не
// трогается (вызыватель его в этом случае не читает).
int ReadWord(IniWordStream& stream, char* out) {
    const char* p = stream.mCur;
    while (*p && isspace(static_cast<uint8>(*p))) {
        ++p;
    }
    if (!*p) {
        stream.mCur = p;
        return 0;
    }
    while (*p && !isspace(static_cast<uint8>(*p))) {
        *out++ = *p++;
    }
    *out        = '\0';
    stream.mCur = p;
    return 1;
}

} // namespace

void TechErrLog(const char* message) {
    if (gErrorSinkTech) {
        gErrorSinkTech(message);
        return;
    }
    puts(message);
    FILE* const f = FilePath::OpenFile("err.log", "at");
    if (f) {
        fputs(message, f);
        fclose(f);
    }
    exit(0);
}

int IniReadFloatArray(const char* section, const char* key, const float* defaults, float* dest, const char* fileName, int count) {
    // Размеры буферов: Dest[104] при nSize=100, Str[100].
    char value[104];
    char word[100];

    IniReadString(section, key, "off", value, 100u, fileName);
    // У int-варианта второй проверки нет.
    const int isSet = strcmp(value, "off") != 0 && value[0] != '\0';

    IniWordStream stream = {value};
    for (int i = 0; i < count; ++i) {
        dest[i] = defaults[i];
        if (!isSet) {
            continue;
        }
        if (!ReadWord(stream, word)) {
            continue;
        }
        // Слово, начинающееся с '#', пропускается (элемент остаётся дефолтным).
        if (word[0] == '#') {
            continue;
        }
        char* endPtr = 0;
        dest[i]      = static_cast<float>(strtod(word, &endPtr));
        if (*endPtr) {
            // Отдельный буфер: в value поток ещё дочитывает остаток значения
            char message[512];
            snprintf(message, sizeof(message), "%s-[%s]-%s:\n Non float word \"%s\".", fileName, section, key, word);
            TechErrLog(message);
        }
    }
    return isSet;
}

int IniReadIntArray(const char* section, const char* key, const int* defaults, int* dest, const char* fileName, int count) {
    char value[104];
    char word[100];

    IniReadString(section, key, "off", value, 100u, fileName);
    // Пустое значение ключа здесь не приравнивается к "off": вернётся 1, и
    // разбор пойдёт по пустой строке.
    const int isSet = strcmp(value, "off") != 0;

    IniWordStream stream = {value};
    for (int i = 0; i < count; ++i) {
        dest[i] = defaults[i];
        if (!isSet) {
            continue;
        }
        if (!ReadWord(stream, word)) {
            continue;
        }
        if (word[0] == '#') {
            continue;
        }
        char* endPtr = 0;
        dest[i]      = strtol(word, &endPtr, 0);
        if (*endPtr) {
            char message[512];
            snprintf(message, sizeof(message), "%s-[%s]-%s:\n Non long word \"%s\".", fileName, section, key, word);
            TechErrLog(message);
        }
    }
    return isSet;
}

int IniGetFloatArray(const char* section, const char* key, uint32 defaultBits, float* dest, const char* fileName, int count) {
    // Буфер на 1000 элементов, count не проверяется: count > 1000 переполняет стек.
    float defaults[1000];
    const float defaultValue = FloatFromBits(static_cast<int32>(defaultBits));
    for (int i = 0; i < count; ++i) {
        defaults[i] = defaultValue;
    }
    return IniReadFloatArray(section, key, defaults, dest, fileName, count);
}

// Плоскость {nx, ny, nz, d}; без ключа все компоненты 1
static int IniGetPlane(const char* section, const char* key, Plane& plane, const char* fileName) {
    float values[4];
    const int found = IniGetFloatArray(section, key, 0x3F800000u, values, fileName, 4);
    plane.normal    = {values[0], values[1], values[2]};
    plane.dist      = values[3];
    return found;
}

int IniGetIntArray(const char* section, const char* key, int defaultValue, int* dest, const char* fileName, int count) {
    int defaults[1000];
    for (int i = 0; i < count; ++i) {
        defaults[i] = defaultValue;
    }
    return IniReadIntArray(section, key, defaults, dest, fileName, count);
}

int IniGetFloatArrayWithDefaults(const char* section, const char* key, const float* defaults, float* dest, const char* fileName, int count) {
    // Дефолты копируются во временный буфер: защита от dest == defaults у
    // вызывателя.
    float localDefaults[1000];
    if (count > 0) {
        memcpy(localDefaults, defaults, sizeof(float) * count);
    }
    return IniReadFloatArray(section, key, localDefaults, dest, fileName, count);
}

int IniGetVector(const char* section, const char* key, const Vector3* defaultValue, Vector3* dest, const char* fileName) {
    return IniReadFloatArray(section, key, &defaultValue->x, &dest->x, fileName, 3);
}

// Перф-калькулятор: передача/обороты/газ под нагрузку + расход топлива.
// Округления во float - строго в отмеченных точках; 0.001f - именно float.

double TopSpeedUnderLoad(int techId, float mass, int32* gearIo, float* outRpm, float* outThrottle) {
    const TechData& td = gTechData[techId];

    const int32 gearIn = *gearIo;
    // Входная передача проверяется только на пригодность; сам перебор ниже
    // стартует с mGearsCount и о gearIn не знает.
    // Сравнения диапазона знаковые; нулевые проверки пропускают NaN в техданных.
    if (gearIn < 0 || gearIn >= 15 || (&td.mReverseTransCoeff)[gearIn] == 0.0f || td.mRearAxleCoeff == 0.0f) {
        *outRpm      = 0.0f;
        *outThrottle = 0.0f;
        // *gearIo здесь не обнуляется - в отличие от выхода "передача не
        // найдена" ниже.
        return 0.0;
    }

    const float rpm = td.mTachWithMaxPower; // по всему перебору неизменны
    // mGearsCount читается один раз: последующая запись в *gearIo, который
    // у реального вызывателя и есть &mGearsCount, перебор уже не задевает.
    for (int32 gear = td.mGearsCount; gear > 2; --gear) {
        const float trans = (&td.mReverseTransCoeff)[gear];
        // Одна цепочка в double до единственного округления во float.
        const float speed = static_cast<float>(
            static_cast<double>(td.mWheelRadius) * 6.2831852 / std::fabs(static_cast<double>(trans) * td.mRearAxleCoeff) * rpm);
        const float resist = static_cast<float>(ResistanceForce(techId, speed, mass));
        // EngineDragEval(rpm, mEngineDragCoeff, 0, 0) = -(rpm * mEngineDragCoeff): множитель
        // sqrt(a4) обнуляет второе слагаемое, но порядок аргументов дословный.
        const float drag = static_cast<float>(EngineDragEval(rpm, td.mEngineDragCoeff, 0.0f, 0.0f));

        float throttle = 0.0f;
        for (;;) {
            const float torque =
                static_cast<float>(ClampedLerp(techId, td.mMaxRotMomentum, drag, throttle));
            // Успех при resist < |force| или NaN.
            if (!(static_cast<double>(resist) >= std::fabs(TechDriveForce(techId, torque, gear)))) {
                *gearIo      = gear;
                *outRpm      = rpm;
                *outThrottle = throttle;
                return speed;
            }
            const double next = static_cast<double>(throttle) + 0.05;
            throttle          = static_cast<float>(next);
            if (!(next < 1.0)) {
                break;
            }
        }
    }

    *outThrottle = 0.0f;
    *gearIo      = 0;
    *outRpm      = 0.0f;
    return 0.0;
}

double FuelConsumptionAtTopSpeed(int techId, float mass, int32* gearIo, float* outRpm, float* outTopSpeed, float* outRange) {
    const TechData& td = gTechData[techId];

    const double topSpeed = BestGearTopSpeed(techId, mass, gearIo, outRpm);
    *outTopSpeed          = static_cast<float>(topSpeed);
    // Работаем только при topSpeed > 0 (NaN - нет).
    if (!(topSpeed > 0.0)) {
        return 0.0;
    }
    // Знаменатель - запас хода на полном баке: скорость * fuelTimeEndurance * 0.001,
    // делённая на долю оборотов rpm/tach. Порядок делений важен.
    const double consumption =
        td.mFuelTank / (topSpeed * td.mFuelTimeEndurance * 0.001f / (static_cast<double>(*outRpm) / td.mTachWithMaxPower));
    --*gearIo;
    *outRange = static_cast<float>(td.mFuelTank / consumption);
    return consumption;
}

double FuelConsumptionUnderLoad(int techId, float mass, int32* gearIo, float* outRpm, float* outTopSpeed, float* outRange, float* throttleIo) {
    const TechData& td = gTechData[techId];

    // throttleIo - тот же буфер, из которого множитель читается строкой ниже.
    const double topSpeed = TopSpeedUnderLoad(techId, mass, gearIo, outRpm, throttleIo);
    *outTopSpeed          = static_cast<float>(topSpeed);
    if (!(topSpeed > 0.0)) {
        return 0.0;
    }
    // Числитель домножен на газ: *throttleIo * mFuelTank.
    const double consumption =
        static_cast<double>(*throttleIo) * td.mFuelTank / (topSpeed * td.mFuelTimeEndurance * 0.001f / (static_cast<double>(*outRpm) / td.mTachWithMaxPower));
    *outRange = static_cast<float>(td.mFuelTank / consumption);
    --*gearIo; // декремент после записи *outRange
    return consumption;
}

// Статические конструкторы таблиц: матрицы таблиц на старте нулевые.
static const Matrix kTechStartMatrix {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

void ConstructTechDataTable() {
    for (int i = 0; i < kTechDataCapacity; ++i) {
        TechData& tech = gTechData[i];

        tech.mMatrix    = kTechStartMatrix;
        tech.mMatrixInv = kTechStartMatrix;

        tech.mCargoBottomCenter = Vector3();
        tech.mObserverOffset    = Vector3();
        tech.mInertia           = Vector3();
        for (int j = 0; j < 8; ++j) {
            tech.mRs[j]                 = Vector3();
            tech.mAuxWheelRs[j]         = Vector3();
            tech.mUnusedWheelVectors[j] = Vector3();
        }
        tech.mCollisionCenter = Vector3();
        for (int j = 0; j < 20; ++j) {
            tech.mCornerMark[j] = Vector3();
            tech.mAddColPnts[j] = Vector3();
        }
        tech.mBodyHalfWidth  = 0.0f;
        tech.mBodyHalfLength = 0.0f;
        tech.mBodyExtentZ    = 0.0f;
        tech.mBoundMax       = Vector3();
        tech.mBoundMin       = Vector3();
        for (int j = 0; j < 4; ++j) {
            tech.mCornerMarkW[j] = Vector3();
        }
        // dist остаётся нетронутым
        for (int j = 0; j < 20; ++j) {
            tech.mCollisionPlane[j].normal = Vector3();
        }
        for (int j = 0; j < 5; ++j) {
            tech.mTvCameraPos[j] = Vector3();
        }
        tech.mTvCameraRightCorner = Vector3();
        tech.mSmokePos            = Vector3();
        tech.mSmokeDir            = Vector3();
        tech.mSmokePos2           = Vector3();
        tech.mSmokeDir2           = Vector3();
        tech.mFlamePlace          = Vector3();
        for (int j = 0; j < 6; ++j) {
            tech.mHeadlight[j] = Vector3();
        }
        tech.mLowSaddle = Vector3();
        tech.mTopSaddle = Vector3();
        tech.mTowHook   = Vector3();
        tech.mCoupler   = Vector3();
        tech.mFaraDir0  = Vector3();
        tech.mFaraDir1  = Vector3();
    }
}

void ConstructTechDataAddTable() {
    for (int i = 0; i < kTechDataAddCapacity; ++i) {
        TechDataAdd& box = gTechDataAdd[i];

        box.mMatrix    = kTechStartMatrix;
        box.mMatrixInv = kTechStartMatrix;

        box.mInertia         = Vector3();
        box.mCollisionCenter = Vector3();
        for (int j = 0; j < 20; ++j) {
            box.mCornerMark[j] = Vector3();
        }
        box.mBodySize = Vector3();
        box.mBoundMax = Vector3();
        box.mBoundMin = Vector3();
        for (int j = 0; j < 4; ++j) {
            box.mShadowQuad[j] = Vector3();
        }
        for (int j = 0; j < 20; ++j) {
            box.mCollisionPlane[j].normal = Vector3();
        }
    }
}

void TechDataCopySectionNames() {
    char section[32];
    char sectionTech[32];

    // Тело ничего не меняет: обе строки уезжают в стековые буферы и там остаются.
    // Второй strcpy берёт имя файла следующей записи: на последней итерации -
    // чтение за концом занятой части таблицы.
    for (int i = 0; i < gTechDataCount; ++i) {
        strcpy(section, gTechData[i].mSection);
        strcpy(sectionTech, gTechData[i + 1].mTechFile);
    }
}

// Бинарный кэш ".\vehicle.tech". mtime в файле 32-битные.

// mtime файла в 32 битах, как в кэше; при отказе ноль
static bool StatModifyTime32(const char* path, int32* modifyTime) {
    int64 time    = 0;
    const bool ok = FilePath::GetFileInfo(path, nullptr, &time);
    *modifyTime   = ok ? static_cast<int32>(time) : 0;
    return ok;
}

// Разность a - b в секундах по правилам _difftime32: отрицательное время даёт ноль
static double DiffTime32(int32 a, int32 b) {
    if (a < 0 || b < 0) {
        return 0.0;
    }
    return static_cast<double>(a - b);
}

int ReadTechCache() {
    int32 statMtime = 0;
    char sourcePath[200];

    gTechCacheValid = 0;
    FILE* file      = FilePath::OpenFile(gTechCachePath, "rb");
    if (!file) {
        return gTechCacheValid;
    }

    // Ранние выходы ниже не закрывают файл: утечка дескриптора.
    int32 pathLen = 0;
    fread(&pathLen, 4, 1, file);
    if (pathLen >= 200 || pathLen < 0) {
        return gTechCacheValid;
    }
    fread(sourcePath, 1, pathLen, file);
    sourcePath[pathLen] = '\0';

    // mtime самого кэша (результат _stat не проверяется).
    int32 cacheMtime = 0;
    StatModifyTime32(gTechCachePath, &cacheMtime);

    int32 storedSourceMtime = 0;
    fread(&storedSourceMtime, 4, 1, file);

    // Кэш годен, только если исходный .tch старше кэша более чем на 10 секунд и не
    // новее запомненного mtime. В стоке .tch нет (_stat == -1), проверка
    // пропускается и кэш принимается всегда.
    if (StatModifyTime32(sourcePath, &statMtime)) {
        if (!(DiffTime32(statMtime, cacheMtime) < -10.0) || DiffTime32(statMtime, storedSourceMtime) > 0.0) {
            return gTechCacheValid;
        }
    }

    uint32 stride = 0;
    fread(&stride, 4, 1, file);
    if (stride != sizeof(TechData)) {
        return gTechCacheValid;
    }

    // Число записей из чужого или битого кэша не должно выводить обход за таблицу: такой кэш не годен
    if (fread(&gTechDataCount, 4, 1, file) != 1 || gTechDataCount < 0 || gTechDataCount > kTechDataCapacity) {
        gTechDataCount = 0;
        fclose(file);
        return gTechCacheValid;
    }
    for (int i = 0; i < kTechClassCount; ++i) {
        fread(&gTechClassFirst[i], 4, 1, file);
    }

    // Читается вся таблица (80 записей), а не techDataCount.
    uint32 read = stride;
    int index   = 0;
    while (read == sizeof(TechData)) {
        read = static_cast<uint32>(fread(&gTechData[index], 1, sizeof(TechData), file));
        ++index;
        if (index >= kTechDataCapacity) {
            if (read == sizeof(TechData)) {
                gTechCacheValid = 1;
            }
            break;
        }
    }
    if (!gTechCacheValid) {
        fclose(file);
        return gTechCacheValid;
    }

    // Хвост головы - по mtime на каждую описанную запись. Записи с тем же именем
    // .tch, что и у предыдущей, пропускаются (одна техника = много секций).
    int missingCount      = 0; // .tch, которых нет на диске
    int freshCount        = 0; // .tch, чей mtime совпал с записанным
    int missingForProduct = 0; // ноль, если цикл не исполнялся вовсе
    if (gTechDataCount > 0) {
        for (int i = 0; i < gTechDataCount; ++i) {
            int32 recordMtime = 0;
            fread(&recordMtime, 4, 1, file);

            const char* techFile = gTechData[i].mTechFile;
            if (i > 0 && strcmp(techFile, gTechData[i - 1].mTechFile) == 0) {
                continue;
            }
            if (!StatModifyTime32(techFile, &statMtime)) {
                ++missingCount;
                continue;
            }
            if (!(DiffTime32(statMtime, cacheMtime) < -10.0) || !(DiffTime32(statMtime, recordMtime) == 0.0)) {
                gTechCacheValid = 0;
                break;
            }
            ++freshCount;
        }
        missingForProduct = missingCount;
    }
    // Смесь "часть исходников на месте и свежа, часть пропала" = кэш не годен.
    // В стоке fresh=0 / missing=4 (все четыре .tch отсутствуют) - произведение
    // ноль, кэш принимается.
    if (freshCount * missingForProduct != 0) {
        gTechCacheValid = 0;
    }

    fclose(file);
    return gTechCacheValid;
}

int ReadTechAddCache() {
    gTechAddCacheValid = 0;
    FILE* file         = FilePath::OpenFile(gTechCachePath, "rb");

    int32 pathLen = 0;
    // fread идёт до проверки file на null: не срабатывает лишь потому, что
    // вызыватель зовёт эту функцию только после успешного ReadTechCache.
    fread(&pathLen, 4, 1, file);

    if (gTechCacheValid) {
        if (!file) {
            return gTechAddCacheValid;
        }
        // Хвост лежит за головой: 4 (длина) + pathLen + 4 (mtime) + 4 (страйд) +
        // 4 (счётчик) + 7*4 (границы) + 80*0x970 + 4*techDataCount.
        const int32 tailOffset = pathLen + 4 * gTechDataCount + 4 + 4 + 4 + 4 + 4 * kTechClassCount + kTechDataCapacity * static_cast<int32>(sizeof(TechData));
        if (fseek(file, tailOffset, SEEK_SET) == 0) {
            int32 stride = 0;
            fread(&stride, 4, 1, file);
            if (stride == static_cast<int32>(sizeof(TechDataAdd)) && fread(&gTechDataAddCount, 1, 4, file) == 4u) {
                int i = 0;
                for (; i < kTechClassCount; ++i) {
                    if (fread(&gTechAddClassFirst[i], 1, 4, file) != 4u) {
                        break;
                    }
                }
                if (i == kTechClassCount && fread(gTechDataAdd, sizeof(TechDataAdd), kTechDataAddCapacity, file) == static_cast<uint32>(kTechDataAddCapacity) && !feof(file)) {
                    gTechAddCacheValid = 1;
                }
            }
        }
    }

    if (file) {
        fclose(file);
    }
    return gTechAddCacheValid;
}

// Скалярные INI-читалки общего слоя. Общий каркас: буфер 0x60 байт, дефолт-маркер
// "N"; IniReadString(section, key, "N", buf, 0x60, fileName); пустой буфер или
// первый символ 'N' = дефолт, иначе разбор strtol(radix 0) / atol / atof.
// Возврат всегда 0 - вызыватели его игнорируют. Ошибка IniReadString не
// проверяется.

namespace {

// Общая голова всех трёх: прочитать значение и сказать, надо ли брать дефолт.
// Возврат true = значение разобрано и лежит в buf.
bool IniReadRawValue(const char* section, const char* key, const char* fileName, char* buf, int32 bufSize) {
    IniReadString(section, key, "N", buf, bufSize, fileName);
    if (strlen(buf) == 0) {
        return false;
    }
    return strncmp(buf, "N", 1) != 0;
}

} // namespace

// 0x603C00 - float-скаляр. Дефолт приходит double, в приёмник кладётся как float.
int IniGetFloat(const char* section, const char* key, double defaultValue, float* dest, const char* fileName) {
    char buf[0x60];
    if (IniReadRawValue(section, key, fileName, buf, sizeof(buf))) {
        *dest = static_cast<float>(atof(buf));
    } else {
        *dest = static_cast<float>(defaultValue);
    }
    return 0;
}

// 0x603A40 - int-скаляр через strtol с radix 0 ("0x" и ведущий ноль - hex/oct).
int IniGetInt(const char* section, const char* key, int defaultValue, int* dest, const char* fileName) {
    char buf[0x60];
    if (IniReadRawValue(section, key, fileName, buf, sizeof(buf))) {
        *dest = static_cast<int>(strtol(buf, nullptr, 0));
    } else {
        *dest = defaultValue;
    }
    return 0;
}

// 0x603AC0 - 16-битный скаляр через atol: в приёмник пишется только слово,
// старшая половина dword'а не тронута. Разбор идёт в 32 битах и усекается без
// проверки переполнения.
int IniGetInt16(const char* section, const char* key, int16 defaultValue, int16* dest, const char* fileName) {
    char buf[0x60];
    if (IniReadRawValue(section, key, fileName, buf, sizeof(buf))) {
        *dest = static_cast<int16>(atol(buf));
    } else {
        *dest = defaultValue;
    }
    return 0;
}

// ReadTch - главный INI-парсер .tch: открытие файла и проверка секции [WHAT],
// перечисление классов техники по ключам "%dveh" / "%dtch" -> имена секций и
// .tch-файлов в записи, единый цикл разбора записей, запись головы бинарного
// кэша vehicle.tech. Клампы не симметричны: NaN попадает в ветку "меньше",
// "больше" - только упорядоченное; округления во float - строго в отмеченных
// точках, промежуточные цепочки в double.

namespace {

// Трансформация точки полной матрицей: порядок сложений тот же, что у
// Matrix::TransformPoint (up*z + front*y + right*x + pos), но вся цепочка в
// double, во float округляется только результат.
Vector3 TransformPointWide(const Matrix& m, const Vector3& v) {
    Vector3 out;
    out.x = static_cast<float>(static_cast<double>(v.z) * m.up.x + static_cast<double>(v.y) * m.front.x + static_cast<double>(v.x) * m.right.x + m.pos.x);
    out.y = static_cast<float>(static_cast<double>(v.z) * m.up.y + static_cast<double>(v.y) * m.front.y + static_cast<double>(v.x) * m.right.y + m.pos.y);
    out.z = static_cast<float>(static_cast<double>(v.z) * m.up.z + static_cast<double>(v.y) * m.front.z + static_cast<double>(v.x) * m.right.z + m.pos.z);
    return out;
}

} // namespace

int ReadTch(char* tchFile, int flag) {
    // Второй аргумент телом не читается.
    (void)flag;

    char section[32];    // копия mSectionTech разбираемой записи
    char fileName[32];   // копия mTechFile разбираемой записи
    char appName[20];    // имя секции класса ("CARS", "LORRIES", ...)
    char buffer[200];    // универсальный буфер значений и сообщений
    char message[200];   // буфер фатальных сообщений
    char keyName[32];    // "%dveh"
    char tchKeyName[32]; // "%dtch"
    float defaults[7];   // буфер дефолтов приборки/окон/углов
    int32 statMtime = 0;

    // открытие файла
    FILE* probe = FilePath::OpenFile(tchFile, "rt");
    if (!probe) {
        sprintf(buffer, "obsolete \"%s\" and \n\"%s\" not found", gTechCachePath, tchFile);
        TechErrLog(buffer);
    }
    // fclose стоит на общем пути и при отсутствии файла получил бы NULL;
    // недостижимо, пока TechErrLog не возвращается.
    fclose(probe);

    IniReadString("WHAT", "what", "not the tech", buffer, 0x46u, tchFile);
    if (strcmp(buffer, "not the tech") != 0) {
        // Сообщение форматируется, но TechErrLog не вызывается: проверка секции
        // [WHAT] мертва.
        sprintf(buffer, "The file \"%s\" is not the tech file", tchFile);
    }

    // перечисление классов техники
    gTechDataCount = 0;
    strcpy(appName, "CARS");

    int32 recordCount = 0; // сколько записей уже описано
    int32 classIndex  = 0; // kTechClassCars .. kTechClassHelicopters
    int32 vehIndex    = 1; // номер машины внутри класса, с 1
    TechData* record  = gTechData;

    do {
        sprintf(keyName, "%dveh", vehIndex);
        IniReadString(appName, keyName, "ThereIsNoMoreAnything", buffer, 0x1Eu, tchFile);
        if (strcmp(buffer, "ThereIsNoMoreAnything") == 0) {
            // Класс кончился: запоминаем его границу и переходим к следующему.
            vehIndex = 0;
            ++classIndex;
            if (classIndex == kTechClassLorries) {
                gTechClassFirst[1] = recordCount;
                strcpy(appName, "LORRIES");
            } else if (classIndex == kTechClassTractors) {
                gTechClassFirst[2] = recordCount;
                strcpy(appName, "TRACTORS");
            } else if (classIndex == kTechClassSemiTrailers) {
                gTechClassFirst[3] = recordCount;
                strcpy(appName, "SEMI-TRAILERS");
            } else if (classIndex == kTechClassTrailers) {
                gTechClassFirst[4] = recordCount;
                strcpy(appName, "TRAILERS");
            } else if (classIndex == kTechClassHelicopters) {
                gTechClassFirst[5] = recordCount;
                strcpy(appName, "HELICOPTERS");
            } else {
                // Классы кончились - выход из перечисления целиком.
                break;
            }
            // gTechClassFirst[0] (CARS) не пишется никогда - остаётся нулём.
        } else {
            if (record >= gTechData + kTechDataCapacity) {
                sprintf(message, "%s\nMaximum is %d but the fact is %d", "There was exceded the total number of vehicles in the tch-files", 80, recordCount + 1);
                TechErrLog(message);
            }
            // Сравнение беззнаковое: класс вне 0..5 не пишется (в этой ветке он
            // всегда 0..5).
            if (static_cast<uint32>(classIndex) <= static_cast<uint32>(kTechClassHelicopters)) {
                record->mTechClass = classIndex;
            }
            strcpy(record->mSection, buffer);
            strcpy(record->mSectionTech, buffer);
            sprintf(tchKeyName, "%dtch", vehIndex);
            // Дефолт значения "%dtch" - сам путь мастер-файла.
            IniReadString(appName, tchKeyName, tchFile, buffer, 0x1Eu, tchFile);
            snprintf(record->mTechFile, sizeof(record->mTechFile), ".\\%s", buffer);
            ++record;
            ++recordCount;
        }
        ++vehIndex;
        // Условие `<=`: при потолке 80 делается лишняя 81-я проверка, которая
        // уходит в фатальный TechErrLog выше.
    } while (record <= gTechData + kTechDataCapacity);

    gTechDataCount     = recordCount;
    gTechClassFirst[6] = recordCount; // копия счётчика, седьмой элемент таблицы

    // разбор записей
    if (recordCount > 0) {
        int32 index = 0;
        do {
            TechData& td = gTechData[index];

            strcpy(section, td.mSectionTech);
            strcpy(fileName, td.mTechFile);

            // двигатель, КПП, топливо
            IniGetFloat(section, "mass", 1000.0, &td.mMass, fileName);
            IniGetFloat(section, "maxrotmomentum", 500.0, &td.mMaxRotMomentum, fileName);
            IniGetFloat(section, "breakpower", 6000.0, &td.mBrakePower, fileName);
            IniGetFloat(section, "rwheel", 0.3, &td.mWheelRadius, fileName);
            IniGetFloat(section, "rwheel1", 0.3, &td.mWheelRadius1, fileName);
            IniGetFloat(section, "front_wheel_thickness", 0.2, &td.mFrontWheelThickness, fileName);
            IniGetFloat(section, "rear_wheel_thickness", 0.4, &td.mRearWheelThickness, fileName);
            IniGetFloat(section, "air_press_coeff", 0.3, &td.mAirPressCoeff, fileName);
            IniGetFloat(section, "air_resist_coeff", 0.3, &td.mAirResistCoeff, fileName);
            IniGetFloat(section, "air_side_resist_coeff", 0.8, &td.mAirSideResistCoeff, fileName);
            IniGetFloat(section, "tach_with_max_power", 1200.0, &td.mTachWithMaxPower, fileName);
            // Обороты хранятся в об/с (1/60).
            td.mTachWithMaxPower =
                static_cast<float>(static_cast<double>(td.mTachWithMaxPower) * 0.016666668f);
            IniGetFloat(section, "rear_axle_coeff", 5.0, &td.mRearAxleCoeff, fileName);
            IniGetFloat(section, "reverse_trans_coeff", -4.0, &td.mReverseTransCoeff, fileName);

            // Передаточные - непрерывный массив 15 float: [0] - реверс,
            // [1] - нейтраль, [2..14] - ключи gear_trans_coeff1..13.
            float* const gearTrans = &td.mReverseTransCoeff;
            td.mGearTransCoeff[0]  = 0.0f;
            td.mGearsCount         = 1;
            for (int32 gear = 2; gear < 15; ++gear) {
                sprintf(buffer, "gear_trans_coeff%d", gear - 1);
                IniGetFloat(section, buffer, -100.0, &gearTrans[gear], fileName);
                // NaN тоже считается "ключа нет".
                if (!(gearTrans[gear] >= -99.0f)) {
                    // 5/7 - продолжение прогрессии от предыдущей.
                    gearTrans[gear] =
                        static_cast<float>(static_cast<double>(gearTrans[gear - 1]) * 0.7142857142857143);
                    // Счётчик пишется только пока он равен 1: при всех 13
                    // заданных ключах он так единицей и остаётся.
                    if (td.mGearsCount == 1) {
                        td.mGearsCount = (gear <= 11) ? gear : 11;
                    }
                }
            }

            // Первое чтение "tank" мёртвое - ниже его перезаписывает второе,
            // с вычисленным дефолтом.
            IniGetFloat(section, "tank", static_cast<double>(td.mMaxRotMomentum) * 0.33333334f, &td.mFuelTank, fileName);
            // "fuelTimeEndurance" тоже мёртвое - его перезаписывает формула.
            IniGetFloat(section, "fuelTimeEndurance", gTechFuelEnduranceDefault, &td.mFuelTimeEndurance, fileName);

            // Знаменатель - удвоенные обороты макс. мощности.
            td.mEngineDragCoeff = static_cast<float>(
                static_cast<double>(td.mMaxRotMomentum) * 0.2 / (static_cast<double>(td.mTachWithMaxPower) + td.mTachWithMaxPower));

            td.mLoadedTopSpeed = static_cast<float>(TopSpeedUnderLoad(
                index, td.mMass, &td.mGearsCount, &td.mLoadedTopSpeedRpm, &td.mLoadedTopSpeedThrottle));

            td.mKilometrage = 50.0f; // ставится до чтения, дефолт читалки тот же
            IniGetFloat(section, "kilometrage", 50.0, &td.mKilometrage, fileName);

            // 0.001f - именно float. В приёмник уходит округлённое значение, а
            // цепочка продолжается неокруглённой.
            const double massScaled = static_cast<double>(td.mMass) * 0.001f;
            td.mFuelConsumption     = static_cast<float>(massScaled);
            IniGetFloat(section, "fuelConsumption", static_cast<double>(gTechFuelConsumptionScale) * massScaled, &td.mFuelConsumption, fileName);

            const double consumption =
                static_cast<double>(td.mFuelConsumption) / gTechFuelConsumptionScale;
            td.mFuelConsumption        = static_cast<float>(consumption);
            const double tankFromRange = consumption * td.mKilometrage;
            td.mFuelTank               = static_cast<float>(tankFromRange);
            // Второе чтение "tank" - единственный выживший файловый параметр
            // топливного блока.
            IniGetFloat(section, "tank", tankFromRange, &td.mFuelTank, fileName);

            td.mFuelTimeEndurance = static_cast<float>(
                static_cast<double>(td.mLoadedTopSpeedThrottle) * td.mFuelTank / (static_cast<double>(td.mFuelConsumption) * td.mLoadedTopSpeed * 0.001f / (static_cast<double>(td.mLoadedTopSpeedRpm) / td.mTachWithMaxPower)));

            td.mTopSpeedFuelConsumption = static_cast<float>(FuelConsumptionAtTopSpeed(
                index, td.mMass, &td.mTopSpeedGear, &td.mTopSpeedRpm, &td.mTopSpeed, &td.mTopSpeedRange));
            // mLoadedTopSpeedGear здесь не инициализирован и уходит как gearIo:
            // результат зависит от того, что осталось в записи от кэша.
            td.mFuelConsumption = static_cast<float>(FuelConsumptionUnderLoad(
                index, td.mMass, &td.mLoadedTopSpeedGear, &td.mLoadedTopSpeedRpm, &td.mLoadedTopSpeed, &td.mKilometrage, &td.mLoadedTopSpeedThrottle));

            td.mTopSpeedTankTime = static_cast<float>(
                static_cast<double>(td.mTopSpeedRange) * 1000.0f / td.mTopSpeed);
            td.mLoadedTankTime = static_cast<float>(
                static_cast<double>(td.mKilometrage) * 1000.0f / td.mLoadedTopSpeed);

            // камера наблюдателя, тензор, подвеска, ЦМ
            Vector3 vec;
            vec.x = static_cast<float>(static_cast<double>(gWorldUp.x) * 0.5f);
            vec.y = static_cast<float>(static_cast<double>(gWorldUp.y) * 0.5f);
            vec.z = static_cast<float>(static_cast<double>(gWorldUp.z) * 0.5f);
            IniGetVector(section, "OV", &vec, &td.mObserverOffset, fileName);

            IniGetFloat(section, "tangViewer", -0.125, &td.mViewerTangent, fileName);
            td.mViewerTangent = static_cast<float>(
                static_cast<double>(td.mViewerTangent) * 0.017453292222222222);

            vec.x = 500.0f;
            vec.y = 200.0f;
            vec.z = 500.0f;
            IniGetVector(section, "I", &vec, &td.mInertia, fileName);

            td.mRsAllSet  = 1;
            vec.x         = -0.6f;
            vec.y         = 1.0f;
            vec.z         = -0.2f;
            int32 rsCount = IniGetVector(section, "rs0", &vec, &td.mRs[0], fileName);
            td.mRsAllSet  = (td.mRsAllSet && rsCount) ? 1 : 0;

            vec.x       = 0.6f;
            vec.y       = 1.0f;
            vec.z       = -0.2f;
            int32 rsSet = IniGetVector(section, "rs1", &vec, &td.mRs[1], fileName);
            rsCount += rsSet;
            td.mRsAllSet = (td.mRsAllSet && rsSet) ? 1 : 0;

            vec.x = -0.6f;
            vec.y = -1.0f;
            vec.z = -0.2f;
            rsSet = IniGetVector(section, "rs2", &vec, &td.mRs[2], fileName);
            rsCount += rsSet;
            td.mRsAllSet = (td.mRsAllSet && rsSet) ? 1 : 0;

            vec.x = 0.6f;
            vec.y = -1.0f;
            vec.z = -0.2f;
            rsSet = IniGetVector(section, "rs3", &vec, &td.mRs[3], fileName);
            rsCount += rsSet;
            td.mRsAllSet = (td.mRsAllSet && rsSet) ? 1 : 0;

            if (rsCount != 0 && !td.mRsAllSet) {
                sprintf(buffer, "%s-[%s]:\n Number of rs is less than 4.(%d)", fileName, section, rsCount);
                TechErrLog(buffer);
            }

            IniGetFloatArray(section, "suspension", 0x3E99999Au, td.mSuspension, fileName, 8);
            memset(td.mSuspensionOffset, 0, 0x20u);
            IniGetFloatArray(section, "ks", 0x46435000u, td.mKs, fileName, 8);
            IniGetFloatArray(section, "cs", 0x3F800000u, td.mCs, fileName, 8);

            IniGetFloat(section, "rubber_collision_coeff", 0.5, &td.mRubberCollisionCoeff, fileName);
            // NaN уходит в первую ветку, то есть заменяется дефолтом.
            if (!(td.mRubberCollisionCoeff >= 0.0f) || td.mRubberCollisionCoeff > 1.0f) {
                td.mRubberCollisionCoeff = 0.2f;
            }
            IniGetFloat(section, "slide_collision_coeff", 0.5, &td.mSlideCollisionCoeff, fileName);
            if (!(td.mSlideCollisionCoeff >= 0.0f) || td.mSlideCollisionCoeff > 1.0f) {
                td.mSlideCollisionCoeff = 0.5f;
            }

            IniGetIntArray(section, "driving_wheels", 1, td.mDrivingWheels, fileName, 8);
            IniGetIntArray(section, "touching_road_wheels", 1, td.mTouchingRoadWheels, fileName, 8);

            // Дефолт "steering_wheels" собирается вручную (1 1 0 0 0 0 0 0) и
            // уходит в IniReadIntArray напрямую, минуя обёртку.
            int steeringDefaults[8];
            steeringDefaults[0] = 1;
            steeringDefaults[1] = 1;
            memset(&steeringDefaults[2], 0, 0x18u);
            IniReadIntArray(section, "steering_wheels", steeringDefaults, td.mSteeringWheels, fileName, 8);

            td.mMatrix = gIdentityMatrix;
            td.mCenterMassSet =
                IniGetVector(section, "CenterMassInB3D", &gZeroVector, &td.mMatrix.pos, fileName);
            td.mMatrixInv = td.mMatrix.GetInverse();
            if (!td.mCenterMassSet) {
                sprintf(buffer, "%s-[%s]:\n CenterMassInB3D must be defined.", fileName, section);
                TechErrLog(buffer);
            }

            IniGetVector(section, "CollisionCenter", &gZeroVector, &td.mCollisionCenter, fileName);
            IniGetFloat(section, "CollisionRadius", 1.0, &td.mCollisionRadius, fileName);
            IniGetInt(section, "horse_power", 150, &td.mHorsePower, fileName);
            IniGetInt(section, "price", 10000, &td.mPrice, fileName);
            // Читалка пишет только слово - соседний gap7CE остаётся таким,
            // каким его оставил кэш.
            IniGetInt16(section, "glowwing", 1, &td.mGlowwing, fileName);

            // сёдла, фаркоп, сцепка, габаритные точки
            vec.x = 0.0f;
            vec.y = -2.0f;
            vec.z = 0.0f;
            IniGetVector(section, "lowSaddle", &vec, &td.mLowSaddle, fileName);
            // Сёдла опускаются на 0.3 вдоль мировой вертикали. x вычитает
            // неокруглённое произведение, y и z - уже округлённые во float.
            {
                const float shiftY = static_cast<float>(static_cast<double>(gWorldUp.y) * 0.3f);
                const float shiftZ = static_cast<float>(static_cast<double>(gWorldUp.z) * 0.3f);
                const float nx     = static_cast<float>(static_cast<double>(td.mLowSaddle.x) - static_cast<double>(gWorldUp.x) * 0.3f);
                const float ny     = static_cast<float>(static_cast<double>(td.mLowSaddle.y) - shiftY);
                const float nz     = static_cast<float>(static_cast<double>(td.mLowSaddle.z) - shiftZ);
                td.mLowSaddle.x    = nx;
                td.mLowSaddle.y    = ny;
                td.mLowSaddle.z    = nz;
            }

            vec.x = 0.0f;
            vec.y = 2.0f;
            vec.z = -1.0f;
            IniGetVector(section, "topSaddle", &vec, &td.mTopSaddle, fileName);
            {
                const float shiftY = static_cast<float>(static_cast<double>(gWorldUp.y) * 0.3f);
                const float shiftZ = static_cast<float>(static_cast<double>(gWorldUp.z) * 0.3f);
                const float nx     = static_cast<float>(static_cast<double>(td.mTopSaddle.x) - static_cast<double>(gWorldUp.x) * 0.3f);
                const float ny     = static_cast<float>(static_cast<double>(td.mTopSaddle.y) - shiftY);
                const float nz     = static_cast<float>(static_cast<double>(td.mTopSaddle.z) - shiftZ);
                td.mTopSaddle.x    = nx;
                td.mTopSaddle.y    = ny;
                td.mTopSaddle.z    = nz;
            }

            IniGetFloat(section, "shiftSaddle", 0.0, &td.mShiftSaddle, fileName);

            vec.x = 0.0f;
            vec.y = -3.0f;
            vec.z = 0.0f;
            IniGetVector(section, "TowHook", &vec, &td.mTowHook, fileName);

            vec.x = 0.0f;
            vec.y = 2.0f;
            vec.z = 0.0f;
            IniGetVector(section, "Coupler", &vec, &td.mCoupler, fileName);

            IniGetFloat(section, "CouplerLength", 2.0, &td.mCouplerLength, fileName);

            // Три перечисления подряд; каждое обрывается на первом отсутствующем
            // ключе, а слот [count] при этом уже затёрт дефолтом (нулём).
            td.mCornerMarkWCount = 0;
            for (int32 i = 0; i < 4; ++i) {
                sprintf(buffer, "Corner_Mark_W%d", i + 1);
                if (!IniGetVector(section, buffer, &gZeroVector, &td.mCornerMarkW[i], fileName)) {
                    break;
                }
                ++td.mCornerMarkWCount;
            }
            td.mCornerMarkCount = 0;
            for (int32 i = 0; i < 20; ++i) {
                sprintf(buffer, "Corner_Mark_%d", i + 1);
                if (!IniGetVector(section, buffer, &gZeroVector, &td.mCornerMark[i], fileName)) {
                    break;
                }
                ++td.mCornerMarkCount;
            }
            td.mAddColPntsCount = 0;
            for (int32 i = 0; i < 20; ++i) {
                sprintf(buffer, "AddColPnts%d", i); // здесь нумерация с нуля
                if (!IniGetVector(section, buffer, &gZeroVector, &td.mAddColPnts[i], fileName)) {
                    break;
                }
                ++td.mAddColPntsCount;
            }

            // AABB по габаритным точкам и коллизия
            float minX        = 10000.0f;
            float maxX        = -10000.0f;
            float minY        = 10000.0f;
            float maxY        = -10000.0f;
            float minZ        = 10000.0f;
            float maxZ        = -10000.0f;
            td.mMaxCornerDist = 0.0f;
            if (td.mCornerMarkCount > 0) {
                int32 i = 0;
                do {
                    const Vector3& corner = td.mCornerMark[i];
                    // Нижние границы - NaN обновляет, верхние - NaN не обновляет.
                    if (!(corner.x >= minX)) {
                        minX = corner.x;
                    }
                    if (corner.x > maxX) {
                        maxX = corner.x;
                    }
                    if (!(corner.y >= minY)) {
                        minY = corner.y;
                    }
                    if (corner.y > maxY) {
                        maxY = corner.y;
                    }
                    if (!(corner.z >= minZ)) {
                        minZ = corner.z;
                    }
                    if (corner.z > maxZ) {
                        maxZ = corner.z;
                    }

                    Vector3 delta;
                    delta.x           = static_cast<float>(static_cast<double>(corner.x) - td.mCollisionCenter.x);
                    delta.y           = static_cast<float>(static_cast<double>(corner.y) - td.mCollisionCenter.y);
                    delta.z           = static_cast<float>(static_cast<double>(corner.z) - td.mCollisionCenter.z);
                    const double dist = delta.Length();
                    if (dist > static_cast<double>(td.mMaxCornerDist)) {
                        td.mMaxCornerDist = static_cast<float>(dist);
                    }
                    ++i;
                } while (i < td.mCornerMarkCount);
            }

            // Полный размер AABB (max - min), не полуразмер.
            td.mBodyHalfWidth  = static_cast<float>(static_cast<double>(maxX) - minX);
            td.mBodyHalfLength = static_cast<float>(static_cast<double>(maxY) - minY);
            td.mBodyExtentZ    = static_cast<float>(static_cast<double>(maxZ) - minZ);
            td.mBoundMax.x     = maxX;
            td.mBoundMax.y     = maxY;
            td.mBoundMax.z     = maxZ;
            td.mBoundMin.x     = minX;
            td.mBoundMin.y     = minY;
            td.mBoundMin.z     = minZ;

            // Кузов/груз: у легковых (полуинтервал [CARS, LORRIES)) параметры
            // выводятся из геометрии, у остальных читаются из файла.
            if (index >= gTechClassFirst[0] && index < gTechClassFirst[1]) {
                IniGetFloat(section, "cargo_and_body_pick_load", 400.0, &td.mCargoPickLoad, fileName);
                td.mCargoBottomCenter = td.mMatrix.pos;
                td.mBodyMass          = static_cast<float>(static_cast<double>(td.mMass) * 0.001f);
                IniGetFloat(section, "body_height", static_cast<double>(td.mBodyExtentZ) * 0.33333334f, &td.mBodyHeight, fileName);
                IniGetFloat(section, "body_square", static_cast<double>(td.mBodyHalfLength) * td.mBodyHalfWidth * 0.33333334f, &td.mBodySquare, fileName);
            } else {
                IniGetFloat(section, "cargo_and_body_pick_load", 6000.0, &td.mCargoPickLoad, fileName);
                IniGetVector(section, "center_of_cargo_bottom", &gZeroVector, &td.mCargoBottomCenter, fileName);
                IniGetFloat(section, "body_mass", 1000.0, &td.mBodyMass, fileName);
                IniGetFloat(section, "body_height", 2.0, &td.mBodyHeight, fileName);
                IniGetFloat(section, "body_square", 10.0, &td.mBodySquare, fileName);
            }

            td.mCollisionPlaneCount = 0;
            td.mMinPlaneDist        = td.mMaxCornerDist;
            for (int32 i = 0; i < 20; ++i) {
                sprintf(buffer, "CollisionPlane%d", i);
                Plane& plane = td.mCollisionPlane[i];
                if (!IniGetPlane(section, buffer, plane, fileName)) {
                    break;
                }
                // Опорная точка плоскости = -d * n; x и y округляются во float,
                // z остаётся в double до вычитания центра.
                const double negD = -static_cast<double>(plane.dist);
                const float px    = static_cast<float>(negD * plane.normal.x);
                const float py    = static_cast<float>(negD * plane.normal.y);
                const double pz   = negD * plane.normal.z;
                Vector3 delta;
                delta.x           = static_cast<float>(static_cast<double>(px) - td.mCollisionCenter.x);
                delta.y           = static_cast<float>(static_cast<double>(py) - td.mCollisionCenter.y);
                delta.z           = static_cast<float>(pz - td.mCollisionCenter.z);
                const double dist = delta.Length();
                // Минимум обновляет и NaN.
                if (!(dist >= static_cast<double>(td.mMinPlaneDist))) {
                    td.mMinPlaneDist = static_cast<float>(dist);
                }
                ++td.mCollisionPlaneCount;
            }

            // --- R5: TV-камера, дымы, огонь, фары -----------------------------
            td.mTvCameraPosCount = 0;
            for (int32 i = 0; i < 5; ++i) {
                sprintf(buffer, "tvCameraPosition%d", i + 1);
                if (!IniGetVector(section, buffer, &gZeroVector, &td.mTvCameraPos[i], fileName)) {
                    break;
                }
                ++td.mTvCameraPosCount;
            }
            IniGetVector(section, "tvCameraRightConer", &gZeroVector, &td.mTvCameraRightCorner, fileName);

            vec.x = static_cast<float>(static_cast<double>(gWorldUp.x) * 20.0f);
            vec.y = static_cast<float>(static_cast<double>(gWorldUp.y) * 20.0f);
            vec.z = static_cast<float>(static_cast<double>(gWorldUp.z) * 20.0f);
            IniGetVector(section, "SmokePosition", &vec, &td.mSmokePos, fileName);

            vec.x = -gWorldRight.x;
            vec.y = -gWorldRight.y;
            vec.z = -gWorldRight.z;
            IniGetVector(section, "SmokeDirection", &vec, &td.mSmokeDir, fileName);

            vec.x = static_cast<float>(static_cast<double>(gWorldUp.x) * 20.0f);
            vec.y = static_cast<float>(static_cast<double>(gWorldUp.y) * 20.0f);
            vec.z = static_cast<float>(static_cast<double>(gWorldUp.z) * 20.0f);
            IniGetVector(section, "SmokePosition2", &vec, &td.mSmokePos2, fileName);
            // Дефолт второго направления - первое, ещё не нормированное.
            IniGetVector(section, "SmokeDirection2", &td.mSmokeDir, &td.mSmokeDir2, fileName);
            td.mSmokeDir.Normalize();
            td.mSmokeDir2.Normalize();

            IniGetVector(section, "flame_place", &gZeroVector, &td.mFlamePlace, fileName);

            // Порядок чтения фар не совпадает с порядком полей: BL пишется в
            // слот 4, BRs - в слот 3, хотя читаются BLs, BL, BRs, BR.
            IniGetVector(section, "Fara_FL", &gZeroVector, &td.mHeadlight[0], fileName);
            IniGetVector(section, "Fara_FR", &gZeroVector, &td.mHeadlight[1], fileName);
            IniGetVector(section, "Fara_BLs", &gZeroVector, &td.mHeadlight[2], fileName);
            IniGetVector(section, "Fara_BL", &gZeroVector, &td.mHeadlight[4], fileName);
            IniGetVector(section, "Fara_BRs", &gZeroVector, &td.mHeadlight[3], fileName);
            IniGetVector(section, "Fara_BR", &gZeroVector, &td.mHeadlight[5], fileName);

            // имена узлов
            // Маркер отсутствия ключа длиннее поля префикса - чтение идёт через буфер
            char prefix[0x1D];
            IniReadString(section, "prefix", "ThereIsNoMoreAnything", prefix, sizeof(prefix), fileName);
            if (strcmp(prefix, "ThereIsNoMoreAnything") == 0) {
                // car_node читается, но TechErrLog зовётся безусловно и не
                // возвращается: отсутствие ключа "prefix" фатально даже при
                // заданном "car_node", вопреки тексту сообщения.
                IniReadString(section, "car_node", "ThereIsNoMoreAnything", prefix, sizeof(prefix), fileName);
                sprintf(buffer, "There is no neither car_node nor prefix \"%s\" in  \"%s\"", section, fileName);
                TechErrLog(buffer);
            }
            CopyString(td.mResourcePrefix, prefix);
            strcpy(td.mCarNode, td.mResourcePrefix);
            IniReadString(section, "prefixCab", td.mResourcePrefix, td.mResourcePrefixCab, sizeof(td.mResourcePrefixCab), fileName);
            td.mNumWheelSlots = 0;
            td.mNumWheels     = 0;
            IniReadString(section, "cockpit_space", "ThereIsNoMoreAnything", td.mCockpitSpace, sizeof(td.mCockpitSpace), fileName);

            // приборка, окна кабины, фары, тип прицепа. Все вызовы ниже отдают
            // один и тот же буфер и как дефолты, и как приёмник - ради этого
            // IniGetFloatArrayWithDefaults копирует дефолты к себе.
            defaults[0] = 50.0f;
            defaults[1] = 240.0f;
            IniGetFloatArrayWithDefaults(section, "TachScale", defaults, defaults, fileName, 2);
            td.mTachScaleX = static_cast<float>(static_cast<double>(defaults[0]) * 1.6666666f);
            td.mTachScaleY =
                static_cast<float>(static_cast<double>(defaults[1]) * 0.017453292222222222);

            defaults[0] = 100.0f;
            defaults[1] = 240.0f;
            IniGetFloatArrayWithDefaults(section, "SpeedScale", defaults, defaults, fileName, 2);
            // 1/3.6: предел спидометра хранится в м/с.
            td.mSpeedScaleX =
                static_cast<float>(static_cast<double>(defaults[0]) * 0.2777777777777778);
            td.mSpeedScaleY =
                static_cast<float>(static_cast<double>(defaults[1]) * 0.017453292222222222);

            defaults[0] = 1.0f;
            defaults[1] = 90.0f;
            IniGetFloatArrayWithDefaults(section, "FuelScale", defaults, defaults, fileName, 2);
            // Обратное деление 1.0 / x.
            td.mFuelScale = static_cast<float>(1.0 / static_cast<double>(defaults[0]) * defaults[1] * 0.017453292222222222);

            defaults[0] = 1.75f;
            defaults[1] = 2.0f;
            defaults[2] = 5.0f;
            IniGetFloatArrayWithDefaults(section, "CabRWindow", defaults, &td.mCabRWindow.x, fileName, 3);
            defaults[0] = 1.75f;
            defaults[1] = 0.5f;
            defaults[2] = 5.0f;
            IniGetFloatArrayWithDefaults(section, "CabLWindow", defaults, &td.mCabLWindow.x, fileName, 3);

            defaults[0] = 1.34f;
            defaults[1] = 1.11f;
            defaults[2] = 1.9f;
            defaults[3] = -0.61f;
            IniGetFloatArrayWithDefaults(section, "CabFrontWindow", defaults, defaults, fileName, 4);
            td.mCabFrontWindow[0] = defaults[0];
            td.mCabFrontWindow[1] = defaults[1];
            td.mCabFrontWindow[2] = defaults[2];
            td.mCabFrontWindow[3] = defaults[3];

            defaults[0] = 70.0f;
            defaults[1] = 20.0f;
            defaults[2] = 10.0f;
            defaults[3] = 0.0f;
            defaults[4] = -10.0f;
            defaults[5] = -20.0f;
            defaults[6] = -70.0f;
            // Углы шеи хранятся в градусах - deg2rad к ним не применяется.
            IniGetFloatArrayWithDefaults(section, "Drivers_neck_Angles", defaults, td.mDriversNeckAngles, fileName, 7);

            defaults[0] = 0.0f;
            defaults[1] = 0.0f;
            IniGetFloatArrayWithDefaults(section, "Fara_Dir", defaults, defaults, fileName, 2);
            {
                const float angle0 = static_cast<float>(static_cast<double>(defaults[0]) * 0.017453292222222222);
                const Matrix rot0  = Matrix::RotationZ(angle0);
                const Vector3 dir0 = TransformPointWide(rot0, gWorldFront);

                Vector3 backFront;
                backFront.x = -gWorldFront.x;
                backFront.y = -gWorldFront.y;
                backFront.z = -gWorldFront.z;

                const float angle1 = static_cast<float>(static_cast<double>(defaults[1]) * 0.017453292222222222);
                td.mFaraDir0       = dir0;
                const Matrix rot1  = Matrix::RotationZ(angle1);
                td.mFaraDir1       = TransformPointWide(rot1, backFront);
            }

            defaults[0] = 0.3f;
            defaults[1] = 0.2f;
            defaults[2] = 0.2f;
            IniGetFloatArrayWithDefaults(section, "Fara_Width", defaults, defaults, fileName, 3);
            td.mFaraWidth.x = defaults[0];
            td.mFaraWidth.y = defaults[1];
            td.mFaraWidth.z = defaults[2];

            if (td.mTechClass == kTechClassSemiTrailers || td.mTechClass == kTechClassTrailers) {
                IniReadString(section, "trailer_type", "off", buffer, 0x1Eu, fileName);
                if (CompareNoCase(buffer, "platform") == 0) {
                    td.mTrailerType = kTrailerTypePlatform;
                } else if (CompareNoCase(buffer, "tank") == 0) {
                    td.mTrailerType = kTrailerTypeTank;
                } else {
                    td.mTrailerType = kTrailerTypeDefault;
                }
            } else {
                td.mTrailerType = kTrailerTypeNone;
            }

            ++index;
        } while (index < gTechDataCount);
    }

    // запись головы бинарного кэша
    FILE* cache = FilePath::OpenFile(gTechCachePath, "wb");
    if (!cache) {
        return 0;
    }

    int32 pathLen = static_cast<int32>(strlen(tchFile)) + 1;
    if (pathLen > 199) {
        pathLen = 199;
    }
    fwrite(&pathLen, 4, 1, cache);
    fwrite(tchFile, 1, static_cast<uint32>(pathLen), cache);

    if (!StatModifyTime32(tchFile, &statMtime)) {
        TechErrLog("Coud not been open tech file by stat");
    }
    fwrite(&statMtime, 4, 1, cache);

    int32 stride = static_cast<int32>(sizeof(TechData));
    fwrite(&stride, 4, 1, cache);
    fwrite(&gTechDataCount, 4, 1, cache);
    for (int i = 0; i < kTechClassCount; ++i) {
        fwrite(&gTechClassFirst[i], 4, 1, cache);
    }

    // Пишется вся таблица (80 записей), а не gTechDataCount.
    for (int i = 0; i < kTechDataCapacity; ++i) {
        fwrite(&gTechData[i], 1, sizeof(TechData), cache);
    }

    if (gTechDataCount > 0) {
        int32 i = 0;
        do {
            const char* techFile = gTechData[i].mTechFile;
            if (!StatModifyTime32(techFile, &statMtime)) {
                sprintf(message, "stat( \"%s\", &buf )==-1", techFile);
                TechErrLog(message);
            }
            fwrite(&statMtime, 4, 1, cache);
            ++i;
        } while (i < gTechDataCount);
    }

    return fclose(cache);
}

// LoadTchFileTechData: секции TECH%02d мастер-файла -> gTechDataAdd + дозапись
// хвоста кэша.

namespace {

// Базы номеров секций по категориям; категория > 7 нумеруется от нуля.
const int32 kTrashCategoryBase[8] = {0, 30, 40, 50, 60, 80, 90, 100};

const float kInertiaScale = 0.083333336f;

// "[%s] - превышено число допустимых trash_box (%d)" в CP1251
const char kTooManyTrashBoxes[] =
    "[%s] - \xef\xf0\xe5\xe2\xfb\xf8\xe5\xed\xee \xf7\xe8\xf1\xeb\xee \xe4\xee\xef\xf3\xf1\xf2\xe8\xec\xfb\xf5 trash_box (%d)";

typedef void (*MakeQhPlanesFn)(Vector3* corners, int32 count, const char* tchFile, const char* section);

// Конструирование полей записи в начале каждой итерации (InitNewArray + Identity).
// Четвёртая компонента плоскостей не трогается.
void ResetTrashBoxRecord(TechDataAdd& rec) {
    rec.mMatrix          = gIdentityMatrix;
    rec.mMatrixInv       = gIdentityMatrix;
    rec.mInertia         = Vector3();
    rec.mCollisionCenter = Vector3();
    for (int32 j = 0; j < 20; ++j) {
        rec.mCornerMark[j] = Vector3();
    }
    rec.mBodySize = Vector3();
    rec.mBoundMax = Vector3();
    rec.mBoundMin = Vector3();
    for (int32 j = 0; j < 4; ++j) {
        rec.mShadowQuad[j] = Vector3();
    }
    for (int32 j = 0; j < 20; ++j) {
        rec.mCollisionPlane[j].normal = Vector3();
    }
}

} // namespace

int32 LoadTchFileTechData(char* tchFile, int32 useQhull) {
    char appName[20];
    char buffer[200];
    char keyName[80];
    char message[200];
    int32 statMtime = 0;

    if (!StatModifyTime32(tchFile, &statMtime)) {
        sprintf(buffer, "tch_file \"%s\" not found", tchFile);
        TechErrLog(buffer);
    }

    int32 index = 1;
    for (int i = 0; i < kTechClassCount; ++i) {
        gTechAddClassFirst[i] = 0;
    }
    MakeQhPlanesFn makeQhPlanes = nullptr;
    void* qhull                 = nullptr;
    if (useQhull) {
        qhull = platform::LoadDynamicLibrary("qhdll.dll");
        if (!qhull) {
            TechErrLog("qhdll.dll NOT FOUND");
        } else {
            makeQhPlanes = reinterpret_cast<MakeQhPlanesFn>(platform::FindLibrarySymbol(qhull, "make_qh_planes"));
            if (!makeQhPlanes) {
                TechErrLog("make_qh_planes in qhdll.dll NOT FOUND");
            }
        }
    }
    FilePath::ClearReadOnly(tchFile);

    gTechDataAddCount = 0;
    int32 category    = 0;
    // Запись переживает итерации и копируется в таблицу целиком.
    TechDataAdd rec {};
    for (;;) {
        ResetTrashBoxRecord(rec);
        const int32 number = (static_cast<uint32>(category) <= 7 ? kTrashCategoryBase[category] : 0) + index;
        sprintf(appName, "TECH%02d", number);
        for (int32 j = category + 1; j < kTechClassCount; ++j) {
            gTechAddClassFirst[j] = gTechDataAddCount;
        }

        IniGetFloat(appName, "mass", -1000.0, &rec.mMass, tchFile);
        if (!(rec.mMass >= 0.0f)) {
            if (index == 1) {
                break;
            }
            index = 1;
            ++category;
            continue;
        }

        if (gTechDataAddCount == 35) {
            sprintf(buffer, kTooManyTrashBoxes, appName, 35);
            TechErrLog(buffer);
        }
        sprintf(rec.mClassName, "Class_trash_box%02d", number);
        IniReadString(appName, "node", "off", buffer, 0x14, tchFile);
        if (strcmp(buffer, "off") == 0) {
            sprintf(rec.mNodeName, "AnmObj02%02d", number);
            if (category != 0) {
                sprintf(buffer, "in the %s there is NO any node in the section [%s]", tchFile, appName);
                TechErrLog(buffer);
            }
        } else {
            strcpy(rec.mNodeName, buffer);
        }
        ++index;

        rec.mMatrix = gIdentityMatrix;
        IniGetVector(appName, "CenterMassInB3D", &gZeroVector, &rec.mMatrix.pos, tchFile);
        rec.mMatrixInv = rec.mMatrix.GetInverse();
        IniGetVector(appName, "CollisionCenter", &gZeroVector, &rec.mCollisionCenter, tchFile);
        IniGetFloat(appName, "CollisionRadius", 1.0, &rec.mCollisionRadius, tchFile);
        const Vector3 inertiaDefault = {500.0f, 200.0f, 500.0f};
        IniGetVector(appName, "I", &inertiaDefault, &rec.mInertia, tchFile);

        rec.mCornerMarkCount = 0;
        for (int32 i = 0; i < 20; ++i) {
            sprintf(keyName, "Corner_Mark_%d", i + 1);
            if (!IniGetVector(appName, keyName, &gZeroVector, &rec.mCornerMark[i], tchFile)) {
                break;
            }
            ++rec.mCornerMarkCount;
        }

        rec.mMaxCornerDist = 0.0f;
        if (category != 3) {
            float minX = 10000.0f;
            float maxX = -10000.0f;
            float minY = 10000.0f;
            float maxY = -10000.0f;
            float minZ = 10000.0f;
            float maxZ = -10000.0f;
            for (int32 i = 0; i < rec.mCornerMarkCount; ++i) {
                const Vector3& c = rec.mCornerMark[i];
                if (!(c.x >= minX)) {
                    minX = c.x;
                }
                if (c.x > maxX) {
                    maxX = c.x;
                }
                if (!(c.y >= minY)) {
                    minY = c.y;
                }
                if (c.y > maxY) {
                    maxY = c.y;
                }
                if (!(c.z >= minZ)) {
                    minZ = c.z;
                }
                if (c.z > maxZ) {
                    maxZ = c.z;
                }
                const double dist = (c - rec.mCollisionCenter).Length();
                if (dist > rec.mMaxCornerDist) {
                    rec.mMaxCornerDist = static_cast<float>(dist);
                }
            }

            const float sizeX    = maxX - minX;
            const float sizeY    = maxY - minY;
            const float sizeZ    = maxZ - minZ;
            rec.mShadowQuadCount = 4;
            rec.mBodySize        = {sizeX, sizeY, sizeZ};
            rec.mBoundMax        = {maxX, maxY, maxZ};
            rec.mBoundMin        = {minX, minY, minZ};
            rec.mShadowQuad[0]   = {minX, maxY, 0.0f};
            rec.mShadowQuad[1]   = {maxX, maxY, 0.0f};
            rec.mShadowQuad[2]   = {minX, minY, 0.0f};
            rec.mShadowQuad[3]   = {maxX, minY, 0.0f};
            if (!(sizeX >= 1.0f) || !(sizeY >= 1.0f) || !(sizeZ >= 1.0f)) {
                sprintf(message, "error while reading [%s] and making TB_Inertia: x<1||y<1||z<1 \n(x=%f,y=%f,z=%f)", appName, sizeX, sizeY, sizeZ);
                TechErrLog(message);
            }

            // z собирается из квадратов, уже округлённых во float, x/y - нет
            const double sqX = static_cast<double>(sizeX) * sizeX;
            const double sqY = static_cast<double>(sizeY) * sizeY;
            const double sqZ = static_cast<double>(sizeZ) * sizeZ;
            rec.mInertia.x   = static_cast<float>((sqY + sqZ) * rec.mMass * kInertiaScale);
            rec.mInertia.y   = static_cast<float>((sqX + sqZ) * rec.mMass * kInertiaScale);
            rec.mInertia.z   = static_cast<float>((static_cast<double>(static_cast<float>(sqX)) + static_cast<float>(sqY)) * rec.mMass * kInertiaScale);
        }

        if (makeQhPlanes) {
            makeQhPlanes(rec.mCornerMark, rec.mCornerMarkCount, tchFile, appName);
        }

        rec.mCollisionPlaneCount = 0;
        rec.mMinPlaneDist        = rec.mMaxCornerDist;
        for (int32 i = 0; i < 20; ++i) {
            sprintf(keyName, "CollisionPlane%d", i);
            Plane& plane = rec.mCollisionPlane[i];
            if (!IniGetPlane(appName, keyName, plane, tchFile)) {
                break;
            }
            // Основание перпендикуляра на плоскость: x/y округляются во float до вычитания центра
            const float negD = -plane.dist;
            Vector3 toPlane;
            toPlane.x         = static_cast<float>(negD * plane.normal.x) - rec.mCollisionCenter.x;
            toPlane.y         = static_cast<float>(negD * plane.normal.y) - rec.mCollisionCenter.y;
            toPlane.z         = static_cast<float>(static_cast<double>(negD) * plane.normal.z - rec.mCollisionCenter.z);
            const double dist = toPlane.Length();
            if (!(dist >= rec.mMinPlaneDist)) {
                rec.mMinPlaneDist = static_cast<float>(dist);
            }
            ++rec.mCollisionPlaneCount;
        }

        IniGetFloat(appName, "rubber_collision_coeff", 0.5, &rec.mRubberCollisionCoeff, tchFile);
        if (!(rec.mRubberCollisionCoeff >= 0.0f) || rec.mRubberCollisionCoeff > 1.0f) {
            rec.mRubberCollisionCoeff = 0.2f;
        }
        rec.mTextureBytes = IniReadInt(appName, "texture_Bytes", 0, tchFile);
        IniReadString(appName, "circular_shadow", "off", buffer, 0x1E, tchFile);
        rec.mCircularShadow = TechDataAdd::kCircularShadowOff;
        if (CompareNoCase(buffer, "x") == 0) {
            rec.mCircularShadow = TechDataAdd::kCircularShadowX;
        } else if (CompareNoCase(buffer, "y") == 0) {
            rec.mCircularShadow = TechDataAdd::kCircularShadowY;
        } else if (CompareNoCase(buffer, "z") == 0) {
            rec.mCircularShadow = TechDataAdd::kCircularShadowZ;
        }

        // Индекс не проверяется: 36-я запись легла бы за таблицу (недостижимо -
        // сообщение на 35-й фатально).
        gTechDataAdd[gTechDataAddCount] = rec;
        ++gTechDataAddCount;
        if (gTechDataAddCount > 35) {
            break;
        }
    }
    if (qhull) {
        platform::FreeDynamicLibrary(qhull);
    }

    FILE* cache = FilePath::OpenFile(gTechCachePath, "ab");
    if (!cache) {
        return 0;
    }
    int32 stride = static_cast<int32>(sizeof(TechDataAdd));
    fwrite(&stride, 4, 1, cache);
    fwrite(&gTechDataAddCount, 4, 1, cache);
    for (int i = 0; i < kTechClassCount; ++i) {
        fwrite(&gTechAddClassFirst[i], 4, 1, cache);
    }
    fwrite(gTechDataAdd, sizeof(TechDataAdd), kTechDataAddCapacity, cache);
    return fclose(cache);
}

namespace {
const struct TechTablesInit {
    TechTablesInit() {
        ConstructTechDataTable();
        ConstructTechDataAddTable();
    }
} sTechTablesInit;
} // namespace
