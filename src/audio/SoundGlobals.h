#pragma once
#include "core/common.h"

#include <mutex>

class Sound;
class SoundFile;
struct SoundChannel;

// Completion-callback голоса: Sound::ResetVoice у gResSounds[handle] и очистка слота
typedef void (*VoiceFreedCb)(int handle);

// Таблица активных звуков-ресурсов [32] (слот голоса = индекс в ней). Сразу за
// ней лежит gAudioInitialized 0x723B48.
inline Sound* gResSounds[32]  = {}; // 0x723AC8
inline int32 gSoundFilesCount = 0;  // 0x723B50
// Таблица SoundFile* по индексу (m_dFileId); [i]->mFlags & kSoundLoaded - загружен
inline SoundFile** gSoundFiles = nullptr; // 0x723B54
// Поколение обновления голосов (пишется в Sound::mVoiceGeneration после старта/апдейта)
inline int32 gVoiceGeneration = 0; // 0x723B58

// Состояние звукового движка (только пишется)
enum : int32 {
    kSoundIdle     = 1,                    // устройство есть, голоса не стартовали
    kSoundNoDevice = 2,
    kSoundPlaying  = 3,                    // стартовал хотя бы один голос
};
inline int32 gSoundState = kSoundNoDevice; // 0x6843EC

// 0x724178 - список голосов; захват бывает вложенным (старт голоса -> GC -> Tick)
inline std::recursive_mutex gVoiceCS;
// Таблица каналов (индекс - fileId)
inline SoundChannel* gChannelTable = nullptr; // 0x724194
inline int32 gChannelCount         = 0;       // 0x724198
inline VoiceFreedCb gVoiceFreedCb  = nullptr; // 0x7241A8
