#pragma ppc_unroll_factor_limit 1
#include "types.h"

void *long2str_801F8DA4(s32 arg0, u8 *arg1, void *arg2) {
    s32 temp_r10;
    s32 temp_r9_2;
    s32 var_r3;
    s32 var_r7;
    s32 var_r8;
    s8 var_r10;
    u32 temp_r3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r4;
    u8 temp_r0;
    u8 temp_r9;
    u8 *var_r6;

    var_r3 = arg0;
    M2C_FIELD(arg1, s8 *, -1) = 0;
    var_r6 = arg1 - 1;
    var_r8 = 0;
    var_r7 = 0;
    if ((var_r3 == 0) && ((s32) M2C_FIELD(arg2, s32 *, 0xC) == 0) && (((u8) M2C_FIELD(arg2, u8 *, 3) == 0) || ((u8) M2C_FIELD(arg2, u8 *, 5) != 0x6F))) {
        return var_r6;
    }
    temp_r9 = M2C_FIELD(arg2, u8 *, 5);
    switch (temp_r9) {
    case 0x64:
    case 0x69:
        if (var_r3 < 0) {
            var_r3 = -var_r3;
            var_r8 = 1;
        }
        break;
    case 0x6F:
        M2C_FIELD(arg2, u8 *, 1) = 0U;
        break;
    case 0x75:
        M2C_FIELD(arg2, u8 *, 1) = 0U;
        break;
    case 0x58:
    case 0x78:
        M2C_FIELD(arg2, u8 *, 1) = 0U;
        break;
    }
    do {
        temp_r10 = var_r3 - (((u32) var_r3 / (u32) M2C_ERROR(/* Read from unset register $r0 */)) * M2C_ERROR(/* Read from unset register $r0 */));
        var_r3 = (s32) ((u32) var_r3 / (u32) M2C_ERROR(/* Read from unset register $r0 */));
        if (temp_r10 < 0xA) {
            var_r10 = temp_r10 + 0x30;
        } else if ((u8) M2C_FIELD(arg2, u8 *, 5) == 0x78) {
            var_r10 = temp_r10 + 0x57;
        } else {
            var_r10 = temp_r10 + 0x37;
        }
        M2C_FIELD(var_r6, s8 *, -1) = var_r10;
        var_r6 -= 1;
        var_r7 += 1;
    } while ((u32) var_r3 != 0U);
    if (((u32) M2C_ERROR(/* Read from unset register $r0 */) == 8U) && ((u8) M2C_FIELD(arg2, u8 *, 3) != 0) && ((s32) M2C_FIELD(var_r6, u8 *, 0) != 0x30)) {
        var_r7 += 1;
        var_r6 -= 1;
        M2C_FIELD(var_r6, s8 *, -1) = 0x30;
    }
    if ((u8) M2C_FIELD(arg2, u8 *, 0) == 2) {
        M2C_FIELD(arg2, s32 *, 0xC) = (s32) M2C_FIELD(arg2, s32 *, 8);
        if ((var_r8 != 0) || ((u8) M2C_FIELD(arg2, u8 *, 1) != 0)) {
            M2C_FIELD(arg2, s32 *, 0xC) = (s32) (M2C_FIELD(arg2, s32 *, 0xC) - 1);
        }
        if (((u32) M2C_ERROR(/* Read from unset register $r0 */) == 0x10U) && ((u8) M2C_FIELD(arg2, u8 *, 3) != 0)) {
            M2C_FIELD(arg2, s32 *, 0xC) = (s32) (M2C_FIELD(arg2, s32 *, 0xC) - 2);
        }
    }
    temp_r9_2 = M2C_FIELD(arg2, s32 *, 0xC);
    if ((s32) (temp_r9_2 + (arg1 - var_r6)) > 0x1FD) {
        return NULL;
    }
    var_r4 = temp_r9_2 - var_r7;
    if (var_r7 < temp_r9_2) {
        temp_r3 = var_r4 >> 3U;
        var_ctr = temp_r3;
        if (temp_r3 != 0) {
            do {
                M2C_FIELD(var_r6, s8 *, -1) = 0x30;
                M2C_FIELD(var_r6, s8 *, -2) = 0x30;
                M2C_FIELD(var_r6, s8 *, -3) = 0x30;
                M2C_FIELD(var_r6, s8 *, -4) = 0x30;
                M2C_FIELD(var_r6, s8 *, -5) = 0x30;
                M2C_FIELD(var_r6, s8 *, -6) = 0x30;
                M2C_FIELD(var_r6, s8 *, -7) = 0x30;
                var_r6 -= 8;
                M2C_FIELD(var_r6, s8 *, -8) = 0x30;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_36;
            }
        } else {
block_36:
            var_ctr_2 = var_r4;
            do {
                var_r6 -= 1;
                M2C_FIELD(var_r6, s8 *, -1) = 0x30;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    if (((u32) M2C_ERROR(/* Read from unset register $r0 */) == 0x10U) && ((u8) M2C_FIELD(arg2, u8 *, 3) != 0)) {
        M2C_FIELD(var_r6, u8 *, -1) = (u8) M2C_FIELD(arg2, u8 *, 5);
        var_r6 -= 2;
        M2C_FIELD(var_r6, s8 *, -2) = 0x30;
    }
    if (var_r8 != 0) {
        var_r6 -= 1;
        M2C_FIELD(var_r6, s8 *, -1) = 0x2D;
    } else {
        temp_r0 = M2C_FIELD(arg2, u8 *, 1);
        if (temp_r0 == 1) {
            var_r6 -= 1;
            M2C_FIELD(var_r6, s8 *, -1) = 0x2B;
        } else if (temp_r0 == 2) {
            var_r6 -= 1;
            M2C_FIELD(var_r6, s8 *, -1) = 0x20;
        }
    }
    return var_r6;
}
