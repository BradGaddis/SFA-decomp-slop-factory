#include "types.h"

#define AT_ADDRESS(addr) : (addr)

typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo AT_ADDRESS(0xCC008000);

extern u8 *__GXData;

void GXSetClipMode(u32 amt) {
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x1005;
    GXWGFifo.u32 = amt;
    *(u16 *)(__GXData + 2) = 1;
}
