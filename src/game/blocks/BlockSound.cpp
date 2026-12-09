#include "BlockSound.h"

#include "audio/Sound.h"
#include "game/world/NamedResourceStorage.h"
#include "io/GameFile.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <cmath>
#include <vector>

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

namespace {

struct HeardSound {
    BlockSound* mSound;
    Matrix mToView;
};

// Звуки, до которых дошёл обход света главного вида
std::vector<HeardSound> gHeardSounds;

} // namespace

// 0x5FADF0 - обход только отмечает звук слышимым; nodeMatrix - матрица узла в пространство
// камеры
int BlockSound::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (renderFlags & kDrawSkipSound) {
        return 0;
    }
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    gHeardSounds.push_back({this, *nodeMatrix});
    return 1;
}

void BlockSound::UpdateHeardVoices() {
    for (const HeardSound& heard : gHeardSounds) {
        heard.mSound->UpdateVoice(heard.mToView);
    }
    gHeardSounds.clear();
}

// Обновление голоса: строит стерео-панораму по двум "ушам"
// слушателя (ось X, разведённая поворотом на +-22.5 гр.) и затухание по mMode,
// затем UpdateSoundVoice(mSound, L, R, (L+R)*mFrequency*0.5).
// m - матрица узла в пространство камеры: ею переводятся позиция и направление звука.
// Каналы: L по левому уху, R по правому.
void BlockSound::UpdateVoice(const Matrix& m) {
    // Правое ухо = rotX(+22.5) * listenerDir; левое = rotX(-22.5) * (-listenerDir)
    Matrix rot;
    rot                 = Matrix::RotationZ(0.39269906f);
    Vector3 earRight    = rot.TransformPoint(gWorldRight);
    Vector3 negListener = {-gWorldRight.x, -gWorldRight.y, -gWorldRight.z};
    rot                 = Matrix::RotationZ(-0.39269906f);
    Vector3 earLeft     = rot.TransformPoint(negListener);

    float volL     = 0.0f;
    float volR     = 0.0f;
    bool attenuate = false;
    float attNum   = 0.0f;
    float attDen   = 1.0f;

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
                return; // за пределами слышимости - голос не обновляем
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
                return;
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
                return;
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
        UpdateSoundVoice(mSound, volL, volR, mix);
    }
}
