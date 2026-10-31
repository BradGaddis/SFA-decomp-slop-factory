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

void __GXSetMatrixIndex(u32 mode) {
    if ((s32)mode < 5) {
        GXWGFifo.u8 = 8;
        GXWGFifo.u8 = 0x30;
        GXWGFifo.u32 = *(u32 *)(__GXData + 0x80);
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u32 = 0x1018;
        GXWGFifo.u32 = *(u32 *)(__GXData + 0x80);
    } else {
        GXWGFifo.u8 = 8;
        GXWGFifo.u8 = 0x40;
        GXWGFifo.u32 = *(u32 *)(__GXData + 0x84);
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u32 = 0x1019;
        GXWGFifo.u32 = *(u32 *)(__GXData + 0x84);
    }
    *(u16 *)(__GXData + 2) = 1;
}
