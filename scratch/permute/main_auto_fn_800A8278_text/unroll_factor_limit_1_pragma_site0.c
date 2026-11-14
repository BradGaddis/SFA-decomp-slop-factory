#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

s32 fn_800A7084(s16 *);                             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D1C40;
__declspec(section ".data") extern M2C_UNK lbl_802D1CA0;

u32 fn_800A8278(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    s16 sp8;
    f32 var_f1;
    s32 temp_r0_2;
    s32 temp_r0_3;
    u32 temp_ret_4;
    u32 temp_r0;
    s32 temp_ret_3;
    s32 temp_r4;
    u32 temp_r23;
    u32 temp_ret;
    u32 temp_r5;
    u32 temp_ret_2;
    s32 temp_r27;
    u32 temp_ret_5;
    u32 var_r25;
    u32 var_r26;
    u32 var_r28;
    u32 var_r29;
    u32 var_r3;

    var_r3 = arg0;
    var_f1 = farg0;
    *((s32 *) &temp_r23) = var_r3;
    var_r25 = arg1;
    var_r26 = 0U;
    temp_r27 = M2C_FIELD(&lbl_802D1CA0, s32 *, 4);
loop_33:
    if (var_r26 < arg2) {
        if (var_r25 == 0) {
            var_r29 = 0;
        } else {
            var_f1 = M2C_FIELD(&lbl_802D1CA0, f32 *, 0x18);
            var_r28 = var_r25;
            var_r29 = 0;
            M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = var_f1;
            if (M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_802D1CA0, f32 *, 0x1C);
loop_22:
            temp_r0 = M2C_FIELD(var_r28, M2C_UNK *, 0);
            if (temp_r0 != 0) {
                if ((s32) temp_r0 != -1) {
                    sp8 = (s16) temp_r0;
                    temp_r4 = temp_r0 & 0xE0000000;
                    temp_r5 = ((u32) M2C_FIELD(var_r28, M2C_UNK *, 0) >> 0x10U) & 0x1FFF;
                    switch (temp_r4) {              /* irregular */
                    default:
                        var_r3 = 0x80000000;
                        if (temp_r4 < 0x80000001) {
                            temp_ret = fn_801EFB1C((f32) var_r29 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
                            var_f1 = M2C_BITWISE(f32, temp_ret);
                            var_r3 = temp_ret;
                            var_r29 = var_r3;
                        }
                        break;
                    case 0x0:
                    case 0x20000000:
                        temp_ret_2 = fn_801EFB1C((f32) var_r29 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
                        var_f1 = M2C_BITWISE(f32, temp_ret_2);
                        var_r3 = temp_ret_2;
                        var_r29 = var_r3;
                        break;
                    case 0xC0000000:
                        fn_800A70F4((s32) var_r3, temp_r4);
                        temp_ret_3 = fn_800A7084(&sp8);
                        var_f1 = M2C_BITWISE(f32, temp_ret_3);
                        var_r3 = temp_ret_3;
                        var_r29 = (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26) + (var_r3 + var_r29);
                        break;
                    case 0x60000000:
                        temp_ret_4 = fn_801EFB1C((f32) var_r29 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
                        var_f1 = M2C_BITWISE(f32, temp_ret_4);
                        var_r3 = temp_ret_4;
                        var_r29 = var_r3;
                        break;
                    }
                    var_r28 += 4;
                    goto loop_22;
                }
            }
        }
        if (var_r29 != 0) {
            temp_r0_2 = temp_r27 + ((u32) (temp_r23 - var_r29) >> 1U);
            if (temp_r0_2 >= 0) {
                M2C_FIELD(&lbl_802D1CA0, s32 *, 4) = (s32) (u16) temp_r0_2;
            }
            if ((s32) M2C_FIELD(&lbl_802D1CA0, s32 *, 8) >= 0) {
                M2C_FIELD(&lbl_802D1CA0, s32 *, 8) = (s32) (u16) M2C_FIELD(&lbl_802D1CA0, s32 *, 8);
            }
  var_f1 = M2C_BITWISE(f32, temp_ret_5);
             temp_ret_5 = fn_800A8774(var_r25, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), var_f1, M2C_ERROR(/* Read from unset register $f2 */));
            var_r3 = temp_ret_5;
        }
loop_31:
        temp_r0_3 = M2C_FIELD(var_r25, M2C_UNK *, 0);
        if (temp_r0_3 == -1) {
            var_r3 = (u32) M2C_FIELD(&lbl_802D1CA0, s32 *, 8);
            var_r26 += 1;
            var_r25 += 4;
            M2C_FIELD(&lbl_802D1CA0, s32 *, 8) = (s32) (var_r3 + M2C_FIELD(&lbl_802D1CA0, u8 *, 0x24));
            goto loop_33;
        }
        if ((u32) temp_r0_3 != 0U) {
            var_r25 += 4;
            goto loop_31;
        }
    }
    return var_r3;
}
