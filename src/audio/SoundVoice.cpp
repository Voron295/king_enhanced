#include "SoundVoice.h"

#include "SoundChannel.h"
#include "SoundFile.h"
#include "audio/AudioSettings.h"
#include "audio/SoundGlobals.h"
#include "platform/AudioDevice.h"

#include <cmath>
#include <cstring>

#ifdef KING_TEST_HARNESS
#include "test/harness/SoundJournal.h"
#endif

static SoundVoice* gVoiceHead = nullptr; // 0x724154 - голова списка (к хвосту через mNext)
static SoundVoice* gVoiceTail = nullptr; // 0x724158 - хвост

// Узел стрим-списка 0x72415C. Вставок в список нет - он всегда пуст.
class SoundStreamNode {
public:
    virtual ~SoundStreamNode() {}
    virtual void Vf1()  = 0;
    virtual void Vf2()  = 0; // перед удалением по fileId
    virtual void Stop() = 0;
    SoundStreamNode* mNext {};
    int32 mFileId {};
    platform::AudioVoice* mOutput {};
};

static SoundStreamNode* gStreamHead = nullptr; // 0x72415C

static void EnterCS() {
    gVoiceCS.lock();
}
static void LeaveCS() {
    gVoiceCS.unlock();
}

// 0x605430 - найти запущенный голос с минимальным приоритетом ниже
// порога (для перехвата канала более приоритетным голосом).
static SoundVoice* PickStartedBelow(uint16 threshold) {
    SoundVoice* best = nullptr;
    for (SoundVoice* v = gVoiceHead; v; v = v->mNext) {
        if (v->mOutput && (uint16)v->mPriority < threshold) {
            best      = v;
            threshold = (uint16)v->mPriority;
        }
    }
    return best;
}

// 0x605170. loop - байт: вызывающий передаёт mFlags в младшем байте, старшие - мусор;
// int32 сделал бы голос вечно "looping".
SoundVoice::SoundVoice(int32 fileId, int32 handle, float volL, float volR, int16 priority, uint8 loop) {
    SoundChannel& ch = gChannelTable[fileId];
    mWaveData        = ch.mWaveData;
    mDataSize        = ch.mDataSize;
    mHandle          = handle;
    mVolL            = volL;
    mVolR            = volR;
    mPriority        = priority;
    mLoop            = loop;
    mFileId          = fileId;
    int32 freq       = (int32)ch.mFormat.mSampleRate;
    mFreqCur         = freq;
    mFreqBase        = freq;

    InsertSorted();
}

// 0x6040A0 - вставка в список по mPriority (по убыванию), под мьютексом.
void SoundVoice::InsertSorted() {
    EnterCS();
    SoundVoice* cur  = gVoiceHead;
    SoundVoice* prev = nullptr;
    bool append      = false;
    if (cur) {
        while ((uint16)cur->mPriority >= (uint16)mPriority) {
            prev = cur;
            cur  = cur->mNext;
            if (!cur) {
                append = true;
                break;
            }
        }
        if (!append) {
            mPrev = prev;
            mNext = cur;
            if (prev) {
                prev->mNext = this;
            } else {
                gVoiceHead = this;
            }
            cur->mPrev = this;
            LeaveCS();
            return;
        }
    }
    mNext      = nullptr;
    mPrev      = prev;
    gVoiceTail = this;
    if (!prev) {
        gVoiceHead = this;
    } else {
        prev->mNext = this;
    }
    LeaveCS();
}

// Изъятие из списка без блокировки и без delete
void SoundVoice::UnlinkNoLock() {
    if (this == gVoiceTail) {
        gVoiceTail = mPrev;
    } else {
        mNext->mPrev = mPrev;
    }
    if (this == gVoiceHead) {
        gVoiceHead = mNext;
    } else {
        mPrev->mNext = mNext;
    }
}

// 0x604250 - найти голос по handle (слот gResSounds).
SoundVoice* SoundVoice::FindBySlot(int handle) {
    for (SoundVoice* v = gVoiceHead; v; v = v->mNext) {
        if (v->mHandle == handle) {
            return v;
        }
    }
    return nullptr;
}

// 0x605400 - незапущенный голос с максимальным приоритетом выше порога.
SoundVoice* SoundVoice::PickReady(uint16 threshold) {
    SoundVoice* best = nullptr;
    for (SoundVoice* v = gVoiceHead; v; v = v->mNext) {
        if (!v->mOutput && (uint16)v->mPriority > threshold) {
            best      = v;
            threshold = (uint16)v->mPriority;
        }
    }
    return best;
}

