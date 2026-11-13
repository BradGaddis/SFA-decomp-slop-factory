#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D2AA8;
extern M2C_UNK lbl_80386170;
extern u32 *lbl_80386220;
extern f32 lbl_803897A0;
extern const f32 lbl_803897B8;
extern f32 lbl_803897DC;
extern f32 lbl_803897E0;

u32 fn_800EB088(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp8;
    f32 temp_f1;
    s32 temp_r3;
    s32 var_r0;
    s32 var_r25;
    u32 *var_r29;
    u32 temp_r27;
    u32 var_r30;
    u32 var_r31;
    u32 var_r3;
    u8 temp_r0;
    u8 var_r24;
    u8 var_r5;
    u8 var_r5_2;
    u8 var_r6;
    u8 var_r6_2;

    var_r3 = arg0;
    temp_r27 = var_r3;
    var_r31 = arg1;
    var_r30 = arg2;
    if (arg3 == 0) {
        temp_f1 = M2C_BITWISE(f32, fn_800D335C((u32) &sp8, (u32) &lbl_80386170, 0U, 0x1C0U, 0U, 0U, 0U, 1U, lbl_803897A0));
        var_r3 = M2C_FIELD(&lbl_80386170, u32 *, 0);
        var_r6 = 0;
        if ((var_r3 != 0) && ((u32) M2C_FIELD(var_r3, M2C_UNK *, 0) == (u32) M2C_FIELD(&lbl_80386170, u32 *, 4))) {
            var_r6 = 1;
        }
        if (var_r6 != 0) {
            var_r6_2 = 0;
            if ((var_r3 != 0) && ((u32) M2C_FIELD(var_r3, M2C_UNK *, 0) == (u32) M2C_FIELD(&lbl_80386170, u32 *, 4))) {
                var_r6_2 = 1;
            }
            if (var_r6_2 != 0) {

            } else {
                var_r3 = 0;
            }
            return fn_800E9D24(var_r3, temp_r27, var_r31, var_r30, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        }
        /* Duplicate return node #45. Try simplifying control flow for better match */
        return var_r3;
    }
    var_r29 = lbl_80386220;
    var_r5 = 0;
    if (var_r29 != NULL) {
        var_r3 = (u32) &lbl_80386220;
        if ((u32) *var_r29 == (u32) M2C_FIELD((u32) &lbl_80386220, u32 *, 4)) {
            var_r5 = 1;
        }
    }
    if (var_r5 != 0) {
        var_r5_2 = 0;
        if (var_r29 != NULL) {
            var_r3 = (u32) &lbl_80386220;
            if ((u32) *var_r29 == (u32) M2C_FIELD((u32) &lbl_80386220, u32 *, 4)) {
                var_r5_2 = 1;
            }
        }
        if (var_r5_2 != 0) {

        } else {
            var_r29 = NULL;
        }
        if (((s32) var_r31 < 0) || ((s32) var_r31 >= 4)) {
            var_r31 = 4;
        }
        if (((s32) var_r30 < 0) || ((s32) var_r30 >= 4)) {
            var_r30 = 4;
        }
        if ((s32) var_r31 != (s32) var_r30) {
            var_r3 = (u32) &lbl_802D2AA8;
            var_r24 = 0;
            var_r25 = 0;
            do {
                if (var_r25 == (s32) var_r31) {
                    var_r3 = fn_80060A38(lbl_803897E0, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                    if ((s32) var_r3 == 0) {
                        var_r24 |= 1 << var_r25;
                    }
                }
                var_r25 += 1;
            } while (var_r25 < 4);
            if (var_r24 != 0) {
                temp_r3 = M2C_FIELD(var_r29, s32 *, 0x360);
                var_r0 = 9;
                if (temp_r3 != 0) {
                    var_r0 = temp_r3 - 1;
                }
                M2C_FIELD(var_r29, s32 *, 0x360) = var_r0;
                var_r3 = (u32) (var_r29 + ((M2C_FIELD(var_r29, s32 *, 0x360) * 0x50) + 0x40));
                M2C_FIELD(var_r3, f32 *, 4) = (f32) lbl_803897B8;
                M2C_FIELD(var_r3, u8 *, 0x14) = var_r24;
                if (temp_r27 != 0) {
                    M2C_FIELD(var_r3, f32 *, 8) = (f32) M2C_FIELD(temp_r27, f32 *, 0);
                    M2C_FIELD(var_r3, f32 *, 0xC) = (f32) M2C_FIELD(temp_r27, f32 *, 4);
                    M2C_FIELD(var_r3, f32 *, 0x10) = (f32) M2C_FIELD(temp_r27, f32 *, 8);
                }
                M2C_FIELD(var_r3, s8 *, 0x15) = (s8) var_r30;
                M2C_FIELD(var_r3, u8 *, 0x16) = (u8) arg3;
                temp_r0 = M2C_FIELD(var_r3, u8 *, 0x16);
                if ((s8) temp_r0) {
                    if (((s8) temp_r0 >= 0) && ((s8) temp_r0 < 4)) {
                        M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_803897DC;
                    }
                    /* Duplicate return node #45. Try simplifying control flow for better match */
                    return var_r3;
                }
                M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_803897DC;
                return var_r3;
            }
            /* Duplicate return node #45. Try simplifying control flow for better match */
            return var_r3;
        }
        /* Duplicate return node #45. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
