#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227C90;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80387A88;
extern const f32 lbl_80387A8C;
extern const f32 lbl_80387A90;
extern const f32 lbl_80387A94;
extern const f32 lbl_80387A98;
extern const f32 lbl_80387A9C;

    extern M2C_UNK fn_80058660;
    extern M2C_UNK fn_8005872C;
    extern M2C_UNK fn_80058A14;
    extern M2C_UNK fn_80058F50;
    extern M2C_UNK fn_80058C80;
    extern M2C_UNK fn_80058534;
    extern M2C_UNK fn_80058CC4;
void fn_80057E9C(void) {
    u8 *var_r6;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    f32 temp_f1;
    u8 *var_r6_2;
    u8 *var_r6_3;
    u8 *var_r7;
    u8 *var_r7_2;
    u8 *var_r7_3;
    u32 b0;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) != 5) {
        goto block_33;
    }
    if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x178) == 0U) {
        goto block_33;
    }
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), -1, 0x50);
    if (temp_r3 == 0) {
        goto block_33;
    }
    M2C_FIELD(temp_r3, s32 *, 0x38) = 1;
    M2C_FIELD(temp_r3, s32 *, 0x3C) = 0;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) {
        goto block_5;
    }
    M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) lbl_80387A88;
    M2C_FIELD(temp_r3, f32 *, 0x4C) = (f32) lbl_80387A8C;
    goto block_6;
block_5:
    M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) lbl_80387A90;
    M2C_FIELD(temp_r3, f32 *, 0x4C) = (f32) lbl_80387A94;
block_6:
    M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *)) (fn_80058CC4);
    M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_80058C80);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0xF0);
    if (temp_r3_2 == 0) {
        goto block_8;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0x38) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x84) = (s32) (M2C_FIELD(&lbl_80227C90, s32 *, 0) | 0x10000000);
    M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 4);
    M2C_FIELD(temp_r3_2, f32 *, 0x44) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 8);
    M2C_FIELD(temp_r3_2, f32 *, 0x48) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0xC);
    M2C_FIELD(temp_r3_2, f32 *, 0x50) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x10);
    M2C_FIELD(temp_r3_2, f32 *, 0x54) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x14);
    M2C_FIELD(temp_r3_2, f32 *, 0x58) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x18);
    M2C_FIELD(temp_r3_2, f32 *, 0x5C) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x1C);
    M2C_FIELD(temp_r3_2, f32 *, 0x60) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, f32 *, 0x64) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, s32 *, 0x68) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x6C) = 4;
    M2C_FIELD(temp_r3_2, f32 *, 0x70) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, f32 *, 0x74) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, f32 *, 0x78) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, f32 *, 0x7C) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, s32 *, 0x80) = 0x01020004;
    M2C_FIELD(temp_r3_2, s32 *, 0xD4) = (s32) (M2C_FIELD(&lbl_80227C90, s32 *, 0x20) | 0x10000000);
    M2C_FIELD(temp_r3_2, f32 *, 0x90) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x24);
    M2C_FIELD(temp_r3_2, f32 *, 0x94) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x28);
    M2C_FIELD(temp_r3_2, f32 *, 0x98) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x2C);
    M2C_FIELD(temp_r3_2, f32 *, 0xA0) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x30);
    M2C_FIELD(temp_r3_2, f32 *, 0xA4) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x34);
    M2C_FIELD(temp_r3_2, f32 *, 0xA8) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x38);
    M2C_FIELD(temp_r3_2, f32 *, 0xAC) = (f32) M2C_FIELD(&lbl_80227C90, f32 *, 0x3C);
    M2C_FIELD(temp_r3_2, f32 *, 0xB0) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, f32 *, 0xB4) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, s32 *, 0xB8) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0xBC) = 4;
    M2C_FIELD(temp_r3_2, f32 *, 0xC0) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, f32 *, 0xC4) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, f32 *, 0xC8) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, f32 *, 0xCC) = (f32) lbl_80387A98;
    M2C_FIELD(temp_r3_2, s32 *, 0xD0) = 0x01020004;
    M2C_FIELD(temp_r3_2, u32 (**)(s32), 0x2C) = (unsigned int (*)(int)) (fn_80058F50);
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
block_8:
    if (temp_r3_2 == 0) {
        goto block_10;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0xE0) = 0;
    M2C_FIELD(temp_r3_2, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_80058A14);
    goto block_11;
