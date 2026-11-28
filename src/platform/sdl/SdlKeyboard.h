#pragma once

#include "core/IntTypes.h"

#include <SDL3/SDL.h>

namespace platform {

// Код клавиши kKey* для события SDL; 0 - клавиши в наборе игры нет
int16 SdlKeyToVirtualKey(const SDL_KeyboardEvent& event);

// Нажатие с зажатым Alt (без Ctrl) и F10 - системное: отпускание игре не
// приходит, символ не порождается
bool IsSystemKey(const SDL_KeyboardEvent& event, int16 virtualKey);

// Управляющий символ, который в Windows рождается из нажатия (Enter, Esc,
// Backspace, Tab, Ctrl+буква): текстовый ввод SDL их не присылает. 0 - нет
int16 SdlKeyToControlChar(const SDL_KeyboardEvent& event, int16 virtualKey);

// Символы строки UTF-8 в байты CP1251; символы вне CP1251 и управляющие
// пропускаются. Возврат - число байт в out
uint32 Utf8ToCp1251(const char* text, uint8* out, uint32 capacity);

} // namespace platform
