#include "core/TruckConfig.h"

#include "core/Log.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "io/ConfigHelpers.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "io/Ini.h"
#include "platform/Platform.h"

#include <cstdio>
#include <cstring>

// truck.ini - конфигурация, читаемая один раз на старте

static const char* const kTruckIni = ".\\truck.ini";
// Секция техданных; её же читает CabChan::Init
static const char* const kTechSection = "CAR";

// Диагностическая печать, секция [ENV]
int32 gPrintJoy          = 0;           // 0x696C94, "prn_joy"
int gPrintSlave          = 0;           // "prn_slave"
int gPrintDynamics       = 0;           // "prn_dynamics"
int gPrintTimeStatistics = 1;           // "prn_time_statistics"

int32 gMaskXView0[5]            = {};   // 0x696C10
int32 gMaskYView0[5]            = {};   // 0x696C24
int32 gMaskYView1[5]            = {};   // 0x696C38
int32 gMaskYTile[5]             = {};   // 0x696C4C
static float gUnusedConst696C64 = 0.0f; // =1.5f; читателей нет
static int gConfAsss            = 0;    // "ASSS"
static int gConfAsbs            = 0;    // "ASBS"
int32 gUseKmph                  = 0;    // "kmph"
int32 gUseTurnHead              = 0;    // "turnHead"
int gJoyDeadZone                = 0;    // 0x696C78, "joydeadzone"

// Приёмники сообщений об ошибках
ErrorLogSink gErrorSinkTech          = nullptr; // 0x6CE38C
static ErrorLogSink gErrorSinkCommon = nullptr; // 0x697878

// 0x4DF9D0 - разбор секции [CAR] в truck.ini. Возврат не используется
static int ReadSomeOptions() {
    char value[80];

    IniReadString(kTechSection, "tch_file", "$$$.$$$", value, 0x46u, kTruckIni);
    if (strcmp(value, "$$$.$$$") == 0) {
        WriteLogError("There is NO appointed tch_file in INI_FILE");
    }
    snprintf(gTechFilePath, sizeof(gTechFilePath), ".\\%s", value);

    IniReadString(kTechSection, "f5f6f7", "off", value, 0x10u, kTruckIni);
    gConfF5F6F7 = strcmp(value, "on") == 0;

    // Константа float 1.4f, не double
    gSurfaceRespMul       = 1.4f;
    gDefaultRubberCoeff   = 0.5f;
    gWheelRoadTraceOption = 1;

    IniReadString(kTechSection, "bolvan_show", "off", value, 0x10u, kTruckIni);
    gConfBolvanShow = strcmp(value, "on") == 0;
    IniReadString(kTechSection, "trace_road", "off", value, 0x10u, kTruckIni);
    gConfTraceRoad = strcmp(value, "on") == 0;
    IniReadString(kTechSection, "trace_veh", "off", value, 0x10u, kTruckIni);
    gConfTraceVeh = strcmp(value, "on") == 0;

    // Маски вьюпортов
    IniGetIntArray(kTechSection, "maskXview0", 0, gMaskXView0, kTruckIni, 5);
    IniGetIntArray(kTechSection, "maskYview0", 10, gMaskYView0, kTruckIni, 5);
    IniGetIntArray(kTechSection, "maskYview1", 380, gMaskYView1, kTruckIni, 5);
    IniGetIntArray(kTechSection, "maskYtile", 430, gMaskYTile, kTruckIni, 5);
    gUnusedConst696C64 = 1.5f; // записывается и никем не читается

    IniReadString(kTechSection, "kmph", "on", value, 0x10u, kTruckIni);
    gUseKmph = strcmp(value, "on") == 0;
    IniReadString(kTechSection, "ASSS", "off", value, 0x10u, kTruckIni);
    gConfAsss = strcmp(value, "on") == 0;
    IniReadString(kTechSection, "ASTS", "off", value, 0x10u, kTruckIni);
    gClutchConfigFlag = strcmp(value, "on") == 0;
    IniReadString(kTechSection, "ASBS", "off", value, 0x10u, kTruckIni);
    gConfAsbs = strcmp(value, "on") == 0;
    IniReadString(kTechSection, "helicopters", "on", value, 0x10u, kTruckIni);
    gUseHelicopters = strcmp(value, "on") == 0;
    IniReadString(kTechSection, "turnHead", "off", value, 0x10u, kTruckIni);
    gUseTurnHead = strcmp(value, "on") == 0;

    IniReadString(kTechSection, "show_guilty", "off", value, 0x10u, kTruckIni);
    const int cmp = strcmp(value, "on");
    gShowGuilty   = cmp == 0;
    return cmp;
}

// 0x4DFF40
void ReadConfigFiles() {
    char message[300];
    char currentDir[204];

    FILE* file = FilePath::OpenFile(kTruckIni, "rt");
    if (!file) {
        platform::CurrentDirectory(currentDir, 0xC8u);
        sprintf(message, "\"%s\" was not found in %s", kTruckIni, currentDir);
        WriteLogError(message); // фатален: уходит в "FATAL dynamic error"
    }
    fclose(file);

    IniReadString("ENV", "prn_joy", "off", message, 0x10u, kTruckIni);
    gPrintJoy = strcmp(message, "on") == 0;
    IniReadString("ENV", "prn_slave", "off", message, 0x10u, kTruckIni);
    gPrintSlave = strcmp(message, "on") == 0;
    IniReadString("ENV", "prn_dynamics", "off", message, 0x10u, kTruckIni);
    gPrintDynamics = strcmp(message, "on") == 0;
    IniReadString("ENV", "prn_time_statistics", "off", message, 0x10u, kTruckIni);
    gPrintTimeStatistics = strcmp(message, "on") == 0;

    int deadZone = 0;
    GetPrivateProfileInt2("ENV", "joydeadzone", -1, &deadZone, kTruckIni);
    gJoyDeadZone = deadZone;

    ReadSomeOptions();

    // Приёмник ошибок обязан стоять до загрузки техники: на него уходит TechErrLog всего .tch-кластера
    gErrorSinkTech   = WriteLogError;
    gErrorSinkCommon = WriteLogError;

    gTechCacheValid = ReadTechCache();
    if (gTechCacheValid) {
        gTechCacheValid = ReadTechAddCache();
        if (gTechCacheValid) {
            return;
        }
    }
    // Мёртвый в stock-данных путь: .tch-исходников в поставке нет.
    ReadTch(gTechFilePath, 1);
    TechDataCopySectionNames();
    LoadTchFileTechData(gTechFilePath, 1);
}