block_10:
    fn_8003CE84((u32) &lbl_802B2900, temp_r3_2);
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3_2);
    return;
block_11:
    temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x220);
    if (temp_r3_3 == 0) {
        goto block_15;
    }
    M2C_FIELD(temp_r3_3, s32 *, 0x38) = 6;
    var_r7 = (u8 *)&lbl_80227C90 + 0x40;
    var_r6 = (unsigned char *) (temp_r3_3 + 0x40);
    var_ctr = 3;
loop_13:
    M2C_FIELD(var_r6, s32 *, 0x44) = (s32) (M2C_FIELD(var_r7, s32 *, 0) | 0x10000000);
    M2C_FIELD(var_r6, f32 *, 0) = (f32) M2C_FIELD(var_r7, f32 *, 4);
    M2C_FIELD(var_r6, f32 *, 4) = (f32) M2C_FIELD(var_r7, f32 *, 8);
    M2C_FIELD(var_r6, f32 *, 8) = (f32) M2C_FIELD(var_r7, f32 *, 0xC);
    M2C_FIELD(var_r6, f32 *, 0x10) = (f32) M2C_FIELD(var_r7, f32 *, 0x10);
    M2C_FIELD(var_r6, f32 *, 0x14) = (f32) M2C_FIELD(var_r7, f32 *, 0x14);
    M2C_FIELD(var_r6, f32 *, 0x18) = (f32) M2C_FIELD(var_r7, f32 *, 0x18);
    M2C_FIELD(var_r6, f32 *, 0x1C) = (f32) M2C_FIELD(var_r7, f32 *, 0x1C);
    M2C_FIELD(var_r6, f32 *, 0x20) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, f32 *, 0x24) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, s32 *, 0x28) = 0;
    M2C_FIELD(var_r6, s32 *, 0x2C) = 4;
    M2C_FIELD(var_r6, f32 *, 0x30) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, f32 *, 0x34) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, f32 *, 0x38) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, f32 *, 0x3C) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, s32 *, 0x40) = 0x01020004;
    M2C_FIELD(var_r6, s32 *, 0x94) = (s32) (M2C_FIELD(var_r7, s32 *, 0x20) | 0x10000000);
    M2C_FIELD(var_r6, f32 *, 0x50) = (f32) M2C_FIELD(var_r7, f32 *, 0x24);
    M2C_FIELD(var_r6, f32 *, 0x54) = (f32) M2C_FIELD(var_r7, f32 *, 0x28);
    M2C_FIELD(var_r6, f32 *, 0x58) = (f32) M2C_FIELD(var_r7, f32 *, 0x2C);
    M2C_FIELD(var_r6, f32 *, 0x60) = (f32) M2C_FIELD(var_r7, f32 *, 0x30);
    M2C_FIELD(var_r6, f32 *, 0x64) = (f32) M2C_FIELD(var_r7, f32 *, 0x34);
    M2C_FIELD(var_r6, f32 *, 0x68) = (f32) M2C_FIELD(var_r7, f32 *, 0x38);
    temp_f1 = M2C_FIELD(var_r7, f32 *, 0x3C);
    var_r7 += 0x40;
    M2C_FIELD(var_r6, f32 *, 0x6C) = temp_f1;
    M2C_FIELD(var_r6, f32 *, 0x70) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, f32 *, 0x74) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, s32 *, 0x78) = 0;
    M2C_FIELD(var_r6, s32 *, 0x7C) = 4;
    M2C_FIELD(var_r6, f32 *, 0x80) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, f32 *, 0x84) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, f32 *, 0x88) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, f32 *, 0x8C) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6, s32 *, 0x90) = 0x01020004;
    var_r6 += 0xA0;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_13;
    }
    M2C_FIELD(temp_r3_3, u32 (**)(s32), 0x2C) = (unsigned int (*)(int)) (fn_80058F50);
    M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) | 1);
