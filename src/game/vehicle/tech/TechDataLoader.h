#pragma once
#include "core/common.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/tech/TechData.h"
#include "math/Vector3.h"

#include <cstdio>

// Загрузчик техданных машин (.tch): INI-слой, главный парсер ReadTch, бинарный
// кэш ".\vehicle.tech" и секции TECH%02d (trash-box тела, qhdll.dll).

// 0x507D10 - лог ошибок кластера. Любой вызов фатален: без колбэка-приёмника
// пишет err.log и делает exit(0), с ним - уходит в фатальный WriteLogError.
void TechErrLog(const char* message);

// 0x507B60 - разбор массива float из значения INI-ключа ("1.0 2.0 3.0").
// defaults[i] кладётся в dest[i] ДО разбора, поэтому недостающие слова оставляют
// дефолт. Значение "off" (или отсутствие ключа) -> только дефолты.
// Возврат: ключ задан и не "off".
int IniReadFloatArray(const char* section, const char* key, const float* defaults, float* dest, const char* fileName, int count);

// 0x507E80 - то же для int (strtol с radix 0, т.е. 0x-префикс = hex).
int IniReadIntArray(const char* section, const char* key, const int* defaults, int* dest, const char* fileName, int count);

// 0x507DC0 - дефолт один на все элементы, задан битовым паттерном float.
int IniGetFloatArray(const char* section, const char* key, uint32 defaultBits, float* dest, const char* fileName, int count);

// 0x508030 - то же для int.
int IniGetIntArray(const char* section, const char* key, int defaultValue, int* dest, const char* fileName, int count);

// 0x507E20 - обёртка: дефолты приходят массивом (копируются во временный буфер).
int IniGetFloatArrayWithDefaults(const char* section, const char* key, const float* defaults, float* dest, const char* fileName, int count);

// 0x507D90 - вектор = массив из трёх float.
int IniGetVector(const char* section, const char* key, const Vector3* defaultValue, Vector3* dest, const char* fileName);

// Скалярные INI-читалки общего слоя. Пустое значение или начинающееся с "N" -
// кладётся дефолт, иначе разбор. Возврат всегда 0.

// 0x603C00 - float-скаляр; дефолт приходит double, в приёмник кладётся float.
int IniGetFloat(const char* section, const char* key, double defaultValue, float* dest, const char* fileName);

// 0x603A40 - int-скаляр через strtol с radix 0.
int IniGetInt(const char* section, const char* key, int defaultValue, int* dest, const char* fileName);

// 0x603AC0 - 16-битный скаляр через atol.
int IniGetInt16(const char* section, const char* key, int16 defaultValue, int16* dest, const char* fileName);

// Перф-калькулятор для ReadTch:
//   TopSpeedUnderLoad(id, mMass, &mGearsCount, &mLoadedTopSpeedRpm,
//                     &mLoadedTopSpeedThrottle) -> mLoadedTopSpeed
//   FuelConsumptionAtTopSpeed(id, mMass, &mTopSpeedGear, &mTopSpeedRpm,
//                     &mTopSpeed, &mTopSpeedRange) -> mTopSpeedFuelConsumption
//   FuelConsumptionUnderLoad(id, mMass, &mLoadedTopSpeedGear, &mLoadedTopSpeedRpm,
//                     &mLoadedTopSpeed, &mKilometrage, &mLoadedTopSpeedThrottle)
//                     -> mFuelConsumption
// mLoadedTopSpeedGear ReadTch не инициализирует: результат третьего вызова зависит
// от прежнего содержимого записи.

// 0x507840 - подбор передачи, оборотов и газа под нагрузку: передачи от
// mGearsCount вниз до 3, газ от 0 до 1.0 с шагом 0.05; первая комбинация, где
// |TechDriveForce| превосходит ResistanceForce на оборотах максимальной мощности.
// Возврат - скорость на найденной передаче (0.0, если ни одна не тянет).
// *gearIo на входе - только гейт пригодности.
double TopSpeedUnderLoad(int techId, float mass, int32* gearIo, float* outRpm, float* outThrottle);

