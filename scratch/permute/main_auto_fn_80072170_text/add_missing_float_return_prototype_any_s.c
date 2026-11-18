#include "types.h"

typedef struct S_auto_fn_80072170_text_0 {
    s32 f_000;
    s32 f_004;
    s16 f_008;
    u8 pad_00A[0x2E];
    s16 f_038;
    s16 f_03A;
    s32 f_03C;
} S_auto_fn_80072170_text_0;
extern s32 fn_8015F4EC();
extern void fn_8015F49C();
extern const f32 lbl_80388070;
extern s16 lbl_80385E2C;
extern s32 lbl_803853B8;
extern s32 lbl_80385DD0;
extern u8 lbl_8020B090[];

s32 fn_80072170(S_auto_fn_80072170_text_0 * __restrict arg0) {
    S_auto_fn_80072170_text_0 *self = arg0;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 var_r30;
    s32 var_r3;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r4_4;
    s32 var_r4_5;
    s32 var_r4_6;

    fn_8015F49C(0x28, 5);
    fn_8015F4EC((s32) &lbl_80388070, self->f_03A, self->f_03C);
    if ((u32) lbl_80385DD0 != 0U) {
        temp_r0 = self->f_038;
        if (temp_r0 != 2) {
            if (temp_r0 < 2) {
                if (temp_r0 < 1) {
                    goto block_10;
                }
                var_r30 = M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 0) + (self->f_03A * 8)), s16 *, 6);
            } else if (temp_r0 < 4) {
                var_r30 = M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 8) + (self->f_03A * 0x30)), s16 *, 8);
            } else {
block_10:
                var_r30 = 0;
            }
        } else {
            var_r30 = M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 4) + (self->f_03A * 0x18)), s16 *, 6);
        }
    }
    fn_8015F49C(0x28, 7);
    if (!(var_r30 & 1)) {
        var_r4 = M2C_FIELD(&lbl_803853B8, s32 *, 0);
    } else {
        var_r4 = M2C_FIELD(&lbl_803853B8, s32 *, 4);
    }
    fn_8015F4EC((s32) (lbl_8020B090 + 0x10C), var_r4);
    fn_8015F49C(0x28, 8);
    if (!(var_r30 & 2)) {
        var_r4_2 = M2C_FIELD(&lbl_803853B8, s32 *, 0);
    } else {
        var_r4_2 = M2C_FIELD(&lbl_803853B8, s32 *, 4);
    }
    fn_8015F4EC((s32) (lbl_8020B090 + 0x118), var_r4_2);
    fn_8015F49C(0x28, 9);
    if (!(var_r30 & 8)) {
        var_r4_3 = M2C_FIELD(&lbl_803853B8, s32 *, 0);
    } else {
        var_r4_3 = M2C_FIELD(&lbl_803853B8, s32 *, 4);
    }
    fn_8015F4EC((s32) (lbl_8020B090 + 0x124), var_r4_3);
    temp_r0_2 = self->f_038;
    if (temp_r0_2 != 2) {
        if (temp_r0_2 < 2) {

        } else if (temp_r0_2 < 4) {
            fn_8015F49C(0x28, 0xB);
            if (var_r30 & 0x20) {
                var_r4_4 = M2C_FIELD(&lbl_803853B8, s32 *, 0);
            } else {
                var_r4_4 = M2C_FIELD(&lbl_803853B8, s32 *, 4);
            }
            fn_8015F4EC((s32) (lbl_8020B090 + 0x13C), var_r4_4);
        }
    } else {
        fn_8015F49C(0x28, 0xB);
        if (var_r30 & 0x20) {
            var_r4_5 = M2C_FIELD(&lbl_803853B8, s32 *, 0);
        } else {
            var_r4_5 = M2C_FIELD(&lbl_803853B8, s32 *, 4);
        }
        fn_8015F4EC((s32) (lbl_8020B090 + 0x130), var_r4_5);
    }
    fn_8015F49C(0x28, 0xC);
    if (!(var_r30 & 0x40)) {
        var_r4_6 = M2C_FIELD(&lbl_803853B8, s32 *, 0);
    } else {
        var_r4_6 = M2C_FIELD(&lbl_803853B8, s32 *, 4);
    }
    var_r3 = fn_8015F4EC((s32) (lbl_8020B090 + 0x148), var_r4_6);
    if (var_r30 & 0x80) {
        fn_8015F49C(0x28, 0xD);
        /* add `extern f32 fn_8015F4EC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8015F4EC((s32) (lbl_8020B090 + 0x154));
    }
    if (lbl_80385E2C & var_r30) {
        fn_8015F49C(0x28, 0x14);
        var_r3 = fn_8015F4EC((s32) (lbl_8020B090 + 0x164), lbl_80385E2C, var_r30);
    }
    return var_r3;
}
