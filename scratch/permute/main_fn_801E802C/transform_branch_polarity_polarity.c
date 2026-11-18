#include "types.h"


u32 fn_801E802C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u16 s0;
    s32 temp_r0;
    s32 var_r6;
    s32 temp_r7;
    s32 var_ctr;
    s32 temp_r9;
    u8 *var_r9;
    u32 *temp_r10_2;
    u32 *temp_r10_3;
    u32 *var_r10;
    u32 temp_r11;
    u32 *temp_r10;
    u32 temp_r30_2;
    u32 temp_r30_3;
    u32 temp_r30_4;
    u32 temp_r3;
    u32 temp_r30;

    temp_r9 = M2C_FIELD(arg1, s32 *, 4);
    var_r6 = 0;
    temp_r7 = temp_r9 / 4;
    temp_r11 = M2C_FIELD(arg0, u32 *, 0xC);
    var_r9 = M2C_FIELD(arg1, void **, 0);
    var_r10 = M2C_FIELD(arg0, u32 **, 0);
    temp_r0 = temp_r11 & 0xFFFFFFFC;
    temp_r3 = (temp_r11 * 4) & 0xFFFFFFF0;
    goto loop_4;
block_1:
    var_ctr = temp_r7;
    if (!(temp_r7 <= 0)) {
        return temp_r3;
    }
        goto block_3;
        }
        loop_2:
        temp_r30 = *var_r10;
        temp_r10 = temp_r0 + var_r10;
        M2C_FIELD(var_r9, s32 *, 0) = (s32) (M2C_FIELD(var_r9, s32 *, 0) & (0xFF0000 | ((temp_r30 >> 8U) & 0xFF00 & ~0xFF000000) | 0xFF)) | (temp_r30 & 0xFF000000);
        M2C_FIELD(var_r9, s32 *, 4) = (s32) (M2C_FIELD(var_r9, s32 *, 4) & (((temp_r30 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r30 << 0x10) & 0xFF000000) | 0xFF0000 | 0xFF));
        temp_r30_2 = *temp_r10;
        temp_r10_2 = temp_r10 + temp_r0;
        M2C_FIELD(var_r9, s32 *, 8) = (s32) (M2C_FIELD(var_r9, s32 *, 8) & (((temp_r30_2 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r30_2 & 0xFF000000) | 0xFF0000 | 0xFF));
        M2C_FIELD(var_r9, s32 *, 0xC) = (s32) (M2C_FIELD(var_r9, s32 *, 0xC) & (((temp_r30_2 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r30_2 << 0x10) & 0xFF000000) | 0xFF0000 | 0xFF));
        temp_r30_3 = *temp_r10_2;
        temp_r10_3 = temp_r10_2 + temp_r0;
        M2C_FIELD(var_r9, s32 *, 0x10) = (s32) (M2C_FIELD(var_r9, s32 *, 0x10) & (((temp_r30_3 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r30_3 & 0xFF000000) | 0xFF0000 | 0xFF));
        M2C_FIELD(var_r9, s32 *, 0x14) = (s32) (M2C_FIELD(var_r9, s32 *, 0x14) & (((temp_r30_3 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r30_3 << 0x10) & 0xFF000000) | 0xFF0000 | 0xFF));
        temp_r30_4 = *temp_r10_3;
        var_r10 = ((temp_r10_3 + temp_r0) - temp_r3) + 4;
        M2C_FIELD(var_r9, s32 *, 0x18) = (s32) (M2C_FIELD(var_r9, s32 *, 0x18) & (((temp_r30_4 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r30_4 & 0xFF000000) | 0xFF0000 | 0xFF));
        M2C_FIELD(var_r9, s32 *, 0x1C) = (s32) (M2C_FIELD(var_r9, s32 *, 0x1C) & (((temp_r30_4 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r30_4 << 0x10) & 0xFF000000) | 0xFF0000 | 0xFF));
        var_r9 += 0x40;
        var_ctr -= 1;
        if (var_ctr != 0) {
        goto loop_2;
        }
        block_3:
        var_r10 += (temp_r11 >> 2U) * 0xC;
        var_r9 += ((s32) (M2C_FIELD(arg1, s32 *, 0xC) - temp_r9) / 4) << 6;
        var_r6 += 1;
        loop_4:
        if (var_r6 < (s32) ((s32) M2C_FIELD(arg1, s32 *, 8) / 4)) {
        goto block_1;
}
