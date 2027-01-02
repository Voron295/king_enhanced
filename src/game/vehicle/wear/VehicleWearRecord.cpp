#include "game/vehicle/wear/VehicleWearRecord.h"

#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/ModelInstanceState.h"

#include <cmath>
#include <cstdio>

// 0x5893B0. NaN и значения вне [0, 1] не записываются; уровень усекается к нулю
void VehicleWearRecord::SetFraction(float v) {
    if (v >= 0.0f && !(v > 1.0f)) {
        mFraction = v;
        mValue    = static_cast<int32>(static_cast<double>(mSource) * v);
    }
}

void VehicleWearRecord::SetLevel(int32 level) {
    if (level >= 0 && level <= mSource) {
        mValue    = level;
        mFraction = static_cast<float>(static_cast<double>(level) / mSource);
    }
}

void VehicleWearRecord::AddWear(float amount) {
    const double fraction = amount * mRate + mFraction;
    mFraction             = static_cast<float>(fraction);
    // NaN-доля не ограничивается
    if (fraction > 1.0f) {
        mFraction = 1.0f;
    }
    mValue = static_cast<int32>(mSource * mFraction);
}

// 0x546840. У зоны FrontCenter, добитой до максимума (mValue == mSource), выставляется
// список 2 вместо уровня повреждения
void ApplyWearRecordsTable(ModelInstanceState& state, const VehicleWearRecord* records, int32 count) {
    if (records == nullptr) {
        return;
    }
    for (int32 i = 0; i < count; ++i) {
        if (i == kWearZoneFrontCenter && records[kWearZoneFrontCenter].mValue == records[kWearZoneFrontCenter].mSource) {
            state.SetList(records[kWearZoneFrontCenter].mDamageKeyBlock, 2);
        } else {
            state.SetList(records[i].mDamageKeyBlock, records[i].mValue);
        }
    }
}

// 0x546570
void BuildWearRecords(VehicleWearRecord** records, int32* count) {
    static const char kZoneNames[9][10] = {
        "1", "FC", "FR", "FL", "R", "L", "BR", "BL", "BC"};

    VehicleWearRecord* const recs = new VehicleWearRecord[9];
    for (int32 i = 0; i < 9; ++i) {
        recs[i].mSource         = 1;
        recs[i].mRate           = 0.05f;
        recs[i].mValue          = 0;
        recs[i].mFraction       = 0.0f;
        recs[i].mDamageKeyBlock = nullptr;
    }

    *records = recs;
    *count   = 9;

    for (int32 i = 0; i < *count; ++i) {
        recs[i].mValue          = 0;
        recs[i].mFraction       = 0.0f;
        recs[i].mDamageKeyBlock = nullptr;
    }

    for (int32 i = 0; i < *count; ++i) {
        char keyName[100];
        sprintf(keyName, "Damage%sKey", kZoneNames[i]);
        recs[i].mDamageKeyBlock = BlockContainer::FindBlockByName(nullptr, keyName);
        recs[i].mValue          = 0;
        recs[i].mFraction       = 0.0f;
    }

    recs[kWearZoneMain].mRate = 0.1f;
    for (int32 i = 2; i < 9; ++i) {
        recs[i].mRate = 0.1f;
    }
    recs[kWearZoneFrontCenter].mRate = 0.05f;

    recs[kWearZoneMain].mSource        = 4;
    recs[kWearZoneFrontCenter].mSource = 3;
    recs[kWearZoneFrontRight].mSource  = 3;
    recs[kWearZoneFrontLeft].mSource   = 3;
    recs[kWearZoneRight].mSource       = 1;
    recs[kWearZoneLeft].mSource        = 1;
    recs[kWearZoneBackRight].mSource   = 3;
    recs[kWearZoneBackLeft].mSource    = 3;
    recs[kWearZoneBackCenter].mSource  = 1;
}

// 0x589430. Полярности сравнений и точки округления значимы: близнец
// CarVBase::RepairDecayRecord отличается от этого тела, выравнивать их нельзя
int32 VehicleWearRecord::Repair(float* budget, float weight) {
    if (!(*budget < 0.0f) && !(*budget > 0.0f)) {
        return 0;
    }
    if (!(weight < 0.0f) && !(weight > 0.0f)) {
        mFraction = 0.0f;
        mValue    = 0;
        return 1;
    }

    const double product = (double)weight * (double)mFraction;
    const float cost     = (float)product;

    if (*budget > 0.0f) {
        const double absProduct = std::fabs(product);
        if (absProduct > *budget) {
            if (cost > 0.0f) { // округлённая копия
                const double v = (double)mFraction - (double)*budget / (double)weight;
                mFraction      = (float)v;
                if (!(v >= 0.0)) {
                    mFraction = 0.0f;
                }
            } else {
                const double v = (double)*budget / (double)weight + (double)mFraction;
                mFraction      = (float)v;
                if (v > 0.0) {
                    mFraction = 0.0f;
                }
            }
            mValue  = (int32)((double)mSource * (double)mFraction);
            *budget = 0.0f;
            return 1;
        }
        *budget   = (float)((double)*budget - absProduct);
        mFraction = 0.0f;
        mValue    = 0;
        return 0;
    }

    const double capacity = (1.0 - std::fabs((double)mFraction)) * (double)weight;
    if (std::fabs((double)*budget) < capacity) {
        // product <= 0 уходит в ветку сложения
        if (product > 0.0) { // полная точность
            const double v = (double)mFraction - (double)*budget / (double)weight;
            mFraction      = (float)v;
            if (v > 1.0) {
                mFraction = 1.0f;
            }
        } else {
            const double v = (double)*budget / (double)weight + (double)mFraction;
            mFraction      = (float)v;
            if (v < -1.0) {
                mFraction = -1.0f;
            }
        }
        mValue  = (int32)((double)mSource * (double)mFraction);
        *budget = 0.0f;
        return 1;
    }

    *budget   = (float)((double)*budget + std::fabs(capacity));
    mValue    = mSource;
    mFraction = (product > 0.0) ? 1.0f : -1.0f;
    return 0;
}
