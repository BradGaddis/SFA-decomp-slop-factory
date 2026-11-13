#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
__declspec(section ".data") extern M2C_UNK lbl_18_data_14;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
void fn_18_4F44(s32 arg0) {
    u16 s0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 b0;
    u32 temp_ret_2;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x100);
    *((s32 *) &temp_r3) = temp_ret;
    if (temp_r3 == 0) {
        goto block_11;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0) < 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0);
    goto block_4;
block_3:
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
block_4:
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0xC);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x10);
    M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) < 0) {
        goto block_9;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) != 0x20D) {
        goto block_7;
    }
    M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3, 0U, temp_r3 + 0x40, 0x1002U);
    goto block_8;
block_7:
    M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3, 0U, temp_r3 + 0x40, 0x19FFU);
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
block_8:
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
    goto block_10;
block_9:
    M2C_FIELD(temp_r3, s16 *, 0xDC) = -1;
block_10:
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
    M2C_FIELD(temp_r3, s8 *, 0xCC) = 0x11;
block_11:
    if (temp_r3 == 0) {
        goto block_23;
    }
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x100);
    temp_r3_2 = temp_ret_2;
    if (temp_r3_2 == 0) {
        goto block_23;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x28) < 0) {
        goto block_15;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x28);
    goto block_16;
block_15:
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
block_16:
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x30);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x34);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x38);
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x2C) < 0) {
        goto block_21;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x2C) != 0x20D) {
        goto block_19;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x2C), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1002U);
    goto block_20;
block_19:
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x2C), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x19FFU);
    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x2000);
block_20:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
    goto block_22;
block_21:
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = -1;
block_22:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
    M2C_FIELD(temp_r3_2, s8 *, 0xCC) = 0x11;
block_23:
    return;
}
