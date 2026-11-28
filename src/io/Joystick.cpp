#include "Joystick.h"

#include "core/Log.h"
#include "input/InputPoll.h" // gCurrentJoyIndex, gJoyDeviceCaps
#include "io/FfbEffectList.h"
#include "io/GamepadRumble.h"
#include "platform/ForceFeedback.h"
#include "platform/Joystick.h"

#include <cstdio>
#include <cstring>

int32 gJoystickFFBReady              = 0;       // 0x6F4BA0
int32 gJoyDeviceCount                = 0;       // 0x6F4BB0
int32 gJoyAutoCenter                 = 1;       // 0x67C4BC
JoyAcquireCallback gJoyBeforeAcquire = nullptr; // 0x6F4BC4
JoyAcquireCallback gJoyAfterAcquire  = nullptr; // 0x6F4BC8

static bool JoystickFfbAvailable() {
    return platform::JoystickIsSelected() && gJoystickFFBReady;
}

int32 joySendFFBCommand(int32 command) {
    if (command == kFfbCommandPause || command == kFfbCommandContinue) {
        gGamepadRumble.SetPaused(command == kFfbCommandPause);
    }
    if (!JoystickFfbAvailable()) {
        return platform::kJoyResultNotInitialized;
    }
    char buf[100];
    std::sprintf(buf, "\nJOYSTICK:joySendFFBCommand - %08Xh", command);
    WriteLogLine(buf);
    if (command == kFfbCommandPause) {
        return platform::FfbPause();
    }
    if (command == kFfbCommandContinue) {
        return platform::FfbContinue();
    }
    return platform::kJoyResultInvalidParam;
}

int32 joySetAutoCenter(int32 toggle) {
    int32 hr = platform::kJoyResultNotInitialized;
    if (JoystickFfbAvailable()) {
        WriteLogLine(toggle ? "\nJOYSTICK:joySetAutoCenter - ON" : "\nJOYSTICK:joySetAutoCenter - OFF");
        hr = platform::FfbSetAutoCenter(toggle != 0);
        if (hr >= 0) {
            return hr;
        }
    }
    // Номер причины в логе
    enum : int32 {
        kLogOther          = 0,
        kLogInvalidParam   = 2,
        kLogNotInitialized = 3,
        kLogNotFound       = 4,
        kLogUnsupported    = 5,
    };
    int32 code = kLogOther;
    switch (platform::ClassifyJoystickResult(hr)) {
        case platform::JoyResultKind::InvalidParam:
            code = kLogInvalidParam;
            break;
        case platform::JoyResultKind::NotInitialized:
            code = kLogNotInitialized;
            break;
        case platform::JoyResultKind::NotFound:
            code = kLogNotFound;
            break;
        case platform::JoyResultKind::Unsupported:
            code = kLogUnsupported;
            break;
        default:
            break;
    }
    char buf[256];
    std::sprintf(buf, "\nJOYSTICK:SetProperty( DIPROP_AUTOCENTER )failed - %08Xh i=%d", hr, code);
    WriteLogLine(buf);
    return hr;
}

int32 AcquireJoystick(int32 acquire) {
    if (!platform::JoystickIsSelected()) {
        return 1;
    }
    if (gJoyBeforeAcquire) {
        WriteLogLine("\n\nJOYSTICK:AcquireJoystick - acqJoyCBF1");
        gJoyBeforeAcquire(acquire);
    }
    WriteLogLine(acquire ? "\nJOYSTICK:AcquireJoystick -   ACQUIRE" : "\nJOYSTICK:AcquireJoystick - UNACQUIRE");
    const int32 hr = platform::JoystickAcquire(acquire != 0);
    if (gJoyAfterAcquire) {
        WriteLogLine("\nJOYSTICK:AcquireJoystick - acqJoyCBF2");
        gJoyAfterAcquire(acquire);
    }

    char text[100];
    std::sprintf(text, "\nJOYSTICK:AcquireJoystick - result=%08X", hr);
    switch (platform::ClassifyJoystickResult(hr)) {
        case platform::JoyResultKind::InvalidParam:
            std::strcat(text, " (DIERR_INVALIDPARAM)");
            break;
        case platform::JoyResultKind::OtherAppHasPriority:
            std::strcat(text, " (DIERR_OTHERAPPHASPRIO )");
            break;
        case platform::JoyResultKind::NotInitialized:
            std::strcat(text, " (DIERR_NOTINITIALIZED)");
            break;
        case platform::JoyResultKind::Ok:
            std::strcat(text, " (DI_OK)");
            break;
        case platform::JoyResultKind::False:
            std::strcat(text, " (S_FALSE==DI_OK)");
            break;
        default:
            break;
    }
    WriteLogLine(text);
    return hr;
}

void ReleaseJoystickEffects() {
    gFfbEffectList.DeleteAll();
}

// 0x579220
void ReleaseJoysticks() {
    gCurrentJoyIndex = 0;
    gJoyDeviceCount  = 0;
    ReleaseJoystickEffects();
    if (platform::JoystickIsSelected()) {
        platform::JoystickAcquire(false);
        if (gJoystickFFBReady == 1) {
            joySetAutoCenter(gJoyAutoCenter == 1 ? 1 : 0);
        }
    }
    platform::JoystickShutdown();
    gJoystickFFBReady = 0;
    gJoyDeviceCaps    = nullptr;
}
