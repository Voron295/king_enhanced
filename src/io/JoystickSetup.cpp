#include "io/Joystick.h"

#include "core/Log.h"
#include "input/InputPoll.h"
#include "platform/Joystick.h"

#include <cstdio>
#include <cstring>

// Диапазон осей (+-1000), масштаб в игре - gAxisScale
static const int32 kJoyAxisRange = 1000;

int32 SetCurrentJoystick(int32 index) {
    char date[100];
    char text[200];

    GetTime(date);
    std::sprintf(text, "\n\nJOYSTICK:set_cur_joystick  #%d  %s", index, date);
    WriteLogLine(text);

    platform::JoystickAcquire(false);
    if (index < 0 || index >= gJoyDeviceCount) {
        return platform::kJoyResultInvalidParam;
    }

    gCurrentJoyIndex  = index;
    gJoyDeviceCaps    = &gJoyDeviceTable[index];
    gJoystickFFBReady = gJoyDeviceCaps->mHasForceFeedback;
    std::sprintf(text,
        "\n\nset_cur_joystick (%d of %d)\n-- product=%s \n-- instance=%s ",
        index + 1,
        gJoyDeviceCount,
        gJoyDeviceCaps->mProductName,
        gJoyDeviceCaps->mInstanceName);
    WriteLogLine(text);

    platform::JoystickSelectResult result {};
    const int32 hr = platform::JoystickSelect(index, kJoyAxisRange, &result);
    if (hr < 0) {
        return hr;
    }
    gJoyAutoCenter = result.mAutoCenter ? 1 : 0;
    for (int32 axis = 0; axis < platform::kJoyAxisCount; ++axis) {
        gJoyDeviceCaps->mAxisEnabled[axis] = result.mAxisUsable[axis] ? 1 : 0;
    }
    return 0;
}

int32 InitJoysticks() {
    for (int32 i = 0; i < platform::kJoyMaxDevices; ++i) {
        gJoyDeviceTable[i] = JoyDeviceCaps {};
    }
    gJoystickFFBReady = 0;
    gJoyDeviceCaps    = nullptr;

    char date[100];
    char text[200];
    GetTime(date);
    std::sprintf(text, "\n\n\n%s -------------------", date);
    WriteLogLine(text);

    if (platform::JoystickInit() < 0) {
        return platform::kJoyResultFail;
    }

    gJoyDeviceCount = platform::JoystickGetCount();
    for (int32 i = 0; i < gJoyDeviceCount; ++i) {
        const platform::JoystickInfo& info = platform::JoystickGetInfo(i);
        JoyDeviceCaps& caps                = gJoyDeviceTable[i];
        std::strcpy(caps.mProductName, info.mProductName);
        std::strcpy(caps.mInstanceName, info.mInstanceName);
        caps.mKind             = info.mKind;
        caps.mHasKnownSubtype  = info.mHasKnownSubtype ? 1 : 0;
        caps.mHasForceFeedback = info.mHasForceFeedback ? 1 : 0;
        caps.mHasRumble        = info.mHasRumble ? 1 : 0;
        for (int32 axis = 0; axis < platform::kJoyAxisCount; ++axis) {
            caps.mAxisEnabled[axis] = info.mAxisPresent[axis] ? 1 : 0;
        }
        caps.mNumAxes    = info.mNumAxes;
        caps.mNumButtons = info.mNumButtons;
        caps.mNumPovs    = info.mNumPovs;
        caps.mNumSliders = info.mNumSliders;
    }

    if (gJoyDeviceCount != 0) {
        int32 index = -1;
        for (int32 i = 0; i < gJoyDeviceCount; ++i) {
            if (gJoyDeviceTable[i].mHasKnownSubtype) {
                index = i;
                break;
            }
        }
        if (index < 0) {
            for (int32 i = 0; i < gJoyDeviceCount; ++i) {
                if (gJoyDeviceTable[i].mHasForceFeedback == 1) {
                    index = i;
                    break;
                }
            }
        }
        if (index < 0) {
            int32 mostAxes = 0;
            for (int32 i = 0; i < gJoyDeviceCount; ++i) {
                if (gJoyDeviceTable[i].mNumAxes > mostAxes) {
                    index    = i;
                    mostAxes = gJoyDeviceTable[i].mNumAxes;
                }
            }
            if (index < 0) {
                index = 0;
            }
        }
        SetCurrentJoystick(index);
    }
    return platform::JoystickIsSelected() ? platform::kJoyResultOk : platform::kJoyResultFail;
}
