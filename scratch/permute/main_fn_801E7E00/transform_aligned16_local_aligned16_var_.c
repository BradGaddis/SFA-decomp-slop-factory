#include "types.h"

u32 fn_801E7E00(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 temp_r10;
    s32 __attribute__((aligned(16))) temp_r11;
    s32 __attribute__((aligned(16))) var_ctr;
    s32 temp_r9;
    s32 temp_r31;
    u32 temp_r3;
    s32 var_r8;
    u8 *temp_r31_2;
    u8 *var_r12;
    u8 *temp_r7;
    u8 *temp_r4;
    u8 *var_r6;

    var_r8 = 0;
    temp_r10 = M2C_FIELD(arg1, s32 *, 4);
    temp_r11 = M2C_FIELD(arg0, s32 *, 0xC);
    temp_r9 = temp_r10 / 4;
    var_r12 = M2C_FIELD(arg1, void **, 0);
    var_r6 = M2C_FIELD(arg0, void **, 0);
    temp_r3 = ((s32) (M2C_FIELD(arg1, s32 *, 0xC) - temp_r10) / 4) << 6;
loop_4:
    if (var_r8 < (s32) ((s32) M2C_FIELD(arg1, s32 *, 8) / 4)) {
        var_ctr = temp_r9;
        if (temp_r9 > 0) {
            do {
                temp_r31 = temp_r11 - 4;
                M2C_FIELD(var_r12, s32 *, 0) = (s32) (M2C_FIELD(var_r12, s32 *, 0) & ((*((u8 *) (arg2) + M2C_FIELD(var_r6, u8 *, 0)) << 0x18) | ((*((u8 *) (arg2) + M2C_FIELD(var_r6, u8 *, 1)) << 8) & ~0xFF000000) | 0xFF0000 | 0xFF));
                temp_r31_2 = 4 + var_r6 + temp_r31;
                M2C_FIELD(var_r12, s32 *, 4) = (s32) (M2C_FIELD(var_r12, s32 *, 4) & (((*((u8 *) (arg2) + M2C_FIELD(var_r6, u8 *, 3)) << 8) & ~0xFF000000) | (*((u8 *) (arg2) + M2C_FIELD(var_r6, u8 *, 2)) << 0x18) | 0xFF0000 | 0xFF));
                temp_r7 = temp_r31_2 + 4 + temp_r31;
                M2C_FIELD(var_r12, s32 *, 8) = (s32) (M2C_FIELD(var_r12, s32 *, 8) & (((*((u8 *) (arg2) + M2C_FIELD(temp_r31_2, u8 *, 1)) << 8) & ~0xFF000000) | (*((u8 *) (arg2) + M2C_FIELD(temp_r31_2, u8 *, 0)) << 0x18) | 0xFF0000 | 0xFF));
                M2C_FIELD(var_r12, s32 *, 0xC) = (s32) (M2C_FIELD(var_r12, s32 *, 0xC) & (((*((u8 *) (arg2) + M2C_FIELD(temp_r31_2, u8 *, 3)) << 8) & ~0xFF000000) | (*((u8 *) (arg2) + M2C_FIELD(temp_r31_2, u8 *, 2)) << 0x18) | 0xFF0000 | 0xFF));
                temp_r4 = temp_r7 + 4 + temp_r31;
                M2C_FIELD(var_r12, s32 *, 0x10) = (s32) (M2C_FIELD(var_r12, s32 *, 0x10) & (((*((u8 *) (arg2) + M2C_FIELD(temp_r7, u8 *, 1)) << 8) & ~0xFF000000) | (*((u8 *) (arg2) + M2C_FIELD(temp_r7, u8 *, 0)) << 0x18) | 0xFF0000 | 0xFF));
                M2C_FIELD(var_r12, s32 *, 0x14) = (s32) (M2C_FIELD(var_r12, s32 *, 0x14) & (((*((u8 *) (arg2) + M2C_FIELD(temp_r7, u8 *, 3)) << 8) & ~0xFF000000) | (*((u8 *) (arg2) + M2C_FIELD(temp_r7, u8 *, 2)) << 0x18) | 0xFF0000 | 0xFF));
                M2C_FIELD(var_r12, s32 *, 0x18) = (s32) (M2C_FIELD(var_r12, s32 *, 0x18) & (((*((u8 *) (arg2) + M2C_FIELD(temp_r4, u8 *, 1)) << 8) & ~0xFF000000) | (*((u8 *) (arg2) + M2C_FIELD(temp_r4, u8 *, 0)) << 0x18) | 0xFF0000 | 0xFF));
                M2C_FIELD(var_r12, s32 *, 0x1C) = (s32) (M2C_FIELD(var_r12, s32 *, 0x1C) & (((*((u8 *) (arg2) + M2C_FIELD(temp_r4, u8 *, 3)) << 8) & ~0xFF000000) | (*((u8 *) (arg2) + M2C_FIELD(temp_r4, u8 *, 2)) << 0x18) | 0xFF0000 | 0xFF));
                var_r6 = ((temp_r4 + 4 + (temp_r11 - 4)) - (4 * temp_r11)) + 4;
                var_r12 += 0x40;
                var_ctr -= 1;
            } while (var_ctr);
        }
        var_r6 += (temp_r11 * 3) + (temp_r11 - temp_r10);
        var_r12 += temp_r3;
        var_r8 += 1;
        goto loop_4;
    }
    return temp_r3;
}
