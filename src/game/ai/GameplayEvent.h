#pragma once
#include "core/common.h"

struct ShapeParams;

// Код игрового события триггер-объёма (ShapeParams::mFlags)
enum : int32 {
    kEventRainShelter   = 4,  // убрать дождь с дворников и капли со стекла
    kEventGlassShelter  = 5,  // убрать только капли со стекла
    kEventBackground    = 6,  // mParam - индекс фона
    kEventRaceLap       = 7,
    kEventJumpPoints    = 11, // точки телепорта JumpToEvent
    kEventRefuel        = 0xE,
    kEventRepair        = 0xF,
    kEventFallThreshold = 0x10, // ниже порога высоты - запрос ролика
    kEventTownOrder     = 0x11,
    kEventInfoPanel     = 0x13,
    kEventPresentCargo  = 0x14,
    kEventRefuelAlt     = 0x15,
    kEventIndoor        = 0x16, // без дождя, солнца и блика, эффекты заморожены
    kEventWeatherZone   = 0x17,
    kEventSemitrailer   = 0x19,
    kEventRaceStart     = 0x1A, // старт светофора либо дисквалификация
    kEventCameraZone    = 27,   // mParam - Viewer::kZone*
    kEventSeaSound      = 0x1C,
    kEventTrafficLight  = 0x1D,
    kEventSpeedRadar    = 0x1E,
    kEventMovie         = 0xCC0 // ролик; старший допустимый код
};

// 0x532EB0 - колбэк точечного запроса
// VisitShapesAtPoint вокруг машины игрока: kEventJumpPoints - точки телепорта
// JumpToEvent, kEventCameraZone - смена зоны камеры, остальное - HandleGameplayEvent, пока
// активный экран меню управления - эта же игра. Возврат вызыватель игнорирует.
int GameplayEventCallback(ShapeParams* params, void* arg);

// 0x56FF60 - игровое событие триггер-объёма (params->mFlags - код,
// mParam - аргумент, mValues - сырые данные формы). Возврат 1 - обработано,
// 0 - неизвестный код либо проигрывание реплея.
int32 HandleGameplayEvent(ShapeParams* pkt);

// 0x569150 - при записи реплея (RecordPlayState == 1) разослать пакет
// 0x3C2 {vrId, value} - состояние предмета (шипы/радар).
void SendItemStateMessage(int32 vrId, int32 value);

// 0x568F20 - открыть панель F3 и запомнить момент открытия.
void OpenHudF3Panel();

// 0x6F3414 - нажата клавиша kActionBuy в этом кадре (ставит TaskTvCameraMonitor::OnPostCamera, гасят потребители)
extern int32 gActionKeyPressed;
// 0x6F3420 - запрос сцепки с полуприцепом (клавиша kActionAttachTrailer)
extern int32 gHitchRequest;
// 0x6F3430 - момент (мс, GameTimeMs) открытия панели F3
extern double gHudF3OpenTime;
// 0x6F34E8 - громкость прибоя
extern double gSeaSoundLevel;
