#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802172C0;
__declspec(section ".data") extern M2C_UNK lbl_8034D508;

u32 fn_8019E4AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r5_3;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r7_4;
    s32 temp_r7_5;
    s32 temp_r7_6;
    s32 temp_r7_7;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    s32 temp_r8_5;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 var_ctr;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_6;
    s32 var_r3;
    s32 var_r4_2;
    s32 var_r4_4;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;
    s8 temp_r5_2;
    s8 temp_r6;
    u32 temp_ret;
    u32 var_ctr_2;
    u32 var_ctr_5;
    u32 var_r3_2;
    u32 var_r4;
    u32 var_r4_3;
    u32 var_r8_2;
    u8 *var_r3_3;
    u8 *var_r5;
    u8 temp_r10_2;
    u8 temp_r12;
    void *temp_r28;
    u8 *temp_r31;
    void *temp_r5;
    u8 *var_r3_4;

    var_r3_2 = arg0;
    var_r8 = 0;
    var_r4 = arg2;
    var_ctr = 8;
loop_1:
    M2C_FIELD(var_r4, s8 *, 0) = (s8) (var_r3_2 % 10);
    if ((var_r3_2 / 10) == 0) {
        *((u8 *) (arg2) + var_r8) = 0;
    } else {
        temp_r8 = var_r8 + 1;
        M2C_FIELD(var_r4, s8 *, 1) = (s8) ((var_r3_2 / 10) % 10);
        if (((var_r3_2 / 10) / 10) == 0) {
            *((u8 *) (arg2) + temp_r8) = 0;
        } else {
            temp_r8_2 = temp_r8 + 1;
            M2C_FIELD(var_r4, s8 *, 2) = (s8) (((var_r3_2 / 10) / 10) % 10);
            if ((((var_r3_2 / 10) / 10) / 10) == 0) {
                *((u8 *) (arg2) + temp_r8_2) = 0;
            } else {
                temp_r8_3 = temp_r8_2 + 1;
                temp_r6 = (((var_r3_2 / 10) / 10) / 10) % 10;
                var_r3_2 = (((var_r3_2 / 10) / 10) / 10) / 10;
                M2C_FIELD(var_r4, s8 *, 3) = temp_r6;
                if (var_r3_2 == 0) {
                    *((u8 *) (arg2) + temp_r8_3) = 0;
                } else {
                    var_r8 = temp_r8_3 + 1;
                    var_r4 += 4;
                    var_ctr -= 1;
                    if (var_ctr != 0) {
                        goto loop_1;
                    }
                }
            }
        }
    }
    temp_r3 = strlen((s32) &lbl_8034D508, (s32) var_r4);
    var_r4_2 = arg3 - 1;
    if (temp_r3 < var_r4_2) {
        var_r4_2 = temp_r3;
    }
    var_r6 = 0;
    if (var_r4_2 > 0) {
        temp_r7 = var_r4_2 - 8;
        if (var_r4_2 > 8) {
            temp_r0 = var_r4_2 - 1;
            var_ctr_2 = (u32) (temp_r7 + 7) >> 3U;
            if (temp_r7 > 0) {
                do {
                    temp_r5 = (void *) (arg2 + var_r6);
                    M2C_FIELD(temp_r5, u8 *, 0) = (u8) *((u8 *)&lbl_8034D508 + (temp_r0 - var_r6));
                    M2C_FIELD(temp_r5, u8 *, 1) = (u8) *((u8 *)&lbl_8034D508 + (temp_r0 - (var_r6 + 1)));
                    temp_r11 = temp_r0 - (var_r6 + 3);
                    temp_r10 = temp_r0 - (var_r6 + 4);
                    temp_r9 = temp_r0 - (var_r6 + 5);
                    temp_r12 = *((u8 *)&lbl_8034D508 + (temp_r0 - (var_r6 + 2)));
                    temp_r8_4 = temp_r0 - (var_r6 + 6);
                    temp_r7_2 = temp_r0 - (var_r6 + 7);
                    var_r6 += 8;
                    M2C_FIELD(temp_r5, u8 *, 2) = temp_r12;
                    M2C_FIELD(temp_r5, u8 *, 3) = (u8) *((u8 *)&lbl_8034D508 + temp_r11);
                    M2C_FIELD(temp_r5, u8 *, 4) = (u8) *((u8 *)&lbl_8034D508 + temp_r10);
                    M2C_FIELD(temp_r5, u8 *, 5) = (u8) *((u8 *)&lbl_8034D508 + temp_r9);
                    M2C_FIELD(temp_r5, u8 *, 6) = (u8) *((u8 *)&lbl_8034D508 + temp_r8_4);
                    M2C_FIELD(temp_r5, u8 *, 7) = (u8) *((u8 *)&lbl_8034D508 + temp_r7_2);
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        var_r3_3 = (unsigned char *) (arg2 + var_r6);
        var_ctr_3 = var_r4_2 - var_r6;
        if (var_r6 < var_r4_2) {
            do {
                temp_r0_2 = (var_r4_2 - 1) - var_r6;
                var_r6 += 1;
                *var_r3_3 = *((u8 *)&lbl_8034D508 + temp_r0_2);
                var_r3_3 += 1;
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
        }
    }
    *((u8 *) (arg2) + var_r6) = 0;
    temp_ret = strlen((s32) arg2, (s32) (u32) (u64) fn_801FA828((void *) arg2, &lbl_802172C0, (arg3 - strlen((s32) arg2, var_r4_2)) - 1));
    temp_r31 = (unsigned char *) (arg2 + strlen((s32) arg2, (s32) (u32) (u64) temp_ret));
    var_r8_2 = arg1;
    var_r3_4 = temp_r31;
    var_r7 = 0;
    var_ctr_4 = 8;
loop_19:
    var_r4_3 = (u32) (var_r8_2 / 10) >> 0x1FU;
    M2C_FIELD(var_r3_4, s8 *, 0) = (s8) (var_r8_2 % 10);
    if ((var_r8_2 / 10) == 0) {
        *(temp_r31 + var_r7) = 0;
    } else {
        temp_r7_3 = var_r7 + 1;
        var_r4_3 = (u32) ((var_r8_2 / 10) / 10) >> 0x1FU;
        M2C_FIELD(var_r3_4, s8 *, 1) = (s8) ((var_r8_2 / 10) % 10);
        if (((var_r8_2 / 10) / 10) == 0) {
            *(temp_r31 + temp_r7_3) = 0;
        } else {
            temp_r7_4 = temp_r7_3 + 1;
            var_r4_3 = (u32) (((var_r8_2 / 10) / 10) / 10) >> 0x1FU;
            M2C_FIELD(var_r3_4, s8 *, 2) = (s8) (((var_r8_2 / 10) / 10) % 10);
            if ((((var_r8_2 / 10) / 10) / 10) == 0) {
                *(temp_r31 + temp_r7_4) = 0;
            } else {
                temp_r7_5 = temp_r7_4 + 1;
                var_r4_3 = (u32) ((((var_r8_2 / 10) / 10) / 10) / 10) >> 0x1FU;
                temp_r5_2 = (((var_r8_2 / 10) / 10) / 10) % 10;
                var_r8_2 = (((var_r8_2 / 10) / 10) / 10) / 10;
                M2C_FIELD(var_r3_4, s8 *, 3) = temp_r5_2;
                if (!var_r8_2) {
                    *(temp_r7_5 + temp_r31) = 0;
                } else {
                    var_r7 = temp_r7_5 + 1;
                    var_r3_4 += 4;
                    var_ctr_4 -= 1;
                    if (var_ctr_4 != 0) {
                        goto loop_19;
                    }
                }
            }
        }
    }
    temp_r3_2 = strlen((s32) &lbl_8034D508, (s32) var_r4_3);
    var_r4_4 = (4 - temp_ret) - 1;
    if (temp_r3_2 < var_r4_4) {
        var_r4_4 = temp_r3_2;
    }
    var_r3 = 0;
    if (var_r4_4 > 0) {
        temp_r7_6 = var_r4_4 - 8;
        if (var_r4_4 > 8) {
            temp_r0_3 = var_r4_4 - 1;
            var_ctr_5 = (u32) (temp_r7_6 + 7) >> 3U;
            if (temp_r7_6 > 0) {
                do {
                    temp_r28 = temp_r31 + var_r3;
                    M2C_FIELD(temp_r28, u8 *, 0) = (u8) *((u8 *)&lbl_8034D508 + (temp_r0_3 - var_r3));
                    M2C_FIELD(temp_r28, u8 *, 1) = (u8) *((u8 *)&lbl_8034D508 + (temp_r0_3 - (var_r3 + 1)));
                    temp_r9_2 = temp_r0_3 - (var_r3 + 3);
                    temp_r8_5 = temp_r0_3 - (var_r3 + 4);
                    temp_r7_7 = temp_r0_3 - (var_r3 + 5);
                    temp_r10_2 = *((u8 *)&lbl_8034D508 + (temp_r0_3 - (var_r3 + 2)));
                    temp_r6_2 = temp_r0_3 - (var_r3 + 6);
                    temp_r5_3 = temp_r0_3 - (var_r3 + 7);
                    var_r3 += 8;
                    M2C_FIELD(temp_r28, u8 *, 2) = temp_r10_2;
                    M2C_FIELD(temp_r28, u8 *, 3) = (u8) *((u8 *)&lbl_8034D508 + temp_r9_2);
                    M2C_FIELD(temp_r28, u8 *, 4) = (u8) *((u8 *)&lbl_8034D508 + temp_r8_5);
                    M2C_FIELD(temp_r28, u8 *, 5) = (u8) *((u8 *)&lbl_8034D508 + temp_r7_7);
                    M2C_FIELD(temp_r28, u8 *, 6) = (u8) *((u8 *)&lbl_8034D508 + temp_r6_2);
                    M2C_FIELD(temp_r28, u8 *, 7) = (u8) *((u8 *)&lbl_8034D508 + temp_r5_3);
                    var_ctr_5 -= 1;
                } while (var_ctr_5 != 0);
            }
        }
        var_r5 = temp_r31 + var_r3;
        var_ctr_6 = var_r4_4 - var_r3;
        if (var_r3 < var_r4_4) {
            do {
                temp_r0_4 = (var_r4_4 - 1) - var_r3;
                var_r3 += 1;
                *var_r5 = *((u8 *)&lbl_8034D508 + temp_r0_4);
                var_r5 += 1;
                var_ctr_6 -= 1;
            } while (var_ctr_6 != 0);
        }
    }
    *(temp_r31 + var_r3) = 0;
    return (u32) var_r3;
}
