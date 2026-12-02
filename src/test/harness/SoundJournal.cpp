#include "test/harness/SoundJournal.h"

#include "audio/Sound.h"
#include "audio/SoundChannel.h"
#include "audio/SoundGlobals.h"
#include "audio/SoundVoice.h"
#include "game/core/TheGame.h"
#include "game/world/Enclosure.h"
#include "platform/AudioDevice.h"
#include "test/harness/HarnessHooks.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <vector>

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

// sound.wav: float стерео, размеры в заголовке обновляются после каждой порции
const uint32 kCaptureChunk    = 4096;
const uint16 kWavFormatFloat  = 3;
const uint16 kCaptureChannels = 2;
const uint32 kWavHeaderBytes  = 44;
const long kWavRiffSizeOffset = 4;
const long kWavDataSizeOffset = 40;

void WriteU32(FILE* file, uint32 value) {
    fwrite(&value, sizeof(value), 1, file);
}

void WriteU16(FILE* file, uint16 value) {
    fwrite(&value, sizeof(value), 1, file);
}

void WriteWavHeader(FILE* file, uint32 sampleRate) {
    const uint16 frameBytes = static_cast<uint16>(kCaptureChannels * sizeof(float));
    fwrite("RIFF", 1, 4, file);
    WriteU32(file, kWavHeaderBytes - 8);
    fwrite("WAVEfmt ", 1, 8, file);
    WriteU32(file, 16);
    WriteU16(file, kWavFormatFloat);
    WriteU16(file, kCaptureChannels);
    WriteU32(file, sampleRate);
    WriteU32(file, sampleRate * frameBytes);
    WriteU16(file, frameBytes);
    WriteU16(file, static_cast<uint16>(8 * sizeof(float)));
    fwrite("data", 1, 4, file);
    WriteU32(file, 0);
}

// Смесь эффектов от первого кадра с идущим игровым временем до текущего момента часов прогона
void CaptureSoundFrame(FILE* journal) {
    const uint32 rate     = platform::AudioDevice::CaptureSampleRate();
    static FILE* file     = nullptr;
    static uint64 start   = 0;
    static uint64 written = 0;
    static std::vector<float> chunk(static_cast<size_t>(kCaptureChunk) * kCaptureChannels);
    if (rate == 0) {
        return;
    }
    if (!file) {
        // Загрузка и меню - в часах прогона, но не в игровом времени
        if (GameTime() <= 0.0) {
            return;
        }
        file = fopen(MapOutputFile("sound.wav").c_str(), "wb");
        if (!file) {
            return;
        }
        WriteWavHeader(file, rate);
        start = PerfCounter();
        if (journal) {
            fprintf(journal, "note %.3f wav start\n", GameTime());
        }
    }
    const uint64 due = (PerfCounter() - start) * rate / PerfFrequency();
    while (written < due) {
        const uint32 count = static_cast<uint32>((std::min)(due - written, static_cast<uint64>(kCaptureChunk)));
        platform::AudioDevice::ReadCapture(chunk.data(), count);
        fwrite(chunk.data(), sizeof(float) * kCaptureChannels, count, file);
        written += count;
    }
    const uint32 dataBytes = static_cast<uint32>(written * kCaptureChannels * sizeof(float));
    fseek(file, kWavRiffSizeOffset, SEEK_SET);
    WriteU32(file, kWavHeaderBytes - 8 + dataBytes);
    fseek(file, kWavDataSizeOffset, SEEK_SET);
    WriteU32(file, dataBytes);
    fseek(file, 0, SEEK_END);
    fflush(file);
}

const char* SlotName(int32 slot) {
    const Sound* const sound = (slot >= 0 && slot < kSlotCount) ? gResSounds[slot] : nullptr;
    return (sound && sound->mName) ? sound->mName : "-";
}

} // namespace

void LogSoundFrame() {
    FILE* const file = Journal();
    CaptureSoundFrame(file);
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

void LogSoundSpace(bool sampled, const Vector3& pos, const Enclosure& raw, float tunnel, float open) {
    static FILE* const file = IsActive() ? fopen(MapOutputFile("space.log").c_str(), "w") : nullptr;
    if (!file) {
        return;
    }
    fprintf(file, "s %.3f %d pos %.1f %.1f %.1f cover %.2f h %.1f left %.2f right %.2f wall %.1f raw %.2f/%.2f mix %.3f/%.3f\n", GameTime(), sampled ? 1 : 0, pos.x, pos.y, pos.z, raw.cover, raw.roofHeight, raw.left, raw.right, raw.wallDistance, raw.tunnel, raw.open, tunnel, open);
}

} // namespace harness
