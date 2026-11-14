#include "types.h"

typedef struct S_auto_fn_8004DB24_text_0 {
    u8 pad_000[0x8];
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
    f32 f_018;
    u8 pad_01C[0x64];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x52];
    u16 f_0DE;
    u8 pad_0E0[0x6];
    u8 f_0E6;
    u8 pad_0E7[0x29];
    f32 f_110;
    u8 pad_114[0x4];
    f32 f_118;
    u8 pad_11C[0xC];
    s32 f_128;
    u8 pad_12C[0x6];
    u16 f_132;
    f32 f_134;
    f32 f_138;
    f32 f_13C;
    u8 pad_140[0x14];
    u8 f_154;
    u8 f_155;
    u8 pad_156[0x2];
    u8 f_158;
    u8 pad_159[0x4B];
    f32 f_1A4;
    u8 pad_1A8[0x5C];
    f32 f_204;
    u8 pad_208[0x58];
    u8 f_260;
    u8 pad_261[0x7];
    s16 f_268;
    u8 pad_26A[0x42];
    s32 f_2AC;
    u8 pad_2B0[0x10];
    u8 * f_2C0;
    f32 f_2C4;
    f32 f_2C8;
    f32 f_2CC;
    u8 pad_2D0[0x4];
    f32 f_2D4;
    u8 pad_2D8[0x34];
    s32 f_30C;
    s32 f_310;
    f32 f_314;
    u8 pad_318[0x18];
    f32 f_330;
    u8 pad_334[0xA0];
    s32 f_3D4;
} S_auto_fn_8004DB24_text_0;
extern f32 fn_8003C370();
extern f32 fn_8003C844();
extern f32 fn_8015ECE4();
extern f64 fn_8003C7E8();
extern s32 fn_8006F280();
extern s32 fn_80090D98();
extern s32 fn_80091020();
extern s32 fn_8015F1BC();
extern void * fn_8004E73C();
extern void * fn_8005751C();
extern void fn_800328A8();
extern void fn_8003CE84();
extern void fn_8003CFD0();
extern void fn_800456D8();
extern void fn_800459F0();
extern void fn_80046ABC();
extern void fn_800472AC();
extern void fn_80047C18();
extern void fn_8004EC34();
extern void fn_800507D0();
extern void fn_80050C20();
extern void fn_80091A44();
extern void fn_80104778();
extern void fn_8015E8A8();
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_8038781C;
extern const f32 lbl_8038782C;
extern const f32 lbl_80387834;
extern const f32 lbl_80387844;
extern const f32 lbl_80387848;
extern const f32 lbl_8038784C;
extern const f32 lbl_80387850;
extern const f32 lbl_80387854;
extern const f32 lbl_80387880;
extern const f32 lbl_80387884;
extern const f32 lbl_80387888;
extern const f32 lbl_8038788C;
extern const f32 lbl_803878B8;
extern const f32 lbl_803878D8;
extern const f32 lbl_803878DC;
extern const f32 lbl_803878E0;
extern const f64 lbl_80387820;
extern f32 lbl_80385B00;
extern f64 lbl_80385200;
extern u8 lbl_80227990[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];

