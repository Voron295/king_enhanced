#pragma once

#include "core/IntTypes.h"
#include "platform/AudioStream.h"
#include "platform/AudioVoice.h"

#include <memory>

namespace platform {

// Формат несжатого PCM. 8 бит - беззнаковые, 16 бит - знаковые.
// mBlockAlign и mBytesPerSecond берутся из заголовка файла как есть.
struct PcmFormat {
    uint32 mSampleRate     = 0;
    uint32 mBytesPerSecond = 0;
    uint16 mChannels       = 0;
    uint16 mBlockAlign     = 0;
    uint16 mBitsPerSample  = 0;
};

// Устройство вывода звуковых эффектов. Звук глохнет, пока окно игры не в
// фокусе: слой окна сообщает об этом через SetFocusMuted.
class AudioDevice {
public:
    // Разовая проба: есть ли устройство и какой формат вывода оно держит.
    static bool Probe();
    // Открыть устройство после удачной пробы.
    static bool Open();
    static void Close();
    // Close и выгрузка библиотеки бэкенда; следующей нужна снова Probe.
    static void Unload();
    static bool IsOpen();

    // Мастер-громкость эффектов, амплитуда 0..1. Get возвращает false без
    // устройства; значение может быть квантовано бэкендом.
    static bool GetMasterVolume(double* amplitude);
    static void SetMasterVolume(float amplitude);

    static void SetFocusMuted(bool muted);
    // Приложение ушло в фон или вернулось: устройства вывода встают и
    // запускаются заново
    static void SetSuspended(bool suspended);

    // nullptr - без открытого устройства или при отказе бэкенда. reflected - звук отражают
    // стены вокруг слушателя (SetSpaceMix)
    static std::unique_ptr<AudioVoice> CreateVoice(const PcmFormat& format, const void* pcm, uint32 bytes, bool reflected);
    // Доли тоннеля и полуоткрытого места вокруг слушателя (улица, выемка, проезд под
    // мостом), 0..1; обе 0 - звук без отражений
    static void SetSpaceMix(float tunnel, float open);
#ifdef KING_TEST_HARNESS
    // Запись харнесса: частота стерео-смеси эффектов; 0 - записи нет
    static uint32 CaptureSampleRate();
    // Следующие count кадров смеси, float стерео
    static void ReadCapture(float* frames, uint32 count);
#endif

    // Работает и без Open: тогда бэкенд поднимает своё устройство на время
    // жизни потока. queueBytes - ёмкость очереди Push.
    static std::unique_ptr<AudioStream> CreateStream(const PcmFormat& format, uint32 queueBytes);
};

} // namespace platform
