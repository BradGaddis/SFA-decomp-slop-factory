#include "types.h"

typedef struct { u8 top:1; u8 :7; } TopBit;
#define TOPBIT(p,off) (*(TopBit *)((u8 *)(p) + (off)))

extern void fn_18_3230();                            /* extern */
extern M2C_UNK fn_18_32E4();                            /* extern */
extern M2C_UNK fn_18_49F0(); /* extern */
extern void fn_18_327C();
extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
__declspec(section ".data") extern M2C_UNK lbl_18_data_14;
__declspec(section ".data") extern f32 lbl_18_rodata_114;
__declspec(section ".data") extern f32 lbl_18_rodata_118;
__declspec(section ".data") extern const f32 lbl_18_rodata_11C;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_90;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
void fn_18_2D0C(s32 arg0) {
    f32 temp_f3;
    s32 var_r28;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;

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
    TOPBIT(temp_r3, 0xB0).top = 1;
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
        goto block_38;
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
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_18_327C);
    M2C_FIELD(temp_r3, void (**)(void *), 0x24) = fn_18_3230;
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x100);
    temp_r3_2 = temp_ret_2;
    if (temp_r3_2 == 0) {
        goto block_23;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x78) < 0) {
        goto block_15;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x78);
    goto block_16;
block_15:
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
block_16:
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x80);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x84);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x88);
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
    TOPBIT(temp_r3_2, 0xB0).top = 1;
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x7C) < 0) {
        goto block_21;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x7C) != 0x20D) {
        goto block_19;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x7C), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1002U);
    goto block_20;
block_19:
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 0x7C), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x19FFU);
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
    fn_18_32E4(temp_r3);
    var_r28 = 0;
loop_24:
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x120);
    temp_r3_3 = temp_ret_3;
    if (temp_r3_3 == 0) {
        goto block_35;
    }
    fn_8002010C(temp_r3_3, 4U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
    M2C_FIELD(temp_r3_3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0) < 0) {
        goto block_27;
    }
    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_18_data_14, s32 *, 0);
    goto block_28;
block_27:
    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
block_28:
    M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 8);
    M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0xC);
    M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_18_data_14, f32 *, 0x10);
    M2C_FIELD(temp_r3_3, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x90) = 0;
    TOPBIT(temp_r3_3, 0xB0).top = 1;
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) < 0) {
        goto block_33;
    }
    if ((s32) M2C_FIELD(&lbl_18_data_14, s32 *, 4) != 0x20D) {
        goto block_31;
    }
    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3_3, 0U, temp_r3_3 + 0x40, 0x1002U);
    goto block_32;
block_31:
    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_18_data_14, s32 *, 4), temp_r3_3, 0U, temp_r3_3 + 0x40, 0x19FFU);
    M2C_FIELD(temp_r3_3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 0xC8) | 0x2000);
block_32:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
    goto block_34;
block_33:
    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = -1;
block_34:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
    M2C_FIELD(temp_r3_3, s8 *, 0xCC) = 0x11;
block_35:
    if (temp_r3_3 == 0) {
        goto block_37;
    }
    temp_f3 = lbl_18_rodata_90 * (lbl_18_rodata_114 * (f32) var_r28);
    M2C_FIELD(temp_r3_3, s32 *, 0x94) = (s32) (temp_f3 / lbl_18_rodata_118);
    fn_18_49F0(temp_r3_3, 0xC, (u8) (var_r28 + 0xE), 2, 0, &lbl_18_rodata_90, lbl_18_rodata_11C * (f32) var_r28, temp_f3);
block_37:
    var_r28 += 1;
    if (var_r28 < 4) {
        goto loop_24;
    }
block_38:
    return;
}
