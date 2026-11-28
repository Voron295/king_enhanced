#include "game/vehicle/NetVehIn.h"

#include "core/Log.h"
#include "game/vehicle/VehicleGlobals.h"
#include "math/EngineAxes.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

// 0x542200 - симметричный кламп угла к +-limit. NaN уходит в -limit; возврат - double
static double getMinAngle(float a, float limit) {
    if (!(a >= -limit)) {
        return -limit;
    }
    if (a <= limit) {
        return a;
    }
    return limit;
}

// 0x541E30 - упаковка снимка машины в mData. Курсор c идёт байтами с 10 (первые 10 байт - заголовок):
// короткий пакет = 24 + 3*mWheelCount == mComSize, полный = 34 + 3*mWheelCount == mVipSize.
// Упаковки байтов - байтовая арифметика: каждый шаг усечён до uint8
void NetVehIn::Put() {
    uint8* const buf = mData;

    // Заголовок: слово 0 - размер полного пакета, слово 1 - младшее слово mFormatVersion.
    // В коротком варианте слово 0 ниже перезаписывается фактическим счётчиком
    const uint16 w0 = static_cast<uint16>(mVipSize);
    const uint16 w1 = static_cast<uint16>(mFormatVersion);
    memcpy(buf + 0, &w0, sizeof(w0));
    memcpy(buf + 2, &w1, sizeof(w1));

    if (mCollisionDetail > 7) { // беззнаковое сравнение
        mCollisionDetail = 7;
    }
    mFlags = (mFlags & ~kFlagCollisionDetailMask) | (static_cast<int32>(mCollisionDetail) << kFlagCollisionDetailShift);
    memcpy(buf + 4, &mFlags, sizeof(mFlags));

    // Режимы 0..4, default оставляет 0
    uint8 mode = 0;
    switch (static_cast<uint32>(mFireState)) {
        case kFireNone:
            mode = 0;
            break;
        case kFireSmoulder:
            mode = 1;
            break;
        case kFireFlame:
            mode = 2;
            break;
        case kFireBurntOut:
            mode = 3;
            break;
        case kFireExtinguished:
            mode = 4;
            break;
        default:
            break;
    }

    // Дальше - байтовые сдвиги
    const int32 tilt = static_cast<int32>(static_cast<double>(mFireElapsed) * -0.25f);
    buf[8]           = static_cast<uint8>(mode - static_cast<uint8>(static_cast<uint8>(tilt) << 3));
    buf[9]           = mSteerByte;

    int32 c = 10;

    // --- пер-колёсный блок: 3 байта на колесо ------------------------------
    for (int32 i = 0; i < mWheelCount; ++i) {
        buf[c] = mSuspTravelByte[i];
        ++c;

        // Одно округление до float до клампа
        const float wrapped = static_cast<float>(WrapAnglePi(mWheelSpinAngle[i])); // "_NetVehIn:put 1"
        const int32 packed =
            static_cast<int32>(getMinAngle(wrapped, 3.1415927f) * 2047.0f * 0.3183098861837907) & 0x3FF;
        buf[c] = static_cast<uint8>(packed);
        ++c;
        buf[c] = static_cast<uint8>(packed >> 8);

        // Результат домешивается сверху в тот же байт
        const int32 lean = static_cast<int32>(getMinAngle(mWheelShake[i], 0.7f) * 10.0);
        buf[c]           = static_cast<uint8>(buf[c] | static_cast<uint8>(static_cast<uint8>(lean) << 2));
        ++c;
    }

    // --- четыре битовых флага в один байт ----------------------------------
    {
        uint8 b = mSupportOnSolid[3];
        b       = static_cast<uint8>((b << 1) | mSupportOnSolid[2]);
        b       = static_cast<uint8>((b << 1) | mSupportOnSolid[1]);
        b       = static_cast<uint8>((b << 1) | mSupportOnSolid[0]);
        buf[c]  = b;
        ++c;
    }

    // --- четыре разностных угла (mContactRefZ - mContactPoints[i].z) -----------------
    for (int32 i = 0; i < 4; ++i) {
        // Ровно одно округление до float
        const float delta   = static_cast<float>(static_cast<double>(mContactRefZ) -
                                               static_cast<double>(mContactPoints[i].z));
        const float wrapped = static_cast<float>(WrapAnglePi(delta)); // "_NetVehIn:put 6"
        // 3.1415901f - не pi во float
        buf[c] = static_cast<uint8>(
            static_cast<int32>(getMinAngle(wrapped, 3.1415901f) * 81.16908953746352));
        ++c;
    }

    // --- четыре нормали: по два байта (x, y) ---
    for (int32 i = 0; i < 4; ++i) {
        buf[c] = static_cast<uint8>(static_cast<int32>(getMinAngle(mContactNormals[i].x, 1.0f) * 127.0));
        ++c;
        buf[c] = static_cast<uint8>(static_cast<int32>(getMinAngle(mContactNormals[i].y, 1.0f) * 127.0));
        ++c;
    }

    buf[c] = static_cast<uint8>(static_cast<uint8>(mGearIndex << 4) + mContactMask);
    ++c;

    if ((mFlags & kFlagFullPacket) == 0) {
        // Короткий пакет: слово 0 заголовка = фактический счётчик.
        const uint16 count = static_cast<uint16>(c);
        memcpy(buf + 0, &count, sizeof(count));
        if (c != mComSize) {
            char str[100];
            sprintf(str, "_NetVehIn::put() : c(%d)>comsize(%d)", c, mComSize);
            WriteLogError(str);
        }
        return;
    }

    // --- хвост полного пакета ----------------------------------------------
    buf[c] = static_cast<uint8>(static_cast<int32>(getMinAngle(std::fabs(mSpeed), 100.0f) * 2.55));
    ++c;
    // Словная запись; адрес buf+c может быть нечётным - через memcpy
    {
        const int16 v = static_cast<int16>(
            static_cast<int32>(static_cast<double>(mOdometer) * 0.01f));
        memcpy(buf + c, &v, sizeof(v));
        c += 2;
    }
    buf[c] = static_cast<uint8>(static_cast<int32>(getMinAngle(mEngineRpm, 100.0f) * 2.55));
    ++c;
    buf[c] = static_cast<uint8>(static_cast<int32>(getMinAngle(mThrottle, 1.0f) * 255.0));
    ++c;
    buf[c] = static_cast<uint8>(static_cast<int32>(static_cast<double>(mFuelFraction) * 255.0));
    ++c;

    if (mEngineState < 0 || mEngineState > 7) {
        WriteLogError("_NetVehIn::put(): nr.engine_state<0||nr.engine_state>7");
    }
    {
        uint8 b = static_cast<uint8>(static_cast<uint8>(mGearboxDamageLevel << 4) |
                                     static_cast<uint8>(mEngineState));
        b       = static_cast<uint8>(b << 2);
        b       = static_cast<uint8>(b | (mIsAutoGearbox != 0 ? kEngineByteAutoGearbox : 0));
        b       = static_cast<uint8>(b | (mTirePunctureEvent != 0 ? kEngineByteTirePuncture : 0));
        b       = static_cast<uint8>(b | (mBreakdownEvent != 0 ? kEngineByteBreakdown : 0));
        buf[c]  = b;
        ++c;
    }
    buf[c] = static_cast<uint8>(mIsParkingBrakeOn != 0);
    ++c;
    buf[c] = static_cast<uint8>(static_cast<int32>(getMinAngle(mSkidPitch, 1.0f) * 255.0));
    ++c;
    buf[c] = static_cast<uint8>(static_cast<int32>(getMinAngle(mSkidIntensity, 1.0f) * 255.0));
    ++c;

    if (c > 58 || c != mVipSize) {
        char str[100];
        sprintf(str, "_NetVehIn::put() : c(%d)>NETVAR_SIZE(%d) || != vipsize(%d)", c, 58, mVipSize);
        WriteLogError(str);
    }
}

