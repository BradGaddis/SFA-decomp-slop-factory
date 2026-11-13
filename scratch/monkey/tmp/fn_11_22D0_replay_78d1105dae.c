#include "types.h"

M2C_UNK fn_11_3607C(void *, s16, void *, void *, M2C_UNK); /* extern */
extern M2C_UNK fn_11_38D38();
M2C_UNK fn_11_3B74C(void *, f32 *);                 /* extern */
M2C_UNK fn_11_3BB18(void *, f32 *);                 /* extern */
s32 fn_11_3BD3C(void *, f32 *);                     /* extern */
M2C_UNK fn_11_3C7F8(f32 *, void *);                 /* extern */
extern M2C_UNK fn_11_3C948();
s32 fn_11_3D610();                                  /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_420;
__declspec(section ".data") extern f32 lbl_11_rodata_424;
__declspec(section ".data") extern f32 lbl_11_rodata_428;
__declspec(section ".data") extern f32 lbl_11_rodata_42C;
__declspec(section ".data") extern f32 lbl_11_rodata_430;
__declspec(section ".data") extern f32 lbl_11_rodata_434;
__declspec(section ".data") extern f32 lbl_11_rodata_438;
__declspec(section ".data") extern f32 lbl_11_rodata_43C;
__declspec(section ".data") extern f32 lbl_11_rodata_440;
__declspec(section ".data") extern f32 lbl_11_rodata_444;
__declspec(section ".data") extern f32 lbl_11_rodata_448;
__declspec(section ".data") extern f32 lbl_11_rodata_44C;
__declspec(section ".data") extern f32 lbl_11_rodata_450;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp40;
    extern M2C_UNK arg_sp3C;
    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp30;
void fn_11_22D0(u8 * __restrict arg0, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, M2C_UNK arg_sp20, f32 arg_sp2C, f32 arg_sp38, M2C_UNK arg_sp50, M2C_UNK arg_sp60) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_ret;
    s32 var_r27_2;
    s32 var_r30;
    s32 var_r30_2;
    u16 temp_r29;
    u32 *var_r27;
    u32 *var_r28;
    u32 *var_r4;
    u32 *var_r4_2;
    void *temp_r30;
    void *temp_r4;

    u8 *sp;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xE0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    fn_8001FDE0(self);
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0 != 2) {
        if (temp_r0 < 2) {
            if (temp_r0 != 0) {
                if (temp_r0 < 0) {

                } else {
                    goto block_7;
                }
            } else {
                fn_11_3C7F8(M2C_FIELD(self, f32 **, 0x184), self + 0x120);
                M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
block_7:
                if ((void *) M2C_FIELD(&lbl_802A2B60, void **, 0x188) == NULL) {
                    var_r28 = NULL;
                } else {
                    var_r28 = NULL;
                    temp_r29 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), u16 *, 8);
                    var_r30 = 0;
                    var_r27 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), u32 **, 0x18);
                    var_f31 = lbl_11_rodata_420;
