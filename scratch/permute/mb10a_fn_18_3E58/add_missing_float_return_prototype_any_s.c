#include "types.h"

extern void fn_18_47A4();                            /* extern */
extern M2C_UNK fn_18_49F0(); /* extern */
extern void fn_18_47F0();
extern void fn_18_49B4();
extern void fn_18_51D0();
extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
__declspec(section ".data") extern M2C_UNK lbl_18_data_14;
__declspec(section ".data") extern f32 lbl_18_rodata_118;
__declspec(section ".data") extern f32 lbl_18_rodata_140;
__declspec(section ".data") extern const f32 lbl_18_rodata_144;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_90;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
typedef struct { u8 hi:1; u8 lo:7; } Bits80;

void fn_18_3E58(s32 arg0) {
    f32 temp_f3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3_6;
    s32 var_r29;
    s8 var_r28;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 var_r30;
    void *temp_r4;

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
    ((Bits80 *) ((u8 *) temp_r3 + 0xB0))->hi = 1;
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
    if (!temp_r3) {
        goto block_81;
    }
    M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, s8 *, 0x108) = 0;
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
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_18_47F0);
    M2C_FIELD(temp_r3, void (**)(void *), 0x24) = fn_18_47A4;
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x100);
    temp_r3_2 = temp_ret_2;
    if (temp_r3_2 == 0) {
        goto block_23;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x3C) < 0) {
        goto block_15;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x3C);
    goto block_16;
block_15:
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
block_16:
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x44);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x48);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x4C);
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
    ((Bits80 *) ((u8 *) temp_r3_2 + 0xB0))->hi = 1;
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x40) < 0) {
        goto block_21;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x40) != 0x20D) {
        goto block_19;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x40), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1002U);
    goto block_20;
block_19:
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x40), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x19FFU);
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
    temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x100);
    temp_r3_3 = temp_ret_3;
    if (temp_r3_3 == 0) {
        goto block_34;
    }
    fn_8002010C(temp_r3_3, 4U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
    M2C_FIELD(temp_r3_3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x64) < 0) {
        goto block_26;
    }
    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x64);
    goto block_27;
block_26:
    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
block_27:
    M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x6C);
    M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x70);
    M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x74);
    M2C_FIELD(temp_r3_3, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x90) = 0;
    ((Bits80 *) ((u8 *) temp_r3_3 + 0xB0))->hi = 1;
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x68) < 0) {
        goto block_32;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x68) != 0x20D) {
        goto block_30;
    }
    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x68), temp_r3_3, 0U, temp_r3_3 + 0x40, 0x1002U);
    goto block_31;
block_30:
    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x68), temp_r3_3, 0U, temp_r3_3 + 0x40, 0x19FFU);
    M2C_FIELD(temp_r3_3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 0xC8) | 0x2000);
block_31:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
    goto block_33;
block_32:
    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = -1;
block_33:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
    M2C_FIELD(temp_r3_3, s8 *, 0xCC) = 0x11;
block_34:
    temp_ret_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x100);
    temp_r3_4 = temp_ret_4;
    if (temp_r3_4 == 0) {
        goto block_45;
    }
    fn_8002010C(temp_r3_4, 4U, (*( f32 *)(void *)&(temp_ret_4)), ((s32)0));
    M2C_FIELD(temp_r3_4, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x50) < 0) {
        goto block_37;
    }
    M2C_FIELD(temp_r3_4, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x50);
    goto block_38;
block_37:
    M2C_FIELD(temp_r3_4, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_4, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 6) & 0xFFFE);
block_38:
    M2C_FIELD(temp_r3_4, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x58);
    M2C_FIELD(temp_r3_4, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x5C);
    M2C_FIELD(temp_r3_4, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x60);
    M2C_FIELD(temp_r3_4, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0x90) = 0;
    ((Bits80 *) ((u8 *) temp_r3_4 + 0xB0))->hi = 1;
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x54) < 0) {
        goto block_43;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x54) != 0x20D) {
        goto block_41;
    }
    M2C_FIELD(temp_r3_4, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x54), temp_r3_4, 0U, temp_r3_4 + 0x40, 0x1002U);
    goto block_42;
block_41:
    M2C_FIELD(temp_r3_4, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x54), temp_r3_4, 0U, temp_r3_4 + 0x40, 0x19FFU);
    M2C_FIELD(temp_r3_4, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 0xC8) | 0x2000);
block_42:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
    goto block_44;
block_43:
    M2C_FIELD(temp_r3_4, s16 *, 0xDC) = -1;
block_44:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
    M2C_FIELD(temp_r3_4, s8 *, 0xCC) = 0x11;
block_45:
    if (temp_r3_4 == 0) {
        goto block_47;
    }
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = (int *) (&fn_18_49B4);
block_47:
    var_r28 = 0;
