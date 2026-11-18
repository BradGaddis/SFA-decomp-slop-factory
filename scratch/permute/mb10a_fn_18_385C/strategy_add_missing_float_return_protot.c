#include "types.h"

extern void fn_18_3C48();                            /* extern */
extern M2C_UNK fn_18_49F0(); /* extern */
extern void fn_18_3C94();
extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
__declspec(section ".data") extern M2C_UNK lbl_18_data_14;
__declspec(section ".data") extern f32 lbl_18_rodata_118;
__declspec(section ".data") extern f32 lbl_18_rodata_130;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_90;
__declspec(section ".data") extern f32 lbl_18_rodata_B0;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
void fn_18_385C(s32 arg0) {
    f32 __attribute__((aligned(16))) temp_f3;
    s32 var_r28;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x170);
    temp_r3 = temp_ret;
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
        goto block_27;
    }
    M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, s8 *, 0x108) = 0;
    var_r28 = 0;
    M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x11C) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x12C) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x138) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x13C) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x140) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x144) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x148) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x14C) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x164) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_18_3C94);
    M2C_FIELD(temp_r3, void (**)(void *), 0x24) = fn_18_3C48;
loop_13:
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x120);
    temp_r3_2 = temp_ret_2;
    if (temp_r3_2 == 0) {
        goto block_24;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0) < 0) {
        goto block_16;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0);
    goto block_17;
block_16:
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
block_17:
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 8);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0xC);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x10);
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) < 0) {
        goto block_22;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) != 0x20D) {
        goto block_20;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1002U);
    goto block_21;
block_20:
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x19FFU);
    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x2000);
block_21:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
    goto block_23;
block_22:
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = -1;
block_23:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
    M2C_FIELD(temp_r3_2, s8 *, 0xCC) = 0x11;
block_24:
    if (!temp_r3_2) {
        goto block_26;
    }
    temp_f3 = lbl_18_rodata_90 * (lbl_18_rodata_B0 * (f32) var_r28);
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = (s32) (temp_f3 / lbl_18_rodata_118);
    fn_18_49F0(temp_r3_2, 0xB, (u8) (var_r28 + 8), 1, 0, &lbl_18_rodata_90, lbl_18_rodata_130 * (f32) var_r28, temp_f3);
block_26:
    var_r28 += 1;
    if (var_r28 < 6) {
        goto loop_13;
    }
block_27:
    return;
}
