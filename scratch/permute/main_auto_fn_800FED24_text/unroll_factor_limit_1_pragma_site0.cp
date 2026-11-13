#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003C9A4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8016F89C(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802D94D0;
extern "C" s32 lbl_80385B14;
extern "C" f32 lbl_803862F8;
extern "C" f32 lbl_803862FC;
extern "C" s32 lbl_80386330;
extern "C" u8 lbl_80386334;
extern "C" const f32 lbl_80389D5C;
extern "C" f32 lbl_80389D6C;
extern "C" f32 lbl_80389DA8;
extern "C" f32 lbl_80389DC0;
extern "C" const f32 lbl_80389DC4;

extern "C" u32 fn_800FED24(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f4;
    s32 temp_r5;
    void *__restrict temp_r30;

    temp_r30 = (u8 *)&lbl_802D94D0 + (lbl_80385B14 * 0x38);
    if ((s8) lbl_80386334 == 0) {
        lbl_80386330 = 0;
        lbl_80386334 = 1;
    }
    if ((u16) M2C_FIELD(temp_r30, u16 *, 0x18) == 1) {
        temp_f3 = M2C_FIELD(arg0, f32 *, 0);
        if ((temp_f3 < lbl_803862F8) != 0) {
            var_f4 = (temp_f3 - (lbl_803862F8 - lbl_80389D6C)) / lbl_80389DC0;
        } else {
            var_f4 = ((lbl_803862F8 + lbl_80389D6C) - temp_f3) / lbl_80389DC0;
        }
        temp_f3_2 = M2C_FIELD(arg0, f32 *, 4);
        if (temp_f3_2 < lbl_803862FC) {
            var_f1 = (temp_f3_2 - (lbl_803862FC - lbl_80389D6C)) / lbl_80389DC0;
        } else {
            var_f1 = ((lbl_803862FC + lbl_80389D6C) - temp_f3_2) / lbl_80389DC0;
        }
        if ((var_f4 > lbl_80389D5C) && (var_f1 > lbl_80389D5C)) {
            M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80389D5C;
        } else {
            var_f0 = lbl_80389D5C;
            if ((var_f4 < var_f0) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((var_f1 == var_f0) != 0))) {
                if (var_f0 < var_f4) {

                } else {
                    var_f0 = var_f4;
                }
                M2C_FIELD(arg0, f32 *, 0x3C) = var_f0;
            } else {
                var_f0_2 = lbl_80389D5C;
                if ((var_f1 < var_f0_2) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((var_f4 == var_f0_2) != 0))) {
                    if (var_f1 > var_f0_2) {

                    } else {
                        var_f0_2 = var_f1;
                    }
                    M2C_FIELD(arg0, f32 *, 0x3C) = var_f0_2;
                } else {
                    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) ((var_f4 + var_f1) * lbl_80389DA8);
                }
            }
        }
    }
    temp_r5 = lbl_80386330 + fn_8003C9A4(3, 6);
    lbl_80386330 = temp_r5;
    if ((u16) M2C_FIELD(temp_r30, u16 *, 0x18) == 1) {
        M2C_FIELD(arg0, s32 *, 0x28) = temp_r5;
        M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * lbl_80389DC4);
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * lbl_80389DC4);
        M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) | 0x20000);
        M2C_FIELD(arg0, s32 *, 0x44) = 0x100039F7;
        fn_8016F89C(arg0);
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) ((-lbl_80386330 / 3) + 0x4000);
        M2C_FIELD(arg0, s32 *, 0x44) = 0x100039F8;
        return fn_8016F89C(arg0);
    }
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (temp_r5 + M2C_FIELD(temp_r30, s32 *, 0x14));
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * lbl_80389DC4);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * lbl_80389DC4);
    M2C_FIELD(arg0, s32 *, 0x44) = 0x100034CF;
    M2C_FIELD(arg0, s32 *, 0x40) = 0x05020094;
    fn_8016F89C(arg0);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) ((-lbl_80386330 / 3) + (M2C_FIELD(temp_r30, s32 *, 0x14) + 0x4000));
    M2C_FIELD(arg0, s32 *, 0x44) = 0x100034CF;
    return fn_8016F89C(arg0);
}
