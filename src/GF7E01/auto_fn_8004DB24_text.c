#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 fn_8003C7E8(f32);
extern f32 fn_8003C370(u32);
extern void fn_8003C844(u32);
extern f32 fn_800456D8(u32, u32, f32);
extern f32 fn_8015ECE4(u32);
extern s32 fn_8006F280(u32, u32);
extern M2C_UNK fn_80047C18();                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227990;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B00;
extern const f32 lbl_80387808;
extern volatile f32 lbl_8038780C;
extern const f32 lbl_8038781C;
extern const f32 lbl_8038782C;
extern volatile f32 lbl_80387834;
extern const f32 lbl_80387844;
extern const f32 lbl_80387848;
extern const f32 lbl_8038784C;
extern f32 lbl_80387850;
extern const f32 lbl_80387854;
extern f32 lbl_80387880;
extern const f32 lbl_80387884;
extern const f32 lbl_80387888;
extern const f32 lbl_8038788C;
extern const f32 lbl_803878B8;
extern f32 lbl_803878D8;
extern const f32 lbl_803878DC;
extern f32 lbl_803878E0;
extern const f32 lbl_80385200;

void fn_8004DB24(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK spC;
    f32 sp8;
    f32 temp_f0;
    f32 var_f0_limit;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f29_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f30_5;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_ret_3;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    f32 var_f30;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r29;
    u16 temp_r3_4;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_4;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r26;
    void *temp_r25;
    void *temp_r26;
    u8 *var_r28;
    u8 *var_r31;

    var_r31 = (u8 *)&lbl_80227990;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) != 0) {
        goto block_2;
    }
    fn_800459F0((void *) arg0);
    M2C_FIELD(arg0, s8 *, 0x158) = 1;
    M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
block_2:
    var_f0_limit = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) -((lbl_8038788C * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x204));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x204);
    if (!(temp_f1 < var_f0_limit)) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) lbl_8038780C;
block_4:
    var_f30 = M2C_FIELD(arg0, f32 *, 0x134);
    sp8 = M2C_FIELD(arg0, f32 *, 0x138);
    temp_f29 = M2C_FIELD(arg0, f32 *, 0x13C);
    temp_f31 = fn_800456D8(arg0, (u32) &sp8, temp_f1);
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) ((lbl_80387844 * lbl_80385B00 * sp8) + M2C_FIELD(arg0, f32 *, 0x2C8));
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x2C8);
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) -((lbl_80387848 * (lbl_80385B00 * temp_f2)) - temp_f2);
    if (!(var_f30 > lbl_8038782C)) {
        goto block_7;
    }
    if (!(temp_f29 > lbl_8038780C)) {
        goto block_7;
    }
    var_f30 += lbl_803878B8 * ((var_f30 - lbl_8038782C) * temp_f29);
block_7:
    if (!(var_f30 < lbl_80387888)) {
        goto block_10;
    }
    if (!(temp_f29 < lbl_8038780C)) {
        goto block_10;
    }
    var_f30 = -((lbl_803878B8 * ((lbl_8038782C + var_f30) * temp_f29)) - var_f30);
block_10:
    temp_f30 = lbl_8038784C * lbl_80385B00 * var_f30;
    M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C4) - temp_f30);
    M2C_FIELD(arg0, f32 *, 0x2C4) = M2C_FIELD(arg0, f32 *, 0x2C4);
    fn_8003C844(arg0);
    temp_f3 = lbl_80387834 * temp_f30;
    var_f2 = lbl_803878D8 * temp_f29 * lbl_80385B00;
    if (!(temp_f3 < lbl_8038780C)) {
        goto block_12;
    }
    var_f1 = -temp_f3;
    goto block_13;
block_12:
    var_f1 = temp_f3;
block_13:
    if (!(var_f2 < lbl_8038780C)) {
        goto block_15;
    }
    var_f0 = -var_f2;
    goto block_16;
block_15:
    var_f0 = var_f2;
block_16:
    if (!(var_f0 < var_f1)) {
        goto block_18;
    }
    var_f2 = temp_f3;