void NetVehIn::Get() {
    const uint8* const buf = mData;
    uint16 received;
    uint16 header;
    memcpy(&received, buf + 0, sizeof(received));
    memcpy(&header, buf + 2, sizeof(header));
    memcpy(&mFlags, buf + 4, sizeof(mFlags));
    mCollisionDetail = static_cast<uint8>((mFlags & kFlagCollisionDetailMask) >> kFlagCollisionDetailShift);
    mFireElapsed     = static_cast<float>((buf[8] >> 3) * 4);
    // Режимы 5..7 оставляют поле как было
    switch (buf[8] & 7) {
        case 0:
            mFireState = kFireNone;
            break;
        case 1:
            mFireState = kFireSmoulder;
            break;
        case 2:
            mFireState = kFireFlame;
            break;
        case 3:
            mFireState = kFireBurntOut;
            break;
        case 4:
            mFireState = kFireExtinguished;
            break;
        default:
            break;
    }
    mSteerByte = static_cast<int8>(buf[9]);

    int32 c = 10;
    for (int32 i = 0; i < mWheelCount; ++i) {
        mSuspTravelByte[i] = buf[c];
        const int32 packed = buf[c + 1] | (buf[c + 2] << 8);
        c += 3;
        mWheelSpinAngle[i] = static_cast<float>((packed & 0x3FF) * 0.0015347301678504117);
        mWheelShake[i]     = static_cast<float>(((packed >> 10) & 7) * 0.1);
    }

    for (int32 i = 0; i < 4; ++i) {
        mSupportOnSolid[i] = (buf[c] & (1 << i)) != 0 ? 1 : 0;
    }
    ++c;

    for (int32 i = 0; i < 4; ++i) {
        mContactPoints[i].z = static_cast<float>(mContactRefZ - buf[c] * 0.012319960784313725);
        ++c;
    }

    for (int32 i = 0; i < 4; ++i) {
        Vector3& n = mContactNormals[i];
        n.x        = static_cast<float>(static_cast<int8>(buf[c]) * 0.007874015748031496);
        n.y        = static_cast<float>(static_cast<int8>(buf[c + 1]) * 0.007874015748031496);
        c += 2;
        n.z = static_cast<float>(std::sqrt((std::max)(0.0, 1.0 - static_cast<double>(n.x) * n.x - static_cast<double>(n.y) * n.y)));
    }

    mGearIndex   = static_cast<uint8>(buf[c] >> 4);
    mContactMask = static_cast<uint8>(buf[c] & 0xF);
    ++c;

    char str[200];
    if ((mFlags & kFlagFullPacket) == 0) {
        if (c == received && c == mComSize) {
            return;
        }
        sprintf(str,
            "This version is incompatible with saved replay files \n"
            "or with others older versions in net game \n"
            " : (%d,%d,%d) (%d,%d)",
            c,
            received,
            mComSize,
            mFormatVersion,
            header);
        WriteLogError(str);
    }

    mSpeed = static_cast<float>(buf[c] * 0.39215686274509803);
    uint16 speed;
    memcpy(&speed, buf + c + 1, sizeof(speed));
    mOdometer           = static_cast<float>(speed * 100);
    mEngineRpm          = static_cast<float>(buf[c + 3] * 0.39215686274509803);
    mThrottle           = static_cast<float>(buf[c + 4] * 0.00392156862745098);
    mFuelFraction       = static_cast<float>(buf[c + 5] * 0.00392156862745098);
    const uint8 engine  = buf[c + 6];
    mBreakdownEvent     = engine & kEngineByteBreakdown;
    mTirePunctureEvent  = (engine >> 1) & 1;
    mEngineState        = (engine >> 2) & 7;
    mIsAutoGearbox      = (engine >> 5) & 1;
    mGearboxDamageLevel = engine >> 6;
    mIsParkingBrakeOn   = buf[c + 7] & 1;
    mSkidPitch          = static_cast<float>(buf[c + 8] * 0.00392156862745098);
    mSkidIntensity      = static_cast<float>(buf[c + 9] * 0.00392156862745098);
    c += 10;

    if (mVipSize > received) {
        sprintf(str,
            "This version is incompatible with saved replay files \n"
            "or with others older versions in net game \n"
            " : (c=%d,received=%d,vipsize=%d) (%d,%d)",
            c,
            received,
            mVipSize,
            mFormatVersion,
            header);
        WriteLogError(str);
    }
    if (c > 58 || c != mVipSize) {
        sprintf(str, "_NetVehIn::get() : c(%d)>NETVAR_SIZE(%d) || != vipsize(%d) || != receivedsize(%d)", c, 58, mVipSize, received);
        WriteLogError(str);
    }
}
