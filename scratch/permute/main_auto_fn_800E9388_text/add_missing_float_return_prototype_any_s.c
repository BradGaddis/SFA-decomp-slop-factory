#include "types.h"

typedef struct S_auto_fn_800E9388_text_0 {
    u8 pad_000[0xC];
    s32 f_00C;
    s32 f_010;
    s32 f_014;
    s32 f_018;
    s32 f_01C;
    s32 f_020;
    s32 f_024;
    s32 f_028;
    s32 f_02C;
    s32 f_030;
    s32 f_034;
    u8 f_038;
    u8 pad_039[0x3];
    f32 f_03C;
    f32 f_040;
    f32 f_044;
    f32 f_048;
    f32 f_04C;
    u8 pad_050[0x20];
    f32 f_070;
    f32 f_074;
    f32 f_078;
} S_auto_fn_800E9388_text_0;
extern f32 fn_80061EE4();
extern s32 fn_801EFB1C();
extern s32 fn_801F9500();
extern void * fn_8001DB04();
extern void fn_8003CFD0();
extern void fn_800D214C();
extern void fn_800D335C();
extern void fn_800EF1A0();
extern void fn_800EF830();
extern void fn_800EFBD0();
extern void fn_80115A94();
extern const f32 lbl_80389708;
extern const f32 lbl_80389710;
extern const f32 lbl_80389718;
extern const f32 lbl_8038971C;
extern const f32 lbl_80389728;
extern const f32 lbl_8038972C;
extern const f32 lbl_80389730;
extern const f32 lbl_8038973C;
extern const f32 lbl_80389748;
extern const f32 lbl_8038975C;
extern const f32 lbl_80389760;
extern const f32 lbl_80389764;
extern const f32 lbl_80389768;
extern const f32 lbl_8038976C;
extern const f32 lbl_80389770;
extern const f32 lbl_80389788;
extern const f32 lbl_8038978C;
extern const f64 lbl_80389740;
extern const f64 lbl_80389778;
extern const f64 lbl_80389780;
extern const s32 lbl_803896F8;
extern f32 lbl_80385B08;
extern u8 lbl_80214F58[];
extern u8 lbl_802B2900[];

