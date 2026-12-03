#include "BlockSound.h"

#include "audio/AudioSettings.h"
#include "audio/Sound.h"
#include "game/world/NamedResourceStorage.h"
#include "io/GameFile.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <vector>

namespace {

// Голос блока у одной машины: копия звука блока (тот же файл и петля) и уровни последнего кадра
struct OwnedVoice {
    const BlockSound* block;
    const void* owner;
    std::unique_ptr<Sound> sound;
    bool levelled;
    float volL;
    float volR;
    int mix;
    // Доля громкости при затухании: 1 - машина обновила голос в этом кадре
    float fade;
};

// Слоты голосов (gResSounds, 32) общие с двигателями, ударами и погодой: голоса машин берут не
// больше этой доли, остальные слоты остаются им
constexpr size_t kMaxOwnedVoices = 4;

std::vector<OwnedVoice> gOwnedVoices;
const void* gSoundOwner = nullptr;

float Loudness(float volL, float volR) {
    return std::max(volL, volR);
}

void LevelOwnedVoice(const BlockSound* block, Sound* source, float volL, float volR, int mix) {
    OwnedVoice* voice = nullptr;
    for (OwnedVoice& v : gOwnedVoices) {
        if (v.block == block && v.owner == gSoundOwner) {
            voice = &v;
            break;
        }
    }
    if (!voice) {
        if (gOwnedVoices.size() >= kMaxOwnedVoices) {
            // Новая машина занимает место самой тихой, если громче неё; иначе её не слышно
            size_t weakest = 0;
            for (size_t i = 1; i < gOwnedVoices.size(); ++i) {
                if (Loudness(gOwnedVoices[i].volL, gOwnedVoices[i].volR) * gOwnedVoices[i].fade < Loudness(gOwnedVoices[weakest].volL, gOwnedVoices[weakest].volR) * gOwnedVoices[weakest].fade) {
                    weakest = i;
                }
            }
            const OwnedVoice& quiet = gOwnedVoices[weakest];
            if (Loudness(volL, volR) <= Loudness(quiet.volL, quiet.volR) * quiet.fade) {
                return;
            }
            gOwnedVoices[weakest].sound->StopVoice();
            gOwnedVoices.erase(gOwnedVoices.begin() + static_cast<std::ptrdiff_t>(weakest));
        }
        gOwnedVoices.push_back({block, gSoundOwner, std::make_unique<Sound>(source->mName, source->m_dFileId, source->mFlags), false, 0.0f, 0.0f, 0, 1.0f});
        voice = &gOwnedVoices.back();
    }
    voice->sound->UpdateSoundVoice(volL, volR, mix);
    voice->levelled = true;
    voice->volL     = volL;
    voice->volR     = volR;
    voice->mix      = mix;
    voice->fade     = 1.0f;
}

} // namespace

const void* BlockSound::SetSoundOwner(const void* owner) {
    const void* const previous = gSoundOwner;
    gSoundOwner                = owner;
    return previous;
}

void BlockSound::FlushOwnedVoices(double frameDt) {
    const double fadeTime = gAudioSettings.sirenFade;
    const float fadeStep  = fadeTime > 0.0 ? static_cast<float>(frameDt / fadeTime) : 1.0f;
    for (size_t i = 0; i < gOwnedVoices.size();) {
        OwnedVoice& voice = gOwnedVoices[i];
        if (voice.levelled) {
            voice.levelled = false;
            ++i;
            continue;
        }
        // Линейное затухание на месте, где машина звучала последний раз
        voice.fade -= fadeStep;
        if (voice.fade > 0.0f) {
            voice.sound->UpdateSoundVoice(voice.volL * voice.fade, voice.volR * voice.fade, voice.mix);
            ++i;
            continue;
        }
        voice.sound->StopVoice();
        gOwnedVoices.erase(gOwnedVoices.begin() + static_cast<std::ptrdiff_t>(i));
    }
}

void BlockSound::ClearOwnedVoices() {
    for (OwnedVoice& voice : gOwnedVoices) {
        voice.sound->StopVoice();
    }
    gOwnedVoices.clear();
}

BlockSound::BlockSound(const char* name)
    : BlockBase(name, BlockType::Sound) {
    mMode           = Mode::Flat2D;
    mFrequency      = 0;
    mSoundFlags     = 0;
    mVolume         = 0.0f;
    mConeInnerAngle = 0.0f;
    mConeOuterAngle = 0.0f;
    mMinDistance    = 0.0f;
    mMaxDistance    = 0.0f;
    mSound          = nullptr;
}

// 0x5FAD50
// Формат: частота, режим, флаги, имя звука (32 байта), позиция, направление,
// углы конуса, радиусы, громкость (последней)
int BlockSound::ReadFromFile(FILE* f, void* data1, void* data2) {
    mFrequency  = ReadIntFromFile(f);
    mMode       = (Mode)ReadIntFromFile(f);
    mSoundFlags = ReadIntFromFile(f);

    char name[64];
    ReadNameFromFile(name, f);
    gNamedResourceStorage.SetLink(name, &mSound);

    ReadVectorFromFile(mPosition, f);
    ReadVectorFromFile(mDirection, f);

    mConeInnerAngle = ReadFloatFromFile(f);
    mConeOuterAngle = ReadFloatFromFile(f);
    mMinDistance    = ReadFloatFromFile(f);
    mMaxDistance    = ReadFloatFromFile(f);
    mVolume         = ReadFloatFromFile(f);
    return 1;
}

