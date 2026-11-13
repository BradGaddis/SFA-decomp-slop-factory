#include "types.h"

extern M2C_UNK fn_17_85E8();   /* extern */
extern void fn_17_6B38();
extern void fn_17_6B84();
extern void fn_17_B4B4();
extern void fn_17_B500();
extern void fn_17_B548();
__declspec(section ".data") extern M2C_UNK lbl_17_data_E8;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385418;

    extern M2C_UNK fn_8003D75C;
void fn_17_6910(s32 arg0, s32 arg1) {
    u16 s0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 b0;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x2E0);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_7;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_17_B500);
    M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_17_B4B4);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0xC8) < 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0xC8);
    goto block_4;
block_3:
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
block_4:
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0xD0);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0xD4);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0xD8);
    M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0xCC) < 0) {
        goto block_6;
    }
    M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0xCC), temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
block_6:
    M2C_FIELD(temp_r3, s8 *, 0xCC) = 7;
block_7:
    if (!temp_r3) {
        goto block_11;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x1B8);
    if (temp_r3_2 == 0) {
        goto block_10;
    }
    M2C_FIELD(temp_r3, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x10);
    M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), s32 *, 0xC8);
    M2C_FIELD(temp_r3, s32 *, 0x108) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x10C) = arg1;
    M2C_FIELD(temp_r3, u32 *, 0x110) = temp_r3_2;
    fn_800950A4(temp_r3 + 0x114, M2C_FIELD(temp_r3, u32 *, 0x110) + 0x38, (u32) (&lbl_80385418 + 8));
    M2C_FIELD(temp_r3, s32 *, 0x2B8) = 1;
    fn_80094D18(temp_r3 + 0x114, M2C_FIELD(temp_r3, s32 *, 0x2B8), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(temp_r3, s8 *, 0x2D0) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x2D2) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_17_6B84);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_17_6B38);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = NULL;
    fn_17_85E8(temp_r3, arg1, &fn_17_6B84, 0);
    M2C_FIELD(temp_r3, s32 *, 0x34) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x108) = 0;
    return;
block_10:
    fn_8003CE84((u32) &lbl_802B2900, temp_r3);
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
block_11:
    return;
}
