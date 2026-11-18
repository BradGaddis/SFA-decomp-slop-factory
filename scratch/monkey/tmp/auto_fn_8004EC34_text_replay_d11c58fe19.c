#include "types.h"

typedef struct S_auto_fn_8004EC34_text_0 {
    u8 pad_000[0x80];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x4];
    s32 f_090;
    s32 f_094;
    s32 f_098;
    u8 pad_09C[0x4A];
    u8 f_0E6;
    u8 pad_0E7[0x29];
    f32 f_110;
    u8 pad_114[0x2A];
    u8 f_13E;
    u8 pad_13F[0x16];
    u8 f_155;
    u8 pad_156[0x66];
    f32 f_1BC;
    u8 pad_1C0[0x4];
    f32 f_1C4;
    f32 f_1C8;
    f32 f_1CC;
    u8 pad_1D0[0x94];
    s16 f_264;
    u8 pad_266[0x8];
    s16 f_26E;
    u8 pad_270[0x54];
    f32 f_2C4;
    f32 f_2C8;
    f32 f_2CC;
    u8 f_2D0;
    u8 f_2D1;
    u8 pad_2D2[0x6];
    f32 f_2D8;
    f32 f_2DC;
    f32 f_2E0;
    f32 f_2E4;
    f32 f_2E8;
    f32 f_2EC;
    f32 f_2F0;
    f32 f_2F4;
    u8 pad_2F8[0x4];
    f32 f_2FC;
    u8 pad_300[0x4];
    s32 f_304;
    u8 pad_308[0x8];
    s32 f_310;
} S_auto_fn_8004EC34_text_0;
extern f32 fn_80061F84();
extern f32 fn_80066520();
extern s32 fn_80045FD4();
extern void * fn_8004FF28();
extern void fn_8003C370();
extern void fn_8003C754();
extern void fn_8004600C();
extern void fn_8004F0FC();
extern void fn_8015E874();
extern void fn_8015E8A8();
extern void fn_8015E8DC();
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387810;
extern const f32 lbl_80387814;
extern const f32 lbl_8038781C;
extern const f32 lbl_8038782C;
extern const f32 lbl_8038783C;
extern const f32 lbl_80387870;
extern const f32 lbl_803878A0;
extern const f32 lbl_80387904;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern f64 lbl_803851F8;
extern u8 lbl_802A2B60[];

