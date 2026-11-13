#include "types.h"

extern u16 fn_11_38B9C();                            /* extern */
extern f32 fn_11_38D38();            /* extern */
extern M2C_UNK fn_11_3A658();                           /* extern */
extern M2C_UNK fn_11_3C948();         /* extern */
extern M2C_UNK fn_11_3C9B4();              /* extern */
extern s32 fn_11_3D880(); /* extern */
extern s16 fn_11_3D8E0();                            /* extern */
extern void fn_11_2D48();
extern void fn_11_4028();
__declspec(section ".data") extern const f32 lbl_11_rodata_4E8;
__declspec(section ".data") extern const f32 lbl_11_rodata_4EC;
__declspec(section ".data") extern const f32 lbl_11_rodata_4F4;
__declspec(section ".data") extern const f32 lbl_11_rodata_518;
__declspec(section ".data") extern const f32 lbl_11_rodata_51C;
__declspec(section ".data") extern const f32 lbl_11_rodata_520;
__declspec(section ".data") extern const f32 lbl_11_rodata_524;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;

u32 fn_11_3B04(s32 arg0, void * __restrict arg1, void * __restrict arg2) {
    void *self = arg1;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r9;
    s32 temp_cr0_eq;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r6;

    __typeof__(fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 5)) __m2c_bw1;
    __typeof__(fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 3)) __m2c_bw2;
    __typeof__(fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 8)) __m2c_bw3;
    __typeof__(fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xA)) __m2c_bw4;
    __typeof__(fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xC)) __m2c_bw5;
    if (self != NULL) {
        goto block_2;
    }
    return 0U;
block_2:
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x240);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_38;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, void **, 0x108) = self;
    temp_r0 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x108), s16 *, 8);
    if (temp_r0 == 0x59) {
        goto block_14;
    }
    if ((temp_r0 >= 0x59) != 0) {
        goto block_11;
    }
    if (temp_r0 == 0xE) {
        goto block_15;
    }
    if ((temp_r0 >= 0xE) != 0) {
        goto block_9;
    }
    if ((temp_r0 >= 0xD) != 0) {
        goto block_14;
    }
    goto block_17;
block_9:
    if ((0x10 <= temp_r0) != 0) {
        goto block_17;
    }
    goto block_16;
block_11:
    if (temp_r0 == 0x5B) {
        goto block_16;
    }
    if (temp_r0 >= 0x5B) {
        goto block_17;
    }
    goto block_15;
block_14:
    M2C_FIELD(temp_r3, s16 *, 0x21C) = 3;
    goto block_18;
block_15:
    M2C_FIELD(temp_r3, s16 *, 0x21C) = 4;
    goto block_18;
block_16:
    M2C_FIELD(temp_r3, s16 *, 0x21C) = 5;
    goto block_18;
block_17:
    M2C_FIELD(temp_r3, s16 *, 0x21C) = -1;
block_18:
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
    fn_8001F4C0((void *) temp_r3, (s32) fn_11_38B9C(M2C_FIELD(temp_r3, void **, 0x108)));
    M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xF);
    M2C_FIELD(temp_r3, u8 *, 0x215) = (u8) M2C_FIELD(arg2, u8 *, 0);
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0x215) == 0) {
        goto block_32;
    }
    temp_r0_2 = M2C_FIELD(temp_r3, s16 *, 0x21C);
    if (temp_r0_2 == 4) {
        goto block_24;
    }
    if (temp_r0_2 >= 4) {
        goto block_22;
    }
    goto block_26;
block_22:
    if (temp_r0_2 >= 6) {
        goto block_26;
    }
    goto block_25;
block_24:
    var_r6 = 6;
    goto block_27;
block_25:
    var_r6 = 7;
    goto block_27;
block_26:
    var_r6 = 5;
