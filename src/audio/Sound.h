#pragma once
#include "audio/MidiPlayer.h" // MidiPlayerDestroy / SetMidiVolume / MidiResume
#include "core/common.h"
#include "math/Vector3.h"

// 0x723B48 - "звуковая подсистема поднялась". Лежит сразу за gResSounds[32] и
// служит таблице голосов маркером конца.
extern int32 gAudioInitialized;

// 0x5FD110
inline bool IsAudioActive() {
    return gAudioInitialized != 0;
}

class Sound {
public:
    char* mName {};          // имя ресурса
    int mFlags {};           // loop-параметр для SoundVoice_Start
    int mVoiceGeneration {}; // штамп gVoiceGeneration после старта/апдейта
    int mPlayFlag {};        // 0 при старте через UpdateSoundVoice, 1 через Play
    int mIsPlaying {};       // голос активен (1) / сброшен (0)
    int mVoiceSlot {-1};     // слот gResSounds / хэндл голоса; -1 = не играет
    int m_dFileId {};        // индекс файла в gSoundFiles/gChannelTable

    Sound(const char* name, int id, int flags);
    virtual ~Sound();

    // 0x5FCD70 - сброс голоса (звук больше не играет). Движок зовёт его по слоту
    // голоса из gResSounds.
    virtual void ResetVoice();

    // 0x5FD3F0 - масштабирует и клампит громкости L/R в [0..1], затем стартует
    // новый либо обновляет уже играющий голос. Возврат потребителями не используется.
    int UpdateSoundVoice(float volL, float volR, int mix);

    // 0x5FDAB0 - проиграть звук-эффект: кламп громкостей и старт нового голоса
    // (уже играющий сперва снимается). volL и volR - независимые каналы.
    void Play(float volL, float volR);

    // 0x5FD5B0 - позиционный гудок: молчит при |dir| >= range*5; панорама - gWorldRight,
    // повёрнутый на +-pi/8, канал = clamp[0,1]((dot+1)*0.475 + 0.05) / (|dir|/max(range,1) + 1),
    // затем *vol -> UpdateSoundVoice(volL, volR, mix). false - гудок не слышен, голос не тронут.
    bool PlayPositionalHorn(Vector3 dir, double range, double vol, int mix);

    // 0x5FD830 - те же громкости каналов, что у PlayPositionalHorn, но разовый запуск через Play.
    void PlayPositional(Vector3 dir, double range, double vol);

    // Снять свой голос и освободить его слот gResSounds
    void StopVoice();

    // 0x5FD580 - частота играющего голоса как доля номинала (1.0 = исходная).
    // Без голоса - ничего.
    void SetFrequencyScale(float scale);
};

// 0x52F970 - звук-эффект в точке pos (относительно слушателя) с
// радиусом слышимости param и громкостью volume, умноженной на громкость
// эффектов из меню звука (без меню - на 1.0). Пусто при sound == nullptr.
void PlaySoundEffectAt(Sound* sound, float param, float volume, const Vector3* pos);

// 0x52F8D0 - UpdateSoundVoice с громкостью volume, умноженной на громкость
// эффектов из меню звука (без меню - на 1.0), в оба канала. Пусто при sound == nullptr.
void UpdateSoundWithMenuVolume(Sound* sound, float volume);

// Звуковой слой Viewer::make_sounds (пусто при sound == nullptr).
// Engine-обёртки домножают громкость на ползунок "engl" меню звука, Skid - на
// "skidl", UpdateSoundEffectAt - на громкость эффектов; без меню множитель 1.0.
// rel - точка звука в системе слушателя, radius - радиус слышимости.

// 0x4E51E0 - продлить петлю с панорамой, если громче 0.01.
void UpdateSoundPanned(Sound* sound, float radius, float volume, const Vector3* rel);
// 0x4E4E22 - панорама по направлению dv (читаются только x и y); mix < 0 - разовый
// запуск, иначе продление петли с этим приоритетом.
void SoundPlay2D(Sound* sound, float volume, const Vector3* dv, int32 mix);
// 0x52F6B0 - разовый моно-звук.
void PlayEngineSound(Sound* sound, float volume);
// 0x52F700 - моно-петля.
void UpdateEngineSound(Sound* sound, float volume);
// 0x52F750 - моно-петля с частотой.
void UpdateEngineSoundFreq(Sound* sound, float volume, float freqScale);
// 0x52F780 - петля с панорамой.
void UpdateEngineSoundAt(Sound* sound, float radius, float volume, const Vector3* rel);
// 0x52F7D0 - петля с панорамой и частотой.
void UpdateEngineSoundAtFreq(Sound* sound, float radius, float volume, float freqScale, const Vector3* rel);
// 0x52F800 - разовый звук с панорамой.
void PlayEngineSoundAt(Sound* sound, float radius, float volume, const Vector3* rel);
// 0x52F920 - петля с панорамой (пара к PlaySoundEffectAt).
void UpdateSoundEffectAt(Sound* sound, float radius, float volume, const Vector3* rel);
// 0x52F850 - петля по направлению dv.
void UpdateSkidSound2D(Sound* sound, float volume, const Vector3* dv);
// 0x52F8B0 - то же; третий аргумент тело не читает.
void UpdateSkidSound2DChecked(Sound* sound, float volume, int32, const Vector3* dv);

// 0x5FD3A0 - остановить голоса всех кэшированных ресурсных звуков и
// вычистить их слоты в gResSounds со сбросом голоса (ResetVoice).
void StopAllResourceSounds();

// 0x5FCED0 - снос звука: таблица каналов, все SoundFile, массив
// gSoundFiles, таблица gResSounds и сам движок (SoundLib_Deinit).
void DeinitSoundFiles();
