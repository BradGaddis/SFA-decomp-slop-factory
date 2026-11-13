#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213AC4;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern u32 lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern s32 lbl_803862B4;

void fn_800CC16C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    M2C_UNK sp20;
    u32 sp1C;
    u32 *sp18;                                      /* compiler-managed */
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    s16 var_r0;
    s16 var_r4_2;
    s32 var_r0_3;
    u16 temp_r29;
    u32 *var_r3_2;
    u32 *var_r3_4;
    u32 temp_r27;
    u32 temp_r3;
    u32 *temp_r3_2;
    u32 temp_ret;
    u32 var_r0_2;
    u32 var_r28;
    u32 var_r4;
    u8 var_r3;
    u8 var_r3_3;
    u8 var_r4_3;
    u8 var_r4_4;

    var_r4 = arg1;
    if (((s32) var_r4 < 0) || ((s32) var_r4 >= 0x14)) {
        var_r4 = 0;
    }
    M2C_STRUCT_COPY((s32) &sp1C + 4, (s32) (&lbl_80213AC4 - 4) + 4, 0xA0);
    var_r4_2 = M2C_FIELD((&sp20 + ((arg3 * 0x50) + (var_r4 * 4))), s16 *, 0);
    if (var_r4_2 != 0x1E6) {

    } else {
        var_r0 = 0x1E6;
        if (arg2 != 0) {
            var_r0 = 0x1E7;
        }
        var_r4_2 = var_r0;
    }
    sp18 = NULL;
    sp1C = -1U;
    if (&sp18 != NULL) {
        sp18 = NULL;
        sp1C = -1U;
    }
    temp_r27 = lbl_80386178;
    if (temp_r27 != 0) {
        temp_r29 = *((u8 *)&lbl_802D3FE0 + (var_r4_2 * 2));
        temp_ret = fn_8003D1D4((u32) &lbl_802B2900, temp_r27, -1U, 0x400U);
        temp_r3 = temp_ret;
        var_r28 = temp_r3;
        if (var_r28 == 0) {
            var_r28 = 0;
        } else {
            fn_800D664C(temp_r3, lbl_803862B4 + (temp_r29 * 4), temp_r27 + 0x58, temp_r27 + 0x38, 1U, M2C_BITWISE(f32, temp_ret));
            if ((u8) M2C_FIELD(var_r28, u8 *, 0x1D6) == 0) {
                if (var_r28 != 0) {
                    fn_800D65BC(var_r28);
                }
                var_r28 = 0;
            }
        }
        if (var_r28 != 0) {
            if (&sp18 != NULL) {
                sp18 = (unsigned int *)(var_r28);
                if (var_r28 != 0) {
                    var_r0_2 = M2C_FIELD(var_r28, u32 *, 0);
                } else {
                    var_r0_2 = -1U;
                }
                sp1C = var_r0_2;
            }
            fn_800D56C4(var_r28);
            M2C_FIELD(var_r28, u32 *, 0x1AC) = (u32) lbl_80386178;
            temp_r3_2 = (unsigned int *)(M2C_FIELD(var_r28, u32 *, 0x1AC));
            if (temp_r3_2 != 0) {
                var_r0_3 = *temp_r3_2;
            } else {
                var_r0_3 = -1;
            }
            M2C_FIELD(var_r28, s32 *, 0x1B0) = var_r0_3;
            fn_800D637C((void *) var_r28, (void *) arg0);
            fn_800D631C((void *) var_r28, 0, 0);
            fn_800D624C((void *) var_r28, M2C_ERROR(/* Read from unset register $r4 */));
            if ((u32) lbl_8038617C != 0U) {
                M2C_FIELD(var_r28, u8 *, 0x46) = (u8) (M2C_FIELD(var_r28, u8 *, 0x46) | 1);
            }
            if ((u32) lbl_80386180 != 0U) {
                fn_800D5B34((void *) var_r28, 0);
            }
            fn_800D59A0((void *) var_r28, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(var_r28, u16 *, 0x44) = (u16) (M2C_FIELD(var_r28, u16 *, 0x44) | 0x100);
        }
    }
    var_r3 = 0;
    sp10 = (u32 *) sp18;
    sp14 = sp1C;
    if ((sp18 != 0) && ((u32) *sp18 == sp1C)) {
        var_r3 = 1;
    }
    if (var_r3 != 0) {
        var_r4_3 = 0;
        if ((sp10 != NULL) && ((u32) *sp10 == sp14)) {
            var_r4_3 = 1;
        }
        if (var_r4_3 != 0) {
            var_r3_2 = sp10;
        } else {
            var_r3_2 = NULL;
        }
        fn_800D5810(var_r3_2, -1, (s32) sp18);
    }
    if ((u32) lbl_8038617C == 0U) {
        var_r3_3 = 0;
        sp8 = (u32 *) sp18;
        spC = sp1C;
        if ((sp18 != 0) && ((u32) *sp18 == sp1C)) {
            var_r3_3 = 1;
        }
        if (var_r3_3 != 0) {
            var_r4_4 = 0;
            if ((sp8 != NULL) && ((u32) *sp8 == spC)) {
                var_r4_4 = 1;
            }
            if (var_r4_4 != 0) {
                var_r3_4 = sp8;
            } else {
                var_r3_4 = NULL;
            }
            M2C_FIELD(var_r3_4, s16 *, 0x4A) = 4;
        }
    }
}
