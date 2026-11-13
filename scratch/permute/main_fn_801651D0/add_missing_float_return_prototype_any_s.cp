#include "types.h"

M2C_UNK fn_801819CC(s32 *, M2C_UNK);                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80336728;

extern M2C_UNK fn_8013B10C(...);
extern M2C_UNK fn_8019691C(...);
extern M2C_UNK fn_8017F58C(...);
extern M2C_UNK fn_80165740(...);
extern M2C_UNK fn_801656FC(...);
extern M2C_UNK fn_80182178(...);
extern M2C_UNK fn_80181D70(...);
u32 fn_801651D0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    s8 spF8;
    s32 spF4;
    s32 spF0;
    s32 spEC;
    s32 sp18;
    s32 sp14;
    M2C_UNK sp8;
    M2C_UNK *var_r19_2;
    f32 temp_f2;
    s32 temp_r10;
    s32 temp_r12;
    s32 temp_r22_3;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4_2;
    s32 temp_r7;
    s32 temp_r9;
    s32 var_r24_2;
    s32 var_r28_2;
    s32 var_r30;
    u32 temp_r22;
    u32 temp_r25;
    u32 var_r0;
    u32 var_r21;
    u32 var_r21_2;
    u32 var_r24;
    u32 var_r24_3;
    u32 var_r25;
    u32 var_r28;
    u32 var_r31;
    u32 var_r8;
    u8 temp_r0;
    u8 temp_r10_2;
    u8 temp_r22_2;
    u8 temp_r4;
    u8 var_r20;
    void *temp_r22_4;
    void *temp_r3_3;
    u8 *var_r19;
    u8 *var_r27;
    u8 *var_r26;

    u32 sp10;
    var_r31 = arg2;
    var_r28 = arg3;
    var_r25 = 0;
    var_r30 = 0;
    if ((u32) (var_r31 + 0x10000) == -1U) {
        var_r31 = 0;
    } else {
        if (var_r31 == 2) {
            var_r20 = 0;
        } else {
            var_r19 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x20));
            var_r24 = arg1;
            var_r21 = 0;
