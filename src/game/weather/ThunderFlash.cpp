#include "game/weather/ThunderFlash.h"

#include "audio/AudioSettings.h"
#include "audio/Sound.h"
#include "audio/SoundCopy.h"
#include "game/core/TheGame.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Material.h"

#include <cstring>

// Цвет палитры, сохранённый на время вспышки.
static uint8 gFlashSavedColor[4] = {};

// Индекс цвета в палитре, который вспышка перекрашивает в белёсый
static const int32 kFlashColorIndex = 8;

// 0x5A5090. Аргументы TaskMotion фиксированные: 7 кадров атласа 8x1, кадр 0.1 с, жизнь 0.7 с,
// taskId 100, один элемент свечения. Ширина столба - lifeTime вызывателя (20.0 у
// TaskThunders), высота - lifeTime * 4.
ThunderFlash::ThunderFlash(TheGame* game, BlockBase* host, Vector3 pos, double lifeTime, const char* materialName, const char* soundName)
    : TaskMotion(game, host, pos, (float)lifeTime, (float)(lifeTime * 4.0), materialName, 7, 8, 1, 0.1f, 0.7f, 100, 1) {
    // Материалу вспышки взводится NOF (не затуманивать). Поиск - по массиву материалов первого
    // модуля списка
    GameModule* const module = game->mGameModules;
    const int32 count        = module->mMaterialCount;
    int32 index              = 0;
    if (count > 0) {
        Material* m = module->mMaterials;
        for (;;) {
            if (strcmp(materialName, m->mName) == 0) {
                break;
            }
            ++index;
            ++m;
            if (index >= count) {
                break;
            }
        }
    }
    if (index < count) {
        module->mMaterials[index].mFlags |= MATERIAL_NOF;
    }

    mSound       = NamedResourceStorage::GetByName<Sound>(soundName);
    mSoundPlayed = 0;
    mSoundVolume = 0.8;
}

// 0x5A5590
void ThunderFlash::Process() {
    // Гром бьёт в конце жизни вспышки; NaN уводит мимо звука
    if (mTheGame->mGlobalRate + mElapsed >= mLifeTime) {
        if (!mSoundPlayed) {
            Sound* const snd = mSound;
            // Признак взводится ДО проверки указателя - при отсутствующем
            // ресурсе повторных попыток не будет
            mSoundPlayed = 1;
            if (snd) {
                const float volume = (float)(mSoundVolume * gAudioSettings.ambience);
                if (snd->mIsPlaying) {
                    // Образец грома длиннее промежутка между ударами: прежний раскат
                    // доигрывает своим голосом, новый идёт копией. Копией владеет слот gResSounds
                    SoundCopy* const copy = new SoundCopy(snd);
                    copy->Play(volume, volume);
                    if (!copy->mIsPlaying) {
                        delete copy;
                    }
                } else {
                    snd->Play(volume, volume);
                }
            }
        }
    }

    // Невиртуальный вызов базы
    TaskMotion::Process();

    // Подмена цвета палитры на время вспышки: кадр 0 запоминает и белит,
    // кадр 1 возвращает. Только в 16-битном режиме и вне режима intensity
    if (mRunCount == 0) {
        if ((mTheGame->mRenderFlags & kRenderIntensity) == 0 && mTheGame->GetDepth() == kDepth16) {
            RGB& color          = mTheGame->mGameModules->mPaletteTextures[0]->mColors[kFlashColorIndex];
            gFlashSavedColor[0] = color.r;
            gFlashSavedColor[1] = color.g;
            gFlashSavedColor[2] = color.b;
            color.r             = 0xEB;
            color.g             = 0xEB;
            color.b             = 0xFF;
        }
    } else if (mRunCount == 1) {
        if ((mTheGame->mRenderFlags & kRenderIntensity) == 0 && mTheGame->GetDepth() == kDepth16) {
            RGB& color = mTheGame->mGameModules->mPaletteTextures[0]->mColors[kFlashColorIndex];
            color.r    = gFlashSavedColor[0];
            color.g    = gFlashSavedColor[1];
            color.b    = gFlashSavedColor[2];
        }
    }
}
