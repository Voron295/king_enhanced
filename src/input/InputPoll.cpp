#include "InputPoll.h"

#include "InputManager.h" // KeyEntry
#include "input/InputCodes.h"
#include "io/FilePath.h"
#include "io/GameFile.h"

#include <cstdio>

JoyDeviceCaps gJoyDeviceTable[10] = {};      // 0x6F3548
int32 gCurrentJoyIndex            = 0;       // 0x6F4BB4
JoyDeviceCaps* gJoyDeviceCaps     = nullptr; // 0x6F4BAC
double gAxisScale                 = 0.001;   // 0x6F3540

// Необязательный дамп снимка в joydata.log; файл открывается на дозапись на каждый вызов
static void DumpJoyState(const JoyState* state) {
    FILE* const f = FilePath::OpenFile("joydata.log", "at");
    if (!f) {
        return;
    }
    const JoyDeviceCaps& caps = gJoyDeviceTable[gCurrentJoyIndex];

    fprintf(f, "\nButtons\n  ");
    for (int32 i = 0; i < caps.mNumButtons; ++i) {
        fprintf(f, (state->mButtons[i] & JoyState::kButtonDown) != 0 ? "1" : "0");
        if (i % 8 == 7) {
            fprintf(f, " ");
        }
    }

    fprintf(f, "\nAxes");
    fprintf(f, "\n  %d %d %d %d %d %d ", state->mAxis[0], state->mAxis[1], state->mAxis[2], state->mAxis[3], state->mAxis[4], state->mAxis[5]);

    fprintf(f, "\nSliders\n  ");
    for (int32 i = 0; i < caps.mNumSliders; ++i) {
        fprintf(f, "  %d", state->mSlider[i]);
    }

    if (caps.mNumPovs != 0) {
        fprintf(f, "\nPOVs\n  ");
        for (int32 i = 0; i < caps.mNumPovs && i < platform::kJoyPovCount; ++i) {
            if (static_cast<uint16>(state->mPov[i]) == JoyState::kPovCentered) {
                fprintf(f, "0xFFFF ");
            } else {
                fprintf(f, "%d ", state->mPov[i]);
            }
        }
    }

    fclose(f);
}

int32 joyReadState(JoyState* state, int32 dumpLog) {
    const int32 hr = platform::JoystickPoll(state);
    if (hr < 0) {
        return hr;
    }
    if (dumpLog != 0) {
        DumpJoyState(state);
    }
    return 0;
}

// 0x52FFF0
void ReleaseUnboundKeys(KeyEntry* entries) {
    for (int32 i = 0; i < input::kKeyEntryCount; ++i) {
        if (entries[i].used == 0) {
            entries[i].pressed = 0;
        }
    }
}
