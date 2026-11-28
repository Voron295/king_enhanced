#pragma once
#include "core/common.h"

// Заливка ряда пикселей; счётчик трактуется беззнаковым.

// 0x5FEA8E - залить count 16-битных пикселей значением color (младшее слово).
void FillRow16(void* dst, uint32 color, int32 count);

// 0x5FEABA - залить count 32-битных пикселей значением color.
void FillRow32(void* dst, uint32 color, int32 count);
