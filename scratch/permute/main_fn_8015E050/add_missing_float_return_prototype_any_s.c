#include "types.h"
extern u32 fn_80142424();
extern u32 fn_80141F54();

u32 fn_8015D214(f32 *);                             /* extern */
extern const f32 lbl_8038AB5C;

u32 fn_8015E050(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 var_f8;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    M2C_UNK sp20;
    s32 sp1C;
    s32 sp10;
    f32 *var_r10_2;
    f32 *var_r11;
    f32 *var_r3_2;
    f32 *var_r6;
    f32 *var_r6_2;
    f32 *var_r7;
    f32 *var_r7_2;
    f32 *var_r9_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    u8 *var_r9;
    s32 var_r30;
    f32 var_f2;
    f32 sp90;
    s32 *var_r10;
    s32 *var_r9_3;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r6;
    s32 var_ctr_2;
    s32 var_r11_2;
    s32 var_r12;
    f32 temp_f8_2;
    s32 var_r31;
    s32 var_r4;
    u32 temp_r0;
    u32 temp_ret;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_r3;
    u32 var_r5;
    f32 temp_f8;
    u8 *temp_r12;

    u32 saved_reg_lr;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -8) = (s32) saved_reg_r30;
  var_r3 = temp_ret;
     temp_ret = fn_8015E350((u32) &sp20, (u32) &sp10, M2C_BITWISE(f32, fn_8015D25C(farg0)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    if (lbl_8038AB5C != M2C_BITWISE(f32, temp_ret)) {
        *((s32 *) &sp60) = lbl_8038AB5C;
        var_r3_2 = &sp60;
        var_r4 = 0;
        *((s32 *) &sp64) = lbl_8038AB5C;
        sp68 = lbl_8038AB5C;
        sp6C = lbl_8038AB5C;
        sp70 = lbl_8038AB5C;
        sp74 = lbl_8038AB5C;
        sp78 = lbl_8038AB5C;
        sp7C = lbl_8038AB5C;
        sp80 = lbl_8038AB5C;
        sp84 = lbl_8038AB5C;
        sp88 = lbl_8038AB5C;
        sp8C = lbl_8038AB5C;
        sp90 = lbl_8038AB5C;
        sp94 = lbl_8038AB5C;
        sp98 = lbl_8038AB5C;
        sp9C = lbl_8038AB5C;
        do {
            var_r11 = var_r3_2;
            var_r10 = &sp10;
            var_r12 = 0;
loop_3:
            temp_r31 = *var_r10;
            var_r30 = 0;
            var_f8 = (f32) (temp_r31 == var_r4);
            if (var_r12 > 0) {
                temp_r6 = (int) ((unsigned char *) (var_r12 - 8));
                if (!(var_r12 <= 8)) {
                    var_r7 = var_r3_2;
                    var_r9 = (unsigned char *) (&sp20 + (temp_r31 * 0x10));
                    var_ctr = (u32) (temp_r6 + 7) >> 3U;
                    if (!(temp_r6 <= 0)) {
                        do {
                            var_r30 += 8;
                            temp_f6 = M2C_FIELD(var_r9, f32 *, 0x10);
                            temp_f5 = M2C_FIELD(var_r9, f32 *, 0x14);
                            temp_f4 = M2C_FIELD(var_r7, f32 *, 0x50);
                            temp_f8 = -((M2C_FIELD(var_r9, f32 *, 0xC) * M2C_FIELD(var_r7, f32 *, 0x30)) - -((M2C_FIELD(var_r9, f32 *, 8) * M2C_FIELD(var_r7, f32 *, 0x20)) - -((M2C_FIELD(var_r9, f32 *, 4) * M2C_FIELD(var_r7, f32 *, 0x10)) - -((M2C_FIELD(var_r9, f32 *, 0) * M2C_FIELD(var_r7, f32 *, 0)) - var_f8))));
                            temp_f3 = M2C_FIELD(var_r9, f32 *, 0x18);
                            temp_f1 = M2C_FIELD(var_r9, f32 *, 0x1C);
                            var_r9 += 0x20;
                            temp_f2 = M2C_FIELD(var_r7, f32 *, 0x60);
                            temp_f8_2 = -((temp_f6 * M2C_FIELD(var_r7, f32 *, 0x40)) - temp_f8);
                            temp_f0 = M2C_FIELD(var_r7, f32 *, 0x70);
                            var_r7 += 0x80;
                            var_f8 = -((temp_f1 * temp_f0) - -((temp_f3 * temp_f2) - -((temp_f5 * temp_f4) - temp_f8_2)));
                            var_ctr -= 1;
                        } while (var_ctr != 0);
                    }
                }
                var_r6 = var_r3_2 + (var_r30 * 0x10);
                var_r9_2 = (float *) (&sp20 + ((temp_r31 * 0x10) + (var_r30 * 4)));
                var_ctr_2 = var_r12 - var_r30;
                if (var_r30 < var_r12) {
                    do {
                        temp_f1_2 = *var_r9_2;
                        var_r9_2 += 4;
                        temp_f0_2 = *var_r6;
                        var_r6 += 0x10;
                        var_f8 = -((temp_f1_2 * temp_f0_2) - var_f8);
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
            var_r12 += 1;
            *var_r11 = var_f8;
            var_r10 += 4;
            var_r11 += 0x10;
            if (var_r12 < 4) {
                goto loop_3;
            }
            var_r9_3 = &sp1C;
            var_r10_2 = var_r3_2 + 0x30;
            var_r31 = 3;
            var_r11_2 = (int) ((unsigned char *) (0xC));
loop_11:
            temp_r30 = var_r31 + 1;
            temp_r12 = (unsigned char *) ((float *) (&sp20 + (*var_r9_3 * 0x10)));
            var_f2 = *var_r10_2;
            var_r6_2 = var_r3_2 + (temp_r30 * 0x10);
            var_r7_2 = (float *) (temp_r12 + (temp_r30 * 4));
            var_r5 = 4 - temp_r30;
            if (temp_r30 < 4) {
                temp_r0 = var_r5 >> 3U;
                var_ctr_3 = temp_r0;
                if (temp_r0 != 0) {
                    do {
                        temp_f2_2 = -((M2C_FIELD(var_r7_2, f32 *, 0x18) * M2C_FIELD(var_r6_2, f32 *, 0x60)) - -((M2C_FIELD(var_r7_2, f32 *, 0x14) * M2C_FIELD(var_r6_2, f32 *, 0x50)) - -((M2C_FIELD(var_r7_2, f32 *, 0x10) * M2C_FIELD(var_r6_2, f32 *, 0x40)) - -((M2C_FIELD(var_r7_2, f32 *, 0xC) * M2C_FIELD(var_r6_2, f32 *, 0x30)) - -((M2C_FIELD(var_r7_2, f32 *, 8) * M2C_FIELD(var_r6_2, f32 *, 0x20)) - -((M2C_FIELD(var_r7_2, f32 *, 4) * M2C_FIELD(var_r6_2, f32 *, 0x10)) - -((M2C_FIELD(var_r7_2, f32 *, 0) * M2C_FIELD(var_r6_2, f32 *, 0)) - var_f2)))))));
                        temp_f1_3 = M2C_FIELD(var_r7_2, f32 *, 0x1C);
                        temp_f0_3 = M2C_FIELD(var_r6_2, f32 *, 0x70);
                        var_r6_2 += 0x80;
                        var_r7_2 += 0x20;
                        var_f2 = -((temp_f1_3 * temp_f0_3) - temp_f2_2);
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                    var_r5 &= 7;
                    if (var_r5 != 0) {
                        goto block_15;
                    }
                } else {
block_15:
                    var_ctr_4 = var_r5;
                    do {
                        temp_f1_4 = *var_r7_2;
                        var_r7_2 += 4;
                        temp_f0_4 = *var_r6_2;
                        var_r6_2 += 0x10;
                        var_f2 = -((temp_f1_4 * temp_f0_4) - var_f2);
                        var_ctr_4 -= 1;
                    } while (var_ctr_4);
                }
            }
            temp_f0_5 = *(var_r11_2 + temp_r12);
            var_r31 -= 1;
            var_r9_3 -= 4;
            var_r11_2 -= 4;
            *var_r10_2 = var_f2 / temp_f0_5;
            var_r10_2 -= 0x10;
            if (var_r31 >= 0) {
                goto loop_11;
            }
            var_r4 += 1;
            var_r3_2 += 4;
        } while (var_r4 < 4);
        /* add `extern f32 fn_8015D214(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8015D214(&sp60);
    }
    return var_r3;
}
