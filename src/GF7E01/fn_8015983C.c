#include "types.h"
#define AT_ADDRESS(addr) : (addr)
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } PPCWGPipe;
volatile PPCWGPipe GXWGFifo AT_ADDRESS(0xCC008000);
extern u8 *__GXData;

void fn_8015983C(u8 nTexGens) {
    u8 *gx = __GXData;
    u32 gen;
    gen = *(u32 *)(gx + 0x204);
    *(u32 *)(gx + 0x204) = __rlwimi(gen, nTexGens, 4, 25, 27);
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x1009;
    GXWGFifo.u32 = nTexGens;
    *(u32 *)(gx + 0x5AC) |= 4;
}
