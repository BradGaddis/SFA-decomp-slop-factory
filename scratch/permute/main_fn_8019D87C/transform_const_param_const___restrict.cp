#include "types.h"
extern u32 fn_80194D08();

u32 fn_8019D87C(u32 arg0, u32 arg1, u32 arg2, s32 * __restrict arg_sp8, s32 const * __restrict arg_spC, s16 * __restrict arg_sp10) {
    s32 *self = arg_sp8;
    u32 temp_r8;
    u32 temp_r9;
    u8 temp_r0;

    M2C_FIELD(arg2, M2C_UNK *, 0) = (s16) (M2C_FIELD(arg0, u8 *, 7) * 0x10);
    *((u8 *)0) = (M2C_FIELD(arg0, u8 *, 9) & 3) + 1;
    *((u8 *)0) = (s32) M2C_FIELD(arg0, u16 *, 0x2A);
    temp_r0 = M2C_FIELD(arg0, u8 *, 8);
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        *((u8 *)0) = 0x10;
        *((u8 *)0) = (s8) *((u8 *)0) * 2;
        *arg_spC = 1;
        temp_r9 = M2C_FIELD(arg0, u32 *, 0xC);
        *self = (s32) ((temp_r9 >> 0x1FU) + temp_r9) >> 1;
        *arg_sp10 = 0;
        break;
    case 1:
        *((u8 *)0) = 8;
        *((u8 *)0) = *((u8 *)0);
        *arg_spC = 1;
        *self = (s32) M2C_FIELD(arg0, u32 *, 0xC);
        *arg_sp10 = 1;
        break;
    default:
        *((u8 *)0) = 4;
        *((u8 *)0) = *((u8 *)0);
        *arg_spC = 2;
        *self = M2C_FIELD(arg0, u32 *, 0xC) * 2;
        *arg_sp10 = 2;
        break;
    }
    *((u8 *)0) = 2;
    *arg_spC = 1;
    temp_r8 = M2C_FIELD(arg0, u32 *, 0xC);
    *self = (s32) ((temp_r8 >> 0x1FU) + temp_r8) >> 1;
    *((u8 *)0) = 0x10;
    *((u8 *)0) = -1;
    return 0U;
}
