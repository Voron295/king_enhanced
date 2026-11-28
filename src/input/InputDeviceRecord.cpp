#include "input/InputDeviceRecord.h"

#include "core/GameApp.h"
#include "input/InputDevices.h"
#include "input/InputManager.h"

#include <cstring>

InputDeviceRecord::InputDeviceRecord() {
    SetDefaults();
    gInputDevicesReady = 0;
}

void InputDeviceRecord::SetDefaults() {
    // Индексы gKeyEntries основных привязок 47 действий, -1 - без клавиши
    static const int16 kDefaultKeys[47] = {
        38, 37, 39, 40, 17, 65, 90, 88, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48, -1, -1, 86, 72, 66, 76, 36, 35, 46, 34, 77, 119, 120, 116, 117, 107, 109, 9, 113, 114, 87, 112, 84, 32, 8, 80, 115, -1, -1};

    const char* name;
    if (gGameApp.mLanguage == GameApp::kLangFrench) {
        name = "CLAVIER";
    } else if (gGameApp.mLanguage == GameApp::kLangRussian) {
        name = "\xD2\xEE\xEB\xFC\xEA\xEE \xEA\xEB\xE0\xE2\xE8\xE0\xF2\xF3\xF0\xE0"; // cp1251
    } else {
        name = "KEYBOARD only";
    }
    strcpy(mName, name);
    mJoyIndex = -1;

    for (int32 i = 0; i < 47; ++i) {
        mKeyBind[i]    = nullptr;
        mKeyBindAlt[i] = nullptr;
    }
    for (int32 i = 0; i < 47; ++i) {
        if (kDefaultKeys[i] >= 0) {
            mKeyBind[i] = &gKeyEntries[kDefaultKeys[i]];
        }
    }

    for (int32 i = 0; i < 3; ++i) {
        mAxisBind[i]    = nullptr;
        mAxisBindAlt[i] = nullptr;
    }
    mSteerAxesDiffer    = 0;
    mInputFromDevice1   = 0;
    mInputFromDevice2   = 0;
    mDeviceType         = 0;
    mPovBindingsEnabled = 4;
    for (int32 i = 0; i < 3; ++i) {
        mAxisInverted[i] = 1;
    }
}
