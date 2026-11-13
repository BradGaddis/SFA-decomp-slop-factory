#include "types.h"

u32 fn_801F2934();                                  /* extern */

u32 fn_801F64F8(u32 arg0) {
    u16 s0;
    u32 var_r30;
    u8 temp_r3;
    u8 temp_r4;

    if (arg0 == 0) {
        return fn_801F2934();
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0xA) != 0) || !(((u16) M2C_FIELD(arg0, u16 *, 4) >> 6U) & 7)) {
        return -1;
    }
    if ((u32) (((u8) M2C_FIELD(arg0, u16 *, 4) >> 3U) & 7) == 1) {
        return 0U;
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 8);
    if ((u32) ((temp_r3 >> 5U) & 7) >= 3U) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) ((temp_r3 & ~0xE0) | 0x40);
    }
    if ((u32) (((u8) M2C_FIELD(arg0, u8 *, 8) >> 5U) & 7) == 2) {
        M2C_FIELD(arg0, s32 *, 0x28) = 0;
    }
    temp_r4 = M2C_FIELD(arg0, u8 *, 8);
    if ((u32) ((temp_r4 >> 5U) & 7) != 1) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (temp_r4 & ~0xE0);
        return 0U;
    }
    if ((u32) (((u16) M2C_FIELD(arg0, u16 *, 4) >> 6U) & 7) != 1) {
        var_r30 = 0;
    } else {
        var_r30 = fn_801F6AC8(arg0, (u32) temp_r4, M2C_ERROR(/* Read from unset register _r5 */));
    }
    if (__flush_buffer(arg0, 0U) != 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, s32 *, 0x28) = 0;
        return -1;
    }
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) & ~0xE0);
    M2C_FIELD(arg0, u32 *, 0x18) = var_r30;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    return 0U;
}
