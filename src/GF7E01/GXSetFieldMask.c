#include "types.h"
typedef union { u8 u8; u32 u32; } PPCWGPipe;
volatile PPCWGPipe GXWGFifo : (0xCC008000);
typedef struct { u16 vNumNot; u16 bpSentNot; } GXData;
extern GXData *const __GXData;
#define WR(v) do { GXWGFifo.u8 = 0x61; GXWGFifo.u32 = (u32)(v); } while (0)
void GXSetFieldMask(u8 odd_mask, u8 even_mask) {
    u32 reg;
    reg = 0;
    reg = __rlwimi(reg, even_mask, 0, 31, 31);
    reg = __rlwimi(reg, odd_mask, 1, 30, 30);
    reg = __rlwimi(reg, 0x44, 24, 0, 7);
    WR(reg);
    __GXData->bpSentNot = 0;
}
