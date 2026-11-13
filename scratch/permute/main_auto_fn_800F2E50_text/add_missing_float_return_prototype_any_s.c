#include "types.h"
extern u32 saved_reg_f30;

extern s8 *lbl_80386AF0;
extern const s32 lbl_80389A08;
extern f32 lbl_80389A18;
extern f32 lbl_80389A20;
extern f32 lbl_80389A24;
extern f32 lbl_80389A34;
extern f32 lbl_80389A38;
extern f32 lbl_80389A50;
extern f32 lbl_80389A54;
extern f32 lbl_80389A58;
extern f32 lbl_80389A5C;
extern f32 lbl_80389A60;
extern f32 lbl_80389A64;
extern f32 lbl_80389A68;
extern f32 lbl_80389A6C;
extern f32 lbl_80389A70;
extern f32 lbl_80389A74;
extern f32 lbl_80389A78;
extern f32 lbl_80389A7C;
extern u32 lbl_8038B6E8;

u32 fn_800F2E50(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f64 sp150;
    f64 sp148;
    f64 sp140;
    f64 sp138;
    f32 temp_f2_3;
    f64 sp128;
    f64 sp120;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    u32 sp34;
    u32 unksp33;
    u32 unksp32;
    u32 unksp31;
    s32 sp30;                                       /* compiler-managed */
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f14;
    f32 temp_f16;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f27;
    f32 temp_f2_2;
    f64 sp130;
    f32 temp_f2_4;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f26;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f64 temp_f2;
    s32 temp_r28;
    s32 temp_r7;
    s32 var_r27;
    s32 var_r6;
    s8 *temp_r3_10;
    s8 *temp_r3_11;
    s8 *temp_r3_12;
    s8 *temp_r3_2;
    s8 *temp_r3_3;
    s8 *temp_r3_4;
    s8 *temp_r3_5;
    s8 *temp_r3_6;
    s8 *temp_r3_7;
    s8 *temp_r3_8;
    s8 *temp_r3_9;
    s8 *temp_r4;
    s8 *var_r3;
    s8 *var_r4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r4_2;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r4_4;
    u8 var_r3_2;
    void *temp_r3;
    void *temp_r4_5;
    void *temp_r5;
    void *temp_r6;

    temp_f2 = fabs(farg1);
    var_f30 = lbl_80389A18;
    sp34 = lbl_8038B6E8;
    sp30 = lbl_80389A08;
    temp_f0 = lbl_80389A38 - ((f32) temp_f2 / (farg0 * lbl_80389A24));
    if (temp_f0 < var_f30) {

    } else {
        var_f30 = temp_f0;
    }
    var_f26 = lbl_80389A18;
    var_r27 = 0;
    temp_f1 = lbl_80389A50 / (f32) M2C_BITWISE(f64, fn_801FF45C(arg0, lbl_8038B6E8, arg2, arg3, ((s32)0), farg0));
    temp_r4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4 + 1);
    temp_f2_2 = farg1 / lbl_80389A54;
    *temp_r4 = 0x98;
    temp_f16 = lbl_80389A38;
    temp_r28 = (s32) temp_f1;
    var_f28 = temp_f2_2;
    temp_f19 = var_f26;
    temp_f18 = lbl_80389A58;
    var_r4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    var_r3 = var_r4 + 2;
    var_f29 = -temp_f2_2;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = var_r3;
    sp150 = (f64) var_f26;
    temp_f27 = temp_f16 / (f32) temp_r28;
    temp_f21 = lbl_80389A5C;
    *var_r4 = (s16) ((temp_r28 * 2) & 0xFFFE);
    temp_f22 = lbl_80389A34;
    temp_f23 = lbl_80389A6C;
    temp_f25 = temp_f18 / (f32) temp_r28;
    temp_f24 = lbl_80389A24;
    sp120 = (f64) lbl_80389A68;
    sp128 = (f64) lbl_80389A74;
    sp130 = (f64) lbl_80389A20;
    sp138 = (f64) lbl_80389A70;
    sp140 = (f64) lbl_80389A78;
    sp148 = (f64) lbl_80389A7C;
