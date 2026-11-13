#include "types.h"

extern void fn_17_A0B4();
extern void fn_17_A154();
extern void fn_17_A194();
extern void fn_17_B4B4();
extern void fn_17_B500();
extern void fn_17_B548();
__declspec(section ".data") extern M2C_UNK lbl_17_data_E8;
__declspec(section ".data") extern const f32 lbl_17_rodata_E0;
__declspec(section ".data") extern const f32 lbl_17_rodata_E4;
__declspec(section ".data") extern const f32 lbl_17_rodata_E8;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
void fn_17_9D90(s32 arg0, s32 arg1) {
    u16 s0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x110);
    *((s32 *) &temp_r3) = temp_ret;
    if (temp_r3 == 0) {
        goto block_7;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_17_B500);
    M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_17_B4B4);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x104) < 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x104);
    goto block_4;
block_3:
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
block_4:
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x10C);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x110);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x114);
    M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x108) < 0) {
        goto block_6;
    }
    M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x108), temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
block_6:
    M2C_FIELD(temp_r3, s8 *, 0xCC) = 7;
block_7:
    if (temp_r3 == 0) {
        goto block_18;
    }
    M2C_FIELD(temp_r3, void **, 0x100) = (void *) M2C_FIELD(arg0, void **, 0x10);
    M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), s32 *, 0xC8);
    M2C_FIELD(temp_r3, s32 *, 0x108) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x10C) = arg1;
    M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) ((lbl_17_rodata_E0 * (lbl_17_rodata_E4 * (f32) arg1)) / lbl_17_rodata_E8);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x120);
    temp_r3_2 = temp_ret_2;
    if (temp_r3_2 == 0) {
        goto block_15;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_17_B500);
    M2C_FIELD(temp_r3_2, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_17_B4B4);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x118) < 0) {
        goto block_11;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x118);
    goto block_12;
block_11:
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
block_12:
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x120);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x124);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x128);
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x11C) < 0) {
        goto block_14;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x11C), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1801U);
    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
block_14:
    M2C_FIELD(temp_r3_2, s8 *, 0xCC) = 7;
block_15:
    if (temp_r3_2 == 0) {
        goto block_17;
    }
    M2C_FIELD(temp_r3_2, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x10), void **, 0x10);
    M2C_FIELD(temp_r3_2, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 0x100), s32 *, 0xC8);
    M2C_FIELD(temp_r3_2, s32 *, 0x108) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x10C) = arg1;
    M2C_FIELD(temp_r3_2, s32 *, 0x114) = -0x4000;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_17_A194);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_17_A154);
block_17:
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_17_A0B4);
block_18:
    return;
}
