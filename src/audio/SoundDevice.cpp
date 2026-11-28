#include "SoundDevice.h"

#include "Sound.h"
#include "SoundChannel.h"
#include "audio/SoundGlobals.h"
#include "platform/AudioDevice.h"

static int32 gDeviceResult   = -1;   // 0x684404
static int32 gCapsProbed     = 1;    // 0x684400
static int32 gInitOnce       = 0;    // 0x7241B8
static float gMasterVol      = 1.0f; // 0x6843FC
static float gMasterVolCache = 0.0f; // 0x7241BC
static int32 gRecMode        = 0;    // 0x724150
static int32 gRecCount       = 0;    // 0x72414C - число каналов

// 0x604700 - проба разово; повтор только после SoundCaps_Shutdown.
int SoundCaps_Init(int a1) {
    (void)a1;
    int result = gDeviceResult;
    if (gDeviceResult < 0 || gCapsProbed != 1) {
        gCapsProbed = 1;
        if (!platform::AudioDevice::Probe()) {
            return kSoundErrNoDirectSound;
        }
        gDeviceResult = 0;
        result        = 0;
    }
    return result;
}

// 0x604AB0
static int CreateDevice() {
    if (!platform::AudioDevice::Open()) {
        return kSoundErrNoDirectSound;
    }
    return 0;
}

// 0x604A60 - однократное создание устройства.
static int CreateDeviceOnce() {
    int result = gDeviceResult;
    if (!gDeviceResult) {
        if (gInitOnce) {
            return 0;
        }
        gSoundState   = kSoundNoDevice;
        result        = CreateDevice();
        gDeviceResult = result;
        ++gInitOnce;
        if (!result) {
            gSoundState = kSoundIdle;
        }
    }
    return result;
}

// 0x605060 - текущая мастер-громкость; без устройства - последняя заданная.
static double GetMasterVolume() {
    double amplitude = 0.0;
    if (!platform::AudioDevice::GetMasterVolume(&amplitude)) {
        return gMasterVol;
    }
    return amplitude;
}

// 0x605020
static void SetMasterVolume(float amp) {
    platform::AudioDevice::SetMasterVolume(amp);
    gMasterVol = amp;
}

// 0x6049F0
int SoundLib_Init(int numChannels, VoiceFreedCb freedCallback) {
    int r = SoundCaps_Init(-1);
    if (r) {
        return r;
    }
    // Параметры таблицы каналов
    gRecMode  = 3;
    gRecCount = numChannels;

    int d = CreateDeviceOnce();
    if (d) {
        gRecCount = 0;
        gRecMode  = 0;
        return d;
    }

    gMasterVolCache = (float)GetMasterVolume();
    SetMasterVolume(gMasterVol);
    gVoiceFreedCb = freedCallback;
    return 0;
}

// 0x604CA0
static void ReleaseDevice() {
    gSoundState = kSoundNoDevice;
    platform::AudioDevice::Close();
}

// 0x605000 - пара к CreateDeviceOnce.
static void ReleaseDeviceOnce() {
    if (gInitOnce > 0) {
        ReleaseDevice();
        --gInitOnce;
    }
}

// 0x604FC0 - громкость устройства возвращается к снятой при
// инициализации, а gMasterVol - к значению до этого вызова.
void SoundLib_Deinit() {
    SoundChannel::TableFree();
    gRecCount             = 0;
    gRecMode              = 0;
    const float masterVol = gMasterVol;
    SetMasterVolume(gMasterVolCache);
    gMasterVol = masterVol;
    ReleaseDeviceOnce();
}

// 0x5FCD00 - громкость эффектов из меню (0..1, сжатие на 0.99); возврат -
// прежняя громкость в шкале меню.
float SetMasterVolumeScaled(float vol) {
    if (!gAudioInitialized) {
        return vol;
    }
    const float prev = (float)(GetMasterVolume() * 1.0101010101010102);
    float v          = vol;
    if (v > 1.0f) {            // NaN не клампится сверху
        v = 1.0f;
    } else if (!(v >= 0.0f)) { // < 0 или NaN -> 0
        v = 0.0f;
    }
    SetMasterVolume((float)(v * 0.99));
    return prev;
}

// 0x6046A0 - текст ошибки инициализации звукового движка по коду.
const char* SoundLib_ErrorString(int32 code) {
    switch (code) {
        case kSoundErrNoDriver:
            return "\t\nSoundLib init error: Sound Driver not present.\n";
        case kSoundErrNoThread:
            return "\t\nSoundLib init error: Sound Thread has not been created.\n";
        case kSoundErrNoMemory:
            return "\t\nSoundLib init error: Not enough memory.\n";
        case kSoundErrNoDirectSound:
            return "\t\nSoundLib init error: DirectSound not present.\n";
        case kSoundErrNotifyParam:
            return "\t\nSoundLib init error: Notification - Invalid parameter.\n";
        case kSoundErrNoNotifyEvent:
            return "\t\nSoundLib init error: Notification event has not been created.\n";
        case kSoundErrNoDirectX5:
            return "\t\nSoundLib init error: The system may not have DirectX 5.0 installed.\n";
        default:
            return "\t\nSoundLib init error: Unknown error\n";
    }
}

// 0x5FCD80 - completion-callback голоса
void ReleaseResSoundSlot(int handle) {
    Sound* snd = gResSounds[handle];
    if (snd) {
        snd->ResetVoice();
        gResSounds[handle] = nullptr;
    }
}

// 0x6049B0
void SoundCaps_Shutdown() {
    if (gDeviceResult != 0) {
        return;
    }
    SoundLib_Deinit();
    platform::AudioDevice::Unload();
    gDeviceResult = -1;
}