loop_19:
    if (var_r27 < temp_r28) {
loop_6:
        if (var_f28 < temp_f19) {
            var_f28 += temp_f16;
            var_f29 -= temp_f16;
            goto loop_6;
        }
loop_9:
        ((s32)0);
        if (var_f28 == temp_f16) {
            var_f28 -= temp_f16;
            var_f29 += temp_f16;
            goto loop_9;
        }
        temp_f14 = (f32) var_r27 / (f32) (temp_r28 - 1);
        temp_f1_2 = (f32) M2C_FIELD(arg0, s32 *, 0x48);
        temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x5C);
        temp_f1_3 = (f32) M2C_FIELD(arg0, s32 *, 0x68);
        sp30 = (s8) (((f32) M2C_FIELD(arg0, u8 *, 0x5D) * M2C_BITWISE(f32, fn_8015F068((u32) (s32) ((temp_f1_2 * var_f28) + (f32) M2C_FIELD(arg0, s32 *, 0x40)), (u32) var_r4, temp_f1_2))) + (f32) temp_r4_2);
        temp_r4_3 = M2C_FIELD(arg0, u8 *, 0x7C);
        temp_f1_4 = (f32) M2C_FIELD(arg0, s32 *, 0x88);
        unksp31 = (s8) (((f32) M2C_FIELD(arg0, u8 *, 0x7D) * M2C_BITWISE(f32, fn_8015F068((u32) (s32) ((temp_f1_3 * var_f28) + (f32) M2C_FIELD(arg0, s32 *, 0x60)), (u32) temp_r4_2, temp_f1_3))) + (f32) temp_r4_3);
        temp_r4_4 = M2C_FIELD(arg0, u8 *, 0x9C);
        temp_f1_5 = (f32) M2C_FIELD(arg0, s32 *, 0xA8);
  temp_ret = fn_8015F068((u32) (s32) ((temp_f1_5 * var_f28) + (f32) M2C_FIELD(arg0, s32 *, 0xA0)), (u32) temp_r4_4, temp_f1_5);
         unksp32 = (s8) (((f32) M2C_FIELD(arg0, u8 *, 0x9D) * M2C_BITWISE(f32, fn_8015F068((u32) (s32) ((temp_f1_4 * var_f28) + (f32) M2C_FIELD(arg0, s32 *, 0x80)), (u32) temp_r4_3, temp_f1_4))) + (f32) temp_r4_4);
        temp_f1_6 = M2C_BITWISE(f32, temp_ret);
        var_r4_2 = (u32) (u64) temp_ret;
        var_r3_2 = M2C_FIELD(arg0, u8 *, 0xBD);
        unksp33 = (s8) (var_f30 * (((f32) var_r3_2 * temp_f1_6) + (f32) M2C_FIELD(arg0, u8 *, 0xBC)));
        if (temp_f14 < temp_f21) {
            /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8015F068((u32) (s32) (lbl_80389A60 * temp_f14), var_r4_2, temp_f1_6);
            temp_f1_7 = M2C_BITWISE(f32, temp_ret_2);
            var_r4_2 = (u32) (u64) temp_ret_2;
            var_r3_2 = (u8) unksp33;
            unksp33 = (s8) ((f32) var_r3_2 * temp_f1_7);
        } else if (temp_f14 > lbl_80389A64) {
            temp_ret_3 = fn_8015F068((u32) (s32) (lbl_80389A60 * (lbl_80389A38 - temp_f14)), var_r4_2, lbl_80389A60);
            temp_f1_8 = M2C_BITWISE(f32, temp_ret_3);
            var_r4_2 = (u32) (u64) temp_ret_3;
            var_r3_2 = (u8) unksp33;
            unksp33 = (s8) ((f32) var_r3_2 * temp_f1_8);
        }
        temp_f31 = var_f28 * temp_f22;
        var_r6 = (s32) (f32) M2C_BITWISE(f64, fn_801FF69C((u32) var_r3_2, var_r4_2, ((s32)0), ((s32)0), ((s32)0), temp_f31));
        temp_f31_2 = temp_f31 - (f32) var_r6;
        var_ctr = (u32) (0x11 - var_r6) / 18U;
        if (var_r6 < 0) {
            do {
                var_r6 += 0x12;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        var_ctr_2 = (u32) var_r6 / 18U;
        if (var_r6 >= 0x12) {
            do {
                var_r6 -= 0x12;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
        temp_f5 = temp_f31_2 - temp_f16;
        temp_f1_9 = temp_f16 + temp_f31_2;
        temp_f0_2 = temp_f31_2 - (f32) sp120;
        temp_r7 = M2C_FIELD(arg0, s32 *, 0x1BC);
        temp_r6 = (void *) (temp_r7 + (var_r6 * 0xC));
        temp_f3 = (temp_f0_2 * (-temp_f31_2 * temp_f5)) / temp_f23;
        temp_r5 = (void *) (temp_r7 + ((var_r6 - 1) * 0xC));
        temp_r4_5 = (void *) (temp_r7 + ((var_r6 + 1) * 0xC));
        temp_f1_10 = (temp_f5 * (temp_f1_9 * temp_f31_2)) / temp_f23;
        temp_r3 = (void *) (temp_r7 + ((var_r6 + 2) * 0xC));
        temp_f2_3 = temp_f0_2 * (temp_f1_9 * temp_f5) * temp_f24;
        temp_f0_3 = temp_f0_2 * (-temp_f1_9 * temp_f31_2) * temp_f24;
        sp40 = (M2C_FIELD(temp_r3, f32 *, 8) * temp_f1_10) + ((M2C_FIELD(temp_r4_5, f32 *, 8) * temp_f0_3) + ((M2C_FIELD(temp_r5, f32 *, 8) * temp_f3) + (M2C_FIELD(temp_r6, f32 *, 8) * temp_f2_3)));
        sp38 = (M2C_FIELD(temp_r3, f32 *, 0) * temp_f1_10) + ((M2C_FIELD(temp_r4_5, f32 *, 0) * temp_f0_3) + ((M2C_FIELD(temp_r5, f32 *, 0) * temp_f3) + (M2C_FIELD(temp_r6, f32 *, 0) * temp_f2_3)));
        sp4C = sp40;
        sp44 = sp38;
        sp3C = (M2C_FIELD(temp_r3, f32 *, 4) * temp_f1_10) + ((M2C_FIELD(temp_r4_5, f32 *, 4) * temp_f0_3) + ((M2C_FIELD(temp_r5, f32 *, 4) * temp_f3) + (M2C_FIELD(temp_r6, f32 *, 4) * temp_f2_3)));
        temp_f1_11 = (f32) sp130 * (sp4C + var_f29);
        sp48 = sp3C;
        sp44 *= M2C_FIELD(arg0, f32 *, 0x1C);
        temp_f4 = (f32) sp138 + M2C_BITWISE(f32, fn_8015EFD0((u32) (s32) ((f32) sp128 * temp_f1_11), (u32) temp_r4_5, temp_f1_11));
        temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        sp2C = sp44;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 4);
        *temp_r3_2 = sp2C;
        sp28 = temp_f18;
        temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x18) * (sp4C + var_f29);
        sp20 = var_f26;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 4);
        *temp_r3_3 = sp28;
        temp_r3_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        sp24 = temp_f2_4;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_4 + 4);
        sp18 = sp44;
        *temp_r3_4 = sp24;
        sp1C = (f32) sp150;
        temp_r3_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_5 + 4);
        *temp_r3_5 = sp34;
        sp10 = temp_f2_4;
        temp_r3_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        sp48 = temp_f4;
        temp_f1_12 = temp_f4 + ((temp_f16 - ((f32) (u8) unksp31 / (f32) sp140)) / (f32) sp148);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_6 + 4);
        *temp_r3_6 = sp20;
        temp_f0_4 = temp_f1_12 * temp_f18;
        sp14 = temp_f0_4;
        temp_r3_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        sp48 = temp_f1_12;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_7 + 4);
        *temp_r3_7 = sp1C;
        sp48 = temp_f0_4;
        temp_r3_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        sp4C = temp_f2_4;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_8 + 4);
        *temp_r3_8 = sp18;
        temp_r3_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (4 + temp_r3_9);
        *temp_r3_9 = sp14;
        temp_r3_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_10 + 4);
        *temp_r3_10 = sp10;
        var_f28 += temp_f27;
        spC = var_f26;
        var_f26 += temp_f25;
        temp_r3_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        var_r27 += 1;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (4 + temp_r3_11);
        *temp_r3_11 = (s32) sp30;
        sp8 = temp_f16;
        temp_r3_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_12 + 4);
        *temp_r3_12 = spC;
        var_r4 = lbl_80386AF0;
        var_r3 = M2C_FIELD(var_r4, s8 **, 8);
        M2C_FIELD(var_r4, s8 **, 8) = (s8 *) (var_r3 + 4);
        *var_r3 = sp8;
        goto loop_19;
    }
    return (u32) var_r3;
}
