#include "types.h"

extern f32 fn_11_38D38();                      /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern M2C_UNK fn_11_3C7F8();                   /* extern */
extern s32 fn_11_3C89C();                             /* extern */
extern M2C_UNK fn_11_3C948(); /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_770;
__declspec(section ".data") extern f32 lbl_11_rodata_778;
__declspec(section ".data") extern f32 lbl_11_rodata_77C;
__declspec(section ".data") extern f32 lbl_11_rodata_780;
__declspec(section ".data") extern f32 lbl_11_rodata_784;
__declspec(section ".data") extern f32 lbl_11_rodata_788;
__declspec(section ".data") extern f32 lbl_11_rodata_78C;
__declspec(section ".data") extern f32 lbl_11_rodata_790;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_620C(u8 *arg0) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    M2C_UNK sp18;
    f32 sp10;
    M2C_UNK spC;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 var_f1;
    f32 var_f31;
    s32 temp_r0;
    s32 temp_ret;
    s32 var_r30;
    u16 temp_r29;
    u32 *var_r27;
    u32 *var_r28;
    u32 *var_r4;
    u32 *var_r4_2;
    void *temp_r4;

    f32 __m2c_bw1;
    u8 *sp14;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_26;
    }
    if (temp_r0 >= 2) {
        goto block_33;
    }
    if (temp_r0 == 0) {
        goto block_6;
    }
    if (temp_r0 >= 0) {
        goto block_7;
    }
    goto block_33;
block_6:
    fn_11_3C7F8(M2C_FIELD(arg0, u32 *, 0x144), arg0 + 0xE0);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_33;
block_7:
    if ((void *) M2C_FIELD(&lbl_802A2B60, void **, 0x188) != NULL) {
        goto block_9;
    }
    var_r28 = NULL;
    goto block_18;
block_9:
    var_r28 = NULL;
    temp_r29 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), u16 *, 8);
    var_r30 = 0;
    var_r27 = M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x188), u32 **, 0x18);
    var_f31 = lbl_11_rodata_778;
    goto loop_17;
block_10:
    if ((u32) (M2C_FIELD(var_r27, u32 *, 0) + 0x10000) == 0xFFFF) {
        goto block_16;
    }
    if (!(M2C_FIELD(var_r27, u8 *, 5) & 8)) {
        goto block_16;
    }
    if (M2C_FIELD(var_r27, f32 *, 0x84) < M2C_FIELD(arg0, f32 *, 0x84)) {
        goto block_16;
    }
    fn_8015E8A8(&sp18, var_r27 + 0x80, arg0 + 0x80);
    __m2c_bw1 = (fn_8015ECE4());
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if (!(var_f31 > temp_f1)) {
        goto block_15;
    }
    var_f31 = temp_f1;
    var_r28 = var_r27;
block_15:
    fn_8003C9F8(var_r27);
    var_r27 = ((s32)0);
block_16:
    var_r30 += 1;
loop_17:
    if (var_r30 < (s32) temp_r29) {
        goto block_10;
    }
block_18:
    M2C_FIELD(arg0, u32 **, 0x130) = var_r28;
    if (var_r28 == NULL) {
        goto block_20;
    }
    M2C_FIELD(arg0, u32 *, 0x134) = (u32) *var_r28;
block_20:
    var_r4 = M2C_FIELD(arg0, u32 **, 0x130);
    if (var_r4 == NULL) {
        goto block_23;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(arg0, u32 *, 0x134)) {
        goto block_23;
    }
    goto block_24;
block_23:
    var_r4 = NULL;
block_24:
    if (var_r4 == NULL) {
        goto block_33;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_33;
block_26:
    var_r4_2 = M2C_FIELD(arg0, u32 **, 0x130);
    if (var_r4_2 == NULL) {
        goto block_29;
    }
    if ((u32) *var_r4_2 != (u32) M2C_FIELD(arg0, u32 *, 0x134)) {
        goto block_29;
    }
    goto block_30;
block_29:
    var_r4_2 = NULL;
block_30:
    if (var_r4_2 == NULL) {
        goto block_32;
    }
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(var_r4_2, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(var_r4_2, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(var_r4_2, f32 *, 0x88);
    goto block_33;
block_32:
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
block_33:
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) - lbl_80385B08);
    var_f1 = M2C_FIELD(arg0, f32 *, 0x140);
    if (!(var_f1 < lbl_11_rodata_770)) {
        goto block_42;
    }
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) ((f32) fn_80020344(0x64, 0xC8) / lbl_11_rodata_77C);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x144) != 0U) {
        goto block_36;
    }
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) (fn_800203E4(0x100) + 0x200);
    var_f1 = (f32) fn_80020344(0x64, 0x12C);
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) (var_f1 / lbl_11_rodata_780);
    goto block_42;
block_36:
    temp_f1_2 = fn_11_38D38(6U);
    if (!(temp_f1_2 <= lbl_11_rodata_770)) {
        goto block_38;
    }
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) ((f32) fn_80020344(0x64, 0x12C) / lbl_11_rodata_780);
    goto block_39;
block_38:
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) (temp_f1_2 - ((f32) fn_80020344(0, 0x64) / lbl_11_rodata_780));
block_39:
    /* add `extern f32 fn_11_38D38(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1_3 = fn_11_38D38(M2C_FIELD(arg0, u32 *, 0x144), 9);
    if (!(temp_f1_3 <= lbl_11_rodata_770)) {
        goto block_41;
    }
    temp_ret = fn_800203E4(0x100);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) (temp_ret + 0x200);
    goto block_42;
block_41:
    var_f1 = (f32) fn_800203E4(0x100);
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) (((lbl_11_rodata_784 * temp_f1_3 * lbl_80385B08) / lbl_11_rodata_788) - var_f1);
block_42:
    temp_r4 = arg0 + 0xE0;
    fn_800208FC((u32) arg0, (u32) temp_r4, (u32) temp_r4, (u32) &sp10, var_f1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 2) {
        goto block_46;
    }
    if (sp10 > lbl_11_rodata_78C) {
        goto block_45;
    }
    if (!((u32) sp14 < (float) lbl_11_rodata_790)) {
        goto block_46;
    }
block_45:
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
block_46:
    if ((u32) M2C_FIELD(arg0, u32 *, 0x144) == 0U) {
        goto block_51;
    }
    sp24 = M2C_FIELD(arg0, f32 *, 0x80);
    sp28 = M2C_FIELD(arg0, f32 *, 0x84);
    sp2C = M2C_FIELD(arg0, f32 *, 0x88);
    if (fn_11_3C89C(&sp24) >= 0) {
        goto block_50;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 3) {
        goto block_51;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    goto block_51;
block_50:
    M2C_FIELD(arg0, s32 *, 0x34) = 3;
    fn_11_3C948(M2C_FIELD(arg0, u32 *, 0x144), arg0 + 0xE0, &sp8, &spC);
    M2C_FIELD(arg0, f32 *, 0xE4) = sp28;
block_51:
    if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, u32 *, 0x144)) >= 0) {
        goto block_53;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, u32 *, 0x144));
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_53:
    return;
}
