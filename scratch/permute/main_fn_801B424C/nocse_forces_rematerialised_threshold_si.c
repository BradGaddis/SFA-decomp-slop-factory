#include "types.h"

__declspec(section ".data") extern u8 lbl_8036C160[];
__declspec(section ".data") extern u8 lbl_8036C164[];

void fn_801B424C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    M2C_UNK sp10;
    M2C_UNK sp8;
    s16 var_r9_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r10;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 var_r5;
    s32 var_r8;
    u32 *var_r7;
    u32 var_r0;
    u32 var_r3;
    u32 var_r4;
    u32 var_r6;
    u32 var_r9;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;

    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1308);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x1310);
    temp_r7 = temp_r0 & 0xFFFFFFFC;
    temp_r5 = (temp_r0 - temp_r7) * 8;
    var_r6 = M2C_FIELD(temp_r7, u32 *, 4);
    var_r7 = (unsigned int *) (temp_r7 + 8);
    var_r5 = temp_r5 + temp_r4;
    if (var_r5 >= 0x20) {
        var_r5 -= 0x20;
        var_r0 = var_r6 << var_r5;
        var_r6 = M2C_FIELD(temp_r7, u32 *, 8);
        var_r7 += 4;
    } else {
        var_r0 = (M2C_FIELD(temp_r7, s32 *, 0) << temp_r5) << temp_r4;
    }
loop_3:
    var_r4 = var_r0 >> 9U;
    if ((var_r5 > 9) != 0) {
        var_r4 |= var_r6 >> (0x29 - var_r5);
    }
    if (var_r4 != 0) {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x334);
loop_7:
        var_r9 = var_r0 >> 0x14U;
        if (!(0x14 >= var_r5)) {
            var_r9 |= var_r6 >> (0x34 - var_r5);
        }
        if ((var_r9 >> 8U) == 0) {
            var_r9_2 = M2C_FIELD(lbl_8036C164 + (var_r9 * 2), M2C_UNK *, 0);
        } else {
            var_r9_2 = M2C_FIELD(lbl_8036C160 + ((var_r9 >> 5U) & 0x07FFFFFE), M2C_UNK *, 0);
        }
        temp_r4_2 = var_r9_2 & 0xF;
        var_r5 += temp_r4_2;
        keep the source, add -opt nocse so 0x20 is reloaded per chain {
            var_r5 -= 0x20;
            var_r0 = var_r6 << var_r5;
            var_r6 = *var_r7;
            var_r7 += 4;
        } else {
            var_r0 <<= temp_r4_2;
        }
        temp_r10 = (s32) (u8) ((u32) var_r9_2 >> 2U) >> 2;
        if (temp_r10 == 0x22) {
            goto loop_7;
        }
        if (temp_r10 == 0x23) {
            M2C_FIELD(arg0, s32 *, 0x334) = (s32) (M2C_FIELD(arg0, s32 *, 0x334) + 0x21);
            goto loop_7;
        }
        if (temp_r10 == 0x24) {
            var_r8 = -2;
        } else {
            M2C_FIELD(arg0, s32 *, 0x334) = (s32) (M2C_FIELD(arg0, s32 *, 0x334) + temp_r10);
            M2C_FIELD(arg0, u32 *, 0x344) = (u32) ((u32) var_r9_2 >> 0xAU);
            temp_r8 = M2C_FIELD(arg0, s32 *, 0x334);
            if (temp_r8 > (s32) M2C_FIELD(arg0, s32 *, 0x340)) {
                var_r8 = -2;
            } else {
                var_r8 = temp_r8 - temp_r3;
                M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) + var_r8);