void fn_8004DB24(S_auto_fn_8004DB24_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    M2C_UNK spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f29_5;
    f32 temp_f29_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f30_5;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_4;
    f32 var_f2;
    f32 var_f30;
    f64 *var_r27;
    f64 var_f1_3;
    s32 temp_r3;
    s32 temp_ret;
    s8 var_r29;
    u16 temp_r3_2;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r26;
    u8 *temp_r25;
    u8 *temp_r26;
    u8 *var_r28;

    if ((s32) arg0->f_2AC == 0) {
        fn_800459F0((s32) arg0);
        arg0->f_158 = 1;
        arg0->f_2AC += 1;
    }
    arg0->f_204 = -((lbl_8038788C * lbl_80385B00) - arg0->f_204);
    temp_f1 = arg0->f_204;
    if (temp_f1 < lbl_8038780C) {
        arg0->f_204 = lbl_8038780C;
    }
    var_f30 = arg0->f_134;
    sp8 = arg0->f_138;
    temp_f29 = arg0->f_13C;
    fn_800456D8((s32) arg0, (s32) &sp8, temp_f1, lbl_80385B00, lbl_8038788C);
    arg0->f_2C8 += lbl_80387844 * lbl_80385B00 * sp8;
    temp_f2 = arg0->f_2C8;
    arg0->f_2C8 = -((lbl_80387848 * (lbl_80385B00 * temp_f2)) - temp_f2);
    if ((var_f30 > lbl_8038782C) && (temp_f29 > lbl_8038780C)) {
        var_f30 += lbl_803878B8 * ((var_f30 - lbl_8038782C) * temp_f29);
    }
    if ((var_f30 < lbl_80387888) && (temp_f29 < lbl_8038780C)) {
        var_f30 = -((lbl_803878B8 * ((lbl_8038782C + var_f30) * temp_f29)) - var_f30);
    }
    temp_f30 = lbl_8038784C * lbl_80385B00 * var_f30;
    arg0->f_2C4 -= temp_f30;
    arg0->f_2C4 = fn_8003C844(arg0->f_2C4);
    temp_f3 = lbl_80387834 * temp_f30;
    var_f2 = lbl_803878D8 * temp_f29 * lbl_80385B00;
    if (temp_f3 < lbl_8038780C) {
        var_f1 = -temp_f3;
    } else {
        var_f1 = temp_f3;
    }
    if (var_f2 < lbl_8038780C) {
        var_f0 = -var_f2;
    } else {
        var_f0 = var_f2;
    }
    if (var_f0 < var_f1) {
        var_f2 = temp_f3;
    }
    arg0->f_2CC += var_f2 + M2C_ERROR(/* Read from unset register $f1 */);
    temp_f1_2 = arg0->f_2CC;
    arg0->f_2CC = -((lbl_8038788C * (lbl_80385B00 * temp_f1_2)) - temp_f1_2);
    fn_80050C20(arg0);
    fn_800507D0((s32) arg0);
    fn_8004EC34((s32) arg0, 0, lbl_8038780C);
    if (arg0->f_084 > M2C_FIELD(fn_8005751C(), f32 *, 0xC)) {
        temp_f30_2 = arg0->f_084 - M2C_FIELD(fn_8005751C(), f32 *, 0xC);
        temp_f29_2 = M2C_FIELD(fn_8005751C(), f32 *, 0xC);
        arg0->f_084 -= fn_8003C370(lbl_8038780C, M2C_FIELD(fn_8005751C(), f32 *, 0x14) - temp_f29_2, lbl_80387850, lbl_80387850, temp_f30_2);
    }
    var_f1_2 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
    if (arg0->f_084 < var_f1_2) {
        temp_f30_3 = arg0->f_084 - M2C_FIELD(fn_8005751C(), f32 *, 0x10);
        temp_f29_3 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
        var_f1_2 = fn_8003C370(lbl_8038780C, -M2C_FIELD(fn_8005751C(), f32 *, 0x18) + temp_f29_3, lbl_80387850, lbl_80387850, temp_f30_3);
        arg0->f_084 -= var_f1_2;
    }
    fn_80046ABC((s32) arg0, var_f1_2);
    if (arg0->f_110 < (lbl_80387854 * arg0->f_118)) {
        arg0->f_1A4 = lbl_8038780C;
    }
    if (arg0->f_132 & 0x4000) {
        fn_800472AC((s32) arg0);
        temp_r3 = arg0->f_3D4;
        if ((temp_r3 >= 0) && (fn_80090D98(temp_r3) != 0)) {
            arg0->f_3D4 = fn_80091020(arg0->f_3D4, lbl_8038780C);
        }
        if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x154) == 0) {
            arg0->f_0DE = 0;
        }
        fn_800328A8((u32) arg0, 0U, (u32) (lbl_80227990 + 0x48 + (arg0->f_155 * 0x18)));
    }
    if ((s16) arg0->f_268 <= 0) {
        fn_80047C18(arg0, 8);
        return;
    }
    if ((u32) arg0->f_128 != 0U) {
        if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13E) == 1)) {
            temp_r25 = arg0->f_2C0;
            var_r28 = lbl_80227990 + 0x78;
            temp_f30_4 = arg0->f_2C4;
            temp_r26 = lbl_80227990 + 0x90;
            var_r29 = 0;
            var_r27 = &lbl_80385200;
loop_37:
            fn_8015E8A8(&spC, var_r28, &arg0->f_080);
            temp_f29_4 = fn_8015ECE4(lbl_80227990 + 0x90);
            if (fn_8015ECE4(&spC) < temp_f29_4) {
                if (fn_8003C7E8(*var_r27 - temp_f30_4) < lbl_8038780C) {
                    var_f1_3 = -fn_8003C7E8(*var_r27 - temp_f30_4);
                } else {
                    var_f1_3 = fn_8003C7E8(*var_r27 - temp_f30_4);
                }
                if (((f32) var_f1_3 < lbl_80387884) && (temp_f2_2 = M2C_FIELD(var_r28, f32 *, 0), temp_f3_2 = arg0->f_080, (((temp_f2_2 - M2C_FIELD(lbl_80227990, f32 *, 0x90)) < temp_f3_2) != 0)) && ((temp_f2_2 + M2C_FIELD(lbl_80227990, f32 *, 0x90)) > temp_f3_2) && (temp_f2_3 = M2C_FIELD(var_r28, f32 *, 4), temp_f1_3 = M2C_FIELD(temp_r26, f32 *, 4), temp_f3_3 = arg0->f_084, (((temp_f2_3 - temp_f1_3) < temp_f3_3) != 0)) && ((temp_f2_3 + temp_f1_3) > temp_f3_3) && (temp_f2_4 = M2C_FIELD(var_r28, f32 *, 8), temp_f1_4 = M2C_FIELD(temp_r26, f32 *, 8), temp_f3_4 = arg0->f_088, (((temp_f2_4 - temp_f1_4) < temp_f3_4) != 0)) && ((temp_f2_4 + temp_f1_4) > temp_f3_4)) {
                    var_r0 = 1U;
                } else {
                    goto block_49;
                }
            } else {
block_49:
                var_r0 = 0U;
            }
            if (var_r0 != 0U) {

            } else {
                var_r29 += 1;
                var_r27 += 4;
                var_r28 += 0xC;
                if (var_r29 >= 2) {
                    var_r29 = -1;
                } else {
                    goto loop_37;
                }
            }
            if (var_r29 >= 0) {
                arg0->f_260 = 1;
                M2C_FIELD(temp_r25, s8 *, 0xA4) = var_r29;
                fn_80047C18(arg0, 0xB);
                return;
            }
            goto block_56;
        }
