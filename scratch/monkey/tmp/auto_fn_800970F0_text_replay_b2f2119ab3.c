#include "types.h"

M2C_UNK fn_80014854(f32 *);                         /* extern */
extern M2C_UNK lbl_80385430;
extern s32 lbl_80385AE8;
extern const f32 lbl_803886F0;
extern f32 lbl_803886F4;
extern const f32 lbl_803886F8;
extern f32 lbl_803886FC;
extern const f32 lbl_80388700;
extern volatile f32 lbl_80388704;
extern const f32 lbl_80388708;
extern const f64 lbl_80388710;

u32 fn_800970F0(u32 arg0, f32 farg0, f32 farg1) {
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f7;
    f32 var_f1;
    s16 temp_r26;
    s32 temp_r4;
    s32 var_r26;
    s32 var_r27;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r28;
    u32 var_r29;
    u32 var_r3;

    temp_r26 = *((u8 *)&lbl_80385430 + (M2C_FIELD(arg0, s16 *, 0x108) * 2));
    temp_ret = fn_80070A88((u32) temp_r26, arg0 + 0xC0, lbl_803886F0, farg1);
    temp_f1 = M2C_BITWISE(f32, temp_ret);
    var_r3 = temp_ret;
    if (temp_f1 > lbl_803886F4) {
        var_r3 = fn_80016D70((u32) temp_r26, arg0 + 0xC0, temp_f1);
    }
    temp_f30 = lbl_803886F8;
    var_r28 = arg0;
    var_r27 = 0;
    do {
        var_r29 = var_r28;
        var_r26 = 0;
loop_4:
        if ((s8) M2C_FIELD(var_r29, u8 *, 0x11C) != 0) {
            fn_80014854(&sp8);
            temp_r4 = var_r26 - 2;
            temp_f2 = (lbl_80388700 * (f32) (temp_r4 & 1)) + (temp_f30 * (f32) (5 - var_r27));
            sp2C = lbl_803886FC;
            sp30 = temp_f2;
            sp34 = lbl_80388704 * (f32) temp_r4;
            fn_800134B4(lbl_80388704, temp_f2, (f32) lbl_80388710, lbl_80388700, lbl_803886FC, M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            temp_ret_2 = fn_80070A88(0x1408U, (u32) &sp8, lbl_803886F0, M2C_ERROR(/* Read from unset register $f2 */));
            var_r3 = temp_ret_2;
            temp_f7 = M2C_FIELD(var_r29, f32 *, 0x118);
            sp8 *= temp_f7;
            spC *= temp_f7;
            sp10 *= temp_f7;
            sp14 *= temp_f7;
            sp18 *= temp_f7;
            sp1C *= temp_f7;
            sp20 *= temp_f7;
            sp24 *= temp_f7;
            sp28 *= temp_f7;
            var_f1 = M2C_BITWISE(f32, temp_ret_2) * M2C_FIELD(var_r29, f32 *, 0x114);
            if (lbl_80385AE8 & 1) {
                var_f1 *= lbl_80388708;
            }
            if (var_f1 > lbl_803886F4) {
                var_r3 = fn_80016D70(0x1408U, (u32) &sp8, var_f1);
            }
        }
        var_r26 += 1;
        var_r29 += 0xC;
        if (var_r26 < 5) {
            goto loop_4;
        }
        var_r27 += 1;
        var_r28 += 0x3C;
    } while (var_r27 < 6);
    return var_r3;
}
