#include "types.h"

extern void fn_18_3570();
extern void fn_18_35C0();
extern void fn_18_36A0();
extern void fn_18_37EC();
extern void fn_18_382C();
extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
extern void *lbl_18_bss_268;
__declspec(section ".data") extern M2C_UNK lbl_18_data_14;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
void fn_18_32E4(s32 arg0) {
    u32 temp_ret_2;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_r3;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x110);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_11;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x8C) < 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x8C);
    goto block_4;
block_3:
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
block_4:
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x94);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x98);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x9C);
    M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x90) < 0) {
        goto block_9;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x90) != 0x20D) {
        goto block_7;
    }
    M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x90), temp_r3, 0U, temp_r3 + 0x40, 0x1002U);
    goto block_8;
block_7:
    M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x90), temp_r3, 0U, temp_r3 + 0x40, 0x19FFU);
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
        goto block_14;
    }
    M2C_FIELD(temp_r3, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x10), void **, 0x10);
    M2C_FIELD(temp_r3, void **, 0x104) = (void *) M2C_FIELD(temp_r3, void **, 0x10);
    fn_8001F4C0((void *) temp_r3, (s32) (u16) M2C_FIELD(lbl_18_bss_268, s32 *, 0xC));
    M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) M2C_FIELD(lbl_18_bss_268, s32 *, 0x10);
    M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), s32 *, 0x124) = (s32) M2C_FIELD(temp_r3, s16 *, 0xDE);
    M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), s32 *, 0x128) = (s32) M2C_FIELD(temp_r3, s16 *, 0xE0);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_18_35C0);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_18_3570);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x110);
    temp_r3_2 = temp_ret_2;
    if (temp_r3_2 == 0) {
        goto block_14;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = -0xE00;
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = -1;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_18_36A0);
    M2C_FIELD(temp_r3_2, s32 *, 0x100) = (s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 0x10), void **, 0x10), s32 *, 0x10);
    M2C_FIELD(temp_r3_2, void **, 0x104) = (void *) M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 0x10), void **, 0x10);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_18_382C);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x24) = (int *) (&fn_18_37EC);
    M2C_FIELD(temp_r3_2, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
block_14:
    return;
}
