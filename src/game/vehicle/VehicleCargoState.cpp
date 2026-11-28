#include "game/vehicle/VehicleCargoState.h"

#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/tech/TechData.h"

VehicleCargoState::VehicleCargoState(int32 techId)
    : mCargoBottomCenter(gTechData[techId].mCargoBottomCenter), mCargoPickLoad(gTechData[techId].mCargoPickLoad), mMassCapacity(gTechData[techId].mCargoPickLoad) {}

// NaN уходит в безопасную ветку: ранние выходы - на неположительном и NaN,
// клампы в хвосте - строгим `>` (NaN клампа не вызывает).
int32 VehicleCargoState::TransferLoad(float* pA, float* pB) {
    if (!(*pA > 0.0f) || !(*pB > 0.0f)) {
        mLoadedVolume = 0.0f;
        mLoadedMass   = 0.0f;
        mBallastMass  = mMinLoadMass;
        return 0;
    }

    mBallastMass = 0.0f;
    if (!(*pB >= mMinLoadMass)) {
        mBallastMass = (float)((double)mMinLoadMass - *pB);
    }
    const double pool = (double)*pB + mBallastMass;

    const float ratioA = (float)((double)mVolumeCapacity / *pA);
    const float ratioB = (float)((double)mMassCapacity / pool);

    // Пока обе доли >= 1, переносится всё (r = 1).
    double r      = 1.0f;
    int32 limited = 0;
    if (!(ratioA >= 1.0f) || !(ratioB >= 1.0f)) {
        if (!(ratioA >= ratioB)) {
            r       = ratioA;
            limited = 1;
        } else {
            r       = ratioB;
            limited = 2;
        }
    }

    mLoadedVolume      = (float)(r * *pA);
    const double moved = pool * r - mBallastMass; // в double до клампа
    mLoadedMass        = (float)moved;

    if (mLoadedVolume > mVolumeCapacity) { // NaN клампа не вызывает
        mLoadedVolume = mVolumeCapacity;
    }
    if (moved > (double)mMassCapacity) {
        mLoadedMass = mMassCapacity;
    }

    *pA                    = (float)((double)*pA - mLoadedVolume);
    *pB                    = (float)((double)*pB - mLoadedMass);
    mReservedSnapshotValue = 0;
    return limited;
}

// Ранние выходы - на неположительном и NaN, развилка по mMinLoadMass и клампы -
// строгим `>` (NaN уходит в else). Ранний выход ничего не пишет, в отличие от
// TransferLoad, который на том же месте зануляет три поля.
int32 VehicleCargoState::TransferLoadB(float* pA, float* pB) {
    if (!(*pA > 0.0f) || !(*pB > 0.0f)) {
        return 0;
    }

    if (*pB > mMinLoadMass) { // ordered: NaN уходит в else
        mLoadedMass  = (float)((double)mLoadedMass + mBallastMass);
        *pB          = (float)((double)*pB - mBallastMass);
        mBallastMass = 0.0f;
    } else {
        mBallastMass = (float)((double)mBallastMass - *pB);
        mLoadedMass  = (float)((double)mLoadedMass + *pB);
        *pB          = 0.0f;
    }

    // Доли берутся от остатка, а не от полной вместимости.
    const float ratioA = (float)(((double)mVolumeCapacity - mLoadedVolume) / *pA);
    const float ratioB = (float)(((double)mMassCapacity - mLoadedMass) / *pB);

    // Пока обе доли >= 1, переносится всё (r = 1).
    double r      = 1.0f;
    int32 limited = 0;
    if (!(ratioA >= 1.0f) || !(ratioB >= 1.0f)) {
        if (!(ratioA >= ratioB)) {
            r       = ratioA;
            limited = 1;
        } else {
            r       = ratioB;
            limited = 2;
        }
    }

    mLoadedVolume = (float)(r * *pA + mLoadedVolume);
    mLoadedMass   = (float)(r * *pB + mLoadedMass);

    if (mLoadedVolume > mVolumeCapacity) { // NaN клампа не вызывает
        mLoadedVolume = mVolumeCapacity;
    }
    if (mLoadedMass > mMassCapacity) {
        mLoadedMass = mMassCapacity;
    }

    mReservedSnapshotValue = 0;
    // Списывается ровно перенесённая доля входа, а не записанное в поля
    // (клампы выше на эти две строки не влияют).
    *pA = (float)((double)*pA - r * *pA);
    *pB = (float)((double)*pB - r * *pB);
    return limited;
}

// Работа только при fraction > 0 (NaN отсекается), кламп сверху - строгим `>`.
// mLoadedMass округляется во float, но разница считается от неокруглённого
// `rest`.
void VehicleCargoState::TransferLoadFraction(float fraction, float* outA, float* outB) {
    if (!(fraction > 0.0f)) {
        return;
    }
    if (fraction > 1.0f) {
        fraction = 1.0f;
    }

    *outA = (float)((double)fraction * mLoadedVolume);
    *outB = (float)((double)fraction * mLoadedMass);

    mLoadedVolume = (float)((double)mLoadedVolume - *outA);

    const double rest = (double)mLoadedMass - *outB;
    mLoadedMass       = (float)rest;
    if (!(rest >= (double)mMinLoadMass)) {
        mBallastMass = (float)((double)mMinLoadMass - rest);
    }
}

void VehicleCargoState::SetMassDataFields(float mass, float height, float square) {
    if (mHasMassData != 0) {
        ClearLoad();
    }
    // Остаток вместимости считается до того, как поля перезаписаны.
    const double capacityLeft = (double)mCargoPickLoad - mass;
    mBodyMass                 = mass;
    mHasMassData              = 1;
    mMassCapacity             = (float)capacityLeft;
    mLoadedMass               = 0.0f;
    mBallastMass              = mMinLoadMass;
    mLoadedVolume             = 0.0f;
    mVolumeCapacity           = (float)((double)height * square);
}

void VehicleCargoState::ClearLoad() {
    // Вызов только при mLoadedMass > 0 (NaN - нет).
    if (mLoadedMass > 0.0f) {
        ClearActiveLoad();
    }
    mHasMassData    = 0;
    mBodyMass       = 0.0f;
    mVolumeCapacity = 0.0f;
    mMassCapacity   = 0.0f;
}

void VehicleCargoState::ClearActiveLoad() {
    mLoadedMass            = 0.0f;
    mReservedSnapshotValue = 0.0f;
    mLoadedVolume          = 0.0f;
    mBallastMass           = 0.0f;
}
