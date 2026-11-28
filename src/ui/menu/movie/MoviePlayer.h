#pragma once
#include "core/common.h"
#include "io/AviFile.h"
#include "platform/AudioDevice.h"
#include "platform/VideoDecoder.h"

#include <atomic>
#include <memory>
#include <thread>
#include <vector>

// MoviePlayer - проигрыватель AVI: контейнер - AviFile, кадры - platform::VideoDecoder,
// звук - очередь platform::AudioStream, которую дозаливает свой поток подкачки.
// Самостоятельным экраном не является: живёт полем ScreenElementMovie.

class MoviePlayer {
public:
    // mState
    enum : int32 {
        kStateClosed  = 0,
        kStateStopped = 1,
        kStatePlaying = 2,
    };

    // Биты mPlayFlags
    enum : int32 {
        kPlayStretch   = 0x1, // растянуть кадр на заданный размер
        kPlayLoopAudio = 0x2, // звук по концу файла идёт сначала
    };

    // mMode - аргумент PlayMovie
    enum : int32 {
        kModeIntro      = 0, // \Kotr.avi
        kModeDemo       = 1, // \KotrDemo.avi
        kModeGameOver   = 2,
        kModeCareerWon  = 3,
        kModeBankrupt   = 4,
        kModeInGameClip = 5, // ролик посреди игры, затем возврат в неё
        kModeNewGame    = 6, // \KotrNewgame.avi
    };

    int32 mFrameIndex = 0; // ScreenElementMovie::Play сбрасывает в 0
    int32 mMode       = 0; // kMode*

    MoviePlayer() = default;
    ~MoviePlayer() { Close(); }
    MoviePlayer(const MoviePlayer&)            = delete;
    MoviePlayer& operator=(const MoviePlayer&) = delete;

    // Остановить, освободить буфера, файл и распаковщик.
    void Close();

    // Открыть .avi: контейнер, распаковщик кадров в BGR 24 и формат звука
    // (если в файле есть аудио). Возврат 0 - успех, иначе 1.
    int32 Open(const char* path, int32 playFlags);

    // Перевести в состояние "открыт и остановлен" со сбросом позиций.
    // Возврат 2 - плеер закрыт, иначе 0.
    int32 Stop();

    // Догнать кадр по времени и вывести его в кадр игры. Возврат 2 - плеер
    // закрыт, 1 - ролик кончился, 0 - кадр выведен.
    int32 DecodeFrame(int32 x, int32 y, uint32 width, uint32 height);

private:
    // Прочитать кадр index и распаковать. Возврат 0 - успех, 1 - сбой.
    int32 ReadVideoFrame(int32 index);

    // Вывести распакованный кадр в кадр игры: 16-битные режимы 565/555, с
    // масштабированием при mPlayFlags & kPlayStretch.
    void BlitFrame(int32 x, int32 y, uint32 width, uint32 height);

    void ResetPositions();

    // Прочитать до *ioSize байт звука с текущей позиции подкачки; в *ioSize
    // возвращается прочитанное.
    int32 ReadAudio(uint8* dst, uint32* ioSize);

    // Звук запускается с первым кадром и гасится при выходе из kStatePlaying.
    // Поток подкачки живёт только между ними, и пока он жив, позиции звука
    // и mSound трогает только он.
    void StartAudio();
    void StopAudio();
    void AudioThread();
    // Долить очередь звука до mAudioLeadBytes.
    void FeedAudio();

    AviFile mFile;
    const AviStream* mVideo = nullptr;
    const AviStream* mAudio = nullptr;
    std::unique_ptr<platform::VideoDecoder> mDecoder;
    std::vector<uint8> mSrcFrame; // сжатый кадр из файла
    std::vector<uint8> mFrame;    // распакованный кадр, BGR 24 снизу вверх
    uint32 mFrameWidth  = 0;
    uint32 mFrameHeight = 0;
    uint32 mFrameStride = 0;

    platform::PcmFormat mAudioFormat;
    uint32 mAudioLeadBytes = 0; // запас звука в очереди - секунда
    std::unique_ptr<platform::AudioStream> mSound;
    std::vector<uint8> mAudioScratch;
    uint32 mAudioCarry = 0; // хвост mAudioScratch, не принятый очередью
    std::thread mAudioThread;
    std::atomic<bool> mAudioQuit {};

    int32 mVideoFrame     = 0;   // следующий кадр видео к распаковке
    int32 mAudioChunk     = 0;   // текущий аудиочанк подкачки
    uint32 mAudioChunkPos = 0;   // сколько байт текущего чанка уже прочитано
    int32 mState          = kStateClosed;
    double mStartTime     = 0.0; // GameTimeMs() старта проигрывания
    double mFrameRate     = 0.0; // dwRate / dwScale видеопотока
    int32 mPlayFlags      = 0;   // kPlay*
};