block_18:
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) (M2C_FIELD(arg0, f32 *, 0x2CC) + (var_f2 + temp_f31));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2CC);
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) -((lbl_8038788C * (lbl_80385B00 * temp_f1_2)) - temp_f1_2);
    fn_80050C20((void *) arg0);
    fn_800507D0(arg0);
    fn_8004EC34(arg0, 0U, lbl_8038780C);
    if (!(M2C_FIELD(arg0, f32 *, 0x84) > M2C_FIELD(fn_8005751C(), f32 *, 0xC))) {
        goto block_20;
    }
    temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(fn_8005751C(), f32 *, 0xC);
    temp_f29_2 = M2C_FIELD(fn_8005751C(), f32 *, 0xC);
    temp_r3 = fn_8005751C();
    temp_f2_2 = M2C_FIELD(temp_r3, f32 *, 0x14) - temp_f29_2;
    temp_f3 = lbl_80387850;
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - ((f32 (*)(u32, f32, f32, f32, f32, f32)) fn_8003C370)(temp_r3, lbl_8038780C, temp_f2_2, temp_f3, temp_f3, temp_f30_2));
block_20:
    var_f1_2 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
    if (!(M2C_FIELD(arg0, f32 *, 0x84) < var_f1_2)) {
        goto block_22;
    }
    temp_f30_3 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(fn_8005751C(), f32 *, 0x10);
    temp_f29_3 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
    var_f1_2 = ((f32 (*)(u32, f32, f32, f32, f32, f32)) fn_8003C370)((temp_r3 = (u32) fn_8005751C()), lbl_8038780C, M2C_FIELD(temp_r3, f32 *, 0x18) - temp_f29_3, lbl_80387850, lbl_80387850, temp_f30_3);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - var_f1_2);
block_22:
    fn_80046ABC(arg0, var_f1_2);
    if (!(M2C_FIELD(arg0, f32 *, 0x110) < (lbl_80387854 * M2C_FIELD(arg0, f32 *, 0x118)))) {
        goto block_24;
    }
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_8038780C;
block_24:
    if (!(M2C_FIELD(arg0, u16 *, 0x132) & 0x4000)) {
        goto block_31;
    }
    fn_800472AC((s32) arg0);
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x3D4);
    if (temp_r3_2 < 0) {
        goto block_28;
    }
    if (fn_80090D98((u32) temp_r3_2) == 0) {
        goto block_28;
    }
    M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
block_28:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) != 0) {
        goto block_30;
    }
    M2C_FIELD(arg0, s16 *, 0xDE) = 0;
block_30:
    fn_800328A8(arg0, 0U, (u32) (var_r31 + 0x48 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18)));
block_31:
    if (M2C_FIELD(arg0, s16 *, 0x268) > 0) {
        goto block_33;
    }
    fn_80047C18(arg0, 8);
    return;
block_33:
    if ((u32) M2C_FIELD(arg0, u32 *, 0x128) == 0U) {
        goto block_79;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_56;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 1) {
        goto block_56;
    }
    temp_r25 = M2C_FIELD(arg0, void **, 0x2C0);
    var_r28 = var_r31 + 0x78;
    temp_f30_4 = M2C_FIELD(arg0, f32 *, 0x2C4);
    temp_r26 = var_r31 + 0x90;
    var_r29 = 0;