loop_48:
    var_r30 = 0;
    if ((s32) (var_r28 + 0xD) >= 0x13) {
        goto block_61;
    }
    temp_ret_5 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x110);
    temp_r3_5 = temp_ret_5;
    var_r30 = temp_r3_5;
    if (var_r30 == 0) {
        goto block_61;
    }
    fn_8002010C(temp_r3_5, 4U, (*( f32 *)(void *)&(temp_ret_5)), ((s32)0));
    temp_r0 = var_r28 + 0xD;
    M2C_FIELD(var_r30, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(var_r30, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if (temp_r0 >= 0x13) {
        goto block_61;
    }
    temp_r4 = (u8 *)&lbl_18_data_14 + (temp_r0 * 0x14);
    temp_r0_2 = M2C_FIELD(temp_r4, s32 *, 0);
    if ((temp_r0_2 < 0) != 0) {
        goto block_53;
    }
    M2C_FIELD(var_r30, s32 *, 0xA8) = temp_r0_2;
    goto block_54;
block_53:
    M2C_FIELD(var_r30, s32 *, 0xA8) = 0;
    M2C_FIELD(var_r30, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(var_r30, u16 *, 6) = (u16) (M2C_FIELD(var_r30, u16 *, 6) & 0xFFFE);
block_54:
    M2C_FIELD(var_r30, f32 *, 0x80) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
    M2C_FIELD(var_r30, f32 *, 0x84) = (f32) M2C_FIELD(temp_r4, f32 *, 0xC);
    M2C_FIELD(var_r30, f32 *, 0x88) = (f32) M2C_FIELD(temp_r4, f32 *, 0x10);
    M2C_FIELD(var_r30, s32 *, 0x98) = 0;
    M2C_FIELD(var_r30, s32 *, 0x94) = 0;
    M2C_FIELD(var_r30, s32 *, 0x90) = 0;
    ((Bits80 *) ((u8 *) var_r30 + 0xB0))->hi = 1;
    temp_r3_6 = M2C_FIELD(temp_r4, s32 *, 4);
    if (temp_r3_6 < 0) {
        goto block_59;
    }
    if (temp_r3_6 != 0x20D) {
        goto block_57;
    }
    M2C_FIELD(var_r30, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_6, var_r30, 0U, var_r30 + 0x40, 0x1002U);
    goto block_58;
block_57:
    M2C_FIELD(var_r30, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_6, var_r30, 0U, var_r30 + 0x40, 0x19FFU);
    M2C_FIELD(var_r30, u16 *, 0xC8) = (u16) (M2C_FIELD(var_r30, u16 *, 0xC8) | 0x2000);
block_58:
    M2C_FIELD(var_r30, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
    goto block_60;
block_59:
    M2C_FIELD(var_r30, s16 *, 0xDC) = -1;
block_60:
    M2C_FIELD(var_r30, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
    M2C_FIELD(var_r30, s8 *, 0xCC) = 0x11;
block_61:
    if (var_r30 == 0) {
        goto block_63;
    }
    M2C_FIELD(var_r30, s32 *, 0x90) = 0xE38;
    M2C_FIELD(var_r30, s32 *, 0x100) = (s32) M2C_FIELD(M2C_FIELD(var_r30, void **, 0x10), s32 *, 0x10);
    M2C_FIELD(var_r30, s8 *, 0x104) = var_r28;
    M2C_FIELD(var_r30, M2C_UNK **, 0x20) = (int *) (&fn_18_51D0);
block_63:
    var_r28 += 1;
    if (var_r28 < 6) {
        goto loop_48;
    }
    var_r29 = 0;
loop_65:
    temp_ret_6 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x120);
    temp_r3_7 = temp_ret_6;
    if (temp_r3_7 == 0) {
        goto block_76;
    }
    fn_8002010C(temp_r3_7, 4U, (*( f32 *)(void *)&(temp_ret_6)), ((s32)0));
    M2C_FIELD(temp_r3_7, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0) < 0) {
        goto block_68;
    }
    M2C_FIELD(temp_r3_7, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0);
    goto block_69;
block_68:
    M2C_FIELD(temp_r3_7, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_7, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_7, u16 *, 6) & 0xFFFE);
block_69:
    M2C_FIELD(temp_r3_7, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 8);
    M2C_FIELD(temp_r3_7, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0xC);
    M2C_FIELD(temp_r3_7, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x10);
    M2C_FIELD(temp_r3_7, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_7, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_7, s32 *, 0x90) = 0;
    ((Bits80 *) ((u8 *) temp_r3_7 + 0xB0))->hi = 1;
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) < 0) {
        goto block_74;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) != 0x20D) {
        goto block_72;
    }
    M2C_FIELD(temp_r3_7, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3_7, 0U, temp_r3_7 + 0x40, 0x1002U);
    goto block_73;
block_72:
    M2C_FIELD(temp_r3_7, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3_7, 0U, temp_r3_7 + 0x40, 0x19FFU);
    M2C_FIELD(temp_r3_7, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_7, u16 *, 0xC8) | 0x2000);
block_73:
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
    goto block_75;
block_74:
    M2C_FIELD(temp_r3_7, s16 *, 0xDC) = -1;
block_75:
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
    M2C_FIELD(temp_r3_7, s8 *, 0xCC) = 0x11;
block_76:
    if (temp_r3_7 == 0) {
        goto block_80;
    }
    if (var_r29 != 0) {
        goto block_79;
    }
    fn_18_49F0(temp_r3_7, 9, (var_r29 & 0xFF), 0, 0, lbl_18_rodata_74);
    goto block_80;
block_79:
    temp_f3 = lbl_18_rodata_90 * (lbl_18_rodata_140 * (f32) (var_r29 - 1));
    M2C_FIELD(temp_r3_7, s32 *, 0x94) = (s32) (temp_f3 / lbl_18_rodata_118);
    fn_18_49F0(temp_r3_7, 0xA, (var_r29 & 0xFF), 0, 0x2000, lbl_18_rodata_144 * (f32) var_r29, temp_f3);
block_80:
    var_r29 += 1;
    if (var_r29 < 8) {
        goto loop_65;
    }
block_81:
    return;
}
