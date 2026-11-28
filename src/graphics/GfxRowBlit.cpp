#include "GfxRowBlit.h"

// 0x5FEA8E
void FillRow16(void* dst, uint32 color, int32 count) {
    const uint16 c16 = (uint16)color;
    const uint32 c32 = ((uint32)c16 << 16) | c16;
    const uint32 n   = (uint32)count;

    uint16* p16 = (uint16*)dst;
    if (n & 1) {
        *p16++ = c16;
    }
    uint32* p32 = (uint32*)p16;
    for (uint32 i = n >> 1; i != 0; --i) {
        *p32++ = c32;
    }
}

// 0x5FEABA
void FillRow32(void* dst, uint32 color, int32 count) {
    uint32* p = (uint32*)dst;
    for (uint32 i = (uint32)count; i != 0; --i) {
        *p++ = color;
    }
}
