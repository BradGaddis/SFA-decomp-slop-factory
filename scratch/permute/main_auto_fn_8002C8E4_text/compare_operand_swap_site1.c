#include "types.h"
extern u32 saved_reg_r30;

f32 fn_8015D214(s32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A150;
__declspec(section ".data") extern f32 lbl_8020A180;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
extern f32 lbl_803871EC;
extern const f32 lbl_803871F0;
extern const f32 lbl_803871F4;
extern const f32 lbl_80387200;
extern const f32 lbl_80387220;
extern const f32 lbl_80387260;

u32 fn_8002C8E4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp20;
    f32 sp10;
    M2C_UNK *var_r31;
    f32 *var_r28;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f29;
    f32 var_f2;
    s32 var_r22;
    s32 var_r22_2;
    u32 var_r21;
    u32 var_r23;
    u32 var_r24;
    u32 var_r25;
    u32 var_r26;
    u32 var_r27;

    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 sp50;
    u32 sp54;
    u32 sp58;
    u32 sp42;
    u32 sp24;
    u32 sp28;
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 sp14;
    u32 sp18;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    var_f1 = fn_8015D214(arg0 + 0x40);
    var_r31 = &lbl_8020A150;
    var_r22 = 0;
    do {
        var_f1 = M2C_BITWISE(f32, fn_8015EA1C(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
        var_r22 += 1;
    } while (var_r22 < 4);
    temp_f30 = lbl_803871EC;
    temp_f31 = lbl_80387220;
    var_r28 = &lbl_8020A180;
    var_r27 = arg0;
    M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    var_r26 = arg0;
    var_r25 = arg3;
    var_r24 = arg3;
    var_r23 = arg0;
    var_r21 = 0;
    var_r22_2 = 0;
    M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    do {
        sp30 = M2C_FIELD(var_r27, f32 *, 0x23C);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x84);
        temp_f2 = M2C_FIELD(var_r27, f32 *, 0x240);
        if (temp_f1 > temp_f2) {
            sp34 = lbl_80387200 + temp_f1;
        } else {
            sp34 = lbl_80387200 + temp_f2;
        }
        var_f2 = *var_r28;
        sp38 = M2C_FIELD(var_r27, f32 *, 0x244);
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x2B4);
        if (temp_f0 < temp_f30) {
            if ((var_r22_2 == 0) || (var_r22_2 == 3)) {
                var_f2 += lbl_803871F4;
            }
        } else if ((temp_f0 > temp_f30) && ((var_r22_2 == 1) || (var_r22_2 == 2))) {
            var_f2 += lbl_803871F4;
        }
        temp_f1_2 = M2C_BITWISE(f32, fn_800317AC(0x2FDU, M2C_FIELD(var_r26, f32 *, 0x28C), var_f2, lbl_803871EC, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
        M2C_FIELD(var_r26, f32 *, 0x28C) = temp_f1_2;
        temp_f2_2 = M2C_FIELD(var_r26, f32 *, 0x28C);
        temp_f1_3 = M2C_BITWISE(f32, fn_80066520((u32) &sp30, (u32) &sp3C, arg0, 8U, temp_f1_2)) + temp_f2_2;
        M2C_FIELD(var_r25, f32 *, 0) = sp50;
        M2C_FIELD(var_r25, f32 *, 4) = sp54;
        M2C_FIELD(var_r25, f32 *, 8) = sp58;
        M2C_FIELD(var_r24, s16 *, 0x40) = sp42;
        var_f29 = M2C_FIELD(var_r27, f32 *, 0x240) - temp_f1_3;
        if (temp_f30 > var_f29) {
            var_f29 = temp_f30;
        }
        if (var_f29 > temp_f31) {
            var_f29 = temp_f31;
        }
        temp_f1_4 = var_f29;
        if (temp_f31 == var_f29) {
            temp_f0_2 = M2C_FIELD(var_r23, f32 *, 0x390);
            if (temp_f31 != temp_f0_2) {
                var_f29 = temp_f0_2;
            }
        } else if ((lbl_803871EC == var_f29) && (temp_f31 == M2C_FIELD(var_r23, f32 *, 0x390)) && (temp_f31 == M2C_FIELD(var_r23, f32 *, 0x394))) {
            var_f29 = temp_f31;
        }
        M2C_FIELD(var_r23, f32 *, 0x394) = (f32) M2C_FIELD(var_r23, f32 *, 0x390);
        M2C_FIELD(var_r23, f32 *, 0x390) = temp_f1_4;
        if (var_f29 < temp_f31) {
            fn_8015E8DC(-var_f29, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */));
            var_r21 += 1;
            temp_f4 = (lbl_80387220 - var_f29) / lbl_80387220;
            M2C_FIELD(var_r27, f32 *, 0x23C) = (f32) (M2C_FIELD(var_r27, f32 *, 0x23C) + sp20);
            M2C_FIELD(var_r27, f32 *, 0x240) = (f32) (M2C_FIELD(var_r27, f32 *, 0x240) + sp24);
            M2C_FIELD(var_r27, f32 *, 0x244) = (f32) (M2C_FIELD(var_r27, f32 *, 0x244) + sp28);
            M2C_FIELD(var_r26, f32 *, 0x27C) = var_f29;
            M2C_FIELD(arg2, f32 *, 4) = (f32) ((lbl_803871F0 * (temp_f4 * temp_f4)) + M2C_FIELD(arg2, f32 *, 4));
            M2C_FIELD(var_r26, f32 *, 0x26C) = (f32) lbl_80387220;
            M2C_FIELD(var_r24, s16 *, 0x48) = 1;
        } else {
            fn_8015E8DC(lbl_80387260, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */));
            M2C_FIELD(var_r27, f32 *, 0x23C) = (f32) (M2C_FIELD(var_r27, f32 *, 0x23C) + sp10);
            M2C_FIELD(var_r27, f32 *, 0x240) = (f32) (M2C_FIELD(var_r27, f32 *, 0x240) + sp14);
            M2C_FIELD(var_r27, f32 *, 0x244) = (f32) (M2C_FIELD(var_r27, f32 *, 0x244) + sp18);
            M2C_FIELD(var_r26, f32 *, 0x27C) = (f32) lbl_80387220;
            M2C_FIELD(arg2, f32 *, 0) = (f32) ((M2C_FIELD(var_r31, f32 *, 0) * lbl_80387220) + M2C_FIELD(arg2, f32 *, 0));
            M2C_FIELD(arg2, f32 *, 8) = (f32) ((M2C_FIELD(var_r31, f32 *, 8) * lbl_80387220) + M2C_FIELD(arg2, f32 *, 8));
            M2C_FIELD(var_r24, s16 *, 0x48) = 0;
        }
        var_r22_2 += 1;
        var_r28 += 4;
        var_r26 += 4;
        var_r25 += 0xC;
        var_r24 += 2;
        var_r23 += 8;
        var_r31 += 0xC;
        var_r27 += 0xC;
    } while (var_r22_2 < 4);
    return var_r21;
}