block_15:
    if (temp_r3_3 == 0) {
        goto block_17;
    }
    M2C_FIELD(temp_r3_3, u32 (**)(f32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(float, float, float, float, float)) (fn_8005872C);
    goto block_18;
block_17:
    fn_8003CE84((u32) &lbl_802B2900, temp_r3_3);
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3_3);
    return;
block_18:
    temp_r3_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x1D0);
    if (temp_r3_4 == 0) {
        goto block_22;
    }
    M2C_FIELD(temp_r3_4, s32 *, 0x38) = 5;
    var_r7_2 = (u8 *)&lbl_80227C90 + 0x100;
    var_r6_2 = (unsigned char *) (temp_r3_4 + 0x40);
    var_ctr_2 = 5;
loop_20:
    M2C_FIELD(var_r6_2, s32 *, 0x44) = (s32) (M2C_FIELD(var_r7_2, s32 *, 0) | 0x10000000);
    M2C_FIELD(var_r6_2, f32 *, 0) = (f32) M2C_FIELD(var_r7_2, f32 *, 4);
    M2C_FIELD(var_r6_2, f32 *, 4) = (f32) M2C_FIELD(var_r7_2, f32 *, 8);
    M2C_FIELD(var_r6_2, f32 *, 8) = (f32) M2C_FIELD(var_r7_2, f32 *, 0xC);
    M2C_FIELD(var_r6_2, f32 *, 0x10) = (f32) M2C_FIELD(var_r7_2, f32 *, 0x10);
    M2C_FIELD(var_r6_2, f32 *, 0x14) = (f32) M2C_FIELD(var_r7_2, f32 *, 0x14);
    M2C_FIELD(var_r6_2, f32 *, 0x18) = (f32) M2C_FIELD(var_r7_2, f32 *, 0x18);
    temp_f1_2 = M2C_FIELD(var_r7_2, f32 *, 0x1C);
    var_r7_2 += 0x20;
    M2C_FIELD(var_r6_2, f32 *, 0x1C) = temp_f1_2;
    M2C_FIELD(var_r6_2, f32 *, 0x20) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_2, f32 *, 0x24) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_2, s32 *, 0x28) = 0;
    M2C_FIELD(var_r6_2, s32 *, 0x2C) = 4;
    M2C_FIELD(var_r6_2, f32 *, 0x30) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_2, f32 *, 0x34) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_2, f32 *, 0x38) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_2, f32 *, 0x3C) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_2, s32 *, 0x40) = 0x01020004;
    var_r6_2 += 0x50;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_20;
    }
    M2C_FIELD(temp_r3_4, u32 (**)(s32), 0x2C) = (unsigned int (*)(int)) (fn_80058F50);
    M2C_FIELD(temp_r3_4, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_4, u16 *, 6) | 1);
block_22:
    if (temp_r3_4 == 0) {
        goto block_24;
    }
    M2C_FIELD(temp_r3_4, void (**)(void *), 0x20) = (void (*)(void *)) (fn_80058660);
    goto block_25;
block_24:
    fn_8003CE84((u32) &lbl_802B2900, temp_r3_4);
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3_4);
    return;
block_25:
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_5 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x190);
    if (temp_r3_5 == 0) {
        goto block_29;
    }
    M2C_FIELD(temp_r3_5, s32 *, 0x38) = 4;
    var_r7_3 = (u8 *)&lbl_80227C90 + 0x1A0;
    var_r6_3 = (unsigned char *) (temp_r3_5 + 0x40);
    var_ctr_3 = 2;