block_56:
        var_r26 = 0U;
        if (arg0->f_330 >= lbl_803878DC) {
            if (arg0->f_132 & 0x80) {
                arg0->f_30C = 1;
                var_r26 = 1U;
                arg0->f_310 = 0;
            }
            if (arg0->f_132 & 0x40) {
                var_r26 = 1U;
                arg0->f_30C = 0;
                arg0->f_310 = 0;
            }
        }
        temp_f29_5 = M2C_FIELD(fn_8005751C(), f32 *, 8);
        temp_f1_5 = arg0->f_080;
        temp_f0 = arg0->f_088;
        var_f1_4 = temp_f1_5 * temp_f1_5;
        temp_f2_5 = M2C_FIELD(fn_8005751C(), f32 *, 8) * temp_f29_5;
        if (((var_f1_4 + (temp_f0 * temp_f0)) > temp_f2_5) || (temp_ret = fn_8006F280((u32) &arg0->f_080, 0U, var_f1_4, temp_f2_5), var_f1_4 = (*( f32 *)(void *)&(temp_ret)), ((temp_ret < 0) != 0))) {
            var_r0_2 = 1U;
        } else {
            var_r0_2 = 0U;
        }
        if (var_r0_2 != 0U) {
            var_r26 = 1U;
            arg0->f_30C = 1;
            arg0->f_310 = 1;
        }
        if (var_r26 != 0U) {
            arg0->f_314 = (f32) fn_8015F1BC(-arg0->f_080, -arg0->f_088) / lbl_8038781C;
            if ((s32) arg0->f_30C == 1) {
                fn_80091A44((s32) arg0->f_0E6, 0x110, 0, 0, 0, lbl_80387808, lbl_8038780C);
                fn_80047C18(arg0, 5);
                return;
            }
            fn_80091A44((s32) arg0->f_0E6, 0x111, 0, 0, 0, lbl_80387808, lbl_8038780C);
            fn_80047C18(arg0, 6);
            return;
        }
        temp_r3_2 = arg0->f_132;
        if (temp_r3_2 & 0x800) {
            arg0->f_2D4 = lbl_803878E0;
            fn_80047C18(arg0, 7);
            return;
        }
        if (temp_r3_2 & 0x1000) {
            arg0->f_2D4 = lbl_80387850;
            fn_80047C18(arg0, 7);
            return;
        }
        if (temp_r3_2 & 0x2000) {
            if (fn_8004E73C((s32) arg0, var_f1_4) != NULL) {
                fn_80047C18(arg0, 4);
                return;
            }
            fn_80104778((u32) arg0->f_0E6);
        }
    } else {
        temp_f30_5 = arg0->f_080;
        temp_f31 = arg0->f_088;
        temp_f29_6 = lbl_80387880 + M2C_FIELD(fn_8005751C(), f32 *, 8);
        temp_f2_6 = M2C_FIELD(fn_8005751C(), f32 *, 8);
        temp_f1_6 = (lbl_80387880 + temp_f2_6) * temp_f29_6;
        if (((temp_f30_5 * temp_f30_5) + (temp_f31 * temp_f31)) > temp_f1_6) {
            fn_8003CE84((s32) lbl_802B2900, (s32) arg0, temp_f1_6, temp_f2_6);
            fn_8003CFD0((s32) lbl_802B2900, (s32) arg0);
        }
    }
}