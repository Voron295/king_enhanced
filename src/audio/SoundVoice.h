#pragma once
#include "core/common.h"
#include "platform/AudioVoice.h"

#include <memory>

// Движок звуковых голосов: голоса живут в двусвязном списке по убыванию mPriority
// (gVoiceHead/gVoiceTail). Вывод - голос platform::AudioDevice, создаётся на каждый
// реальный старт.

// 0x652E20 - один играющий голос.
class SoundVoice {
public:
    void* mWaveData;                               // PCM (копия mWaveData канала)
    uint32 mDataSize;                              // размер PCM
    int32 mState {};
    SoundVoice* mNext {};                          // следующий (к хвосту)
    SoundVoice* mPrev {};                          // предыдущий (к голове)
    int32 mHandle;                                 // слот gResSounds; идёт в completion-callback
    float mVolL;                                   // громкость L [0..1]
    float mVolR;                                   // громкость R [0..1]
    int16 mPriority;                               // ключ сортировки списка
    int32 mLoop;
    int32 mFreqCur;                                // текущая частота (питч)
    int32 mFreqBase;                               // номинальная частота (делитель питча)
    int32 mFileId;                                 // индекс канала в gChannelTable
    std::unique_ptr<platform::AudioVoice> mOutput; // nullptr - не запущен

    // 0x605170 - заполняет поля, вставляет в список, ставит частоту из формата.
    // loop - байт: вызывающий передаёт mFlags в младшем байте, старшие - мусор.
    SoundVoice(int32 fileId, int32 handle, float volL, float volR, int16 priority, uint8 loop);

    virtual ~SoundVoice() = default;                                  // 0x605200
    virtual int Play();                                               // 0x6053D0
    virtual int UpdateParams(float volL, float volR, int16 priority); // 0x6054A0
    virtual int SetFreqPermille(int permille);                        // 0x6055C0
    virtual int GetFreqPermille();                                    // 0x605630
    virtual int StopBuffer();                                         // 0x605510
    virtual int ReleaseBuffer();                                      // 0x6054F0
    virtual int IsPlaying();                                          // 0x605520

    int RealStart();                                                  // 0x605280 - создать голос вывода (копия PCM) и играть
    int ApplyPriority();                                              // 0x605460 - применить приоритет к backend
    void InsertSorted();                                              // 0x6040A0 - вставка в список по mPriority (по убыванию)
    void UnlinkNoLock();                                              // изъятие из списка без блокировки и без delete

    static SoundVoice* FindBySlot(int handle);                        // 0x604250
    static int Tick();                                                // 0x605550
    static void GC();                                                 // 0x605120
    static SoundVoice* PickReady(uint16 threshold);                   // 0x605400
};

int SoundVoice_Start(int fileId, int slot, float volL, float volR, int priority, int loop); // 0x604E90
int SoundVoice_Update(int slot, float volL, float volR, int a4);                            // 0x604F70
int SoundVoice_SetFreq(int slot, int permille);                                             // 0x604FA0
void SoundVoice_Stop(int slot);                                                             // 0x604F50
int SoundVoice_UnloadFile(int fileId);                                                      // 0x604E40
// 0x604DE0 - остановить все голоса и дренировать стрим-список
void SoundVoice_StopAllAndDrainStreams();
// 0x604300 - удалить узлы стрим-списка с данным fileId.
void SoundStream_StopByFileId(int fileId);
