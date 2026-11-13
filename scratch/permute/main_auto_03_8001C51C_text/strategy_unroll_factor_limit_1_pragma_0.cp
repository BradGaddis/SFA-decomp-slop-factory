#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 lbl_80385C80;
extern s32 lbl_80385C84;

u32 fn_8001C51C(u32 arg0, u32 arg1) {
    s32 temp_r3;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_r7;
    s32 var_r8;
    u8 temp_r0_2;
    u32 temp_r0;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r5;

    if (((s32) arg0 < -2) || ((s32) arg0 >= 0x14)) {
        var_r7 = 0;
    } else if ((s32) arg0 < 0) {
        var_r7 = (lbl_80385C84 - 0x1B4) - (arg0 * 0x1B4);
    } else {
        var_r7 = lbl_80385C80 + (arg0 * 0x1B4);
    }
    if ((s32) arg1 == -1) {
        var_r8 = 0;
        var_r3 = 0;
        var_r4 = 0xA - 0;
        if (0 < 0xA) {
            temp_r0 = var_r4 >> 3U;
            var_ctr = temp_r0;
            if (temp_r0 != 0) {
                do {
                    temp_r3 = var_r3 + (s8) M2C_FIELD(var_r7 + (var_r8 + 0x22), M2C_UNK *, 0) + (s8) M2C_FIELD(var_r7 + (var_r8 + 0x23), M2C_UNK *, 0) + (s8) M2C_FIELD(var_r7 + (var_r8 + 0x24), M2C_UNK *, 0) + (s8) M2C_FIELD(var_r7 + (var_r8 + 0x25), M2C_UNK *, 0) + (s8) M2C_FIELD(var_r7 + (var_r8 + 0x26), M2C_UNK *, 0);
                    temp_r0_2 = (s8) M2C_FIELD(var_r7 + (var_r8 + 0x27), M2C_UNK *, 0);
                    temp_r5 = M2C_FIELD(var_r7 + (var_r8 + 0x28), M2C_UNK *, 0);
                    temp_r6 = var_r8 + 0x29;
                    var_r8 += 8;
                    var_r3 = temp_r0_2 + temp_r3 + (s8) temp_r5 + (s8) M2C_FIELD(var_r7 + temp_r6, M2C_UNK *, 0);
                    var_ctr -= 1;
                } while (var_ctr != 0);
                var_r4 &= 7;
                if (var_r4 != 0) {
                    goto block_11;
                }
                /* Duplicate return node #16. Try simplifying control flow for better match */
                return var_r3;
            }
block_11:
            *((s32 *) &var_ctr_2) = var_r4;
            do {
                temp_r6_2 = var_r8 + 0x22;
                var_r8 += 1;
                var_r3 += (s8) M2C_FIELD(var_r7 + temp_r6_2, M2C_UNK *, 0);
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
            return var_r3;
        }
        return var_r3;
    }
    return (u32) (s8) M2C_FIELD((u8 *) var_r7, u8 *, arg1 + 0x22);
}

u32 fn_8001C644(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s16 temp_r8;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r12_2;
    s32 temp_r12_3;
    s32 temp_r12_4;
    s32 temp_r12_5;
    s32 temp_r12_6;
    s32 temp_r12_7;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_r12;
    s32 var_r9;
    u32 temp_r0;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    u32 var_r4;

    if (((s32) arg0 < -2) || ((s32) arg0 >= 0x14)) {
        var_r9 = 0;
    } else if ((s32) arg0 < 0) {
        var_r9 = (lbl_80385C84 - 0x1B4) - (arg0 * 0x1B4);
    } else {
        var_r9 = lbl_80385C80 + (arg0 * 0x1B4);
    }
    var_r12 = 0;
    var_r3 = 0;
    temp_r11 = (arg1 * 2) + 0x1A;
    var_r4 = 0xA - 0;
    if (0 < 0xA) {
        temp_r0 = var_r4 >> 3U;
        *((s32 *) &var_ctr) = temp_r0;
        if (temp_r0 != 0) {
            do {
                temp_r8 = M2C_FIELD(var_r9 + temp_r11, M2C_UNK *, 0);
                temp_r12 = var_r12 + 1;
                temp_r12_2 = temp_r12 + 1;
                temp_r12_3 = temp_r12_2 + 1;
                temp_r12_4 = temp_r12_3 + 1;
                temp_r12_5 = temp_r12_4 + 1;
                temp_r12_6 = temp_r12_5 + 1;
                temp_r5 = temp_r8 & (1 << temp_r12_6);
                temp_r12_7 = temp_r12_6 + 1;
                temp_r3 = var_r3 + ((temp_r8 & (1 << var_r12)) != 0) + ((temp_r8 & (1 << temp_r12)) != 0) + ((temp_r8 & (1 << temp_r12_2)) != 0) + ((temp_r8 & (1 << temp_r12_3)) != 0) + ((temp_r8 & (1 << temp_r12_4)) != 0);
                temp_r10 = (temp_r8 & (1 << temp_r12_5)) != 0;
                temp_r6 = 1 << temp_r12_7;
                var_r12 = temp_r12_7 + 1;
                var_r3 = temp_r3 + temp_r10 + (temp_r5 != 0) + ((temp_r8 & temp_r6) != 0);
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_10;
            }
            /* Duplicate return node #14. Try simplifying control flow for better match */
            return var_r3;
        }
block_10:
        var_ctr_2 = var_r4;
        do {
            temp_r6_2 = 1 << var_r12;
            var_r12 += 1;
            var_r3 += (M2C_FIELD(var_r9 + temp_r11, M2C_UNK *, 0) & temp_r6_2) != 0;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
        return var_r3;
    }
    return var_r3;
}
