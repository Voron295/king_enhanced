#include "Sound.h"

#include "AudioSettings.h"
#include "SoundChannel.h"
#include "SoundDevice.h"
#include "SoundFile.h"
#include "SoundVoice.h"
#include "audio/SoundGlobals.h"
#include "core/Log.h"
#include "game/vehicle/VehicleGlobals.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/menu/ingame/MenuInGameSound.h"

#include <cmath>
#include <cstdio>
#include <cstring>

// 0x5FD330
Sound::Sound(const char* name, int id, int flags) {
    mName = new char[strlen(name) + 1];
    strcpy(mName, name);
    m_dFileId = id; // индекс в gSoundFiles
    mFlags    = flags;
}

// 0x5FCD70 - помечает голос как неиграющий (движок зовёт при остановке)
void Sound::ResetVoice() {
    mIsPlaying = 0;
    mVoiceSlot = -1;
}

Sound::~Sound() {
    delete[] mName;
}

// Сразу за gResSounds[32] в памяти: &gResSounds[32] == &gAudioInitialized служит концом таблицы.
int32 gAudioInitialized = 0; // 0x723B48

// Общий множитель громкости
static float gSoundVolumeScale = 1.0f; // 0x683C0C

// 0x5FD540 - занимает свободный слот в gResSounds[32] под звук snd.
// Возвращает индекс 0..31 либо -1 (звук выключен / нет свободных слотов).
static int AllocVoiceSlot(Sound* snd) {
    if (!gAudioInitialized) {
        return -1;
    }
    int result   = 0;
    Sound** slot = gResSounds;
    while (*slot) {
        ++slot;
        ++result;
        // Дошли до конца таблицы (упёрлись в gAudioInitialized) - мест нет
        if (slot >= gResSounds + 32) {
            return -1;
        }
    }
    if (result >= 32) {
        return -1;
    }
    gResSounds[result] = snd;
    return result;
}

// 0x5FDAB0 - проиграть звук-эффект; volL и volR - независимые громкости каналов.
void Sound::Play(float volL, float volR) {
    if (!gAudioInitialized) {
        return;
    }
    if (!(gSoundFiles[m_dFileId]->mFlags & SoundFile::kSoundLoaded)) {
        return;
    }

    // Кламп в [0..1], NaN уходит в ноль
    float vl = gSoundVolumeScale * volL;
    if (vl > 1.0f) {
        vl = 1.0f;
    } else if (!(vl >= 0.0f)) {
        vl = 0.0f;
    }
    float vr = gSoundVolumeScale * volR;
    if (vr > 1.0f) {
        vr = 1.0f;
    } else if (!(vr >= 0.0f)) {
        vr = 0.0f;
    }

    if (mIsPlaying == 0) {
        const int slot = AllocVoiceSlot(this);
        if (slot == -1) {
            return;
        }
        mVoiceSlot = slot;
        mIsPlaying = 1;
        mPlayFlag  = 1; // путь через UpdateSoundVoice ставит 0
        // Множитель 0.99 считается в double и роняется во float один раз
        SoundVoice_Start(m_dFileId, slot, (float)(vl * 0.99), (float)(vr * 0.99), 1000, 0);
    } else {
        StopVoice();
        const int slot = AllocVoiceSlot(this);
        if (slot == -1) {
            return;
        }
        mVoiceSlot = slot;
        mPlayFlag  = 1;
        mIsPlaying = 1;
        SoundVoice_Start(m_dFileId, slot, (float)(vl * 0.99), (float)(vr * 0.99), 1000, 0);
    }
}

void Sound::StopVoice() {
    if (!gAudioInitialized || mVoiceSlot == -1) {
        return;
    }
    SoundVoice_Stop(mVoiceSlot);
    if (gResSounds[mVoiceSlot] == this) {
        gResSounds[mVoiceSlot] = nullptr;
    }
    mVoiceSlot = -1;
    mIsPlaying = 0;
}

// 0x5FD3F0
int Sound::UpdateSoundVoice(float volL, float volR, int mix) {
    int result = gAudioInitialized;
    if (!gAudioInitialized) {
        return result;
    }

    result = m_dFileId;
    if (!(gSoundFiles[m_dFileId]->mFlags & SoundFile::kSoundLoaded)) {
        return result;
    }

    // Масштаб + кламп в [0..1]: сначала верхняя граница, затем нижняя
    float vl = gSoundVolumeScale * volL;
    if (vl > 1.0f) {
        vl = 1.0f;
    } else if (vl < 0.0f) {
        vl = 0.0f;
    }
    float vr = gSoundVolumeScale * volR;
    if (vr > 1.0f) {
        vr = 1.0f;
    } else if (vr < 0.0f) {
        vr = 0.0f;
    }

    // Множитель 0.99 считается в double, затем усекается до float
    if (mIsPlaying) {
        // Голос уже играет - только обновить громкости/панораму
        SoundVoice_Update(mVoiceSlot, (float)(vl * 0.99), (float)(vr * 0.99), mix);
        result           = gVoiceGeneration;
        mVoiceGeneration = result;
    } else {
        result = AllocVoiceSlot(this);
        if (result != -1) {
            mVoiceSlot = result;
            mIsPlaying = 1;
            mPlayFlag  = 0;
            SoundVoice_Start(m_dFileId, result, (float)(vl * 0.99), (float)(vr * 0.99), mix, mFlags);
            result           = gVoiceGeneration;
            mVoiceGeneration = result;
        }
    }
    return result;
}

