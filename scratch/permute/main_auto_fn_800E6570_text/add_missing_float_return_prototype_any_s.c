#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern volatile s32 lbl_80385538;
extern M2C_UNK lbl_80385590;
extern f32 lbl_80385B08;
extern f32 lbl_80385DF4;
extern const f32 lbl_803895A8;
extern const f32 lbl_803895B0;
extern f32 lbl_803895B4;
extern const f32 lbl_80389610;
extern const f32 lbl_8038961C;
extern const f32 lbl_80389650;
extern const f32 lbl_80389660;
extern const f32 lbl_803896A0;
extern f32 lbl_803896D0;

void fn_800E6570(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp48;
    u32 sp44;
    u32 b0;
    u32 *sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    M2C_UNK sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r27;
    s32 var_r29_2;
    s32 var_r30_2;
    u32 *var_r3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r27_2;
    u32 var_r29;
    u8 var_r30;
    u8 var_r4;
    u8 var_r5;
    u8 var_r5_2;
    void *temp_r4;
    void *temp_r4_2;

    u8 *sp50;
    sp40 = NULL;
    sp44 = -1U;
    var_r4 = 0;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1)) {
        var_r4 = 1;
    }
    var_r30 = 0;
    if ((var_r4 == 0) && (fn_800D37E8() == 0)) {
        var_r30 = 1;
    }
    *((s32 *) &var_r29) = arg0;
    var_r27 = 0;
    do {
        if (var_r30) {
            sp38 = M2C_FIELD(var_r29, s32 *, 0x3C);
            sp3C = M2C_FIELD(var_r29, s32 *, 0x40);
            fn_800D1780((u32) &sp38, 0xFFU, 0xFFU, 0xFFU, 0xFFU, -1U);
        } else {
            sp30 = M2C_FIELD(var_r29, s32 *, 0x3C);
            sp34 = M2C_FIELD(var_r29, s32 *, 0x40);
            fn_800D1780((u32) &sp30, 0U, 0U, 0U, 0U, -1U);
        }
        var_r27 += 1;
        var_r29 += 8;
    } while (var_r27 < 4);
    if (var_r4 != 0) {
        M2C_FIELD(arg0, f32 *, 0x288) = (f32) (M2C_FIELD(arg0, f32 *, 0x288) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x288) < lbl_803895A8) {
            M2C_FIELD(arg0, f32 *, 0x288) = (f32) (M2C_FIELD(arg0, f32 *, 0x288) + (lbl_80389610 + ((lbl_803896A0 * (f32) fn_801F9500()) / lbl_803895B4)));
            M2C_FIELD(arg0, f32 *, 0x284) = (f32) (((lbl_803895B0 + ((lbl_803896D0 * (f32) fn_801F9500()) / lbl_803895B4)) - M2C_FIELD(arg0, f32 *, 0x280)) / M2C_FIELD(arg0, f32 *, 0x288));
        }
        M2C_FIELD(arg0, f32 *, 0x280) = (f32) ((M2C_FIELD(arg0, f32 *, 0x284) * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x280));
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) -((lbl_80385B08 * lbl_80385DF4) - M2C_FIELD(arg0, f32 *, 0x5C));
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x5C);
        if ((temp_f2 < lbl_803895A8) != 0) {
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (temp_f2 + M2C_FIELD(arg0, f32 *, 0x280));
            M2C_FIELD(arg0, s32 *, 0x27C) = (s32) ((M2C_FIELD(arg0, s32 *, 0x27C) + 1) % 6);
            fn_800D335C((u32) &sp28, (u32) &sp40, arg0, 0x159U, 0U, 0U, 0U, 1U, lbl_80389650);
            sp20 = sp40;
            sp24 = sp44;
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x27C);
            fn_800D1B50(&sp20, 5, arg0 + ((temp_r0 * 0x3C) + 0x60), arg0 + ((temp_r0 * 0x1E) + 0x1C8), (s32) &lbl_80385590);
            sp18 = sp40;
            sp1C = sp44;
            fn_800D1BE0((u32) &sp18, lbl_80385538, lbl_80385538 / 3, ((s32)0), ((s32)0), ((s32)0));
            sp10 = sp40;
            *((s32 *) &sp14) = sp44;
            fn_800D20C8(&sp10, 1);
            sp8 = sp40;
            spC = sp44;
            fn_800D214C(&sp8, 0);
            var_r3 = sp40;
            var_r5 = 0;
            if ((var_r3 != NULL) && ((u32) *var_r3 == sp44)) {
                var_r5 = 1;
            }
            if (var_r5 != 0) {
                var_r5_2 = 0;
                if ((var_r3 != NULL) && ((u32) *var_r3 == sp44)) {
                    var_r5_2 = 1;
                }
                if (var_r5_2 != 0) {

                } else {
                    var_r3 = NULL;
                }
                fn_800E8FAC(var_r3);
            }
            temp_f31 = lbl_803895A8 + ((lbl_80389660 * (f32) fn_801F9500()) / lbl_803895B4);
            temp_f30 = lbl_803895A8 + ((lbl_8038961C * (f32) fn_801F9500()) / lbl_803895B4);
            var_r29_2 = 0;
            var_r30_2 = 0;
            var_r27_2 = 0;
            temp_f29 = lbl_803895A8 + ((lbl_80389660 * (f32) fn_801F9500()) / lbl_803895B4);
            do {
                temp_r4 = (void *) (arg0 + ((M2C_FIELD(arg0, s32 *, 0x27C) * 0x3C) + var_r29_2 + 0x60));
                M2C_FIELD(temp_r4, f32 *, 0) = temp_f29;
                M2C_FIELD(temp_r4, f32 *, 4) = temp_f30;
                M2C_FIELD(temp_r4, f32 *, 8) = temp_f31;
                temp_r3 = fn_8001DB04(var_r27_2);
                if (temp_r3 != 0) {
                    temp_r0_2 = (M2C_FIELD(arg0, s32 *, 0x27C) * 0x3C) + var_r29_2 + 0x64;
                    M2C_FIELD(arg0 + temp_r0_2, u8 ***, 0) = M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) + M2C_FIELD(temp_r3, u8 ***, 0x84);
                    temp_f2_2 = M2C_FIELD(temp_r3, f32 *, 0x88);
                    temp_f1 = M2C_FIELD(temp_r3, f32 *, 0x84);
                    sp54 = M2C_FIELD(temp_r3, f32 *, 0x80);
                    sp58 = temp_f1;
                    sp5C = temp_f2_2;
                    fn_80089D18((u32) &sp48, (u32) &sp54, temp_f1, temp_f2_2, ((s32)0), ((s32)0));
                    /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r3_2 = fn_8015F1BC(sp48, sp50, ((s32)0));
                    temp_r4_2 = (void *) (arg0 + ((M2C_FIELD(arg0, s32 *, 0x27C) * 0x1E) + var_r30_2 + 0x1C8));
                    M2C_FIELD(temp_r4_2, s16 *, 0) = 0;
                    M2C_FIELD(temp_r4_2, s16 *, 2) = (s16) temp_r3_2;
                    M2C_FIELD(temp_r4_2, s16 *, 4) = 0;
                }
                var_r27_2 += 1;
                var_r30_2 += 6;
                var_r29_2 += 0xC;
            } while ((s32) var_r27_2 < 4);
        }
    }
}