loop_24:
                temp_r4_3 = M2C_FIELD(arg0, s32 *, 0x1D8);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x33C) >= temp_r4_3) {
                    M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) - temp_r4_3);
                    M2C_FIELD(arg0, s32 *, 0x338) = (s32) (M2C_FIELD(arg0, s32 *, 0x338) + 1);
                    goto loop_24;
                }
            }
        }
        if ((u32) (var_r8 + 0x10000) != -2U) {
            if (M2C_FIELD(arg0, u32 *, 0x344) & 0x10) {
                if (var_r5 >= 0x1B) {
                    var_r5 -= 0x1B;
                    if (var_r5 != 0) {
                        var_r3 = (u32) (var_r0 | (var_r6 >> (5 - var_r5))) >> 0x1BU;
                        var_r0 = var_r6 << var_r5;
                    } else {
                        var_r3 = var_r0 >> 0x1BU;
                        var_r0 = var_r6;
                    }
                    var_r6 = *var_r7;
                    var_r7 += 4;
                } else {
                    var_r3 = var_r0 >> 0x1BU;
                    var_r0 <<= 5;
                    var_r5 += 5;
                }
                M2C_FIELD(arg0, u32 *, 0x2E8) = var_r3;
            }
            M2C_FIELD(arg0, u32 *, 0) = var_r0;
            M2C_FIELD(arg0, u32 *, 4) = var_r6;
            M2C_FIELD(arg0, s32 *, 8) = var_r5;
            M2C_FIELD(arg0, u32 **, 0xC) = var_r7;
            M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x2C8)(arg0);
            M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x2D0)(arg0);
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x1324) - 1;
            M2C_FIELD(arg0, s32 *, 0x1324) = temp_r0_2;
            if (temp_r0_2 <= 0) {
                M2C_FIELD(arg0, s32 *, 0x1324) = (s32) M2C_FIELD(arg0, s32 *, 0x1AC);
                M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x1B0)(M2C_FIELD(arg0, s32 *, 0x1B4));
            }
            var_r5 = M2C_FIELD(arg0, s32 *, 8);
            var_r7 = M2C_FIELD(arg0, u32 **, 0xC);
            temp_r31 = var_r5 & 7;
            var_r0 = M2C_FIELD(arg0, u32 *, 0);
            var_r6 = M2C_FIELD(arg0, u32 *, 4);
            temp_r4_4 = (int) (((var_r7 + ((s32) ((var_r5 - temp_r31) + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308));
            if ((s32) (M2C_FIELD(arg0, s32 *, 0x130C) - temp_r4_4) <= 0x800) {
                temp_r3_2 = (void *) (arg0 + 0x1308);
                fn_801AA83C(temp_r3_2, temp_r4_4, temp_r3_2, &sp10);
                temp_r6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, s32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6);
                temp_r6_2 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                M2C_FIELD(temp_r6_2, u64 (**)(u32, M2C_UNK, M2C_UNK *, void *), 0x1C)(arg1, 1, &sp10, temp_r6_2);
                M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
                temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x1308);
                temp_r7_2 = temp_r0_3 & 0xFFFFFFFC;
                temp_r5_2 = (temp_r0_3 - temp_r7_2) * 8;
                var_r6 = M2C_FIELD(temp_r7_2, u32 *, 4);
                var_r7 = (unsigned int *) (temp_r7_2 + 8);
                var_r5 = temp_r5_2 + temp_r31;
                if (0x20 <= var_r5) {
                    var_r5 -= 0x20;
                    var_r0 = var_r6 << var_r5;
                    var_r6 = M2C_FIELD(temp_r7_2, u32 *, 8);
                    var_r7 += 4;
                } else {
                    var_r0 = (M2C_FIELD(temp_r7_2, s32 *, 0) << temp_r5_2) << temp_r31;
                }
            }
            goto loop_3;
        }
    }
    temp_r3_3 = (void *) (arg0 + 0x1308);
    fn_801AA83C(temp_r3_3, ((var_r7 + ((s32) (var_r5 + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308), temp_r3_3, &sp8);
    temp_r6_3 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_3, M2C_UNK (**)(u32, M2C_UNK, s32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6_3);
    temp_r6_4 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    fn_801B5A58(arg1, (u32) M2C_FIELD(temp_r6_4, u64 (**)(u32, M2C_UNK, M2C_UNK *, void *), 0x1C)(arg1, 1, &sp8, temp_r6_4), ((s32)0));
}