// Общая часть PlayPositionalHorn и PlayPositional: громкости каналов позиционного
// звука, false - звук дальше range*5. 0.47499999962747097 - точное значение
// константы оригинала (не 0.475), 0.05f берётся как float.
static bool ComputePositionalVolumes(const Vector3& dir, double range, double& volL, double& volR) {
    double len = dir.Length();
    if (!(len < range * 5.0)) { // NaN проходит дальше
        return false;
    }
    // gWorldRight, повёрнутый на +pi/8 - правый канал
    Matrix rotR = Matrix::RotationZ(0.39269906f);
    float rx    = (float)((double)gWorldRight.z * rotR.up.x + (double)gWorldRight.y * rotR.front.x + (double)gWorldRight.x * rotR.right.x + rotR.pos.x);
    float ry    = (float)((double)gWorldRight.z * rotR.up.y + (double)gWorldRight.y * rotR.front.y + (double)gWorldRight.x * rotR.right.y + rotR.pos.y);
    float rz    = (float)((double)gWorldRight.z * rotR.up.z + (double)gWorldRight.y * rotR.front.z + (double)gWorldRight.x * rotR.right.z + rotR.pos.z);
    // -gWorldRight, повёрнутый на -pi/8 - левый канал
    float nx     = -gWorldRight.x;
    float ny     = -gWorldRight.y;
    float nz     = -gWorldRight.z;
    Matrix rotL  = Matrix::RotationZ(-0.39269906f);
    float lx     = (float)((double)nz * rotL.up.x + (double)ny * rotL.front.x + (double)nx * rotL.right.x + rotL.pos.x);
    float ly     = (float)((double)nz * rotL.up.y + (double)ny * rotL.front.y + (double)nx * rotL.right.y + rotL.pos.y);
    float lz     = (float)((double)nz * rotL.up.z + (double)ny * rotL.front.z + (double)nx * rotL.right.z + rotL.pos.z);
    Vector3 n    = dir.Normalized();
    double left  = ((double)n.z * lz + (double)n.y * ly + (double)lx * n.x + 1.0) * 0.47499999962747097 + (double)0.05f;
    double right = ((double)n.z * rz + (double)n.y * ry + (double)n.x * rx + 1.0) * 0.47499999962747097 + (double)0.05f;
    double r     = range;
    if (!(r >= 1.0)) { // range < 1 или NaN -> 1
        r = 1.0;
    }
    double div = len / r + 1.0;
    volL       = left / div;
    volR       = right / div;
    if (!(volL >= 0.0)) { // < 0 или NaN -> 0
        volL = 0.0;
    } else if (volL > 1.0) {
        volL = 1.0;
    }
    if (!(volR >= 0.0)) {
        volR = 0.0;
    } else if (volR > 1.0) {
        volR = 1.0;
    }
    return true;
}

// 0x5FD5B0
bool Sound::PlayPositionalHorn(Vector3 dir, double range, double vol, int mix) {
    double volL;
    double volR;
    if (!ComputePositionalVolumes(dir, range, volL, volR)) {
        return false;
    }
    UpdateSoundVoice((float)(volL * vol), (float)(volR * vol), mix);
    return true;
}

// 0x5FD830
void Sound::PlayPositional(Vector3 dir, double range, double vol) {
    double volL;
    double volR;
    if (!ComputePositionalVolumes(dir, range, volL, volR)) {
        return;
    }
    Play((float)(volL * vol), (float)(volR * vol));
}

// 0x5FD580
void Sound::SetFrequencyScale(float scale) {
    if (mVoiceSlot == -1) {
        return;
    }
    SoundVoice_SetFreq(mVoiceSlot, static_cast<int32>(static_cast<double>(scale) * 1000.0f));
}