void fn_8004EC34(S_auto_fn_8004EC34_text_0 *arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    u32 sp3C;
    u32 sp40;
    u32 sp8A;
    M2C_UNK sp84;
    M2C_UNK sp50;
    f32 sp4C;
    s32 sp48;
    s32 sp44;
    f32 sp38;
    M2C_UNK sp2C;
    M2C_UNK sp20;
    M2C_UNK sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    S_auto_fn_8004EC34_text_0 *var_r28;
    S_auto_fn_8004EC34_text_0 *var_r29;
    f32 *temp_r3;
    f32 *temp_r3_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r30;
    s32 var_r27;
    u32 var_r0;
    u32 var_r30;

    arg0->f_2D0 = 0;
    arg0->f_2FC -= lbl_80385B08;
    temp_r0 = (s32) (lbl_8038781C * arg0->f_2C4);
    sp44 = temp_r0;
    sp4C = lbl_80387808;
    temp_r0_2 = -(s32) (lbl_8038781C * arg0->f_2C8);
    sp48 = temp_r0_2;
    arg0->f_090 = -temp_r0_2;
    arg0->f_094 = temp_r0;
    arg0->f_098 = (s32) (lbl_8038781C * arg0->f_2CC);
    fn_8003C754(&sp38, &sp44);
    temp_f1 = arg0->f_2E4;
    if (temp_f1 > lbl_8038780C) {
        arg0->f_080 += arg0->f_2D8 * (temp_f1 * lbl_80385B00);
        arg0->f_084 += arg0->f_2DC * (arg0->f_2E4 * lbl_80385B00);
        arg0->f_088 += arg0->f_2E0 * (arg0->f_2E4 * lbl_80385B00);
        arg0->f_110 = lbl_8038780C;
        arg0->f_2E4 = -((lbl_803878A0 * lbl_80385B00) - arg0->f_2E4);
    }
    temp_f1_2 = arg0->f_2F4;
    if (temp_f1_2 > lbl_8038780C) {
        arg0->f_080 += arg0->f_2E8 * (temp_f1_2 * lbl_80385B00);
        arg0->f_084 += arg0->f_2EC * (arg0->f_2F4 * lbl_80385B00);
        arg0->f_088 += arg0->f_2F0 * (arg0->f_2F4 * lbl_80385B00);
        arg0->f_2F4 = -((lbl_803878A0 * lbl_80385B00) - arg0->f_2F4);
    }
    fn_8015E8DC(&sp2C, &sp38, arg0->f_110 * lbl_80385B00);
    if (arg1 != 2) {
        if (arg1 < 2) {
            if (arg1 < 1) {

            } else if ((u32) arg0->f_304 == 0U) {
                fn_8015E8A8(&sp2C, &sp2C, arg0 + 0x324);
            }
        }
    } else if ((u32) arg0->f_304 == 0U) {
        fn_8015E8DC(&sp20, arg0 + 0x324, lbl_80387808 - farg0);
        fn_8015E8A8(&sp2C, &sp2C, &sp20);
    }
    temp_r3 = &arg0->f_080;
    fn_8015E874(temp_r3, temp_r3, &sp2C);
    if ((fn_80066520((s32) &arg0->f_080, (s32) &sp84, (s32) arg0, 0x7FF) > (arg0->f_084 - *((u8 *)&lbl_803851F8 + (arg0->f_155 * 4)))) && (sp8A == 0x1F)) {
        var_r0 = 1U;
    } else {
        var_r0 = 0U;
    }
    if (var_r0 != 0U) {
        arg0->f_2D1 = 1;
        if ((u8) arg0->f_0E6 < 4U) {
            fn_8004600C((s32) arg0, 2);
            return;
        }
        fn_8004600C((s32) arg0, 2, arg0->f_26E * 0xA);
        return;
    }
    if (((u32) arg0->f_310 == 0U) || (arg1 != 2) || ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13E) != 1)) {
        temp_f3 = -sp3C;
        temp_f31 = arg0->f_080;
        temp_f30 = arg0->f_084;
        temp_f29 = arg0->f_088;
        sp8 = -sp38;
        spC = temp_f3;
        sp10 = -sp40;
        temp_f1_3 = fn_80061F84((s32) &arg0->f_080, (s32) &sp8, (s32) &sp50, (s32) arg0, 2, lbl_80387814, lbl_80387904, temp_f3);
        if (temp_f1_3 >= lbl_8038780C) {
            fn_8003C370(lbl_8038780C, lbl_80387810, lbl_8038782C, lbl_8038782C, temp_f1_3);
            fn_8015E8DC(&sp14, &sp38);
            temp_r3_2 = &arg0->f_080;
            fn_8015E874(temp_r3_2, temp_r3_2, &sp14);
            var_r30 = 1U;
        } else {
            var_r30 = 0U;
        }
        if ((fn_8004FF28((s32) arg0, (s32) &sp38) != NULL) && (var_r30 != 0U)) {
            arg0->f_080 = temp_f31;
            arg0->f_084 = temp_f30;
            arg0->f_088 = temp_f29;
        }
        fn_8004F0FC((s32) arg0, (s32) &sp38);
    }
    temp_f31_2 = lbl_8038783C;
    var_r29 = arg0;
    var_r28 = arg0;
    var_r27 = 0;
    do {
        if (var_r29->f_1BC > temp_f31_2) {
            temp_r30 = fn_80045FD4(var_r28->f_264);
            if (arg0->f_2FC < lbl_8038780C) {
                if ((u8) arg0->f_0E6 < 4U) {
                    fn_8004600C((s32) arg0, var_r27, 0x46);
                } else {
                    fn_8004600C((s32) arg0, var_r27, 0x2BC);
                }
                arg0->f_2FC = lbl_80387808;
            }
            if (fn_80045FD4(var_r28->f_264) > temp_r30) {
                arg0->f_2F4 = lbl_80387870;
                arg0->f_2E8 = arg0->f_1C4;
                arg0->f_2EC = arg0->f_1C8;
                arg0->f_2F0 = arg0->f_1CC;
            }
        }
        var_r27 += 1;
        var_r28 += 2;
        var_r29 += 4;
    } while (var_r27 < 2);
}
