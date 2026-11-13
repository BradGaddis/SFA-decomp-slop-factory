#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_8015EAE8(f32 *, f32 *);                  /* extern */
extern f32 lbl_80389FE8;
extern const f32 lbl_80389FF0;

u32 fn_801087A4(u32 arg0, f32 farg0, f32 farg1) {
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_r24;
    s32 var_r25;
    u32 var_r26;
    u32 var_r27;
    u32 var_r29;
    u32 var_r30;
    u32 var_r31;
    u32 var_r3;

    u32 saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (int) ((unsigned char *)((s32) saved_reg_lr));
    var_r25 = 0;
    var_r27 = arg0;
    var_r26 = arg0;
    do {
        fn_8015D1C4();
        fn_8015D660(M2C_FIELD(var_r27, u32 *, 0x36C) + 0x8000, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        var_r3 = fn_8015D840(-M2C_FIELD(var_r27, f32 *, 0x360), -M2C_FIELD(var_r27, f32 *, 0x368), lbl_80389FE8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        var_r31 = var_r26;
        var_r30 = var_r26;
        var_r29 = var_r26;
        var_r24 = 0;
loop_2:
        if (var_r25 != var_r24) {
            temp_f1 = M2C_FIELD(var_r31, f32 *, 0x130);
            if ((lbl_80389FE8 != temp_f1) && (lbl_80389FF0 == temp_f1)) {
                M2C_FIELD(var_r31, f32 *, 0x120) = M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                sp10 = lbl_80389FE8;
                sp14 = lbl_80389FE8;
                sp18 = lbl_80389FF0;
                fn_8015CD34(lbl_80389FE8);
                fn_8015D1C4();
                fn_8015D484(M2C_FIELD(var_r27, u32 *, 0x36C), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_8015EAE8(&sp10, &sp10);
                fn_8015E904(&sp20, &sp20);
                fn_8015E904(&sp10, &sp10);
                if (fn_8015ECBC(&sp20, &sp10) < lbl_80389FE8) {
                    M2C_FIELD(var_r29, s8 *, 0x170) = 1;
                } else {
                    M2C_FIELD(var_r29, s8 *, 0x170) = 0;
                }
                fn_8015CD98();
                sp20 = M2C_FIELD(var_r30, f32 *, 0xF0);
                temp_f1_2 = M2C_FIELD(var_r30, f32 *, 0xF8);
                sp24 = temp_f1_2;
                sp28 = lbl_80389FE8;
                var_r3 = fn_8015EA1C(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                if ((lbl_80389FE8 == sp20) && (lbl_80389FE8 == sp24)) {
                    M2C_FIELD(var_r31, f32 *, 0x130) = (f32) lbl_80389FE8;
                } else {
                    var_r3 = fn_8015E904(&sp20, &sp20);
                    M2C_FIELD(var_r30, f32 *, 0x140) = sp20;
                    M2C_FIELD(var_r30, f32 *, 0x144) = sp24;
                    M2C_FIELD(var_r30, f32 *, 0x148) = (f32) lbl_80389FE8;
                }
            }
        }
        var_r24 += 1;
        var_r30 += 0xC;
        var_r29 += 1;
        var_r31 += 4;
        if ((var_r24 < 4) != 0) {
            goto loop_2;
        }
        var_r25 += 1;
        var_r26 += 0xA0;
        var_r27 += 0x10;
    } while (var_r25 < 4);
    return var_r3;
}
