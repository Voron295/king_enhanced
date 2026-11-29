#include "test/harness/SoundJournal.h"

#include "audio/Sound.h"
#include "audio/SoundChannel.h"
#include "audio/SoundGlobals.h"
#include "audio/SoundVoice.h"
#include "game/core/TheGame.h"
#include "test/harness/HarnessHooks.h"

#include <cstdarg>
#include <cstdio>

namespace harness {

namespace {

const int32 kSlotCount = 32;

double gSlotStart[kSlotCount] = {};

FILE* Journal() {
    static FILE* const file = IsActive() ? fopen(MapOutputFile("sound.log").c_str(), "w") : nullptr;
    return file;
}

double GameTime() {
    return gTheGame ? gTheGame->mTimePassed : 0.0;
}

double SampleSeconds(const SoundVoice* voice) {
    const platform::PcmFormat& format = gChannelTable[voice->mFileId].mFormat;
    const double bytesPerSecond       = static_cast<double>(format.mSampleRate) * format.mChannels * (format.mBitsPerSample / 8);
    return bytesPerSecond > 0.0 ? voice->mDataSize / bytesPerSecond : 0.0;
}

const char* SlotName(int32 slot) {
    const Sound* const sound = (slot >= 0 && slot < kSlotCount) ? gResSounds[slot] : nullptr;
    return (sound && sound->mName) ? sound->mName : "-";
}

} // namespace

void LogSoundFrame() {
    FILE* const file = Journal();
    if (!file) {
        return;
    }
    fprintf(file, "f %.3f\n", GameTime());
    for (int32 slot = 0; slot < kSlotCount; ++slot) {
        const SoundVoice* const voice = gResSounds[slot] ? SoundVoice::FindBySlot(slot) : nullptr;
        if (voice) {
            fprintf(file, "v %d %s %d %.4f %.4f %d\n", slot, SlotName(slot), voice->mFileId, voice->mVolL, voice->mVolR, voice->mFreqCur);
        }
    }
}

void LogSoundStart(int32 slot) {
    FILE* const file              = Journal();
    const SoundVoice* const voice = SoundVoice::FindBySlot(slot);
    if (!file || !voice || slot < 0 || slot >= kSlotCount) {
        return;
    }
    gSlotStart[slot] = GameTime();
    fprintf(file, "start %.3f %d %s %d %.3f\n", gSlotStart[slot], slot, SlotName(slot), voice->mFileId, SampleSeconds(voice));
}

void LogSoundCut(int32 slot) {
    FILE* const file              = Journal();
    const SoundVoice* const voice = SoundVoice::FindBySlot(slot);
    if (!file || !voice || slot < 0 || slot >= kSlotCount) {
        return;
    }
    const double now = GameTime();
    fprintf(file, "cut %.3f %d %s %d %.3f %.3f\n", now, slot, SlotName(slot), voice->mFileId, now - gSlotStart[slot], SampleSeconds(voice));
}

void LogSoundNote(const char* format, ...) {
    FILE* const file = Journal();
    if (!file) {
        return;
    }
    fprintf(file, "note %.3f ", GameTime());
    va_list args;
    va_start(args, format);
    vfprintf(file, format, args);
    va_end(args);
    fputc('\n', file);
}

} // namespace harness
