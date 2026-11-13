#include "types.h"

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_18_bss_26C;
__declspec(section ".data") extern f32 lbl_18_rodata_100;
__declspec(section ".data") extern const f32 lbl_18_rodata_104;
__declspec(section ".data") extern f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_7C;
__declspec(section ".data") extern f32 lbl_18_rodata_AC;
__declspec(section ".data") extern f64 lbl_18_rodata_F0;
__declspec(section ".data") extern f64 lbl_18_rodata_F8;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AA8;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp28;
void fn_18_22AC(u8 * __restrict arg0, f32 farg1, f32 farg2, f32 farg3, void * __restrict arg_sp0, f32 arg_sp10, s32 arg_sp14, M2C_UNK arg_sp1C, s32 arg_sp24, M2C_UNK arg_sp2C, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, M2C_UNK arg_sp50, f32 arg_sp80, f32 arg_sp84, f32 arg_sp88) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f4;
    f32 var_f2;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_cr0_eq;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r5_2;
    s32 var_r0;
    s32 var_r26;
    u32 temp_r3_3;
    u32 temp_ret;
    void *temp_r29;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r5;
    u8 *var_r27;

    u8 *sp;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xE0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    temp_r5 = M2C_FIELD(self, void **, 0x50);
    temp_r4 = M2C_FIELD(self, void **, 0x4C);
    arg_sp40 = M2C_FIELD(temp_r5, f32 *, 0) - M2C_FIELD(temp_r4, f32 *, 0);
    arg_sp44 = M2C_FIELD(temp_r5, f32 *, 4) - M2C_FIELD(temp_r4, f32 *, 4);
    temp_f1 = M2C_FIELD(temp_r5, f32 *, 8);
    arg_sp48 = temp_f1 - M2C_FIELD(temp_r4, f32 *, 8);
    temp_f30 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, farg1, farg2, farg3));
    fn_8015E904(&arg_sp34, &arg_sp40);
    M2C_FIELD(self, f32 *, 0xA4) = (f32) (M2C_FIELD(M2C_FIELD(self, void **, 0x4C), f32 *, 0) - arg_sp34);
    M2C_FIELD(self, f32 *, 0xA8) = (f32) (M2C_FIELD(M2C_FIELD(self, void **, 0x4C), f32 *, 4) - arg_sp38);
    M2C_FIELD(self, f32 *, 0xAC) = (f32) (M2C_FIELD(M2C_FIELD(self, void **, 0x4C), f32 *, 8) - arg_sp3C);
    M2C_FIELD(self, f32 *, 0xB0) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x4C), f32 *, 0);
    M2C_FIELD(self, f32 *, 0xB4) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x4C), f32 *, 4);
    M2C_FIELD(self, f32 *, 0xB8) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x4C), f32 *, 8);
    M2C_FIELD(self, f32 *, 0x11C) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x50), f32 *, 0);
    M2C_FIELD(self, f32 *, 0x120) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x50), f32 *, 4);
    M2C_FIELD(self, f32 *, 0x124) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x50), f32 *, 8);
    M2C_FIELD(self, f32 *, 0x128) = (f32) (M2C_FIELD(M2C_FIELD(self, void **, 0x50), f32 *, 0) + arg_sp34);
    M2C_FIELD(self, f32 *, 0x12C) = (f32) (M2C_FIELD(M2C_FIELD(self, void **, 0x50), f32 *, 4) + arg_sp38);
    M2C_FIELD(self, f32 *, 0x130) = (f32) (M2C_FIELD(M2C_FIELD(self, void **, 0x50), f32 *, 8) + arg_sp3C);
    var_f2 = (arg_sp40 * arg_sp40) + (arg_sp48 * arg_sp48);
    if (var_f2 > lbl_18_rodata_74) {
        temp_f1_2 = __frsqrte(var_f2);
        temp_f1_3 = lbl_18_rodata_F0 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - lbl_18_rodata_F8);
        temp_f1_4 = lbl_18_rodata_F0 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - lbl_18_rodata_F8);
        var_f2 = (f32) ((f64) var_f2 * (lbl_18_rodata_F0 * temp_f1_4 * -(((f64) var_f2 * (temp_f1_4 * temp_f1_4)) - lbl_18_rodata_F8)));
    } else if (var_f2 < lbl_18_rodata_74) {
        var_f2 = lbl_80385AA8;
    } else {
        *((s32 *) &arg_sp10) = var_f2;
        temp_r3 = M2C_BITWISE(s32, arg_sp10) & 0x7F800000;
        if (temp_r3 != 0x7F800000) {
            if (temp_r3 < 0x7F800000) {
                if (temp_r3 != 0) {
                    goto block_14;
                }
                if (M2C_BITWISE(s32, arg_sp10) & 0x7FFFFF) {
                    var_r0 = 5;
                } else {
                    var_r0 = 3;
                }
            } else {
block_14:
                var_r0 = 4;
            }
        } else if (M2C_BITWISE(s32, arg_sp10) & 0x7FFFFF) {
            var_r0 = 1;
        } else {
            var_r0 = 2;
        }
        if (var_r0 == 1) {
            var_f2 = lbl_80385AA8;
        }
    }
    M2C_FIELD(self, s16 *, 0x60) = (s16) -fn_8015F1BC(arg_sp44, var_f2, ((s32)0));
    M2C_FIELD(self, s16 *, 0x62) = fn_8015F1BC(arg_sp40, arg_sp48, ((s32)0));
    fn_8015D1C4();
    temp_ret = fn_8015D484((u32) M2C_FIELD(self, s16 *, 0x62), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D2A4((u32) M2C_FIELD(self, s16 *, 0x60), (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_f30_2 = temp_f30 / lbl_18_rodata_100;
    var_r27 = self;
    var_r26 = 0;
    do {
        fn_8015CD34();
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        fn_8015D25C(&arg_sp50);
        fn_8015CD98();
        temp_r0 = var_r26 + 1;
        temp_r3_2 = M2C_FIELD(self, void **, 0x4C);
        var_r26 += 1;
        temp_f4 = temp_f30_2 * (f32) temp_r0;
        temp_f1_5 = (arg_sp34 * temp_f4) + M2C_FIELD(temp_r3_2, f32 *, 0);
        arg_sp40 = temp_f1_5;
        arg_sp44 = (arg_sp38 * temp_f4) + M2C_FIELD(temp_r3_2, f32 *, 4);
        arg_sp48 = (arg_sp3C * temp_f4) + M2C_FIELD(temp_r3_2, f32 *, 8);
        M2C_FIELD(var_r27, f32 *, 0xBC) = (f32) (arg_sp80 + temp_f1_5);
        M2C_FIELD(var_r27, f32 *, 0xC0) = (f32) (arg_sp84 + arg_sp44);
        M2C_FIELD(var_r27, f32 *, 0xC4) = (f32) (arg_sp88 + arg_sp48);
        var_r27 += 0xC;
    } while (var_r26 < 8);
    temp_r0_2 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0_2 != 1) {
        if (temp_r0_2 < 1) {
            if (temp_r0_2 < 0) {
                return;
            }
            M2C_FIELD(self, f32 *, 0x54) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x4C), f32 *, 0);
            M2C_FIELD(self, f32 *, 0x58) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x4C), f32 *, 4);
            M2C_FIELD(self, f32 *, 0x5C) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x4C), f32 *, 8);
            fn_800D335C((u32) &arg_sp2C, (u32) (self + 0x38), (u32) self, 0x267U, 0U, 0U, 0U, 1U, lbl_18_rodata_7C);
            arg_sp24 = M2C_FIELD(self, s32 *, 0x38);
            arg_sp28 = M2C_FIELD(self, s32 *, 0x3C);
            fn_800D2D78(&arg_sp24, (s32) (self + 0x54));
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
            return;
        }
        if (temp_r0_2 < 3) {
            M2C_FIELD(self, f32 *, 0x54) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x50), f32 *, 0);
            M2C_FIELD(self, f32 *, 0x58) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x50), f32 *, 4);
            M2C_FIELD(self, f32 *, 0x5C) = (f32) M2C_FIELD(M2C_FIELD(self, void **, 0x50), f32 *, 8);
            M2C_FIELD(self, f32 *, 0x48) = (f32) (M2C_FIELD(self, f32 *, 0x48) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0x48) == lbl_18_rodata_74) {
                fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
            }
        }
    } else {
        M2C_FIELD(self, f32 *, 0x40) = (f32) (M2C_FIELD(self, f32 *, 0x40) + lbl_80385B08);
        temp_r5_2 = (s32) (lbl_18_rodata_100 * (M2C_FIELD(self, f32 *, 0x40) / M2C_FIELD(self, f32 *, 0x44)));
        fn_8003B898(self + 0x54, self + (((temp_r5_2 + 1) * 0xC) + 0xA4), self + (((temp_r5_2 + 2) * 0xC) + 0xA4), 0, ((s32)0));
        ((s32)0);
        if ((M2C_FIELD(self, f32 *, 0x40) / M2C_FIELD(self, f32 *, 0x44)) == lbl_18_rodata_7C) {
            temp_r29 = M2C_FIELD(self, void **, 0x50);
            memset(&lbl_18_bss_26C, 0, 0x2C);
            M2C_FIELD(&lbl_18_bss_26C, void **, 0) = self;
            M2C_FIELD(&lbl_18_bss_26C, s32 *, 0x24) = 0x2F0;
            M2C_FIELD(&lbl_18_bss_26C, s8 *, 0x20) = 1;
            M2C_FIELD(&lbl_18_bss_26C, f32 *, 4) = (f32) M2C_FIELD(temp_r29, f32 *, 0);
            M2C_FIELD(&lbl_18_bss_26C, f32 *, 8) = (f32) M2C_FIELD(temp_r29, f32 *, 4);
            temp_f1_6 = M2C_FIELD(temp_r29, f32 *, 8);
            M2C_FIELD(&lbl_18_bss_26C, f32 *, 0xC) = temp_f1_6;
            M2C_FIELD(&lbl_18_bss_26C, f32 *, 0x10) = (f32) lbl_18_rodata_104;
            M2C_FIELD(&lbl_18_bss_26C, s16 *, 0x28) = 0xA5;
            M2C_FIELD(&lbl_18_bss_26C, s8 *, 0x2A) = 5;
            temp_cr0_eq = fn_80025494((u32) &lbl_18_bss_26C, temp_f1_6) == 0;
            M2C_FIELD(self, f32 *, 0x48) = (f32) lbl_18_rodata_AC;
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
            if (temp_cr0_eq == 0) {
                temp_r3_3 = fn_8001DB04(0U);
                if (temp_r3_3 != 0) {
                    fn_800D335C((u32) &arg_sp1C, (u32) &lbl_80386170, temp_r3_3, 0x269U, 0U, 0U, 0U, 1U, lbl_18_rodata_7C);
                    arg_sp14 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    arg_sp18 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D2D78(&arg_sp14, temp_r3_3 + 0x80);
                }
            }
        }
    }
}
