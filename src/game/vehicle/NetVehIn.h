#pragma once
#include "core/common.h"
#include "math/Vector3.h"

// Сетевой снимок состояния машины: Put() упаковывает его в пакет сети и записи,
// Get() разбирает у машины, чьё состояние приходит извне (сетевой пир или
// проигрывание записи). Короткий пакет - 24 + 3W байт, полный - 34 + 3W.

class NetVehIn {
public:
    // Именованные биты mFlags. Бит 0 - "полный" пакет; бит 17 - есть сцепленный полуприцеп
    enum : int32 {
        kFlagFullPacket          = 0x00001,
        kFlagGearShift           = 0x00002,
        kFlagLowBeam             = 0x00004,
        kFlagNight               = 0x00008, // горят габаритные огни
        kFlagHighBeam            = 0x00010,
        kFlagBrakeLight          = 0x00020,
        kFlagReverseLight        = 0x00040,
        kFlagCollisionDetailMask = 0x00380, // mCollisionDetail в битах 7..9
        kFlagEngineUnderLoad     = 0x00400,
        kFlagWheelVapor          = 0x08000,
        kFlagWheelVaporStrong    = 0x10000,
        kFlagHasTrailerCoupled   = 0x20000,
        kFlagUnused18            = 0x40000 // никто не взводит, в пакете всегда 0
    };
    enum : int32 {
        kFlagCollisionDetailShift = 7
    };
    // Биты байта состояния двигателя в хвосте полного пакета (mEngineState - в битах 2..4,
    // mGearboxDamageLevel - в битах 6..7)
    enum : int32 {
        kEngineByteBreakdown    = 0x01,
        kEngineByteTirePuncture = 0x02,
        kEngineByteAutoGearbox  = 0x20
    };

    // Значения mFireState
    enum : int32 {
        kFireNone         = 0,
        kFireSmoulder     = 1,
        kFireFlame        = 2, // горит с лампой пламени
        kFireBurntOut     = 3,
        kFireExtinguished = 4
    };

    int32 mFormatVersion {1};      // +0x00 - младшее слово уходит в mData[2..3]
    int32 mComSize {};             // +0x04 - размер КОРОТКОГО пакета (24 + 3*mWheelCount)
    int32 mVipSize {};             // +0x08 - размер ПОЛНОГО пакета (mComSize + 10)
    int32 mNetRecordId {};         // +0x0C - номер регистрируемого узла (SetupFromTechData)
    int32 mWheelCount {};          // +0x10 - Vehicle::mNumWheelSlots
    uint8 mData[58] {};            // +0x14 - сам пакет (NETVAR_SIZE = 58)
    int32 mFlags {};               // +0x50 - бит 0 = "полный" пакет; Put() домешивает mCollisionDetail << 7 и копирует в mData[4..7]
    uint8 mCollisionDetail {};     // +0x54 - Put() клампит к 7; ctor Vehicle кладёт MovingBox::mBoxCollisionDetail
    float mFireElapsed {};         // +0x58
    int32 mFireState {kFireNone};  // +0x5C - режим 0..4 (прочее Put() пишет как 0)
    int8 mSteerByte {};            // +0x60
    uint8 mSuspTravelByte[8] {};   // +0x61 - восемь байтовых флагов (пер-колёсные)
    float mWheelSpinAngle[8] {};   // +0x6C - угол колеса #1 (свёртка 2pi, 10 бит)
    float mWheelShake[8] {};       // +0x8C - угол колеса #2 (кламп +-0.7, 6 бит)
    float mOdometer {};            // +0xAC
    float mSpeed {};               // +0xB0
    float mEngineRpm {};           // +0xB4
    float mThrottle {};            // +0xB8
    uint8 mGearIndex {1};          // +0xBC
    uint8 mContactMask {};         // +0xBD - маска опор с контактом (make_vehIn, бит на опору)
    uint8 mSupportOnSolid[4] {};   // +0xBE - четыре битовых флага; Put() пакует их в один байт, старший - [3]
    float mContactRefZ {-0.5f};    // +0xC4 - InitFromTechData перезаписывает: mRs[0].z - mSuspensionOffset[0]
    Vector3 mContactPoints[4] {};  // +0xC8 - точки контакта опор в системе кузова (в Put() берётся .z)
    Vector3 mContactNormals[4] {}; // +0xF8 - нормали контакта опор в системе кузова (в Put() .x и .y)
    float mFuelFraction {1.0f};    // +0x128
    int32 mBreakdownEvent {};      // +0x12C
    int32 mTirePunctureEvent {};   // +0x130
    int32 mEngineState {};         // +0x134 - допустимо 0..7
    int32 mIsAutoGearbox {1};      // +0x138
    int32 mGearboxDamageLevel {};  // +0x13C
    int32 mIsParkingBrakeOn {};    // +0x140
    float mSkidPitch {};           // +0x144
    float mSkidIntensity {};       // +0x148
    float mTotalWear {};           // +0x14C - износ, RunFromNetState копирует в Vehicle::mDashTotalWear

    // 0x541930
    NetVehIn() = default;

    // 0x541E30 - упаковать состояние в mData
    void Put();

    // 0x541A80 - распаковать mData, зеркало Put
    void Get();
};
