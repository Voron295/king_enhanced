#pragma once
#include "audio/SoundGlobals.h"
#include "core/common.h"

// Жизненный цикл звукового устройства и мастер-громкость эффектов поверх platform::AudioDevice.

// 0x6049F0 - открыть устройство, снять громкость, зарегистрировать callback.
// Возврат: 0 успех, иначе код ошибки kSoundErr*.
int SoundLib_Init(int numChannels, VoiceFreedCb freedCallback);

// 0x604700 - проба устройства (разово). a1 не используется.
int SoundCaps_Init(int a1);

// 0x5FCD80 - completion-callback: gResSounds[handle]->ResetVoice() + очистка слота.
void ReleaseResSoundSlot(int handle);

// 0x604FC0 - снос движка: таблица каналов, запись параметров, мастер-громкость,
// устройство (однократно).
void SoundLib_Deinit();

// 0x5FCD00 - громкость эффектов из меню (0..1, на устройство уходит vol * 0.99).
// Возврат - прежняя громкость в шкале меню; без звука - сам vol.
float SetMasterVolumeScaled(float vol);

// Коды ошибок инициализации звукового движка
enum : int32 {
    kSoundErrNoDriver      = 1,
    kSoundErrNoThread      = 2,
    kSoundErrNoMemory      = 3,
    kSoundErrNoDirectSound = 4,
    kSoundErrNotifyParam   = 5,
    kSoundErrNoNotifyEvent = 6,
    kSoundErrNoDirectX5    = 7,
};

// 0x6046A0 - текст ошибки инициализации звукового движка по коду kSoundErr*.
const char* SoundLib_ErrorString(int32 code);

// 0x6049B0 - пара к SoundCaps_Init: снести движок и выгрузить бэкенд
void SoundCaps_Shutdown();
