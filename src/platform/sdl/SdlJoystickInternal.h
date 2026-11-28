#pragma once

#include "platform/Joystick.h"

#include <SDL3/SDL.h>

namespace platform {

// Коды результата - значения HRESULT DirectInput: лог игры печатает их
// и разбирает по ним причину
constexpr int32 kSdlResultFalse       = 1;
constexpr int32 kSdlResultNotFound    = static_cast<int32>(0x80070002);
constexpr int32 kSdlResultUnsupported = static_cast<int32>(0x80004001);

// Haptic текущего устройства (nullptr - нет устройства или у него нет FFB)
SDL_Haptic* SdlJoystickHaptic();
// Растёт при каждом закрытии haptic: эффект, созданный на прежнем, становится пустым
uint32 SdlJoystickHapticGeneration();

} // namespace platform
