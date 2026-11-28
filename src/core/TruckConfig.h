#pragma once
#include "core/common.h"

// 0x4DFF40 - truck.ini: печать [ENV], секция [CAR], затем техданные из кэша либо из .tch
void ReadConfigFiles();

// Флаги диагностической печати из truck.ini [ENV]
extern int32 gPrintJoy;          // "prn_joy"
extern int gPrintSlave;          // "prn_slave"
extern int gPrintDynamics;       // "prn_dynamics"
extern int gPrintTimeStatistics; // "prn_time_statistics"
// [ENV] joydeadzone - мёртвая зона джойстика в процентах
extern int gJoyDeadZone;

// truck.ini: "kmph" (0 - мили) и "turnHead" (поворот головы в кабине)
extern int32 gUseKmph;
extern int32 gUseTurnHead;
// truck.ini "f5f6f7": F5/F6/F7 уходят игре и во время реплея
inline int32 gConfF5F6F7 = 0; // 0x696C60
// truck.ini [CAR], по 5 int: "maskXview0" 0x696C10, "maskYview0" 0x696C24,
// "maskYview1" 0x696C38 - положение и высота окна обзора приборной панели;
// "maskYtile" 0x696C4C - высота плоской панели кабины по стороне бокового обзора.
// Записи [2] и [3] каждого - лобовой и боковой вид
extern int32 gMaskXView0[5];
extern int32 gMaskYView0[5];
extern int32 gMaskYView1[5];
extern int32 gMaskYTile[5];

typedef void (*ErrorLogSink)(const char*);
// 0x6CE38C - приёмник ошибок загрузчика техданных
extern ErrorLogSink gErrorSinkTech;