// Обёртка над Sound::UpdateSoundVoice
static void UpdateSoundVoice(void* snd, float volL, float volR, int mix) {
    ((Sound*)snd)->UpdateSoundVoice(volL, volR, mix);
}

// Пан по "уху": ((dot(dir, ear) + 1) * 0.475 + 0.05) * mVolume
static float PanChannel(const Vector3& dir, const Vector3& ear, float volume) {
    double d = dir.x * ear.x + dir.y * ear.y + dir.z * ear.z;
    return (float)(((d + 1.0) * 0.475f + 0.05f) * volume);
}

// 0x5FADF0 - покадровый апдейт голоса: строит стерео-панораму по двум "ушам"
// слушателя (ось X, разведённая поворотом на +-22.5 гр.) и затухание по mMode,
// затем UpdateSoundVoice(mSound, L, R, (L+R)*mFrequency*0.5).
// nodeMatrix = model->view матрица узла (позиция/направление звука переводятся ею во
// view-пространство камеры). Каналы: L по левому уху, R по правому.
int BlockSound::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (renderFlags & kDrawSkipSound) {
        return 0;
    }

    // Правое ухо = rotX(+22.5) * listenerDir; левое = rotX(-22.5) * (-listenerDir)
    Matrix rot;
    rot                 = Matrix::RotationZ(0.39269906f);
    Vector3 earRight    = rot.TransformPoint(gWorldRight);
    Vector3 negListener = {-gWorldRight.x, -gWorldRight.y, -gWorldRight.z};
    rot                 = Matrix::RotationZ(-0.39269906f);
    Vector3 earLeft     = rot.TransformPoint(negListener);

    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }

    const Matrix& m = *nodeMatrix;
    float volL      = 0.0f;
    float volR      = 0.0f;
    bool attenuate  = false;
    float attNum    = 0.0f;
    float attDen    = 1.0f;

    switch (mMode) {
        case Mode::Flat2D:
            // Оба канала = mVolume
            volL = mVolume;
            volR = mVolume;
            break;
        case Mode::Directional: {
            // Направление звука в view-пространство (только поворот), пан по ушам
            Vector3 dir = m.TransformDir(mDirection);
            volL        = PanChannel(dir, earLeft, mVolume);
            volR        = PanChannel(dir, earRight, mVolume);
            break;
        }
        case Mode::PointAttenuated: {
            // Точка + линейное затухание mMinDistance..mMaxDistance
            Vector3 pos = m.TransformPoint(mPosition);
            float dist  = static_cast<float>(pos.Length());
            Vector3 dir = pos.Normalized();
            volL        = PanChannel(dir, earLeft, mVolume);
            volR        = PanChannel(dir, earRight, mVolume);
            if (dist >= mMaxDistance) {
                return 1; // за пределами слышимости - голос не обновляем
            }
            if (dist > mMinDistance) {
                attenuate = true;
                attNum    = dist - mMinDistance;
                attDen    = mMaxDistance - mMinDistance;
            }
            break;
        }
        case Mode::Cone: {
            // Точка + затухание по дистанции И по углу конуса
            Vector3 pos = m.TransformPoint(mPosition);
            float dist  = static_cast<float>(pos.Length());
            Vector3 dir = pos.Normalized();
            volL        = PanChannel(dir, earLeft, mVolume);
            volR        = PanChannel(dir, earRight, mVolume);
            if (dist >= mMaxDistance) {
                return 1;
            }
            if (dist > mMinDistance) {
                float att = 1.0f - (dist - mMinDistance) / (mMaxDistance - mMinDistance);
                volL *= att;
                volR *= att;
            }
            // Угол между осью конуса (в view) и направлением на слушателя. Внешний порог сверяется с acos в double,
            // внутренний - в float
            Vector3 coneDir = m.TransformDir({-mDirection.x, -mDirection.y, -mDirection.z});
            double ang      = acos(dir.x * coneDir.x + dir.y * coneDir.y + dir.z * coneDir.z);
            if (ang > mConeOuterAngle) {
                return 1;
            }
            float angF = (float)ang;
            if (angF > mConeInnerAngle) {
                attenuate = true;
                attNum    = angF - mConeInnerAngle;
                attDen    = mConeOuterAngle - mConeInnerAngle;
            }
            break;
        }
        default:
            break;
    }

    if (attenuate) {
        float att = 1.0f - attNum / attDen;
        volL *= att;
        volR *= att;
    }

    if (volL < 0.0f) {
        volL = 0.0f;
    } else if (volL > 1.0f) {
        volL = 1.0f;
    }
    if (volR < 0.0f) {
        volR = 0.0f;
    } else if (volR > 1.0f) {
        volR = 1.0f;
    }

    if (mSound) {
        int mix = (int)((double)(volL + volR) * mFrequency * 0.5);
        if (gSoundOwner && gAudioSettings.sirenPerCar) {
            LevelOwnedVoice(this, static_cast<Sound*>(mSound), volL, volR, mix);
        } else {
            UpdateSoundVoice(mSound, volL, volR, mix);
        }
    }
    return 1;
}