// 0x5FD3A0
void StopAllResourceSounds() {
    if (!gAudioInitialized) {
        return;
    }
    for (Sound** slot = gResSounds; slot < gResSounds + 32; ++slot) {
        Sound* const sound = *slot;
        if (sound && sound->mVoiceSlot != -1) {
            SoundVoice_Stop(sound->mVoiceSlot);
            *slot = nullptr;
            // SoundCopy в ResetVoice удаляет себя
            sound->ResetVoice();
        }
    }
}

// 0x5FCED0. Таблицу каналов освобождает и SoundLib_Deinit: TableFree вызывается дважды.
void DeinitSoundFiles() {
    if (!gAudioInitialized) {
        return;
    }
    gAudioInitialized = 0;
    SoundChannel::TableFree();
    for (int32 i = 0; i < gSoundFilesCount; ++i) {
        SoundFile* const file = gSoundFiles[i];
        if (file) {
            delete file;
        }
    }
    delete[] gSoundFiles; // указатель не зануляется и остаётся висячим
    for (int32 i = 0; i < 32; ++i) {
        Sound* const sound = gResSounds[i];
        gResSounds[i]      = nullptr;
        if (sound) {
            sound->ResetVoice();
        }
    }
    SoundLib_Deinit();
}

namespace {

// 0x4E5018 - громкости каналов для звука в точке rel относительно
// слушателя: затухание по радиусу слышимости radius и панорама по знаку x.
void ComputeStereoVolumes(float radius, float volume, const Vector3* rel, float* outLeft, float* outRight) {
    const float distSq = static_cast<float>(rel->x * rel->x + rel->y * rel->y + rel->z * rel->z);
    float falloff      = radius * radius / distSq;
    if (falloff > 1.0f) {
        falloff = 1.0f;
    }
    const double root = std::sqrt(static_cast<double>(falloff));
    // NaN-корень берётся как есть
    const double scale = root > 1.0 ? 1.0 : static_cast<float>(root);
    float level        = static_cast<float>(volume * scale);
    if (level > 1.0f) {
        level = 1.0f;
    }
    // Не число в положении - панорама оригинала ниже, она уводит звук в крайнее положение
    if (gAudioSettings.softPan && std::isfinite(rel->x) && std::isfinite(rel->y)) {
        // Громкое ухо - уровень по расстоянию, дальнее тише по синусу угла от оси взгляда (спереди
        // и сзади одинаково): -10 дБ ровно сбоку
        const double kFarEarAtSide = 0.31622776601683794; // -10 дБ
        const double flat          = std::sqrt(static_cast<double>(rel->x) * rel->x + static_cast<double>(rel->y) * rel->y);
        const double side          = flat > 0.0 ? std::fabs(rel->x) / flat : 0.0;
        const float farEar         = static_cast<float>(level * (1.0 - (1.0 - kFarEarAtSide) * side));
        *outLeft                   = rel->x > 0.0 ? farEar : level;
        *outRight                  = rel->x > 0.0 ? level : farEar;
        return;
    }
    float pan;
    // При NaN панорама уходит в крайнее положение
    if (!(std::fabs(rel->y) * 1.0f >= std::fabs(rel->x))) {
        pan = rel->x > 0.0 ? 0.0f : 1.0f;
    } else {
        pan = static_cast<float>(0.5 - rel->x * 0.5 / (std::fabs(rel->y) * 1.0f));
    }
    const float norm = pan > 0.5 ? pan : 1.0f - pan;
    *outLeft         = level * pan / norm;
    *outRight        = (1.0f - pan) * level / norm;
}

// 0x4E5251 - проиграть звук с панорамой, если громче 0.01.
void PlaySoundPanned(Sound* sound, float radius, float volume, const Vector3* rel) {
    if (!sound) {
        return;
    }
    float left;
    float right;
    ComputeStereoVolumes(radius, volume, rel, &left, &right);
    const float loudest = left > right ? left : right;
    if (loudest > 0.01) {
        sound->Play(left, right);
    }
}

// Множители громкости из меню звука (проценты), без меню - 1.0.
double EngineVolumeScale() {
    return gMenuInGameSound ? gMenuInGameSound->GetEngineVolumePercent() * 0.01 : 1.0;
}

double SkidVolumeScale() {
    return gMenuInGameSound ? gMenuInGameSound->GetSkidVolumePercent() * 0.01 : 1.0;
}

double EffectVolumeScale() {
    return gMenuInGameSound ? gMenuInGameSound->GetEffectVolumePercent() * 0.01 : 1.0;
}

} // namespace

void UpdateSoundPanned(Sound* sound, float radius, float volume, const Vector3* rel) {
    if (!sound) {
        return;
    }
    float left;
    float right;
    ComputeStereoVolumes(radius, volume, rel, &left, &right);
    // При NaN берётся right
    const float loudest = left > right ? left : right;
    if (loudest > 0.01) {
        sound->UpdateSoundVoice(left, right, 0);
    }
}