loop_27:
    M2C_FIELD(var_r6_3, s32 *, 0x44) = (s32) (M2C_FIELD(var_r7_3, s32 *, 0) | 0x10000000);
    M2C_FIELD(var_r6_3, f32 *, 0) = (f32) M2C_FIELD(var_r7_3, f32 *, 4);
    M2C_FIELD(var_r6_3, f32 *, 4) = (f32) M2C_FIELD(var_r7_3, f32 *, 8);
    M2C_FIELD(var_r6_3, f32 *, 8) = (f32) M2C_FIELD(var_r7_3, f32 *, 0xC);
    M2C_FIELD(var_r6_3, f32 *, 0x10) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x10);
    M2C_FIELD(var_r6_3, f32 *, 0x14) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x14);
    M2C_FIELD(var_r6_3, f32 *, 0x18) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x18);
    M2C_FIELD(var_r6_3, f32 *, 0x1C) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x1C);
    M2C_FIELD(var_r6_3, f32 *, 0x20) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, f32 *, 0x24) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, s32 *, 0x28) = 0;
    M2C_FIELD(var_r6_3, s32 *, 0x2C) = 4;
    M2C_FIELD(var_r6_3, f32 *, 0x30) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, f32 *, 0x34) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, f32 *, 0x38) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, f32 *, 0x3C) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, s32 *, 0x40) = 0x01020004;
    M2C_FIELD(var_r6_3, s32 *, 0x94) = (s32) (M2C_FIELD(var_r7_3, s32 *, 0x20) | 0x10000000);
    M2C_FIELD(var_r6_3, f32 *, 0x50) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x24);
    M2C_FIELD(var_r6_3, f32 *, 0x54) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x28);
    M2C_FIELD(var_r6_3, f32 *, 0x58) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x2C);
    M2C_FIELD(var_r6_3, f32 *, 0x60) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x30);
    M2C_FIELD(var_r6_3, f32 *, 0x64) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x34);
    M2C_FIELD(var_r6_3, f32 *, 0x68) = (f32) M2C_FIELD(var_r7_3, f32 *, 0x38);
    temp_f1_3 = M2C_FIELD(var_r7_3, f32 *, 0x3C);
    var_r7_3 += 0x40;
    M2C_FIELD(var_r6_3, f32 *, 0x6C) = temp_f1_3;
    M2C_FIELD(var_r6_3, f32 *, 0x70) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, f32 *, 0x74) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, s32 *, 0x78) = 0;
    M2C_FIELD(var_r6_3, s32 *, 0x7C) = 4;
    M2C_FIELD(var_r6_3, f32 *, 0x80) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, f32 *, 0x84) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, f32 *, 0x88) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, f32 *, 0x8C) = (f32) lbl_80387A98;
    M2C_FIELD(var_r6_3, s32 *, 0x90) = 0x01020004;
    var_r6_3 += 0xA0;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_27;
    }
    M2C_FIELD(temp_r3_5, u32 (**)(s32), 0x2C) = (unsigned int (*)(int)) (fn_80058F50);
    M2C_FIELD(temp_r3_5, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_5, u16 *, 6) | 1);
block_29:
    if (temp_r3_5 == 0) {
        goto block_31;
    }
    M2C_FIELD(temp_r3_5, void (**)(void *), 0x20) = (void (*)(void *)) (fn_80058534);
    goto block_32;
block_31:
    fn_8003CE84((u32) &lbl_802B2900, temp_r3_5);
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3_5);
    return;
block_32:
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) = (u16) (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) | 1);
    fn_80177900(3U);
    fn_80091E9C(0xF3U, 0U, 0U, 0U, lbl_80387A98, lbl_80387A9C);
block_33:
    return;
}
