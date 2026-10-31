#include "types.h"
extern void *__GXData;
u32 GXSetNumTevStages(u32 arg0) {
    u8 *gx = (u8 *) __GXData;
    u32 temp_r3;
    temp_r3 = (M2C_FIELD(gx, u32 *, 0x204) & ~0x3C00) | ((((u8) arg0 - 1) << 0xA) & 0x3C00);
    M2C_FIELD(gx, u32 *, 0x204) = temp_r3;
    M2C_FIELD(gx, s32 *, 0x5AC) = (s32) (M2C_FIELD(gx, s32 *, 0x5AC) | 4);
    return temp_r3;
}
