#include "types.h"

extern M2C_UNK memcpy();               /* extern */
extern void fn_80120128();
__declspec(section ".data") extern M2C_UNK lbl_8021D1E0;
__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_8025F7C0;
__declspec(section ".data") extern M2C_UNK lbl_8025F7E4;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A6D8;

    extern M2C_UNK fn_80121664;
    extern M2C_UNK fn_801216F8;
    extern M2C_UNK fn_8011FA4C;
u32 fn_8011F7A0(u32 arg0) {
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 var_r29;
    u8 *var_r29_2;
    u8 *var_r3;
    u8 *var_r27;
    u32 var_r28_3;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r0_2;
    s32 var_r27_3;
    f32 temp_f28;
    u32 temp_r0;
    u32 temp_ret;
    u32 var_r27_2;
    u32 var_r28;
    u32 var_r28_2;
    f32 temp_f29;
    void *temp_r3;

    var_r27 = (u8 *)(&lbl_8025F7C0);
    var_r28 = 0U;
loop_1:
    sp10 = 0;
    sp12 = 0;
    sp14 = 0;
    fn_801201FC(arg0, (u32) var_r27, (u32) &sp10, 0U);
    var_r28 += 1;
    var_r27 += 0xC;
    if (var_r28 < 3U) {
        goto loop_1;
    }
    var_r3 = (u8 *)(&lbl_802A2B60);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        goto block_12;
    }
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x170);
    var_r3 = (u8 *)((int *) (temp_ret));
    if (!var_r3) {
        goto block_12;
    }
    fn_8002010C((u32) var_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(var_r3, u32 (**)(u32, u32), 0x20) = (unsigned int (*)(unsigned int, unsigned int)) (fn_8011FA4C);
    M2C_FIELD(var_r3, M2C_UNK **, 0x2C) = (int *) (&fn_80120128);
    M2C_FIELD(var_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_801216F8);
    M2C_FIELD(var_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80121664);
    M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
    M2C_FIELD(var_r3, s8 *, 0xC4) = 0x14;
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r27_2 = fn_8015FFD4(0xF00);
    if (var_r27_2 != 0) {
        goto block_6;
    }
    var_r27_2 = 0;
    goto block_8;
block_6:
    temp_f29 = M2C_FIELD(&lbl_80223460, f32 *, 0);
    temp_f28 = lbl_8038A6D8;
    temp_f30 = M2C_FIELD(&lbl_80223460, f32 *, 4);
    var_r28_2 = var_r27_2;
    temp_f31 = M2C_FIELD(&lbl_80223460, f32 *, 8);
    var_r29 = 0;
loop_7:
    memcpy((void *) var_r28_2, (u32) var_r3, 0x38);
    M2C_FIELD(var_r28_2, s32 *, 0x34) = -1;
    M2C_FIELD(var_r28_2, f32 *, 0x80) = temp_f28;
    M2C_FIELD(var_r28_2, f32 *, 0x84) = temp_f28;
    M2C_FIELD(var_r28_2, f32 *, 0x88) = temp_f28;
    M2C_FIELD(var_r28_2, s32 *, 0x90) = 0;
    M2C_FIELD(var_r28_2, s32 *, 0x94) = 0;
    M2C_FIELD(var_r28_2, s32 *, 0x98) = 0;
    memcpy(var_r28_2 + 0x40, (u32) &lbl_8021D1E0, 0x40);
    M2C_FIELD(var_r28_2, f32 *, 0x9C) = temp_f29;
    var_r29 += 1;
    M2C_FIELD(var_r28_2, f32 *, 0xA0) = temp_f30;
    M2C_FIELD(var_r28_2, f32 *, 0xA4) = temp_f31;
    M2C_FIELD(var_r28_2, s32 *, 0xA8) = 0;
    M2C_FIELD(var_r28_2, s8 *, 0xAC) = 0;
    M2C_FIELD(var_r28_2, s16 *, 0xB0) = 0;
    var_r28_2 += 0xC0;
    if (0x14 > var_r29) {
        goto loop_7;
    }
block_8:
    M2C_FIELD(var_r3, u32 *, 0xC0) = var_r27_2;
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0xC0);
    if (temp_r0 != 0) {
        goto block_10;
    }
    return fn_8003CFD0((u32) &lbl_802B2900, (u32) var_r3);
block_10:
    var_r28_3 = temp_r0;
    var_r27_3 = 0;
    var_r29_2 = (u8 *)(&lbl_8025F7E4);
loop_11:
    temp_r3 = (void *) (var_r28_3 + 0x80);
    M2C_FIELD(var_r28_3, f32 *, 0x80) = (f32) M2C_FIELD(var_r29_2, f32 *, 8);
    M2C_FIELD(var_r28_3, f32 *, 0x84) = (f32) M2C_FIELD(var_r29_2, f32 *, 0xC);
    M2C_FIELD(var_r28_3, f32 *, 0x88) = (f32) M2C_FIELD(var_r29_2, f32 *, 0x10);
    fn_8015E8DC(temp_r3, temp_r3, ((s32)0));
    M2C_FIELD(var_r28_3, s32 *, 0x98) = 0;
    M2C_FIELD(var_r28_3, s32 *, 0x94) = 0;
    M2C_FIELD(var_r28_3, s32 *, 0x90) = 0;
    sp8 = (s16) M2C_FIELD(var_r28_3, s32 *, 0x90);
    spA = (s16) M2C_FIELD(var_r28_3, s32 *, 0x94);
    spC = (s16) M2C_FIELD(var_r28_3, s32 *, 0x98);
    fn_80014E84(var_r28_3 + 0x40, (u32) &sp8, (u32) M2C_FIELD(var_r28_3, u8 *, 0xAC), var_r28_3 + 0x80);
    var_r3 = (u8 *)((int *) (fn_80067D2C(M2C_FIELD(var_r29_2, u32 *, 4), var_r28_3, 0U, var_r28_3 + 0x40, 0x21FFU)));
    M2C_FIELD(var_r28_3, M2C_UNK **, 0x34) = (M2C_UNK *)var_r3;
    var_r27_3 += 1;
    temp_r0_2 = M2C_FIELD(var_r29_2, s32 *, 0);
    var_r29_2 += 0x14;
    M2C_FIELD(var_r28_3, s32 *, 0xA8) = temp_r0_2;
    var_r28_3 += 0xC0;
    if (var_r27_3 < 0x14) {
        goto loop_11;
    }
block_12:
    return (u32) var_r3;
}
