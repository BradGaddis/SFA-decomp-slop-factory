#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s16 lbl_80385D80;
extern s32 lbl_80385D88;
extern s16 lbl_80385D98;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB4;

u32 fn_80061F84(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 temp_f31;
    f32 temp_f5;
    f32 var_f1;
    f32 var_f29;
    f32 var_f30;
    s16 *var_r25;
    s16 temp_r0;
    s32 var_r29;
    s16 var_r0_2;
    s16 var_r30;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 var_r0_3;
    s32 var_r24;
    s16 var_r0;
    u8 *temp_r3;
    u8 *temp_r3_2;
    void *temp_r4_2;

    var_f1 = M2C_BITWISE(f32, fn_80016560(3U, 1U, -0xF01U));
    var_f30 = farg1;
    var_f29 = lbl_80387DB4;
    temp_f31 = lbl_80387DA4;
    var_r25 = (short *)((u8 *)&lbl_802B2CD0 + 0x55A0);
    var_r30 = -1;
    var_r29 = -1;
    var_r24 = 0;
loop_4:
    if (var_r24 < (s16) lbl_80385D80) {
        var_f1 = M2C_BITWISE(f32, fn_80062224((u32) *var_r25, arg0, arg1, 0U, arg3, arg4, farg0, var_f30, ((s32)0)));
        ((s32)0);
        if (var_f1 == temp_f31) {
            var_f30 -= var_f1;
            var_r30 = *var_r25;
            var_r29 = lbl_80385D88;
            var_f29 = farg1 - var_f30;
        }
        var_r25 += 2;
        var_r24 += 1;
        goto loop_4;
    }
    if (arg2 != 0) {
        M2C_FIELD(arg2, s16 *, 0) = var_r30;
        M2C_FIELD(arg2, s16 *, 4) = (s16) var_r29;
        if ((var_r30 < 0) || (var_r30 >= 0x200) || (temp_r4 = var_r30 * 0x24, temp_r3 = (u8 *)&lbl_802B2CD0 + 0xDA0, (((u32) *(temp_r3 + temp_r4) == 0U) != 0))) {
            var_r0 = -1;
        } else {
            var_r0 = M2C_FIELD((temp_r3 + temp_r4), s16 *, 0x20);
        }
        M2C_FIELD(arg2, s16 *, 2) = var_r0;
        if ((var_r30 < 0) || (var_r30 >= 0x200)) {
            var_r0_2 = lbl_80385D98;
        } else {
            temp_r0 = M2C_FIELD(((u8 *)&lbl_802B2CD0 + 0xDA0 + (var_r30 * 0x24)), s16 *, 0x18);
            if ((temp_r0 < 0) || (temp_r0 >= 0x2D0)) {
                var_r0_2 = lbl_80385D98;
            } else {
                temp_r4_2 = (void *)(*((u8 *)&lbl_802B2CD0 + 0x260 + (temp_r0 * 4)));
                if (temp_r4_2 == NULL) {
                    var_r0_2 = lbl_80385D98;
                } else if ((var_r29 < 0) || (var_r29 >= (s16) M2C_FIELD(temp_r4_2, s16 *, 0x20))) {
                    var_r0_2 = lbl_80385D98;
                } else {
                    var_r0_2 = (s16) (s8) M2C_FIELD(M2C_FIELD(temp_r4_2, s32 *, 0x50) + ((var_r29 * 0x10) + 8), M2C_UNK *, 0);
                }
            }
        }
        M2C_FIELD(arg2, s16 *, 6) = var_r0_2;
        fn_80067098((u32) var_r30, (u32) var_r29, arg2 + 8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), var_f1, ((s32)0));
        ((s32)0);
        if (var_f29 == lbl_80387DA4) {
            temp_f5 = farg1 - var_f29;
            M2C_FIELD(arg2, f32 *, 0x14) = (f32) ((temp_f5 * M2C_FIELD(arg1, f32 *, 0)) + M2C_FIELD(arg0, f32 *, 0));
            M2C_FIELD(arg2, f32 *, 0x18) = (f32) ((temp_f5 * M2C_FIELD(arg1, f32 *, 4)) + M2C_FIELD(arg0, f32 *, 4));
            M2C_FIELD(arg2, f32 *, 0x1C) = (f32) ((temp_f5 * M2C_FIELD(arg1, f32 *, 8)) + M2C_FIELD(arg0, f32 *, 8));
        }
        M2C_FIELD(arg2, f32 *, 0x2C) = var_f29;
        fn_80066F38(arg2 + 0x20, (s32) var_r30);
        if ((var_r30 < 0) || (var_r30 >= 0x200) || (temp_r4_3 = var_r30 * 0x24, temp_r3_2 = (u8 *)&lbl_802B2CD0 + 0xDA0, (((u32) *(temp_r3_2 + temp_r4_3) == 0U) != 0))) {
            var_r0_3 = 0;
        } else {
            var_r0_3 = M2C_FIELD((temp_r3_2 + temp_r4_3), s32 *, 0xC);
        }
        M2C_FIELD(arg2, s32 *, 0x30) = var_r0_3;
    }
    fn_80016388(3U, 1U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return M2C_BITWISE(u32, var_f29);
}