block_27:
    /* add `extern f32 fn_800554C8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_800554C8(temp_r3, 1U, 1U, var_r6);
    temp_cr0_eq = temp_r3_2 == 0;
    if (temp_cr0_eq) {
        goto block_31;
    }
    M2C_FIELD(temp_r3, u32 *, 0x220) = temp_r3_2;
    if (temp_cr0_eq != 0) {
        goto block_30;
    }
    M2C_FIELD(temp_r3, s32 *, 0x224) = (s32) M2C_FIELD(temp_r3_2, s32 *, 0);
block_30:
    M2C_FIELD(temp_r3_2, f32 *, 0x19C) = (f32) M2C_FIELD(temp_r3, f32 *, 0xF0);
block_31:
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_11_4028);
block_32:
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_2D48);
    M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_11_rodata_518;
    M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_11_rodata_51C;
    fn_11_3C9B4(M2C_FIELD(temp_r3, void **, 0x108), temp_r3 + 0x80, lbl_11_rodata_518);
    M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
    M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
    M2C_FIELD(temp_r3, s32 *, 0x100) = 0;
    fn_80020BC4(temp_r3 + 0x120);
    M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) lbl_11_rodata_520;
    M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 6, &lbl_11_rodata_520) / lbl_11_rodata_524);
    M2C_FIELD(temp_r3, f32 *, 0x138) = (f32) (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 7) / lbl_11_rodata_524);
    M2C_FIELD(temp_r3, f32 *, 0x194) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 4);
    __m2c_bw1 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 5));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw1));
    M2C_FIELD(temp_r3, f32 *, 0x198) = (f32) ((s32)0);
    __m2c_bw2 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 3));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw2));
    M2C_FIELD(temp_r3, f32 *, 0x1C4) = (f32) ((s32)0);
    M2C_FIELD(temp_r3, f32 *, 0x1A0) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 1);
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0x215) == 0) {
        goto block_36;
    }
    __m2c_bw3 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 8));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw3));
    M2C_FIELD(temp_r3, f32 *, 0x1A4) = (f32) ((s32)0);
    M2C_FIELD(temp_r3, f32 *, 0x1AC) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 9);
    __m2c_bw4 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xA));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw4));
    M2C_FIELD(temp_r3, f32 *, 0x1A8) = (f32) ((s32)0);
    M2C_FIELD(temp_r3, f32 *, 0x1B4) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xB);
    __m2c_bw5 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xC));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw5));
    M2C_FIELD(temp_r3, f32 *, 0x1B0) = (f32) ((s32)0);
    M2C_FIELD(temp_r3, f32 *, 0x1B8) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xD);
    goto block_37;
block_36:
    M2C_FIELD(temp_r3, f32 *, 0x1D0) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 2);
block_37:
    M2C_FIELD(temp_r3, s16 *, 0xF6) = (s16) M2C_FIELD(arg2, s16 *, 2);
    M2C_FIELD(temp_r3, s16 *, 0xF8) = (s16) M2C_FIELD(arg2, s16 *, 4);
    temp_r9 = M2C_FIELD(arg2, s16 *, 8);
    M2C_FIELD(temp_r3, s16 *, 0xFA) = (s16) M2C_FIELD(arg2, s16 *, 6);
    M2C_FIELD(temp_r3, s16 *, 0xFC) = temp_r9;
    M2C_FIELD(temp_r3, s32 *, 0x14C) = 0x3000;
    M2C_FIELD(temp_r3, s32 *, 0x158) = 0x2000;
    M2C_FIELD(temp_r3, s32 *, 0x15C) = -0x2000;
    M2C_FIELD(temp_r3, f32 *, 0x1C8) = (f32) lbl_11_rodata_4E8;
    M2C_FIELD(temp_r3, f32 *, 0x1CC) = (f32) lbl_11_rodata_4EC;
    M2C_FIELD(temp_r3, f32 *, 0x1EC) = (f32) lbl_11_rodata_4F4;
    M2C_FIELD(temp_r3, s16 *, 0x23C) = -1;
    M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) M2C_FIELD(temp_r3, f32 *, 0x134);
    M2C_FIELD(temp_r3, f32 *, 0x188) = (f32) M2C_FIELD(temp_r3, f32 *, 0x138);
    M2C_FIELD(temp_r3, s32 *, 0x18C) = (s32) M2C_FIELD(temp_r3, s16 *, 0x160);
    M2C_FIELD(temp_r3, s32 *, 0xA8) = fn_11_3D880(M2C_FIELD(temp_r3, void **, 0x108), 0, &lbl_11_rodata_4EC, -0x2000, 0x2000, 0x3000, temp_r9, lbl_11_rodata_4EC, lbl_11_rodata_4E8);
    fn_8001F4C0((void *) temp_r3, (s32) fn_11_38B9C(M2C_FIELD(temp_r3, void **, 0x108)));
    M2C_FIELD(temp_r3, s16 *, 0xF4) = fn_11_3D8E0(M2C_FIELD(temp_r3, void **, 0x108));
    fn_11_3C948(M2C_FIELD(temp_r3, void **, 0x108), temp_r3 + 0x200, temp_r3 + 0x20C, temp_r3 + 0x210);
    fn_800572A4(temp_r3);
    fn_11_3A658(temp_r3);
block_38:
    return temp_r3;
}
