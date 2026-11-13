#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_16_217C();
extern void fn_16_21BC();
__declspec(section ".data") extern M2C_UNK lbl_16_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_16_data_37C;
__declspec(section ".data") extern M2C_UNK lbl_16_rodata_140;
extern M2C_UNK lbl_802B2900;

void fn_16_22D0(s32 arg0, s32 arg1) {
    u8 spC;
    s32 sp8;
    M2C_UNK *var_r30;
    f32 temp_f1;
    s32 *var_r29;
    s32 temp_r3;
    s32 var_r26;
    s32 var_r27;
    u32 temp_ret;
    u8 temp_r0;

    var_r30 = &lbl_16_data_37C;
    var_r27 = arg0;
    var_r29 = &sp8;
    var_r26 = 0;
    do {
        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, var_r27, -1, 0x400);
        temp_f1 = (*( f32 *)(void *)&(temp_ret));
        temp_r3 = temp_ret;
        var_r27 = temp_r3;
        if (var_r27 != 0) {
            fn_8002010C((u32) temp_r3, 2U, temp_f1, ((s32)0));
            if ((s16) M2C_FIELD(var_r30, s16 *, 0x14) > 0) {
                if ((s16) M2C_FIELD(var_r30, s16 *, 0x16) >= 0) {
                    M2C_FIELD(var_r27, u16 *, 0xC8) = (u16) (M2C_FIELD(var_r27, u16 *, 0xC8) | 0x100);
                    fn_80025FD0((void *) var_r27, (s32) M2C_FIELD(var_r30, s16 *, 0x16), arg0, 0x1FF);
                    M2C_FIELD(var_r27, u16 *, 0xC8) = (u16) (M2C_FIELD(var_r27, u16 *, 0xC8) | 0x100);
                }
            }
            M2C_FIELD(var_r27, M2C_UNK **, 0x20) = (int *) (&fn_16_21BC);
            M2C_FIELD(var_r27, M2C_UNK **, 0x2C) = (int *) (&fn_16_217C);
            M2C_FIELD(var_r27, f32 *, 0x80) = (f32) M2C_FIELD(var_r30, f32 *, 0);
            M2C_FIELD(var_r27, f32 *, 0x84) = (f32) M2C_FIELD(var_r30, f32 *, 4);
            M2C_FIELD(var_r27, f32 *, 0x88) = (f32) M2C_FIELD(var_r30, f32 *, 8);
            M2C_FIELD(var_r27, s32 *, 0x90) = (s32) M2C_FIELD(var_r30, s16 *, 0xC);
            M2C_FIELD(var_r27, s32 *, 0x94) = (s32) M2C_FIELD(var_r30, s16 *, 0xE);
            M2C_FIELD(var_r27, s32 *, 0x98) = (s32) M2C_FIELD(var_r30, s16 *, 0x10);
            M2C_FIELD(var_r27, s32 *, 0xE0) = arg0;
            M2C_FIELD(var_r27, s32 *, 0xA8) = (s32) M2C_FIELD(var_r30, s16 *, 0x12);
            M2C_FIELD(var_r27, u8 *, 0xB0) = (u8) (M2C_FIELD(var_r27, u8 *, 0xB0) | 0x80);
            M2C_FIELD(var_r27, s8 *, 0xAC) = 2;
            M2C_FIELD(var_r27, s32 *, 0xE4) = arg1;
            M2C_FIELD(var_r27, s32 *, 0xE8) = var_r26;
            sp8 = M2C_FIELD(&lbl_16_rodata_140, s32 *, 0);
            spC = M2C_FIELD(&lbl_16_rodata_140, u8 *, 4);
            if (var_r26 < 5) {
                temp_r0 = *var_r29;
                if ((s8) temp_r0 != -1) {
                    *((u8 *)&lbl_16_bss_260 + (arg1 * 0x10) + ((s8) temp_r0 * 4)) = var_r27 + 0x70;
                }
            }
        }
        var_r26 += 1;
        var_r29 += 1;
        var_r30 += 0x18;
    } while (var_r26 < 5);
}
