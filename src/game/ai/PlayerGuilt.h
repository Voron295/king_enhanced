#pragma once

#include "core/common.h" // int32/uint8

#include <vector>

// PlayerGuilt и вложенный GuiltCharge - под-блоки "GILT" / "CGLT" записи игрока в
// сохранении и сетевом состоянии (AI_Player::mGuilt).

// Под-блок "CGLT": в поток идут 12 байт, mViolationMask первым.
struct GuiltCharge {
    // Биты mViolationMask - нарушения ПДД (тексты VIOLATION_*)
    enum : int32 {
        kViolationWrongSide        = 0x1,
        kViolationReverseGear      = 0x2,
        kViolationIllegalParking   = 0x4,
        kViolationCrossingFullLine = 0x8,
        kViolationChangingLane     = 0x10,
        kViolationNegligence       = 0x20
    };

    double mAmount;       // +0x00
    int32 mViolationMask; // +0x08

    // 0x472780
    void WriteInetData(std::vector<char>* out);

    // 0x472830
    void ReadInetData(char** data);
};

// Под-блок "GILT": два вложенных "CGLT", три double и три байта. Порядок в
// потоке не совпадает с порядком полей, double идут невыровненно.
struct PlayerGuilt {
    uint8 mHasContraband;      // +0x00
    uint8 mHasMafiaCargo;      // +0x01
    GuiltCharge mPoliceCharge; // +0x08
    GuiltCharge mMafiaDebt;    // +0x18
    double mSpeedingFine;      // +0x28
    double mRedLightFine;      // +0x30
    double mBriberyFine;       // +0x38
    uint8 mIsTractorStolen;    // +0x40

    // 0x472910
    void WriteInetData(std::vector<char>* out);

    // 0x472A50
    void ReadInetData(char** data);
};
