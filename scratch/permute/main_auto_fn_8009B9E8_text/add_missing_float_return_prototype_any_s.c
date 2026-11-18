#include "types.h"

typedef struct S_auto_fn_8009B9E8_text_0 {
    u8 pad_000[0x3];
    u8 f_003;
    u8 pad_004[0x130];
    f32 f_134;
    u8 pad_138[0xC];
    f32 f_144;
    u8 pad_148[0x8];
    s16 f_150;
    u8 pad_152[0x2];
    s16 f_154;
    u8 pad_156[0x76];
    s16 f_1CC;
} S_auto_fn_8009B9E8_text_0;
extern f32 fn_80070A88();
extern void fn_800134B4();
extern void fn_80016D70();
extern void fn_80017F98();
extern void fn_8009A75C();
extern void fn_8016106C();
extern void fn_80162610();
extern const f32 lbl_803888B8;
extern const f32 lbl_803888BC;
extern const f32 lbl_803888C4;
extern const f32 lbl_80388918;
extern const f32 lbl_8038891C;
extern const f32 lbl_80388920;
extern const f32 lbl_80388924;
extern const f64 lbl_803888D0;
extern f64 lbl_80385480;
extern u8 lbl_8021D1B0[];
extern u8 lbl_80234CA4[];
extern u8 lbl_80385E0C;

void fn_8009B9E8(S_auto_fn_8009B9E8_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    M2C_UNK sp8;
    S_auto_fn_8009B9E8_text_0 *var_r28;
    S_auto_fn_8009B9E8_text_0 *var_r28_2;
    S_auto_fn_8009B9E8_text_0 *var_r28_3;
    S_auto_fn_8009B9E8_text_0 *var_r29_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 var_f1;
    s16 temp_r26;
    s16 temp_r3;
    s32 temp_r27;
    s32 var_r26;
    s32 var_r27;
    s32 var_r29;
    s32 var_r30_2;
    u8 *var_r30;

    temp_f31 = lbl_803888C4;
    var_r27 = 0;
    var_r28 = arg0;
    do {
        temp_f30 = fn_80070A88((void *)0xE97, (u32) &var_r28->pad_004[0xD0], lbl_803888BC) * arg0->f_134;
        if (temp_f30 > temp_f31) {
            fn_80162610(0);
            fn_8016106C(0xE97U, 3U);
            fn_80016D70(0xE97U, (u32) &var_r28->pad_004[0xD0], temp_f30);
            var_r30 = lbl_80234CA4;
            var_r26 = 0;
            do {
                fn_800139B8((s32) &sp8, (s32) &lbl_80385480, 4, (s32) var_r30);
                fn_800134B4((s32) &sp8, (s32) &sp8, (s32) &var_r28->pad_004[0xD0]);
                fn_80016D70(0xE96U, (u32) &sp8, temp_f30);
                var_r26 += 1;
                var_r30 += 0xC;
            } while (var_r26 < 3);
        }
        var_r27 += 1;
        var_r28 += 0x30;
    } while (var_r27 < 2);
    fn_8009A75C();
    if ((s16) arg0->f_150 != 0) {
        temp_f31_2 = lbl_803888C4;
        var_r28_2 = arg0;
        var_r29 = 0;
        do {
            temp_r26 = var_r28_2->f_154;
            /* add `extern f32 fn_80070A88(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f1 = fn_80070A88((void *) temp_r26, (u32) lbl_8021D1B0, lbl_803888BC);
            if (temp_f1 > temp_f31_2) {
                fn_80016D70((u32) temp_r26, (u32) lbl_8021D1B0, temp_f1);
            }
            var_r29 += 1;
            var_r28_2 += 2;
        } while (var_r29 < 4);
        if ((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 3) != 0) {
            temp_r3 = arg0->f_1CC;
            if (temp_r3 != 0) {
                temp_f31_3 = lbl_803888C4;
                var_r28_3 = arg0;
                var_r29_2 = arg0;
                temp_r27 = temp_r3 >> 8;
                var_r30_2 = 0;
                do {
                    fn_800139B8((s32) &sp8, (s32) &var_r29_2->pad_156[0x52], 4, (s32) &var_r28_3->pad_156[0xA]);
                    var_f1 = fn_80070A88((void *)0xE87, (u32) &sp8, lbl_803888BC);
                    if ((temp_r27 > 0) && (temp_r27 < 0x3C)) {
                        var_f1 *= (f32) temp_r27 / lbl_80388918;
                    }
                    if (var_f1 > temp_f31_3) {
                        fn_80016D70(0xE87U, (u32) &sp8, var_f1);
                    }
                    var_r30_2 += 1;
                    var_r29_2 += 6;
                    var_r28_3 += 0xC;
                } while (var_r30_2 < 3);
            }
        }
    }
    temp_f2 = arg0->f_144;
    if (temp_f2 >= lbl_803888C4) {
        fn_80017F98(((s32) (lbl_80388924 * temp_f2) << 0x18) | 0xF00000 | 0xF0F0, lbl_803888B8, lbl_803888B8, lbl_8038891C, lbl_80388920);
    }
}