loop_37:
    fn_8015E8A8(&spC, var_r28, arg0 + 0x80);
    temp_f29 = fn_8015ECE4((u32) (var_r31 + 0x90));
    /* add `extern f32 fn_8015ECE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1_3 = fn_8015ECE4((u32) &spC);
    if (!(temp_f1_3 < temp_f29)) {
        goto block_49;
    }
    temp_f1_4 = fn_8003C7E8(lbl_80385200 - temp_f30_4);
    if (!(temp_f1_4 < lbl_8038780C)) {
        goto block_40;
    }
    var_f1_3 = -fn_8003C7E8(lbl_80385200 - temp_f30_4);
    goto block_41;
block_40:
    var_f1_3 = fn_8003C7E8(lbl_80385200 - temp_f30_4);
block_41:
    if (!(var_f1_3 < lbl_80387884)) {
        goto block_49;
    }
    temp_f2_2 = M2C_FIELD(var_r28, f32 *, 0);
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x80);
    if (!((temp_f2_2 - M2C_FIELD(&lbl_80227990, f32 *, 0x90)) < temp_f3_2)) {
        goto block_49;
    }
    if (!((temp_f2_2 + M2C_FIELD(&lbl_80227990, f32 *, 0x90)) > temp_f3_2)) {
        goto block_49;
    }
    temp_f2_3 = M2C_FIELD(var_r28, f32 *, 4);
    temp_f1_4 = M2C_FIELD(temp_r26, f32 *, 4);
    temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x84);
    if (!((temp_f2_3 - temp_f1_4) < temp_f3_3)) {
        goto block_49;
    }
    if (!((temp_f2_3 + temp_f1_4) > temp_f3_3)) {
        goto block_49;
    }
    temp_f2_4 = M2C_FIELD(var_r28, f32 *, 8);
    temp_f1_5 = M2C_FIELD(temp_r26, f32 *, 8);
    temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x88);
    if (!((temp_f2_4 - temp_f1_5) < temp_f3_4)) {
        goto block_49;
    }
    if (!((temp_f2_4 + temp_f1_5) > temp_f3_4)) {
        goto block_49;
    }
    var_r0 = 1U;
    goto block_50;
block_49:
    var_r0 = 0U;
block_50:
    if (var_r0 == 0U) {
        goto block_52;
    }
    goto block_54;
block_52:
    var_r29 += 1;
    var_r28 += 0xC;
    if (!(var_r29 >= 2)) {
        goto loop_37;
    }
    var_r29 = -1;
block_54:
    if ((var_r29 < 0) != 0) {
        goto block_56;
    }
    M2C_FIELD(arg0, s8 *, 0x260) = 1;
    M2C_FIELD(temp_r25, s8 *, 0xA4) = var_r29;
    fn_80047C18(arg0, 0xB);
    return;
block_56:
    var_r26 = 0U;
    if (!(M2C_FIELD(arg0, f32 *, 0x330) >= lbl_803878DC)) {
        goto block_61;
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x132) & 0x80)) {
        goto block_59;
    }
    M2C_FIELD(arg0, s32 *, 0x30C) = 1;
    var_r26 = 1U;
    M2C_FIELD(arg0, s32 *, 0x310) = 0;
block_59:
    if (!(M2C_FIELD(arg0, u16 *, 0x132) & 0x40)) {
        goto block_61;
    }
    var_r26 = 1U;
    M2C_FIELD(arg0, s32 *, 0x30C) = 0;
    M2C_FIELD(arg0, s32 *, 0x310) = 0;
block_61:
    temp_f29_4 = M2C_FIELD(fn_8005751C(), f32 *, 8);
    temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x88);
    var_f1_4 = temp_f1_6 * temp_f1_6;
    temp_f2_5 = M2C_FIELD(fn_8005751C(), f32 *, 8) * temp_f29_4;
    if (((temp_f1_5 = temp_f0 * temp_f0), (var_f1_4 + temp_f1_5)) > temp_f2_5) {
        goto block_63;
    }
    temp_ret_4 = fn_8006F280(arg0 + 0x80, 0U);
    if ((s32) temp_ret_4 >= 0) {
        goto block_64;
    }
block_63:
    var_r0_2 = 1U;
    goto block_65;
block_64:
    var_r0_2 = 0U;
block_65:
    if (var_r0_2 == 0U) {
        goto block_67;
    }
    var_r26 = 1U;
    M2C_FIELD(arg0, s32 *, 0x30C) = 1;
    M2C_FIELD(arg0, s32 *, 0x310) = 1;
block_67:
    if (var_r26 == 0U) {
        goto block_71;
    }
    M2C_FIELD(arg0, f32 *, 0x314) = (f32) ((f32) fn_8015F1BC(-M2C_FIELD(arg0, f32 *, 0x80), -M2C_FIELD(arg0, f32 *, 0x88)) / lbl_8038781C);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x30C) != 1) {
        goto block_70;
    }
    fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x110U, 0U, 0U, 0U, lbl_80387808, lbl_8038780C);
    fn_80047C18(arg0, 5);
    return;
block_70:
    fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x111U, 0U, 0U, 0U, lbl_80387808, lbl_8038780C);
    fn_80047C18(arg0, 6);
    return;
block_71:
    temp_r3_4 = M2C_FIELD(arg0, u16 *, 0x132);
    if (!(temp_r3_4 & 0x800)) {
        goto block_73;
    }
    M2C_FIELD(arg0, f32 *, 0x2D4) = (f32) lbl_803878E0;
    fn_80047C18(arg0, 7);
    return;
block_73:
    if (!(temp_r3_4 & 0x1000)) {
        goto block_75;
    }
    M2C_FIELD(arg0, f32 *, 0x2D4) = (f32) lbl_80387850;
    fn_80047C18(arg0, 7);
    return;
block_75:
    if (!(temp_r3_4 & 0x2000)) {
        goto block_81;
    }
    if ((u32) fn_8004E73C(arg0) == 0U) {
        goto block_78;
    }
    fn_80047C18(arg0, 4);
    return;
block_78:
    fn_80104778((s32) M2C_FIELD(arg0, u8 *, 0xE6));
    return;
block_79:
    temp_f30_5 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f31_2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f29_5 = lbl_80387880 + M2C_FIELD(fn_8005751C(), f32 *, 8);
    if (!(((temp_f30_5 * temp_f30_5) + (temp_f31_2 * temp_f31_2)) > ((lbl_80387880 + M2C_FIELD(fn_8005751C(), f32 *, 8)) * temp_f29_5))) {
        goto block_81;
    }
    fn_8003CE84((u32) (void *) &lbl_802B2900, arg0);
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_81:
    return;
}
