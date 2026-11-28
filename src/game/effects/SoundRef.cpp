#include "SoundRef.h"

#include "audio/SoundCopy.h"
#include "game/world/NamedResourceStorage.h"

// 0x4DD980
SoundRef::SoundRef(const char* name) {
    mSound = NamedResourceStorage::GetByName<Sound>(name);
}

// 0x4DD9A0. Копией с голосом владеет слот gResSounds (её удаляет ResetVoice),
// копию без голоса удаляем сразу
void SoundRef::PlayAt(Vector3 pos, double range, double volume) {
    if (mSound) {
        SoundCopy* const copy = new SoundCopy(mSound);
        copy->PlayPositional(pos, range, volume);
        if (!copy->mIsPlaying) {
            delete copy;
        }
    }
}
