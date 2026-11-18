#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
__declspec(section ".data") extern s16 lbl_802B8270;
extern s16 lbl_80385D80;

void fn_80067984(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    void *temp_r5;

    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x200)) {
        return;
    }
    temp_r5 = (u8 *)&lbl_802B3A70 + (arg0 * 0x24);
    M2C_FIELD(temp_r5, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_r5, s16 *, 0x1A) & 0xFFFFF800);
    M2C_FIELD(temp_r5, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_r5, s16 *, 0x1A) | arg1);
    M2C_FIELD(temp_r5, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r5, s16 *, 0x1A);
}

void fn_800679D4(u32 arg0, u32 arg1, u32 arg2) {
    void *temp_r4;

    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x200)) {
        return;
    }
    temp_r4 = (u8 *)&lbl_802B3A70 + (arg0 * 0x24);
    M2C_FIELD(temp_r4, s16 *, 0x1A) = (s16) M2C_FIELD(temp_r4, s16 *, 0x1C);
    M2C_FIELD(temp_r4, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r4, s16 *, 0x1A);
}

void fn_80067A14(u32 arg0, u32 arg1, u32 arg2) {
    void *temp_r4;

    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x200)) {
        return;
    }
    temp_r4 = (u8 *)&lbl_802B3A70 + (arg0 * 0x24);
    M2C_FIELD(temp_r4, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_r4, s16 *, 0x1A) & 0xFFFFF000);
    M2C_FIELD(temp_r4, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r4, s16 *, 0x1A);
}

void fn_80067A58(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 *var_r9;
    s16 temp_r8;
    s32 temp_r6;
    s32 var_r10;
    u32 *temp_r3;
    u32 __attribute__((aligned(16))) temp_r0;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    void *temp_r4;

    var_r10 = 0;
loop_11:
    if (var_r10 < (s16) lbl_80385D80) {
        var_r9 = &(&lbl_802B8270)[var_r10];
        temp_r8 = *var_r9;
  temp_r4 = (u8 *)&lbl_802B3A70 + temp_r6;
         temp_r6 = temp_r8 * 0x24;
        temp_r3 = M2C_FIELD(temp_r4, u32 **, 0xC);
        if ((temp_r3 != NULL) && ((u32) *temp_r3 != (u32) M2C_FIELD(temp_r4, u32 *, 0x10))) {
            M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r6), s16 *, 0x18) = -1;
            var_r3 = 0x1FF - var_r10;
            if (var_r10 < 0x1FF) {
                temp_r0 = var_r3 >> 3U;
                var_ctr = temp_r0;
                if (temp_r0 != 0) {
                    do {
                        M2C_FIELD(var_r9, s16 *, 0) = M2C_FIELD(var_r9, s16 *, 2);
                        M2C_FIELD(var_r9, s16 *, 2) = (s16) M2C_FIELD(var_r9, s16 *, 4);
                        M2C_FIELD(var_r9, s16 *, 4) = (s16) M2C_FIELD(var_r9, s16 *, 6);
                        M2C_FIELD(var_r9, s16 *, 6) = (s16) M2C_FIELD(var_r9, s16 *, 8);
                        M2C_FIELD(var_r9, s16 *, 8) = (s16) M2C_FIELD(var_r9, s16 *, 0xA);
                        M2C_FIELD(var_r9, s16 *, 0xA) = (s16) M2C_FIELD(var_r9, s16 *, 0xC);
                        M2C_FIELD(var_r9, s16 *, 0xC) = (s16) M2C_FIELD(var_r9, s16 *, 0xE);
                        M2C_FIELD(var_r9, s16 *, 0xE) = (s16) M2C_FIELD(var_r9, s16 *, 0x10);
                        var_r9 += 0x10;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r3 &= 7;
                    if (var_r3 != 0) {
                        goto block_7;
                    }
                } else {
block_7:
                    var_ctr_2 = var_r3;
                    do {
                        M2C_FIELD(var_r9, s16 *, 0) = M2C_FIELD(var_r9, s16 *, 2);
                        var_r9 += 2;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
            var_r10 -= 1;
            M2C_FIELD(&lbl_802B8270, s16 *, 0x3FE) = temp_r8;
            lbl_80385D80 -= 1;
        }
        var_r10 += 1;
        goto loop_11;
    }
}

void fn_80067B58(u32 arg0) {
    s16 *var_r4;
    s16 *var_r5;
    s16 var_ctr;
    s32 var_r8;
    u32 temp_r0;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r4_2;

    var_r4 = &lbl_802B8270;
    var_r8 = 0;
    *((s32 *) &var_ctr) = lbl_80385D80;
    if ((s16) lbl_80385D80 > 0) {
loop_1:
        if ((s32) arg0 != (s16) *var_r4) {
            var_r4 += 2;
            var_r8 += 1;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_1;
            }
        }
    }
    if (var_r8 >= (s16) lbl_80385D80) {
        return;
    }
    M2C_FIELD(((u8 *)&lbl_802B3A70 + (arg0 * 0x24)), s16 *, 0x18) = -1;
    var_r5 = &(&lbl_802B8270)[var_r8];
    var_r4_2 = 0x1FF - var_r8;
    if (var_r8 < 0x1FF) {
        temp_r0 = var_r4_2 >> 3U;
        *((s32 *) &var_ctr_2) = temp_r0;
        if (temp_r0 != 0) {
            do {
                M2C_FIELD(var_r5, s16 *, 0) = M2C_FIELD(var_r5, s16 *, 2);
                M2C_FIELD(var_r5, s16 *, 2) = (s16) M2C_FIELD(var_r5, s16 *, 4);
                M2C_FIELD(var_r5, s16 *, 4) = (s16) M2C_FIELD(var_r5, s16 *, 6);
                M2C_FIELD(var_r5, s16 *, 6) = (s16) M2C_FIELD(var_r5, s16 *, 8);
                M2C_FIELD(var_r5, s16 *, 8) = (s16) M2C_FIELD(var_r5, s16 *, 0xA);
                M2C_FIELD(var_r5, s16 *, 0xA) = (s16) M2C_FIELD(var_r5, s16 *, 0xC);
                M2C_FIELD(var_r5, s16 *, 0xC) = (s16) M2C_FIELD(var_r5, s16 *, 0xE);
                M2C_FIELD(var_r5, s16 *, 0xE) = (s16) M2C_FIELD(var_r5, s16 *, 0x10);
                var_r5 += 0x10;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
            var_r4_2 &= 7;
            if (var_r4_2 != 0) {
                goto block_9;
            }
        } else {
block_9:
            var_ctr_3 = var_r4_2;
            do {
                M2C_FIELD(var_r5, s16 *, 0) = M2C_FIELD(var_r5, s16 *, 2);
                var_r5 += 2;
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
        }
    }
    M2C_FIELD(&lbl_802B8270, s16 *, 0x3FE) = (s16) arg0;
    lbl_80385D80 -= 1;
}