loop_15:
            temp_r0 = M2C_FIELD(arg0, u8 *, 0x1B);
            if (var_r21 < temp_r0) {
                if ((s32) (M2C_FIELD(var_r19, s32 *, 0) & 0x0FFFFF00) != 0x300) {
                    var_r8 = 0;
                } else {
                    var_r8 = 1;
                }
                temp_r3 = fn_8017F58C(var_r21, var_r25, M2C_FIELD(var_r19, u32 *, 4), M2C_FIELD(var_r19, u32 *, 8), M2C_FIELD(var_r19, u32 *, 0xC), var_r8, 0U);
                M2C_FIELD(var_r24, M2C_UNK *, 0) = temp_r3;
                if ((temp_r3 < 0xE) != 0) {
                    if (temp_r3 < 0xC) {
                        goto block_13;
                    }
                    var_r25 += 2;
                } else {
block_13:
                    var_r25 += 1;
                }
                var_r24 += 4;
                var_r21 += 1;
                var_r19 += 0x20;
                goto loop_15;
            }
            var_r20 = temp_r0;
        }
        if (var_r31 != 0) {
            var_r24_2 = 0;
            var_r21_2 = 0U;
            var_r19_2 = &lbl_80336728;
loop_29:
            if (var_r21_2 < 4U) {
                if ((u32) M2C_FIELD(var_r19_2, u32 *, 0) != 0U) {
                    fn_8019691C((s32) var_r21_2);
                    fn_8013B10C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    temp_f2 = M2C_FIELD(arg0, f32 *, 0xC);
                    if (!((sp10 - temp_f2) > M2C_FIELD(var_r19_2, f32 *, 0x14)) && !((sp10 + temp_f2) < M2C_FIELD(var_r19_2, f32 *, 0x18))) {
                        M2C_FIELD(var_r28, M2C_UNK *, 0) = var_r21_2;
                        temp_r22 = var_r24_2 + var_r20;
                        var_r28 += 4;
                        /* add `extern f32 fn_8017F58C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_r3_2 = fn_8017F58C(temp_r22, var_r25, M2C_FIELD(var_r19_2, u32 *, 8), 0x90U, 0U, 0U, 0U);
                        M2C_FIELD(arg1 + (temp_r22 * 4), M2C_UNK *, 0) = temp_r3_2;
                        if (temp_r3_2 < 0xE) {
                            if (temp_r3_2 < 0xC) {
                                goto block_26;
                            }
                            var_r25 += 2;
                        } else {
block_26:
                            var_r25 += 1;
                        }
                        var_r24_2 += 1;
                    }
                }
                var_r21_2 += 1;
                var_r19_2 += 0x120;
                goto loop_29;
            }
            switch (var_r24_2) {                    /* irregular */
            case 0:
                var_r31 = 4 & (2 - (2 + M2C_CARRY));
                break;
            case 1:
                var_r0 = 3;
                if (var_r31 != 2) {
                    var_r0 = var_r31;
                }
                var_r31 = var_r0;
                break;
            }
            if ((u32) var_r24_2 < 4U) {
                M2C_FIELD(var_r28, M2C_UNK *, 0) = -1U;
            }
        } else {
            var_r31 = 0;
        }
    }
    if (arg4 != 0) {
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x24);
        if ((temp_r3_3 != NULL) && ((s8) M2C_FIELD(temp_r3_3, u8 *, 0xA) != 0)) {
            fn_80182178(9U, arg4, (M2C_FIELD(arg0, u8 *, 0x67) * fn_801656FC(M2C_FIELD(arg0, u8 *, 0x66) & 0xF) * 2) & 0xFE);
            if ((u16) M2C_FIELD(arg0, u16 *, 0x6C) != 0) {
                temp_r22_2 = M2C_FIELD(arg0, u8 *, 0x67);
                fn_80182178(0xAU, arg4 + (temp_r22_2 * 2), (temp_r22_2 * fn_801656FC(M2C_FIELD(arg0, u8 *, 0x66) & 0xF) * 2) & 0xFE);
            }
        } else {
            fn_80182178(9U, arg4, (u32) (u8) (M2C_FIELD(arg0, u8 *, 0x67) * fn_801656FC(M2C_FIELD(arg0, u8 *, 0x66) & 0xF)));
            if ((u16) M2C_FIELD(arg0, u16 *, 0x6C) != 0) {
                fn_80182178(0xAU, arg5, (u32) (u8) (M2C_FIELD(arg0, u8 *, 0x6F) * fn_801656FC(M2C_FIELD(arg0, u8 *, 0x6E) & 0xF)));
            }
        }
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0x64) != 0) {
        spEC = 9;
        var_r30 = 1;
        spF0 = 1;
        temp_r4 = M2C_FIELD(arg0, u8 *, 0x66);
        spF4 = temp_r4 & ~0xFFFFFFF0;
        spF8 = (s8) ((s32) temp_r4 >> 4);
        sp14 = 9;
        sp18 = 3;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0x6C) != 0) {
        temp_r9 = var_r30 * 0x10;
        temp_r10 = var_r30 * 8;
        *(&spEC + temp_r9) = 0xA;
        *(&spF0 + temp_r9) = 0;
        var_r30 += 1;
        *(&spF4 + temp_r9) = M2C_FIELD(arg0, u8 *, 0x6E) & 0xF;
        *(&sp14 + temp_r10) = 0xA;
        *(&spF8 + temp_r9) = (s8) ((s32) M2C_FIELD(arg0, u8 *, 0x6E) >> 4);
        *(&sp18 + temp_r10) = 3;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0x74) != 0) {
        fn_80182178(0xBU, M2C_FIELD(arg0, u32 *, 0x70), (u32) fn_80165740((s32) M2C_FIELD(arg0, u8 *, 0x76)));
        temp_r12 = var_r30 * 0x10;
        temp_r22_3 = var_r30 * 8;
        *(&spEC + temp_r12) = 0xB;
        temp_r10_2 = M2C_FIELD(arg0, u8 *, 0x77);
        var_r30 += 1;
        *(&temp_r12 + spF0) = (u32) ((3 - temp_r10_2) | (temp_r10_2 - 3)) >> 0x1FU;
        *(&sp14 + temp_r22_3) = 0xB;
        *(&spF4 + temp_r12) = M2C_FIELD(arg0, u8 *, 0x76) & 0xF;
        *(&spF8 + temp_r12) = 0;
        *(&sp18 + temp_r22_3) = 3;
    }
    var_r24_3 = 0U;
    var_r28_2 = 0;
    var_r27 = (unsigned char *) (&spEC + (var_r30 * 0x10));
    var_r26 = (unsigned char *) (&sp14 + (var_r30 * 8));
loop_56:
    if (var_r24_3 < (u8) M2C_FIELD(arg0, u8 *, 0x1A)) {
        temp_r22_4 = (void *) (M2C_FIELD(arg0, s32 *, 0x1C) + var_r28_2);
        temp_r25 = var_r24_3 + 0xD;
        fn_80182178(temp_r25, M2C_FIELD(temp_r22_4, u32 *, 0), (u32) (u8) (M2C_FIELD(temp_r22_4, u8 *, 7) * fn_801656FC(M2C_FIELD(temp_r22_4, u8 *, 6) & 0xF)));
        M2C_FIELD(var_r27, u32 *, 0) = temp_r25;
        temp_r4_2 = var_r28_2 + 6;
        M2C_FIELD(var_r27, s32 *, 4) = 1;
        var_r30 += 1;
        var_r28_2 += 8;
        var_r24_3 += 1;
        M2C_FIELD(var_r27, s32 *, 8) = (s32) (M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x1C) + temp_r4_2, M2C_UNK *, 0) & 0xF);
        M2C_FIELD(var_r26, u32 *, 0) = temp_r25;
        M2C_FIELD(var_r27, s8 *, 0xC) = (s8) ((s32) M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x1C) + temp_r4_2, M2C_UNK *, 0) >> 4);
        var_r27 += 0x10;
        M2C_FIELD(var_r26, s32 *, 4) = 3;
        var_r26 += 8;
        goto loop_56;
    }
    temp_r7 = var_r30 * 0x10;
    *(&temp_r7 + spEC) = 0xFF;
    *(&spF0 + temp_r7) = 0;
    *(&spF4 + temp_r7) = 0;
    *(&spF8 + temp_r7) = 0;
    fn_80181D70(0U);
    *(&sp14 + (var_r30 * 8)) = 0xFF;
    fn_801819CC(&sp14, 0xFF);
    return var_r31;
}
