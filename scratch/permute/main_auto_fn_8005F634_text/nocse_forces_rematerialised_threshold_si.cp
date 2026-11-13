#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_8020ADD0;
__declspec(section ".data") extern M2C_UNK lbl_802B8690;
__declspec(section ".data") extern M2C_UNK lbl_802B869C;
extern "C" void *lbl_80385D9C;
extern "C" f32 lbl_80385DA0;
extern "C" const f32 lbl_80387DA4;
extern "C" const f32 lbl_80387DB0;
extern "C" const f32 lbl_80387DB4;
extern "C" const f32 lbl_80387DB8;

extern "C" u32 fn_8005F634(u32 *arg0, u32 *arg1, u32 *arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1) {
    f32 temp_f1;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f10;
    f32 temp_f11;
    f32 sp1C;
    f32 temp_f1_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f8;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r0;
    void *temp_r7;

    temp_f4 = M2C_FIELD(lbl_80385D9C, f32 *, 0);
    temp_f5 = M2C_FIELD(lbl_80385D9C, f32 *, 4);
    temp_f10 = (temp_f4 * (f32) *arg2) + M2C_FIELD(lbl_80385D9C, f32 *, 0x24);
    temp_f6 = M2C_FIELD(lbl_80385D9C, f32 *, 8);
    temp_f11 = (temp_f5 * (f32) *arg1) + M2C_FIELD(lbl_80385D9C, f32 *, 0x28);
    temp_f1 = (temp_f6 * (f32) *arg0) + M2C_FIELD(lbl_80385D9C, f32 *, 0x2C);
    if (M2C_FIELD(&lbl_802B869C, f32 *, 0) < lbl_80387DB8) {
        temp_f9 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 0));
        spC = lbl_80387DB4;
        sp8 = (temp_f10 - M2C_FIELD(&lbl_802B8690, f32 *, 0)) * temp_f9;
    } else if (M2C_FIELD(&lbl_802B869C, f32 *, 0) > lbl_80387DB0) {
        temp_f8 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 0));
        sp8 = lbl_80387DB4;
        spC = ((temp_f10 + temp_f4) - M2C_FIELD(&lbl_802B8690, f32 *, 0)) * temp_f8;
    } else {
        spC = lbl_80387DB4;
        sp8 = lbl_80387DB4;
    }
    if (M2C_FIELD(&lbl_802B869C, f32 *, 4) < lbl_80387DB8) {
        temp_f9_2 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 4));
        sp14 = lbl_80387DB4;
        sp10 = (temp_f11 - M2C_FIELD(&lbl_802B8690, f32 *, 4)) * temp_f9_2;
    } else if (M2C_FIELD(&lbl_802B869C, f32 *, 4) > lbl_80387DB0) {
        temp_f8_2 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 4));
        sp10 = lbl_80387DB4;
        sp14 = ((temp_f11 + temp_f5) - M2C_FIELD(&lbl_802B8690, f32 *, 4)) * temp_f8_2;
    } else {
        sp14 = lbl_80387DB4;
        sp10 = lbl_80387DB4;
    }
    if (M2C_FIELD(&lbl_802B869C, f32 *, 8) < lbl_80387DB8) {
        temp_f8_3 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 8));
        sp1C = lbl_80387DB4;
        sp18 = (temp_f1 - M2C_FIELD(&lbl_802B8690, f32 *, 8)) * temp_f8_3;
    } else if (M2C_FIELD(&lbl_802B869C, f32 *, 8) > lbl_80387DB0) {
        temp_f1_2 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 8));
        sp18 = lbl_80387DB4;
        sp1C = ((temp_f1 + temp_f6) - M2C_FIELD(&lbl_802B8690, f32 *, 8)) * temp_f1_2;
    } else {
        sp1C = lbl_80387DB4;
        sp18 = lbl_80387DB4;
    }
    var_r0 = -1;
    var_f8 = lbl_80385DA0;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((sp8 == lbl_80387DA4) && (sp8 < var_f8)) {
        var_f8 = sp8;
        var_r0 = 0;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((spC == lbl_80387DA4) && (spC < var_f8)) {
        var_f8 = spC;
        var_r0 = 1;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((sp10 == lbl_80387DA4) && (sp10 < var_f8)) {
        var_f8 = sp10;
        var_r0 = 2;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((sp14 == lbl_80387DA4) && (sp14 < var_f8)) {
        var_f8 = sp14;
        var_r0 = 3;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((sp18 == lbl_80387DA4) && (sp18 < var_f8)) {
        var_f8 = sp18;
        var_r0 = 4;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((sp1C == lbl_80387DA4) && (sp1C < var_f8)) {
        var_f8 = sp1C;
        var_r0 = 5;
    }
    keep the source, add -opt nocse so 0 is reloaded per chain {
        temp_r0 = var_r0 * 6;
        M2C_FIELD(&lbl_802B8690, f32 *, 0) = (f32) ((M2C_FIELD(&lbl_802B869C, f32 *, 0) * var_f8) + M2C_FIELD(&lbl_802B8690, f32 *, 0));
        M2C_FIELD(&lbl_802B8690, f32 *, 4) = (f32) ((M2C_FIELD(&lbl_802B869C, f32 *, 4) * var_f8) + M2C_FIELD(&lbl_802B8690, f32 *, 4));
        temp_r7 = (u8 *)&lbl_8020ADD0 + temp_r0;
        M2C_FIELD(&lbl_802B8690, f32 *, 8) = (f32) ((M2C_FIELD(&lbl_802B869C, f32 *, 8) * var_f8) + M2C_FIELD(&lbl_802B8690, f32 *, 8));
        lbl_80385DA0 -= var_f8;
        *arg2 = (s32) (*arg2 + *((u8 *)&lbl_8020ADD0 + temp_r0));
        *arg1 = (s32) (*arg1 + M2C_FIELD(temp_r7, s16 *, 2));
        *arg0 = (s32) (*arg0 + M2C_FIELD(temp_r7, s16 *, 4));
        temp_r5 = *arg2;
        if ((temp_r5 >= 0) && (temp_r5 < (s16) M2C_FIELD(lbl_80385D9C, s16 *, 0x18))) {
            temp_r4 = *arg1;
            if ((temp_r4 >= 0) && (temp_r4 < (s16) M2C_FIELD(lbl_80385D9C, s16 *, 0x1A))) {
                temp_r3 = *arg0;
                if ((temp_r3 >= 0) && (temp_r3 < (s16) M2C_FIELD(lbl_80385D9C, s16 *, 0x1C))) {
                    return 0U;
                }
            }
        }
        return -1U;
    }
    return -1U;
}