// 0x605460 - перехват канала по приоритету.
int SoundVoice::ApplyPriority() {
    if (mOutput) {
        // Есть более приоритетный незапущенный голос - уступаем ему
        if (PickReady((uint16)mPriority)) {
            mOutput->Stop();
        }
        return 0;
    }
    // Нет буфера: перехватываем канал у менее приоритетного запущенного голоса
    SoundVoice* victim = PickStartedBelow((uint16)mPriority);
    if (victim) {
        return victim->StopBuffer();
    }
    return 0;
}

// 0x605280 - реальный старт. При отказе голос остаётся в списке без вывода и
// будет переспрошен на следующем тике.
int SoundVoice::RealStart() {
    const SoundChannel& ch = gChannelTable[mFileId];
    const SoundFile* file  = (mFileId >= 0 && mFileId < gSoundFilesCount) ? gSoundFiles[mFileId] : nullptr;
    const bool reflected   = gAudioSettings.reverb && file && file->mReflected;
    mOutput                = platform::AudioDevice::CreateVoice(ch.mFormat, mWaveData, mDataSize, reflected);
    if (!mOutput) {
        return 0;
    }
    mOutput->SetGains(mVolL, mVolR);
    mOutput->Play(mLoop != 0);
    return 1;
}

// 0x6053D0 - старт голоса: GC мёртвых -> реальный старт.
int SoundVoice::Play() {
    EnterCS();
    GC();
    int r = RealStart();
    if (r) {
        gSoundState = kSoundPlaying;
    }
    LeaveCS();
    return r;
}

// 0x6054A0 - обновить громкости/приоритет играющего голоса.
int SoundVoice::UpdateParams(float volL, float volR, int16 priority) {
    mVolR     = volR;
    mVolL     = volL;
    mPriority = priority;
    if (mOutput) {
        mOutput->SetGains(mVolL, mVolR);
    }
    return ApplyPriority();
}

// Границы частоты голоса DirectSound 3-5 (DSBFREQUENCY_MIN / DSBFREQUENCY_MAX)
static const int32 kFreqMin = 100;
static const int32 kFreqMax = 100000;

// 0x6055C0 - установить питч (permille от номинала).
int SoundVoice::SetFreqPermille(int permille) {
    if (permille == 1000) {
        mFreqCur = mFreqBase;
        if (mOutput) {
            mOutput->SetFrequency(0);
            return 0;
        }
        return mFreqBase;
    }
    uint32 f = (uint32)permille * (uint32)mFreqBase / 1000u;
    mFreqCur = (int32)f;
    if ((uint32)mFreqCur > kFreqMax) {
        mFreqCur = kFreqMax;
    }
    if ((uint32)mFreqCur < kFreqMin) {
        mFreqCur = kFreqMin;
    }
    if (mOutput) {
        mOutput->SetFrequency((uint32)mFreqCur);
        return 0;
    }
    return mFreqCur;
}

// 0x605630 - получить питч (permille от номинала).
int SoundVoice::GetFreqPermille() {
    if (mOutput) {
        uint32 hz = 0;
        if (mOutput->GetFrequency(&hz)) {
            mFreqCur = (int32)hz;
        }
    }
    return (int)((uint32)(1000 * mFreqCur) / (uint32)mFreqBase);
}

// 0x605510 - стоп вывода (без освобождения).
int SoundVoice::StopBuffer() {
    if (mOutput) {
        mOutput->Stop();
    }
    return 0;
}

// 0x6054F0 - освободить вывод.
int SoundVoice::ReleaseBuffer() {
    mOutput.reset();
    return 0;
}

// 0x605520 - играет ли голос (без вывода считается "играющим" = 1).
int SoundVoice::IsPlaying() {
    if (!mOutput) {
        return 1;
    }
    return mOutput->IsPlaying() ? 1 : 0;
}

// 0x605120 - GC: чистка мёртвых стриминговых узлов, затем прогон tick голосов.
void SoundVoice::GC() {
    SoundStreamNode* node = gStreamHead;
    while (node) {
        platform::AudioVoice* const output = node->mOutput;
        if (!output || output->IsPlaying()) {
            node = node->mNext;
        } else {
            node->Stop();
            SoundStreamNode* const next = node->mNext;
            delete node;
            node = next;
        }
    }
    Tick();
}

// 0x605550 - tick: снять доигравшие голоса (callback + Release + удаление).
// Хвостовой проход с порогом 0xFFFF пуст: word-приоритет его не достигает.
int SoundVoice::Tick() {
    SoundVoice* v = gVoiceHead;
    while (v) {
        if (v->IsPlaying()) {
            v = v->mNext;
        } else {
            if (gVoiceFreedCb) {
                gVoiceFreedCb(v->mHandle);
            }
            v->ReleaseBuffer();
            if (v->mLoop) {
                v = v->mNext;
            } else {
                SoundVoice* nx = v->mNext;
                EnterCS();
                v->UnlinkNoLock();
                LeaveCS();
                delete v;
                v = nx;
            }
        }
    }
    while (SoundVoice* r = PickReady(0xFFFF)) {
        r->RealStart();
    }
    return 0;
}

