#include "audio/SoundCopy.h"

// 0x4DDA40
SoundCopy::SoundCopy(const Sound* source)
    : Sound("Copy Sound", source->m_dFileId, 0) {
}

// 0x4DDA90
void SoundCopy::ResetVoice() {
    Sound::ResetVoice();
    delete this;
}