void SoundPlay2D(Sound* sound, float volume, const Vector3* dv, int32 mix) {
    if (!sound) {
        return;
    }
    const double norma = std::fabs(static_cast<double>(dv->y)) + std::fabs(static_cast<double>(dv->x));
    // NaN, отрицательная или огромная норма только пишется в журнал
    if (!(norma >= 0.0) || norma > 1000000.0) {
        char buf[0x100];
        std::sprintf(buf, "SoundPlay2D: norma=%f dv.x=%f dv.y=%f", norma, static_cast<double>(dv->x), static_cast<double>(dv->y));
        WriteLogError(buf);
    }
    // Чуть меньше точного 2pi/3
    const double spread = 2.0943951023933334;
    const double angle  = -std::atan2(static_cast<double>(dv->x), static_cast<double>(dv->y));
    // WrapAnglePi принимает float
    const double a1 = WrapAnglePi(static_cast<float>(angle - spread));
    const double a2 = WrapAnglePi(static_cast<float>(angle + spread));
    const double c1 = std::cos(a1 / 2.0);
    const double c2 = std::cos(a2 / 2.0);
    float left      = static_cast<float>(volume * c1 * c1);
    float right     = static_cast<float>(volume * c2 * c2);
    if (!(left >= 0.0f)) { // NaN -> 0
        left = 0.0f;
    }
    if (!(right >= 0.0f)) {
        right = 0.0f;
    }
    if (left > 1.0f) {
        left = 1.0f;
    }
    if (right > 1.0f) {
        right = 1.0f;
    }
    if (mix < 0) {
        sound->Play(left, right);
    } else {
        sound->UpdateSoundVoice(left, right, mix);
    }
}

void PlayEngineSound(Sound* sound, float volume) {
    if (!sound) {
        return;
    }
    const float v = static_cast<float>(volume * EngineVolumeScale());
    sound->Play(v, v);
}

void UpdateEngineSound(Sound* sound, float volume) {
    if (!sound) {
        return;
    }
    const float v = static_cast<float>(volume * EngineVolumeScale());
    sound->UpdateSoundVoice(v, v, 0);
}

void UpdateEngineSoundFreq(Sound* sound, float volume, float freqScale) {
    if (!sound) {
        return;
    }
    UpdateEngineSound(sound, volume);
    sound->SetFrequencyScale(freqScale);
}

void UpdateEngineSoundAt(Sound* sound, float radius, float volume, const Vector3* rel) {
    if (!sound) {
        return;
    }
    UpdateSoundPanned(sound, radius, static_cast<float>(EngineVolumeScale() * volume), rel);
}

void UpdateEngineSoundAtFreq(Sound* sound, float radius, float volume, float freqScale, const Vector3* rel) {
    if (!sound) {
        return;
    }
    UpdateEngineSoundAt(sound, radius, volume, rel);
    sound->SetFrequencyScale(freqScale);
}

void PlayEngineSoundAt(Sound* sound, float radius, float volume, const Vector3* rel) {
    if (!sound) {
        return;
    }
    PlaySoundPanned(sound, radius, static_cast<float>(EngineVolumeScale() * volume), rel);
}

void UpdateSoundEffectAt(Sound* sound, float radius, float volume, const Vector3* rel) {
    if (!sound) {
        return;
    }
    UpdateSoundPanned(sound, radius, static_cast<float>(EffectVolumeScale() * volume), rel);
}

void UpdateSkidSound2D(Sound* sound, float volume, const Vector3* dv) {
    if (!sound) {
        return;
    }
    const float v = static_cast<float>(volume * SkidVolumeScale());
    SoundPlay2D(sound, v, dv, 0);
    // Панорама SoundPlay2D тут же перетирается моно-громкостью
    sound->UpdateSoundVoice(v, v, 0);
}

void UpdateSkidSound2DChecked(Sound* sound, float volume, int32, const Vector3* dv) {
    if (sound) {
        UpdateSkidSound2D(sound, volume, dv);
    }
}

void PlaySoundEffectAt(Sound* sound, float param, float volume, const Vector3* pos) {
    if (!sound) {
        return;
    }
    const double master = gMenuInGameSound ? gMenuInGameSound->GetEffectVolumePercent() * 0.01 : 1.0;
    PlaySoundPanned(sound, param, static_cast<float>(master * volume), pos);
}

void UpdateSoundWithMenuVolume(Sound* sound, float volume) {
    if (!sound) {
        return;
    }
    double scale = 1.0;
    if (gMenuInGameSound) {
        scale = gMenuInGameSound->GetEffectVolumePercent() * 0.01;
    }
    const float scaled = static_cast<float>(volume * scale);
    sound->UpdateSoundVoice(scaled, scaled, 0);
}
