#pragma once
#include "core/common.h"

// 0x5D4B70 - имя DirectX/DirectDraw-ошибки по HRESULT. prefix - необязательный контекст-ярлык
// ("check_pf" и т.п.), nullptr - без префикса. Результат "<prefix> <имя>" собирается в общем
// статическом буфере и возвращается указателем на него. Неизвестный код -> "(unknown)".
char* GetErrorName(int32 errorId, const char* prefix);
