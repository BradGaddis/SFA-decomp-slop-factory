#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_8038AE28;
extern f32 lbl_8038AE2C;

u32 fn_80179A94(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s32 sp3F60;
    f32 sp3F5C;
    s32 sp3F58;
    s32 sp3F54;
    s32 sp3F50;
    s32 sp3F4C;
    s32 sp3F48;
    M2C_UNK sp68;
    s32 sp64;
    f32 sp60;
    s32 sp5C;
    s32 sp58;
    s16 sp56;
    u8 *unksp22;
    u8 *unksp1E;
    u8 *unksp16;
    u8 *unksp1A;
    u8 *unksp3A;
    u8 *unksp32;
    u8 *unksp36;
    u8 *unksp5A;
    u8 *unksp3E;
    s16 sp54;                                       /* compiler-managed */
    s16 sp52;
    s16 sp50;                                       /* compiler-managed */
    s16 sp4E;
    s16 sp4C;                                       /* compiler-managed */
    s32 sp48;
    f32 sp44;
    s32 sp40;                                       /* compiler-managed */
    s32 sp3C;                                       /* compiler-managed */
    s32 sp38;                                       /* compiler-managed */
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    f32 sp28;
    s32 sp24;                                       /* compiler-managed */
    s32 sp20;                                       /* compiler-managed */
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    u8 sp13;
    u8 sp12;
    u8 sp11;
    u8 sp10;
    u8 spF;
    u8 spE;
    u8 spD;
    u8 spC;
    u8 spB;
    u8 spA;
    u8 sp9;
    u8 sp8;
    M2C_UNK *var_r24_6;
    M2C_UNK *var_r28_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f6;
    f32 var_f1;
    f32 var_f31;
    s32 temp_r7_2;
    s32 var_r12;
    s32 var_r23;
    s32 var_r23_2;
    s32 var_r23_3;
    s32 var_r23_4;
    s32 var_r23_5;
    s32 var_r23_6;
    s32 var_r28;
    s32 var_r29_2;
    s32 var_r30;
    s32 var_r6;
    s32 var_r6_2;
    u16 temp_r0;
    u16 temp_r0_2;
    u16 temp_r23;
    u16 temp_r24;
    u16 temp_r25;
    u16 temp_r26;
    u16 temp_r26_2;
    u16 temp_r30;
    u16 temp_r4_2;
    u16 temp_r4_3;
    u32 var_r11;
    u32 var_r24;
    u32 var_r24_2;
    u32 var_r24_3;
    u32 var_r24_4;
    u32 var_r24_5;
    u32 var_r29;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r4;
    void *temp_r5;
    void *temp_r7;
    void *var_r3;
    void *var_r3_2;

    var_f1 = farg0;
    ((s32)0);
    temp_r4 = M2C_FIELD(arg1, void **, 0);
    if (M2C_FIELD(temp_r4, u16 *, 0) & 0x100) {
        var_r3 = M2C_FIELD(arg2, void **, 0);
        var_r29 = arg0;
        if (!(M2C_FIELD(var_r3, u16 *, 0) & 0x100)) {
            var_r30 = 0;
            var_r28 = 0;
loop_16:
            temp_r3_5 = M2C_FIELD(arg1, void **, 0);
            if (var_r30 < (s32) M2C_FIELD(temp_r3_5, u16 *, 2)) {
                var_f1 = M2C_BITWISE(f32, fn_80178E98(arg1, var_r29, (u32) var_r30, ((s32)0), ((s32)0), var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                if ((arg2 != 0) && ((u8) *(M2C_FIELD(arg1, u8 ***, 8) + (var_r28 + 4)) == 7)) {
                    temp_r5 = M2C_FIELD(arg2, void **, 0);
                    var_r6 = M2C_FIELD(arg2, s32 *, 0x18);
                    temp_r4_2 = M2C_FIELD(temp_r5, u16 *, 0);
                    if ((temp_r4_2 & 2) && (*((u8 *) M2C_FIELD(arg2, u8 ***, 8) + (var_r28 + 7)) & 2)) {
                        var_r3_2 = NULL;
                    } else if ((temp_r4_2 & 4) && (var_r6 != 0)) {
                        temp_r7 = (void *) (M2C_FIELD(arg2, s32 *, 8) + var_r28);
                        if (M2C_FIELD(temp_r7, u8 *, 7) & 4) {
                            var_r6 = 0;
                            goto block_13;
                        }
                        var_r3_2 = (void *) (M2C_FIELD(M2C_FIELD(arg2, void **, 4), s32 *, 0xC) + (((var_r6 - 1) * M2C_FIELD(temp_r5, u16 *, 6)) + M2C_FIELD(temp_r7, s32 *, 8) + M2C_FIELD(arg2, s32 *, 0x10)));
                    } else {
block_13:
                        var_r3_2 = *(M2C_FIELD(arg2, u8 ***, 8) + (var_r28 + 0xC)) + ((var_r6 * M2C_FIELD(M2C_FIELD(arg2, void **, 4), s32 *, 0xC)) + M2C_FIELD(arg2, s32 *, 0x10));
                    }
                    sp13 = M2C_FIELD(var_r3_2, u8 *, 0);
                    sp12 = M2C_FIELD(var_r3_2, u8 *, 1);
                    sp11 = M2C_FIELD(var_r3_2, u8 *, 2);
                    sp10 = M2C_FIELD(var_r3_2, u8 *, 3);
                    M2C_FIELD(var_r29, f32 *, 0) = M2C_BITWISE(f32, sp10);
                    spF = M2C_FIELD(var_r3_2, u8 *, 4);
                    spE = M2C_FIELD(var_r3_2, u8 *, 5);
                    spD = M2C_FIELD(var_r3_2, u8 *, 6);
                    spC = M2C_FIELD(var_r3_2, u8 *, 7);
                    M2C_FIELD(var_r29, f32 *, 4) = M2C_BITWISE(f32, spC);
                    spB = M2C_FIELD(var_r3_2, u8 *, 8);
                    spA = M2C_FIELD(var_r3_2, u8 *, 9);
                    sp9 = M2C_FIELD(var_r3_2, u8 *, 0xA);
                    sp8 = M2C_FIELD(var_r3_2, u8 *, 0xB);
                    M2C_FIELD(var_r29, f32 *, 8) = M2C_BITWISE(f32, sp8);
                }
                var_r29 += 0x20;
                var_r28 += 0x10;
                var_r30 += 1;
                goto loop_16;
            }
            ((s32)0);
            return (u32) temp_r3_5;
        }
        /* Duplicate return node #59. Try simplifying control flow for better match */
        ((s32)0);
        return (u32) var_r3;
    }
    temp_r7_2 = M2C_FIELD(temp_r4, u8 *, 0xF) & 0xF;
    if (temp_r7_2 < 2) {
        if (temp_r7_2 < 0) {
            goto block_32;
        }
        temp_f1 = M2C_FIELD(arg1, f32 *, 0x1C);
        var_r6_2 = (s32) temp_f1;
        var_r29_2 = var_r6_2 + 1;
        if (var_r29_2 < (s32) M2C_FIELD(temp_r4, u16 *, 4)) {
            temp_f2 = (f32) var_r6_2;
            var_f31 = temp_f1 - temp_f2;
            if (lbl_8038AE2C == var_f31) {
                M2C_FIELD(arg1, u32 *, 0x18) = fn_801EFB1C(temp_f1, temp_f2);
                var_r24 = arg0;
                var_r23 = 0;
loop_25:
                temp_r3_4 = M2C_FIELD(arg1, void **, 0);
                if (var_r23 < (s32) M2C_FIELD(temp_r3_4, u16 *, 2)) {
                    fn_8017886C(var_r24, arg1, arg2, (u32) var_r23);
                    var_r24 += 0x20;
                    var_r23 += 1;
                    goto loop_25;
                }
                ((s32)0);
                return (u32) temp_r3_4;
            }
            if (lbl_8038AE28 == var_f31) {
                M2C_FIELD(arg1, u32 *, 0x18) = (u32) var_r29_2;
                var_r24_2 = arg0;
                var_r23_2 = 0;
loop_30:
                temp_r3_3 = M2C_FIELD(arg1, void **, 0);
                if (var_r23_2 < (s32) M2C_FIELD(temp_r3_3, u16 *, 2)) {
                    fn_8017886C(var_r24_2, arg1, arg2, (u32) var_r23_2);
                    var_r24_2 += 0x20;
                    var_r23_2 += 1;
                    goto loop_30;
                }
                ((s32)0);
                return (u32) temp_r3_3;
            }
            goto block_45;
        }
        M2C_FIELD(arg1, u32 *, 0x18) = fn_801EFB1C(temp_f1, farg1);
        var_r3 = (void *) (fn_801781FC(arg0, arg1, arg2));
        ((s32)0);
        return (u32) var_r3;
    }
block_32:
    temp_f3 = M2C_FIELD(arg1, f32 *, 0x1C);
    temp_f1_2 = temp_f3 / (f32) temp_r7_2;
    var_r6_2 = (s32) temp_f1_2;
    var_r29_2 = var_r6_2 + 1;
    if (var_r29_2 > (s32) ((s32) M2C_FIELD(temp_r4, u16 *, 4) / temp_r7_2)) {
        var_f31 = (f32) ((s32) temp_f3 % temp_r7_2) / (f32) (M2C_FIELD(temp_r4, u16 *, 4) % temp_r7_2);
    } else {
        var_f31 = temp_f1_2 - (f32) var_r6_2;
    }
    if (lbl_8038AE2C == var_f31) {
        M2C_FIELD(arg1, u32 *, 0x18) = (u32) var_r6_2;
        var_r24_3 = arg0;
        var_r23_3 = 0;
loop_38:
        temp_r3_2 = M2C_FIELD(arg1, void **, 0);
        if (var_r23_3 < (s32) M2C_FIELD(temp_r3_2, u16 *, 2)) {
            fn_8017886C(var_r24_3, arg1, arg2, (u32) var_r23_3);
            var_r24_3 += 0x20;
            var_r23_3 += 1;
            goto loop_38;
        }
        ((s32)0);
        return (u32) temp_r3_2;
    }
    if (lbl_8038AE28 == var_f31) {
        M2C_FIELD(arg1, u32 *, 0x18) = (u32) var_r29_2;
        var_r24_4 = arg0;
        var_r23_4 = 0;
loop_43:
        temp_r3 = M2C_FIELD(arg1, void **, 0);
        if (var_r23_4 < (s32) M2C_FIELD(temp_r3, u16 *, 2)) {
            fn_8017886C(var_r24_4, arg1, arg2, (u32) var_r23_4);
            var_r24_4 += 0x20;
            var_r23_4 += 1;
            goto loop_43;
        }
        ((s32)0);
        return (u32) temp_r3;
    }
block_45:
    M2C_FIELD(arg1, u32 *, 0x18) = (u32) var_r6_2;
    var_r24_5 = arg0;
    var_r23_5 = 0;
loop_47:
    if (var_r23_5 < (s32) M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 2)) {
        fn_8017886C(var_r24_5, arg1, arg2, (u32) var_r23_5);
        var_r24_5 += 0x20;
        var_r23_5 += 1;
        goto loop_47;
    }
    var_r28_2 = &sp68;
    M2C_FIELD(arg1, u32 *, 0x18) = (u32) var_r29_2;
    var_r24_6 = var_r28_2;
    var_r23_6 = 0;
loop_50:
    if (var_r23_6 < (s32) M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 2)) {
        fn_8017886C((u32) var_r24_6, arg1, arg2, (u32) var_r23_6);
        var_r24_6 += 0x20;
        var_r23_6 += 1;
        goto loop_50;
    }
    var_r11 = arg0;
    var_r12 = 0;
loop_56:
    if (var_r12 < (s32) M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 2)) {
        temp_f2_2 = M2C_FIELD(var_r11, f32 *, 0);
        sp20 = sp58;
        sp3C = sp58;
        M2C_FIELD(var_r11, f32 *, 0) = (f32) ((var_f31 * (M2C_FIELD(var_r28_2, f32 *, 0) - temp_f2_2)) + temp_f2_2);
        temp_f2_3 = M2C_FIELD(var_r11, f32 *, 4);
        M2C_FIELD(var_r11, f32 *, 4) = (f32) ((var_f31 * (M2C_FIELD(var_r28_2, f32 *, 4) - temp_f2_3)) + temp_f2_3);
        temp_f2_4 = M2C_FIELD(var_r11, f32 *, 8);
        sp24 = sp5C;
        sp28 = sp60;
        M2C_FIELD(var_r11, f32 *, 8) = (f32) ((var_f31 * (M2C_FIELD(var_r28_2, f32 *, 8) - temp_f2_4)) + temp_f2_4);
        sp4C = M2C_FIELD(var_r11, s16 *, 0x18);
        sp4E = M2C_FIELD(var_r11, s16 *, 0x1A);
        sp50 = M2C_FIELD(var_r11, s16 *, 0x1C);
        sp14 = (s32) sp4C;
        sp52 = M2C_FIELD(var_r28_2, s16 *, 0x18);
        sp54 = M2C_FIELD(var_r28_2, s16 *, 0x1A);
        sp56 = M2C_FIELD(var_r28_2, s16 *, 0x1C);
        sp18 = (s32) sp50;
        sp1C = (s32) sp54;
        temp_r0 = (unsigned short) (unksp1A - (u16) sp14);
        temp_r26 = (u16) sp1C - (u32) unksp16;
        temp_r25 = (unsigned short) (unksp1E - (u16) sp18);
        sp30 = (s32) sp4C;
        sp34 = (s32) sp50;
        sp38 = (s32) sp54;
        sp40 = sp5C;
        temp_f6 = ((f32) (s16) temp_r25 * (f32) (s16) temp_r25) + (((f32) (s16) temp_r0 * (f32) (s16) temp_r0) + ((f32) (s16) temp_r26 * (f32) (s16) temp_r26));
        sp44 = sp60;
        sp48 = sp64;
        sp2C = sp64;
        sp20 = temp_r0;
        unksp22 = (unsigned char *) (temp_r26);
        sp24 = temp_r25;
        sp28 = temp_f6;
        temp_r4_3 = (unsigned short) (unksp36 + 0x8000);
        temp_r0_2 = 0x8000 - (u16) sp38;
        temp_r24 = temp_r4_3 - (u16) sp30;
        temp_r26_2 = temp_r0_2 - (u32) unksp32;
        temp_r23 = (unsigned short) (unksp3A + 0x8000);
        temp_r30 = temp_r23 - (u16) sp34;
        unksp36 = (unsigned char *) (temp_r4_3);
        sp38 = temp_r0_2;
        unksp3A = (unsigned char *) (temp_r23);
        sp3C = temp_r24;
        temp_f1_3 = ((f32) (s16) temp_r30 * (f32) (s16) temp_r30) + (((f32) (s16) temp_r24 * (f32) (s16) temp_r24) + ((f32) (s16) temp_r26_2 * (f32) (s16) temp_r26_2));
        unksp3E = (unsigned char *) (temp_r26_2);
        sp40 = temp_r30;
        sp44 = temp_f1_3;
        if (temp_f6 < temp_f1_3) {
            sp3F48 = (s32) sp4C;
            sp3F4C = (s32) sp50;
            sp3F50 = (s32) sp54;
            sp3F54 = (s32) sp20;
            sp3F58 = (s32) sp24;
            sp3F5C = sp28;
            sp3F60 = sp64;
        } else {
            sp3F48 = (s32) sp4C;
            sp3F4C = sp34;
            sp3F50 = (s32) sp38;
            sp3F54 = (s32) sp3C;
            sp3F58 = (s32) sp40;
            sp3F5C = sp44;
            sp3F60 = sp64;
        }
        var_r28_2 += 0x20;
        var_r12 += 1;
        sp58 = sp3F54;
        sp4C = sp3F48;
        sp50 = sp3F4C;
        sp5C = sp3F58;
        M2C_FIELD(var_r11, s16 *, 0x18) = (s16) ((var_f31 * (f32) (s16) sp58) + (f32) (u16) sp4C);
        sp54 = sp3F50;
        M2C_FIELD(var_r11, s16 *, 0x1A) = (s16) ((var_f31 * (f32)(u32) unksp5A) + (f32) (u16) sp4E);
        sp60 = sp3F5C;
        sp64 = sp3F60;
        M2C_FIELD(var_r11, s16 *, 0x1C) = (s16) ((var_f31 * (f32) (s16) sp5C) + (f32) (u16) sp50);
        var_r11 += 0x20;
        goto loop_56;
    }
    ((s32)0);
    return 0x8000U;
}