loop_17:
                    if (var_r30 < (s32) temp_r29) {
                        if (((u32) (M2C_FIELD(var_r27, u32 *, 0) + 0x10000) != -1U) && (M2C_FIELD(var_r27, u8 *, 5) & 8) && !(M2C_FIELD(var_r27, f32 *, 0x84) < M2C_FIELD(self, f32 *, 0x84))) {
                            fn_8015E8A8(&arg_sp20, var_r27 + 0x80, self + 0x80);
                            temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                            if (var_f31 > temp_f1) {
                                var_f31 = temp_f1;
                                var_r28 = var_r27;
                            }
                            fn_8003C9F8(var_r27);
                            var_r27 = ((s32)0);
                        }
                        var_r30 += 1;
                        goto loop_17;
                    }
                }
                M2C_FIELD(self, u32 **, 0x170) = var_r28;
                if (var_r28 != NULL) {
                    M2C_FIELD(self, u32 *, 0x174) = (u32) *var_r28;
                }
                var_r4 = M2C_FIELD(self, u32 **, 0x170);
                if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(self, u32 *, 0x174))) {

                } else {
                    var_r4 = NULL;
                }
                if (var_r4 != NULL) {
                    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
                }
            }
        }
    } else {
        var_r4_2 = M2C_FIELD(self, u32 **, 0x170);
        if ((var_r4_2 != NULL) && ((u32) *var_r4_2 == (u32) M2C_FIELD(self, u32 *, 0x174))) {

        } else {
            var_r4_2 = NULL;
        }
        if (var_r4_2 != NULL) {
            M2C_FIELD(self, f32 *, 0x120) = (f32) M2C_FIELD(var_r4_2, f32 *, 0x80);
            M2C_FIELD(self, f32 *, 0x124) = (f32) M2C_FIELD(var_r4_2, f32 *, 0x84);
            M2C_FIELD(self, f32 *, 0x128) = (f32) M2C_FIELD(var_r4_2, f32 *, 0x88);
        } else {
            M2C_FIELD(self, s32 *, 0x34) = 0;
        }
    }
    M2C_FIELD(self, f32 *, 0x180) = (f32) (M2C_FIELD(self, f32 *, 0x180) - lbl_80385B08);
    var_f1 = M2C_FIELD(self, f32 *, 0x180);
    if (var_f1 < lbl_11_rodata_424) {
        M2C_FIELD(self, f32 *, 0x180) = (f32) ((f32) fn_80020344(0x64, 0xC8) / lbl_11_rodata_428);
        if ((f32 *) M2C_FIELD(self, f32 **, 0x184) == NULL) {
            M2C_FIELD(self, s32 *, 0x150) = (s32) (fn_800203E4(0x100) + 0x200);
            var_f1 = (f32) fn_80020344(0x64, 0x12C);
            M2C_FIELD(self, f32 *, 0x134) = (f32) (var_f1 / lbl_11_rodata_42C);
        } else {
            temp_f1_2 = fn_11_38D38((f32 *)6U);
            ((s32)0);
            if (temp_f1_2 == lbl_11_rodata_424) {
                M2C_FIELD(self, f32 *, 0x134) = (f32) ((f32) fn_80020344(0x64, 0x12C) / lbl_11_rodata_42C);
            } else {
                M2C_FIELD(self, f32 *, 0x134) = (f32) (temp_f1_2 - ((f32) fn_80020344(0, 0x64) / lbl_11_rodata_42C));
            }
            /* add `extern f32 fn_11_38D38(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f1_3 = fn_11_38D38(M2C_FIELD(self, f32 **, 0x184), 9);
            ((s32)0);
            if (temp_f1_3 == lbl_11_rodata_424) {
                temp_ret = fn_800203E4(0x100);
                var_f1 = M2C_BITWISE(f32, temp_ret);
                M2C_FIELD(self, s32 *, 0x150) = (s32) (temp_ret + 0x200);
            } else {
                var_f1 = (f32) fn_800203E4(0x100);
                M2C_FIELD(self, s32 *, 0x150) = (s32) (((lbl_11_rodata_430 * temp_f1_3 * lbl_80385B08) / lbl_11_rodata_434) - var_f1);
            }
        }
    }
    temp_r4 = self + 0x120;
    fn_800208FC((u32) self, (u32) temp_r4, (u32) temp_r4, (u32) &arg_sp18, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8001F770((u32) self);
    temp_r30 = M2C_FIELD(self, void **, 0x10);
    if ((f32 *) M2C_FIELD(self, f32 **, 0x184) != NULL) {
        fn_11_3C948(&arg_sp38, &arg_sp10, &arg_sp14);
        arg_sp2C = M2C_FIELD(self, f32 *, 0x80);
        arg_sp30 = M2C_FIELD(self, f32 *, 0x84);
        arg_sp34 = M2C_FIELD(self, f32 *, 0x88);
        if ((u8) M2C_FIELD(temp_r30, u8 *, 4) == 4) {
            arg_sp38 = M2C_FIELD(temp_r30, f32 *, 0x80);
            arg_sp3C = M2C_FIELD(temp_r30, f32 *, 0x84);
            arg_sp40 = M2C_FIELD(temp_r30, f32 *, 0x88);
        }
        if (fn_80126A4C(arg_sp10, arg_sp14, ((s32)0), ((s32)0), ((s32)0)) < 0) {
            if ((s32) M2C_FIELD(self, s32 *, 0x34) == 3) {
                M2C_FIELD(self, s32 *, 0x34) = 0;
            }
        } else {
            M2C_FIELD(self, s32 *, 0x34) = 3;
            fn_11_3C948(M2C_FIELD(self, f32 **, 0x184), self + 0x120, &arg_sp10, &arg_sp14);
        }
    }
    temp_f1_4 = M2C_FIELD(self, f32 *, 0x17C);
    var_r30_2 = 0;
    M2C_FIELD(self, f32 *, 0x17C) = (f32) (temp_f1_4 - lbl_80385B08);
    var_f1_2 = fn_11_38D38(M2C_FIELD(self, f32 **, 0x184), 3, temp_f1_4);
    if (lbl_11_rodata_424 == var_f1_2) {
        var_f1_2 = lbl_11_rodata_428;
    }
    if (arg_sp18 < var_f1_2) {
        ((s32)0);
        if (M2C_FIELD(self, f32 *, 0x17C) == lbl_11_rodata_424) {
            if ((f32 *) M2C_FIELD(self, f32 **, 0x184) != NULL) {
                if ((arg_sp18 < lbl_11_rodata_438) && (arg_sp1C > lbl_11_rodata_43C)) {
                    var_r30_2 = 1;
                    M2C_FIELD(self, f32 *, 0x17C) = (f32) lbl_11_rodata_440;
                } else {
                    var_r27_2 = (s32) fn_11_38D38((f32 *)1U);
                    if (!var_r27_2) {
                        var_r27_2 = 0x64;
                    }
                    if ((s32) (fn_80015AB8(0) % 100) < var_r27_2) {
                        var_r30_2 = 1;
                        M2C_FIELD(self, f32 *, 0x17C) = (f32) lbl_11_rodata_444;
                    }
                }
            } else {
                var_r30_2 = 1;
                M2C_FIELD(self, f32 *, 0x17C) = (f32) lbl_11_rodata_448;
            }
        }
    }
    if (var_r30_2 == 1) {
        fn_800208A0((s32) self, (s32) &arg_sp50, (s32) M2C_FIELD(self, s16 *, 0xF6));
        fn_800CF3D0((u32) self, (u32) M2C_FIELD(self, s16 *, 0xF6), (u32) (self + 0x40), (u32) &arg_sp50, 1U, lbl_11_rodata_444);
        fn_800284DC((u32) self, (u32) (self + 0x80), (u32) (self + 0x140), (u32) M2C_FIELD(self, s16 *, 0xF6));
    }
    if (((s32) M2C_FIELD(self, s32 *, 0x34) == 2) && ((arg_sp18 > lbl_11_rodata_44C) || (arg_sp1C < lbl_11_rodata_450))) {
        M2C_FIELD(self, s32 *, 0x34) = 0;
    }
    if ((u16) M2C_FIELD(self, u16 *, 0xE2) != 0) {
        if (M2C_FIELD(self, s16 *, 0xDE) <= 0) {
            fn_11_3607C(M2C_FIELD(self, void **, 0x10), M2C_FIELD(self, s16 *, 0xF4), self + 0x80, self + 0x90, 0);
            fn_11_3B74C(self, M2C_FIELD(self, f32 **, 0x184));
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
            return;
        }
        fn_8009145C(0x36U, (u32) (self + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_444, lbl_11_rodata_424);
        M2C_FIELD(self, u16 *, 0xE2) = 0U;
        M2C_FIELD(self, f32 *, 0x178) = (f32) lbl_11_rodata_440;
        goto block_72;
    }
block_72:
    if (fn_11_3BD3C(self, M2C_FIELD(self, f32 **, 0x184)) < 0) {
        fn_11_3B74C(self, M2C_FIELD(self, f32 **, 0x184));
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) == 7) {
        ((s32)0);
        if (M2C_BITWISE(f32, fn_80061F84((u32) (self + 0x80), (u32) (self + 0x140), (u32) &arg_sp60, (u32) self, 0x20U, lbl_11_rodata_448, lbl_11_rodata_448, ((s32)0), ((s32)0), ((s32)0))) == lbl_11_rodata_424) {
            fn_11_3607C(M2C_FIELD(self, void **, 0x10), M2C_FIELD(self, s16 *, 0xF4), self + 0x80, self + 0x90, 0);
            fn_11_3BB18(self, M2C_FIELD(self, f32 **, 0x184));
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
            return;
        }
    }
    M2C_FIELD(self, f32 *, 0x178) = (f32) (M2C_FIELD(self, f32 *, 0x178) - lbl_80385B08);
    if ((f32 *) M2C_FIELD(self, f32 **, 0x184) == NULL) {
        fn_800FE83C(0, 2, ((s32)0), ((s32)0), ((s32)0));
        return;
    }
    temp_r3 = fn_11_3D610();
    fn_800FE83C(0, temp_r3, ((s32)0), ((s32)0), ((s32)0));
    if ((temp_r3 == 1) || (temp_r3 == 3)) {
        fn_8010A61C(0, (s32) self, ((s32)0));
    }
}