// 0x507A10 - расход топлива на максимальной скорости (BestGearTopSpeed).
// Возврат - расход (литр/км), *outRange - запас хода = mFuelTank / расход.
double FuelConsumptionAtTopSpeed(int techId, float mass, int32* gearIo, float* outRpm, float* outTopSpeed, float* outRange);

// 0x507AA0 - то же под нагрузкой (через TopSpeedUnderLoad): числитель расхода
// домножен на газ, который TopSpeedUnderLoad положил в *throttleIo.
double FuelConsumptionUnderLoad(int techId, float mass, int32* gearIo, float* outRpm, float* outTopSpeed, float* outRange, float* throttleIo);

// Бинарный кэш ".\vehicle.tech" - единственный путь загрузки в стоковых данных
// (.tch-исходников в поставке нет). Формат (голову пишет ReadTch, хвост -
// LoadTchFileTechData):
//   u32 len | char[len] путь исходного .tch | i32 mtime исходника |
//   u32 stride==0x970 | i32 techDataCount | i32 [7] границы классов |
//   TechData[80] целиком | i32 mtime x techDataCount |
//   u32 stride==0x36C | i32 max_trashbox | i32 [7] границы категорий | TechDataAdd[35]

// 0x507060 / 0x5072D0 - начальное состояние таблиц gTechData и gTechDataAdd:
// нулевые векторные поля и единичные матрицы. Вызываются до main.
void ConstructTechDataTable();
void ConstructTechDataAddTable();

// 0x506FE0 - зовётся между ReadTch и LoadTchFileTechData и ничего не делает:
// копирует имена секций в стековые буферы без использования.
void TechDataCopySectionNames();

// 0x697880 - "бинарный кэш годен". ReadConfigFiles перезаписывает его
// результатом ReadTechAddCache, так что итог отражает годность обеих половин.
inline int gTechCacheValid = 0;

// 0x6CE34C - сколько записей gTechData описано (ёмкость таблицы - 80).
inline int gTechDataCount = 0;

// 0x6C6B88 - таблица trash-box (ёмкость 35) и 0x6CE36C - число описанных записей.
extern TechDataAdd* const gTechDataAdd;
inline int gTechDataAddCount = 0;

// 0x6CE370 - границы классов придорожных записей gTechDataAdd, тот же смысл, что
// у gTechClassFirst. Фабрики trash-объектов читают [0], [3], [4], [5]; фабрика
// гнущихся объектов берёт [5] как готовый techId.
inline int gTechAddClassFirst[7] = {};

// 0x508090 - голова кэша: валидация по mtime исходных .tch и наполнение всех 80
// записей TechData. Возврат - gTechCacheValid.
int ReadTechCache();

// 0x50A630 - хвост кэша (таблица TechDataAdd) и его валидация.
int ReadTechAddCache();

// 0x696BE8 - путь мастер-файла .tch: ".\\" + truck.ini [CAR] tch_file (до 0x45
// символов).
inline char gTechFilePath[72] = {};

// Главный парсер .tch. В стоковых данных не исполняется; проверяется фикстурой
// tools/tch_fixture, которая восстанавливает .tch из кэша и сверяет заново
// записанный vehicle.tech бит в бит.

// 0x508390 - INI-парсер .tch -> gTechData и запись головы кэша. flag не
// читается. Возврат: результат fclose кэша либо 0, если кэш не открылся.
int ReadTch(char* tchFile, int flag);

// 0x50A7D0 - секции TECH%02d мастер-файла (trash-box тела) -> gTechDataAdd,
// qhdll.dll при useQhull, дозапись хвоста кэша. Возврат: результат fclose кэша
// либо 0, если кэш не открылся; вызыватели его игнорируют.
int32 LoadTchFileTechData(char* tchFile, int32 useQhull);
