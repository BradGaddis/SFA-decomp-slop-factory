#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_12_58E4();
extern M2C_UNK memcpy();               /* extern */
extern void fn_12_4114();
extern void fn_12_53A4();
extern void fn_12_5544();
extern void fn_12_55B0();
__declspec(section ".data") extern M2C_UNK lbl_12_data_220;
__declspec(section ".data") extern M2C_UNK lbl_12_data_240;
extern M2C_UNK lbl_802B2900;

void fn_12_3F10(s32 arg0) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK *var_r28;
    M2C_UNK *var_r28_2;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    s32 *temp_r3_3;
    s32 *temp_r3_4;
    s32 var_r27;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r27_2;
    u32 var_r30;
    u32 var_r30_2;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x380);
    temp_r3 = temp_ret;
    if (temp_r3) {
        var_r30 = temp_r3;
        fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_4114);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_55B0);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_5544);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_53A4);
        var_r28 = &lbl_12_data_220;
        var_r27 = 0;
        M2C_FIELD(var_r30, u8 *, 0xB0) = (u8) (M2C_FIELD(var_r30, u8 *, 0xB0) | 0x80);
        M2C_FIELD(var_r30, s8 *, 0xAC) = 2;
        M2C_FIELD(temp_r3, u32 *, 0x34) = -1U;
        M2C_FIELD(temp_r3, u8 *, 0x378) = 2U;
loop_3:
        if (var_r27 < (s8) M2C_FIELD(temp_r3, u8 *, 0x378)) {
            memcpy((void *) var_r30, temp_r3, 0xC0);
            var_r27 += 1;
            M2C_FIELD(var_r30, s32 *, 0xA8) = (s32) M2C_FIELD(var_r28, s16 *, 0);
            M2C_FIELD(var_r30, f32 *, 0x80) = (f32) M2C_FIELD(var_r28, f32 *, 4);
            M2C_FIELD(var_r30, f32 *, 0x84) = (f32) M2C_FIELD(var_r28, f32 *, 8);
            temp_f0 = M2C_FIELD(var_r28, f32 *, 0xC);
            var_r28 += 0x10;
            M2C_FIELD(var_r30, f32 *, 0x88) = temp_f0;
            var_r30 += 0xC0;
            goto loop_3;
        }
        temp_ret_2 = fn_80067D2C(0x226U, temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
        M2C_FIELD(temp_r3, u32 *, 0x34) = temp_ret_2;
        temp_r3_2 = M2C_FIELD(temp_r3, u32 *, 0x34);
        if ((s32) temp_r3_2 >= 0) {
            fn_80067A14(temp_r3_2, (u32) (u64) temp_ret_2, ((s32)0));
        }
        M2C_FIELD(temp_r3, s32 *, 0x368) = arg0;
        var_r28_2 = &lbl_12_data_240;
        var_r30_2 = temp_r3;
        var_r27_2 = 0U;
        M2C_FIELD(temp_r3, u8 ***, 0x36C) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
        do {
            temp_f3 = M2C_FIELD(var_r28_2, f32 *, 8);
            temp_f4 = M2C_FIELD(var_r28_2, f32 *, 4) - M2C_FIELD(&lbl_12_data_220, f32 *, 4);
            temp_f1 = M2C_FIELD(var_r28_2, f32 *, 0xC);
            temp_f2 = temp_f3 - M2C_FIELD(&lbl_12_data_220, f32 *, 8);
            sp8 = temp_f4;
            spC = temp_f2;
            sp10 = temp_f1 - M2C_FIELD(&lbl_12_data_220, f32 *, 0xC);
            M2C_FIELD(var_r30_2, s32 **, 0x328) = (int *) (fn_12_58E4(temp_r3, M2C_FIELD(var_r28_2, s16 *, 0), &sp8, 0, 0, temp_f1, temp_f2, temp_f3, temp_f4));
            temp_r3_3 = M2C_FIELD(var_r30_2, s32 **, 0x328);
            if (temp_r3_3 != NULL) {
                M2C_FIELD(var_r30_2, s32 *, 0x32C) = (s32) *temp_r3_3;
            }
            M2C_FIELD(var_r30_2, s32 **, 0x330) = (int *) (fn_12_58E4(temp_r3, M2C_FIELD(var_r28_2, s16 *, 0), &sp8, 1, 0));
            temp_r3_4 = M2C_FIELD(var_r30_2, s32 **, 0x330);
            if (temp_r3_4 != NULL) {
                M2C_FIELD(var_r30_2, s32 *, 0x334) = (s32) *temp_r3_4;
            }
            var_r27_2 += 1;
            var_r30_2 += 0x10;
            var_r28_2 += 0x10;
        } while (var_r27_2 < 4U);
    }
}