// 0x604120 - остановить голос по слоту (+ снять зацикливание, удалить).
static void StopBySlot(int slot) {
    SoundVoice* v = SoundVoice::FindBySlot(slot);
    if (!v) {
        return;
    }
#ifdef KING_TEST_HARNESS
    if (v->IsPlaying()) {
        harness::LogSoundCut(slot);
    }
#endif
    EnterCS();
    v->mLoop = 0;
    v->ReleaseBuffer();
    v->UnlinkNoLock();
    LeaveCS();
    delete v;
}

// 0x604200 - остановить и удалить все голоса.
static void StopAll() {
    EnterCS();
    SoundVoice* v = gVoiceHead;
    while (v) {
        v->ReleaseBuffer();
        gVoiceHead = v->mNext;
        delete v;
        v = gVoiceHead;
    }
    LeaveCS();
    gVoiceTail = nullptr;
}

// 0x604270 - остановить все голоса данного файла (по mWaveData канала).
static void StopAllByFileId(int fileId) {
    void* wave = gChannelTable[fileId].mWaveData;
    EnterCS();
    SoundVoice* v = gVoiceHead;
    while (v) {
        if (v->mWaveData == wave) {
            v->ReleaseBuffer();
            SoundVoice* nx = v->mNext;
            v->UnlinkNoLock();
            delete v;
            v = nx;
        } else {
            v = v->mNext;
        }
    }
    LeaveCS();
}

// 0x604DE0 - остановить и удалить все голоса и дренировать стрим-список
// (он всегда пуст).
void SoundVoice_StopAllAndDrainStreams() {
    StopAll();
    EnterCS();
    while (SoundStreamNode* node = gStreamHead) {
        node->Stop();
        if (!gStreamHead) {
            break;
        }
        delete gStreamHead; // dtor выцепляет узел
    }
    LeaveCS();
}

// 0x604E90 - старт голоса (публичная точка).
int SoundVoice_Start(int fileId, int slot, float volL, float volR, int priority, int loop) {
    if (fileId >= (int)(uint16)gChannelCount || slot == -1 || gChannelTable[fileId].mWaveData == nullptr) {
        SoundVoice::GC();
        return 0;
    }

    SoundVoice* existing = SoundVoice::FindBySlot(slot);
    if (existing) {
        if (existing->IsPlaying()) {
            SoundVoice::GC();
            return 0;
        }
        existing->ReleaseBuffer();
        if (existing->mLoop) {
            SoundVoice::GC();
            return 0;
        }
        // unlink + delete
        EnterCS();
        existing->UnlinkNoLock();
        LeaveCS();
        delete existing;
    }

    SoundVoice* v    = new SoundVoice(fileId, slot, volL, volR, (int16)priority, static_cast<uint8>(loop));
    const int result = v->Play();
#ifdef KING_TEST_HARNESS
    harness::LogSoundStart(slot);
#endif
    return result;
}

// 0x604F70 - обновить параметры играющего голоса.
int SoundVoice_Update(int slot, float volL, float volR, int a4) {
    SoundVoice* v = SoundVoice::FindBySlot(slot);
    if (v) {
        return v->UpdateParams(volL, volR, (int16)a4);
    }
    return 0;
}

// 0x604FA0 - питч голоса по слоту.
int SoundVoice_SetFreq(int slot, int permille) {
    SoundVoice* v = SoundVoice::FindBySlot(slot);
    if (v) {
        return v->SetFreqPermille(permille);
    }
    return 0;
}

// 0x604F50 - остановить голос по слоту (-1 = все).
void SoundVoice_Stop(int slot) {
    if (slot == -1) {
        StopAll();
    } else {
        StopBySlot(slot);
    }
}

// 0x604300. Список всегда пуст, тело не исполняется.
void SoundStream_StopByFileId(int fileId) {
    SoundStreamNode* node = gStreamHead;
    while (node) {
        SoundStreamNode* const next = node->mNext;
        if (node->mFileId == fileId) {
            EnterCS();
            node->Vf2();
            delete node;
            LeaveCS();
        }
        node = next;
    }
}

// 0x604E40 - выгрузить звуковой файл.
int SoundVoice_UnloadFile(int fileId) {
    int count = (uint16)gChannelCount;
    if (fileId >= count) {
        return count;
    }
    if (gChannelTable[fileId].mWaveData == nullptr) {
        return count;
    }
    StopAllByFileId(fileId);
    SoundStream_StopByFileId(fileId);
    gChannelTable[fileId].Unload();
    return count;
}
