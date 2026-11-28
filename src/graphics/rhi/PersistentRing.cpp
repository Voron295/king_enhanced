#include "graphics/rhi/PersistentRing.h"

namespace rhi {

void PersistentRing::Init(uint32 storageSize, uint32 slotSize) {
    *this        = {};
    mStorageSize = storageSize;
    mSlotSize    = slotSize;
}

PersistentRing::Reservation PersistentRing::Reserve(uint32 offset, uint32 size) const {
    Reservation reservation;
    if (mSlotSize != 0) {
        size   = mSlotSize;
        offset = mWriteEnd + size > mStorageSize ? 0 : mWriteEnd;
    }
    reservation.mOffset  = offset;
    reservation.mSize    = size;
    reservation.mAdvance = offset >= mWriteEnd ? offset + size - mWriteEnd : mStorageSize - mWriteEnd + offset + size;
    const uint32 needed  = mFrameUsed + reservation.mAdvance;
    if (needed > mStorageSize) {
        reservation.mWait = Wait::AllWork;
    } else if (needed + mPrevUsed > mStorageSize) {
        reservation.mWait = Wait::PreviousFrame;
    } else if (needed + mPrevUsed + mBeforePrevUsed > mStorageSize) {
        reservation.mWait = Wait::FrameBeforePrevious;
    }
    return reservation;
}

void PersistentRing::Commit(const Reservation& reservation) {
    mFrameUsed += reservation.mAdvance;
    mWriteEnd = reservation.mOffset + reservation.mSize;
}

void PersistentRing::Release(Wait wait) {
    switch (wait) {
        case Wait::None:
            break;
        case Wait::AllWork:
            mFrameUsed = 0;
            [[fallthrough]];
        case Wait::PreviousFrame:
            mPrevUsed = 0;
            [[fallthrough]];
        case Wait::FrameBeforePrevious:
            mBeforePrevUsed = 0;
            break;
    }
}

} // namespace rhi
