#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016388(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80016560(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80065554(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80066F38(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800672D8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern "C" s16 lbl_80385D80;
extern "C" s32 lbl_80385D88;
extern "C" u32 lbl_80385D8C;
extern "C" s16 lbl_80385D98;
extern "C" const f32 lbl_80387DA0;
extern "C" const f32 lbl_80387DA4;
extern "C" f32 lbl_80387DB4;

extern "C" u32 fn_80065284(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    u16 s0;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f29;
    f32 var_f30;
    s16 *var_r25;
    s16 temp_r0;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r30;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 var_r0_3;
    s32 var_r24;
    s32 var_r29;
    u32 var_r28;
    u8 *temp_r3;
    u8 *temp_r3_2;
    void *temp_r5;
    void *temp_r4_2;

    u32 saved_reg_r28;
    var_r28 = saved_reg_r28;
    var_f1 = M2C_BITWISE(f32, fn_80016560(3U, 1U, -0xF10U));
    var_f29 = farg0;
    var_f30 = lbl_80387DB4;
    temp_f31 = lbl_80387DA4;
    var_r25 = (short *) ((u8 *)&lbl_802B2CD0 + 0x55A0);
    var_r30 = -1;
    var_r29 = -1;
    var_r24 = 0;
loop_4:
    if (var_r24 < (s16) lbl_80385D80) {
        var_f1 = M2C_BITWISE(f32, fn_80065554((u32) *var_r25, arg0, 0U, arg2, arg3, var_f29, ((s32)0), ((s32)0)));
        ((s32)0);
        if (var_f1 == temp_f31) {
            var_f29 -= var_f1;
            var_r30 = *var_r25;
            var_r29 = lbl_80385D88;
            var_r28 = lbl_80385D8C;
            var_f30 = farg0 - var_f29;
        }
        var_r25 += 2;
        var_r24 += 1;
        goto loop_4;
    }
    if (arg1 != 0) {
        M2C_FIELD(arg1, s16 *, 0) = var_r30;
        M2C_FIELD(arg1, s16 *, 4) = (s16) var_r29;
        if ((var_r30 < 0) || (var_r30 >= 0x200) || (temp_r4 = var_r30 * 0x24, temp_r3 = (u8 *)&lbl_802B2CD0 + 0xDA0, (((u32) *(temp_r3 + temp_r4) == 0U) != 0))) {
            var_r0 = -1;
        } else {
            var_r0 = M2C_FIELD((temp_r3 + temp_r4), s16 *, 0x20);
        }
        M2C_FIELD(arg1, s16 *, 2) = var_r0;
        if ((var_r30 < 0) || (var_r30 >= 0x200)) {
            var_r0_2 = lbl_80385D98;
        } else {
            temp_r0 = M2C_FIELD(((u8 *)&lbl_802B2CD0 + 0xDA0 + (var_r30 * 0x24)), s16 *, 0x18);
            if ((temp_r0 < 0) || (temp_r0 >= 0x2D0)) {
                var_r0_2 = lbl_80385D98;
            } else {
                temp_r4_2 = (void *) (*((u8 *)&lbl_802B2CD0 + 0x260 + (temp_r0 * 4)));
                if (temp_r4_2 == NULL) {
                    var_r0_2 = lbl_80385D98;
                } else if ((var_r29 < 0) || (var_r29 >= (s16) M2C_FIELD(temp_r4_2, s16 *, 0x20))) {
                    var_r0_2 = lbl_80385D98;
                } else {
                    var_r0_2 = (s16) (s8) *(M2C_FIELD(temp_r4_2, u8 ***, 0x50) + ((var_r29 * 0x10) + 8));
                }
            }
        }
        M2C_FIELD(arg1, s16 *, 6) = var_r0_2;
        if ((var_r30 < 0) || (var_r30 >= 0x200) || (temp_r5 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (var_r30 * 0x24), (((u32) M2C_FIELD(temp_r5, u32 *, 0) == 0U) != 0))) {
            M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_80387DA4;
            M2C_FIELD(arg1, f32 *, 0xC) = (f32) lbl_80387DA0;
            M2C_FIELD(arg1, f32 *, 0x10) = (f32) lbl_80387DA4;
        } else {
            fn_800672D8((u32) M2C_FIELD(temp_r5, s16 *, 0x18), M2C_FIELD(temp_r5, u32 *, 4), M2C_FIELD(temp_r5, u32 *, 8), (u32) var_r29, arg1 + 8, var_r28, arg0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        ((s32)0);
        if (var_f30 == lbl_80387DA4) {
            M2C_FIELD(arg1, f32 *, 0x14) = (f32) -((var_f29 * M2C_FIELD(arg1, f32 *, 8)) - M2C_FIELD(arg0, f32 *, 0));
            M2C_FIELD(arg1, f32 *, 0x18) = (f32) -((var_f29 * M2C_FIELD(arg1, f32 *, 0xC)) - M2C_FIELD(arg0, f32 *, 4));
            M2C_FIELD(arg1, f32 *, 0x1C) = (f32) -((var_f29 * M2C_FIELD(arg1, f32 *, 0x10)) - M2C_FIELD(arg0, f32 *, 8));
        }
        M2C_FIELD(arg1, f32 *, 0x2C) = var_f30;
        fn_80066F38(arg1 + 0x20, (s32) var_r30);
        if ((var_r30 < 0) || (var_r30 >= 0x200) || (temp_r4_3 = var_r30 * 0x24, temp_r3_2 = (u8 *)&lbl_802B2CD0 + 0xDA0, (((u32) *(temp_r3_2 + temp_r4_3) == 0U) != 0))) {
            var_r0_3 = 0;
        } else {
            var_r0_3 = M2C_FIELD((temp_r3_2 + temp_r4_3), s32 *, 0xC);
        }
        M2C_FIELD(arg1, s32 *, 0x30) = var_r0_3;
    }
    fn_80016388(3U, 1U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return M2C_BITWISE(u32, var_f30);
}
