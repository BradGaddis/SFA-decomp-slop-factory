#include "types.h"

typedef struct S_auto_fn_8007F640_text_0 {
    u8 pad_000[0x130];
    u8 * f_130;
    u8 pad_134[0x8];
    f32 f_13C;
    f32 f_140;
    f32 f_144;
} S_auto_fn_8007F640_text_0;
typedef struct S_auto_fn_8007F640_text_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    u8 pad_00C[0x102];
    u8 f_10E;
} S_auto_fn_8007F640_text_1;
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern s32 fn_8015F1BC();
extern void fn_80083C70();
extern const f32 lbl_803881EC;
extern const f32 lbl_80388228;
extern const f32 lbl_80388238;
extern const f32 lbl_803882B0;
extern const f64 lbl_80388220;
extern const f64 lbl_80388288;
extern f32 lbl_80385B00;
extern u8 lbl_802B2900[];

s32 fn_8007F640(S_auto_fn_8007F640_text_0 *arg0, S_auto_fn_8007F640_text_1 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f30;
    f64 var_f1;
    s16 temp_r3_2;
    s32 temp_r28;
    s32 var_r29;
    u8 *temp_r4;
    u8 temp_r3;
    void *var_r30;

    f32 __m2c_bw1;
  temp_f31 = -lbl_803882B0;
     var_f30 = lbl_803882B0 * lbl_803882B0;
    var_r30 = M2C_FIELD(lbl_802B2900, void **, 0);
    var_r29 = 0;
    temp_r28 = M2C_FIELD(lbl_802B2900, s32 *, 0x20) + M2C_FIELD(lbl_802B2900, s32 *, 0x3C) + M2C_FIELD(lbl_802B2900, s32 *, 0x58) + M2C_FIELD(lbl_802B2900, s32 *, 0x74);
loop_12:
    if (var_r29 < temp_r28) {
        if (((u8) M2C_FIELD(var_r30, u8 *, 4) == 5) && (var_r30 != arg0)) {
            temp_r3 = M2C_FIELD(var_r30, u8 *, 0x1FE);
            if (((s8) temp_r3 != 0) && ((s8) temp_r3 != 0x15)) {
                temp_f1 = arg0->f_140 - M2C_FIELD(var_r30, f32 *, 0x140);
                if ((temp_f1 > temp_f31) && (temp_f1 < lbl_803882B0)) {
                    temp_f2 = arg0->f_144 - M2C_FIELD(var_r30, f32 *, 0x144);
                    temp_f1_2 = arg0->f_13C - M2C_FIELD(var_r30, f32 *, 0x13C);
                    temp_f29 = (temp_f1_2 * temp_f1_2) + (temp_f2 * temp_f2);
                    if (temp_f29 < var_f30) {
                        /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_r3_2 = fn_8015F1BC((s32) temp_r3);
                        arg1->f_000 = fn_8015F068((u32) temp_r3_2);
                        arg1->f_008 = fn_8015EFD0((s32) temp_r3_2);
                        var_f30 = temp_f29;
                        arg1->f_004 = lbl_803881EC;
                        temp_r4 = arg0->f_130;
                        if (temp_r4 != NULL) {
                            temp_f4 = arg1->f_008;
                            temp_f3 = M2C_FIELD(var_r30, f32 *, 0x150);
                            temp_f2_2 = (temp_f4 * temp_f3) + ((arg1->f_000 * M2C_FIELD(var_r30, f32 *, 0x148)) + (arg1->f_004 * M2C_FIELD(var_r30, f32 *, 0x14C)));
                            if (temp_f2_2 > (lbl_80388228 * lbl_80385B00)) {
                                M2C_FIELD(temp_r4, s8 *, 0x10E) = 1;
                                fn_80083C70((s32) arg0, 1, 0, 0, lbl_80388228, temp_f2_2, temp_f3, temp_f4);
                            }
                        }
                    }
                }
            }
        }
        var_r30 = M2C_FIELD(var_r30, void **, 0x18);
        var_r29 += 1;
        goto loop_12;
    }
    if (var_f30 >= lbl_80388238) {
        return (*( s32 *)(void *)&(lbl_803881EC));
    }
    if (lbl_803881EC == var_f30) {
        var_f1 = lbl_80388220;
    } else {
        var_f1 = (f64) var_f30 * __frsqrte(var_f30);
    }
    __m2c_bw1 = ((f32) (lbl_80388288 - var_f1));
    return (*( s32 *)(void *)&__m2c_bw1);
}