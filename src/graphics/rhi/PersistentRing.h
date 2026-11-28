#pragma once
#include "core/common.h"

namespace rhi {

// Учёт записи по кругу в постоянно отображённый буфер, который видеокарта
// читает с отставанием: запись двух прошлых кадров ещё может читаться
class PersistentRing {
public:
    // Что видеокарта должна закончить до записи; кадры считаются от записываемого
    enum class Wait : uint8 {
        None,
        // Кадр перед прошлым
        FrameBeforePrevious,
        // Прошлый кадр и всё до него
        PreviousFrame,
        // Вся отданная работа: кольцо пройдено за кадр целиком
        AllWork,
    };

    struct Reservation {
        uint32 mOffset {};
        uint32 mSize {};
        uint32 mAdvance {};
        Wait mWait {};
    };

    // slotSize != 0 - кольцо кусков: каждая запись занимает следующий кусок целиком
    void Init(uint32 storageSize, uint32 slotSize);

    // Место записи и ожидание, нужное до неё; место в кольце кусков выбирается здесь.
    // Ожидание касается всех колец владельца: после него каждое отпускается
    // Release, и только затем Commit
    Reservation Reserve(uint32 offset, uint32 size) const;
    void Commit(const Reservation& reservation);

    // Видеокарта закончила то, что требовало ожидание wait
    void Release(Wait wait);
    // Кадр отдан видеокарте
    void EndFrame() {
        mBeforePrevUsed = mPrevUsed;
        mPrevUsed       = mFrameUsed;
        mFrameUsed      = 0;
    }

    uint32 GetStorageSize() const { return mStorageSize; }
    uint32 GetSlotSize() const { return mSlotSize; }

private:
    uint32 mStorageSize {};
    uint32 mSlotSize {};
    // Сдвиги в байтах; m*Used - пройденное кольцом за текущий кадр и два прошлых
    uint32 mWriteEnd {};
    uint32 mFrameUsed {};
    uint32 mPrevUsed {};
    uint32 mBeforePrevUsed {};
};

} // namespace rhi