void fn_800E9388(S_auto_fn_800E9388_text_0 *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    u32 sp34;
    s32 sp30;
    M2C_UNK sp28;
    u32 sp24;
    s32 sp20;
    M2C_UNK sp18;
    u32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f64 var_f2;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 *var_r10;
    s32 var_r29;
    u32 temp_r3_2;
    u32 temp_r4;
    u8 var_r4;
    u8 var_r4_2;
    void **temp_r29;
    void *temp_r3;

    arg0->f_048 += lbl_80385B08;
    if (arg0->f_048 >= arg0->f_04C) {
        temp_f31 = lbl_80389710 + arg0->f_040;
        temp_f30 = (arg0->f_044 + ((lbl_8038971C * (f32) fn_801F9500()) / lbl_80389728)) - lbl_8038975C;
        temp_f4 = (f32) fn_801F9500();
        sp54 = temp_f31;
        sp58 = temp_f30;
        sp30 = 0;
        sp50 = (arg0->f_03C + ((lbl_8038971C * temp_f4) / lbl_80389728)) - lbl_8038975C;
        sp34 = -1U;
        fn_800D335C((s32) &sp28, (s32) &sp30, 0, 0x17E, (s32) &sp50, 0, 0, 1, lbl_8038972C);
        sp20 = sp30;
        sp24 = sp34;
        fn_800D214C((s32) &sp20, 0, sp30);
        if ((u8) arg0->f_038 == 0) {
            fn_800D335C((s32) &sp18, (s32) &sp30, 0, 0x2A0, (s32) &sp50, 0, 0, 1, lbl_8038972C);
            var_r10 = (int *)(sp30);
            var_r4 = 0;
            if (((u32) var_r10 != 0U) && ((u32) *var_r10 == sp34)) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                var_r4_2 = 0;
                spC = lbl_803896F8;
                sp5C = M2C_FIELD(lbl_80214F58, s32 *, 0xC);
                sp60 = M2C_FIELD(lbl_80214F58, s32 *, 0x10);
                sp64 = M2C_FIELD(lbl_80214F58, s32 *, 0x14);
                sp68 = M2C_FIELD(lbl_80214F58, s32 *, 0x18);
                sp6C = M2C_FIELD(lbl_80214F58, s32 *, 0x1C);
                sp70 = M2C_FIELD(lbl_80214F58, s32 *, 0x20);
                if (((u32) var_r10 != 0U) && ((u32) *var_r10 == sp34)) {
                    var_r4_2 = 1;
                }
                if (var_r4_2 != 0) {

                } else {
                    var_r10 = 0;
                }
                temp_r29 = M2C_FIELD(var_r10, void ***, 0x1D8);
                fn_800EFBD0(temp_r29, 3U, lbl_80389760, lbl_80389748);
                fn_800EF1A0((s32) temp_r29, 2, (s32) &sp5C, 6, 1, lbl_80389764);
                fn_800EF830((s32) temp_r29, 5, lbl_80389768, lbl_80389708);
                sp8 = spC;
                M2C_FIELD(*temp_r29, M2C_UNK (**)(void **, s32 *), 0x18)(temp_r29, &sp8);
                sp10 = sp30;
                sp14 = sp34;
                fn_800D214C((s32) &sp10, 0, sp30);
            }
            var_r29 = 0;
            do {
                temp_r3 = fn_8001DB04(var_r29);
                if (temp_r3 != NULL) {
                    sp44 = M2C_FIELD(lbl_80214F58, f32 *, 0x24);
                    sp48 = M2C_FIELD(lbl_80214F58, f32 *, 0x28);
                    sp4C = M2C_FIELD(lbl_80214F58, f32 *, 0x2C);
                    temp_f1 = M2C_FIELD(temp_r3, f32 *, 0x70);
                    sp44 = temp_f1;
                    temp_f1_2 = sp50 - temp_f1;
                    temp_f4_2 = M2C_FIELD(temp_r3, f32 *, 0x74);
                    sp48 = temp_f4_2;
                    temp_f1_3 = M2C_FIELD(temp_r3, f32 *, 0x78);
                    temp_f5 = sp58 - temp_f1_3;
                    sp4C = temp_f1_3;
                    temp_f30_2 = (temp_f1_2 * temp_f1_2) + (temp_f5 * temp_f5);
                    if (temp_f30_2 < lbl_8038976C) {
                        sp38 = M2C_FIELD(lbl_80214F58, f32 *, 0x30);
                        sp3C = M2C_FIELD(lbl_80214F58, f32 *, 0x34);
                        sp40 = M2C_FIELD(lbl_80214F58, f32 *, 0x38);
                        sp38 = sp50;
                        sp3C = lbl_8038973C + temp_f4_2;
                        sp40 = sp58;
                        if (fn_80061EE4(&sp44, &sp38, 0, 0, 0x10, lbl_80389770) < lbl_80389708) {
                            if (lbl_80389708 == temp_f30_2) {
                                var_f2 = lbl_80389778;
                            } else {
                                var_f2 = (f64) temp_f30_2 * __frsqrte(temp_f30_2);
                            }
                            fn_80115A94(var_r29, fn_801EFB1C(lbl_80389718 * (lbl_8038972C - (f32) (var_f2 / lbl_80389780)), lbl_80389718) | ~0xFF, lbl_80389788);
                        }
                    }
                }
                var_r29 += 1;
            } while (var_r29 < 4);
        }
        if ((u8) arg0->f_038 == 0) {
            /* add `extern f32 fn_801F9500(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3_2 = fn_801F9500();
            temp_r4 = temp_r3_2 >> 0x1FU;
            if ((((temp_r3_2 & 1) ^ temp_r4) - temp_r4) != 0) {
                fn_8003CFD0((s32) lbl_802B2900, (s32) arg0);
                return;
            }
            temp_r31 = fn_801F9500();
            arg0->f_04C += (f32) (fn_801F9500() + temp_r31) / lbl_8038978C;
            return;
        }
        if ((fn_801F9500() % 3) != 0) {
            fn_8003CFD0((s32) lbl_802B2900, (s32) arg0);
            return;
        }
        temp_r31_2 = fn_801F9500();
        arg0->f_04C += lbl_80389730 * ((f32) (fn_801F9500() + temp_r31_2) / lbl_8038978C);
    }
}
