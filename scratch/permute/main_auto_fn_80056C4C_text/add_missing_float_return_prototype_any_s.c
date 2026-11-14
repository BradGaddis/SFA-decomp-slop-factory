#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802B2BE0;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_803879E4;
extern const f32 lbl_803879E8;
extern const f32 lbl_803879F0;
extern const f32 lbl_80387A00;
extern f32 lbl_80387A08;
extern const f32 lbl_80387A0C;
extern const f32 lbl_80387A30;
extern f32 lbl_80387A38;

u32 fn_80056C4C(u32 arg0) {
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp30;
    s32 sp2C;
    f32 phi_f31;
    s32 sp24;
    s32 sp20;
    M2C_UNK sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f3;
    s16 temp_r3_3;
    s32 temp_r0;
    s32 temp_r0_2;
    u32 *temp_r29;
    u32 temp_r3;
    u8 temp_r30;
    void *temp_r31;
    void *temp_r3_2;
    void *temp_r3_4;
    s32 sp28;
    f32 phi_f0;
    f32 phi_f0_2;
    s32 phi_r4;
    s16 phi_r30;
    f32 phi_f3;
    u32 phi_r29;
    u32 phi_r3;

    temp_r31 = M2C_FIELD(arg0, void **, 0x338);
    if ((s32) M2C_FIELD(&lbl_802B2BE0, s32 *, 0x6C) < (s32) (M2C_FIELD(temp_r31, s32 *, 0x44) - 1)) {
        fn_80106FBC(&lbl_802B2BE0);
    }
    if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x338), u8 *, 0x48) != 0) {
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) | 0x80);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x338), u8 *, 0x48) = 0U;
    } else {
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) & ~0x80);
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2AC);
    phi_f31 = lbl_803879F0 * M2C_FIELD(&lbl_802B2BE0, f32 *, 0x64);
    phi_r30 = M2C_FIELD(&lbl_802B2BE0, s16 *, 0x68);
    if (temp_r0 != 2) {
        if ((temp_r0 < 2) != 0) {
            if (temp_r0 != 0) {
                if (temp_r0 < 0) {

                } else {
                    goto block_13;
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x120) = (f32) lbl_80387A30;
                M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_80387A30;
                M2C_FIELD(arg0, s32 *, 0x2AC) = 1;
block_13:
                if (M2C_FIELD(arg0, s16 *, 0x268) <= 0) {
                    if (fn_8001D100((s32) &lbl_802B2BE0) == -1) {
                        M2C_FIELD(arg0, s16 *, 0x268) = 1;
                    } else {
                        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                        M2C_FIELD(M2C_FIELD(arg0, void **, 0x338), f32 *, 0x40) = (f32) lbl_803879E4;
                        sp38 = 0;
                        sp3C = -1;
                        fn_800D335C((u32) &sp30, (u32) &sp38, arg0, 0x12BU, 0U, 0U, 0U, 1U, lbl_80387A0C);
                        sp28 = sp38;
                        *((s32 *) &sp2C) = sp3C;
                        fn_800D2D78(&sp28, arg0 + 0x70);
                        *((s32 *) &sp20) = sp38;
                        *((s32 *) &sp24) = sp3C;
                        fn_800D2718(&sp20, sp38);
                        fn_800D335C((u32) &sp18, (u32) &sp38, arg0, 0x12CU, 0U, 0U, 0U, 1U, lbl_80387A0C);
                        *((s32 *) &sp10) = sp38;
                        *((s32 *) &sp14) = sp3C;
                        fn_800D2D78(&sp10, arg0 + 0x70);
                        sp8 = sp38;
                        spC = sp3C;
                        fn_800D2718(&sp8, sp38);
                        M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_803879E8;
                        M2C_FIELD(arg0, s32 *, 0x2AC) = 2;
                    }
                }
            }
        } else if (temp_r0 < 4) {
            goto block_27;
        }
    } else {
        temp_r3 = fn_8001DBB8(0U);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, s8 *, 0x3A0) = 2;
            M2C_FIELD(temp_r3, s8 *, 0x3A2) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x250) = (f32) lbl_80387A00;
        }
        ((s32)0);
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x338), f32 *, 0x40) == lbl_80387A38) {
            if (temp_r3 != 0) {
                fn_80078F8C(temp_r3, 1U);
            }
            fn_8009145C(0x113U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_803879E8, lbl_803879E4);
            M2C_FIELD(arg0, s8 *, 0x156) = 0;
            M2C_FIELD(arg0, s32 *, 0x2AC) = 3;
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 0x338);
        M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0x40) + lbl_80385B08);
block_27:
        phi_f31 = lbl_803879E4;
        phi_r30 = 0;
    }
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x110);
    phi_r4 = 0;
    if (temp_f3 < lbl_803879E4) {
        M2C_FIELD(arg0, f32 *, 0x110) = phi_f31;
    } else {
        ((s32)0);
        if (temp_f3 == phi_f31) {
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_803879F0 * (M2C_FIELD(arg0, f32 *, 0x120) * lbl_80385B00)) + temp_f3);
  phi_f0 = temp_f0;
             temp_f0 = M2C_FIELD(arg0, f32 *, 0x110);
            if (temp_f0 > phi_f31) {
                phi_f0 = phi_f31;
            }
            M2C_FIELD(arg0, f32 *, 0x110) = phi_f0;
        } else {
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((lbl_803879F0 * (M2C_FIELD(arg0, f32 *, 0x124) * lbl_80385B00)) - temp_f3);
            temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x110);
            phi_f0_2 = temp_f0_2;
            if (phi_f31 > temp_f0_2) {
                phi_f0_2 = phi_f31;
            }
            M2C_FIELD(arg0, f32 *, 0x110) = phi_f0_2;
            phi_r4 = 1;
        }
    }
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x110) == lbl_803879E4) {
        phi_r4 = 1;
    }
    fn_800482C4((void *) arg0, phi_r4);
    fn_80107104(((s32)0));
    temp_r3_3 = M2C_FIELD(temp_r31, s16 *, 0x3A);
    if (temp_r3_3 != phi_r30) {
        M2C_FIELD(temp_r31, s16 *, 0x38) = temp_r3_3;
        M2C_FIELD(temp_r31, s16 *, 0x3A) = phi_r30;
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) lbl_803879E4;
    }
    temp_f2 = M2C_FIELD(temp_r31, f32 *, 0x3C);
    phi_f3 = lbl_803879E8;
    if (temp_f2 < lbl_803879E8) {
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) ((lbl_80385B08 * lbl_80387A08) + temp_f2);
        temp_f0_3 = M2C_FIELD(temp_r31, f32 *, 0x3C);
        if (temp_f0_3 > lbl_803879E8) {

        } else {
            phi_f3 = temp_f0_3;
        }
        M2C_FIELD(temp_r31, f32 *, 0x3C) = phi_f3;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_802B2BE0, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_802B2BE0, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_802B2BE0, f32 *, 8);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) -M2C_FIELD(&lbl_802B2BE0, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(&lbl_802B2BE0, s32 *, 0x24) + 0x8000);
    M2C_FIELD(arg0, s32 *, 0x98) = fn_8003BF68((s32) M2C_FIELD(temp_r31, s16 *, 0x38), (s32) M2C_FIELD(temp_r31, s16 *, 0x3A), 1, ((s32)0));
    phi_r3 = (u32) &lbl_802A2B60;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x173) >> 1U) & 1) {
        temp_r30 = M2C_FIELD(arg0, u8 *, 0xE6);
        fn_800328A8(arg0, 0U, 0U);
        fn_8003CE84((u32) &lbl_802B2900, arg0);
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        temp_r0_2 = temp_r30 * 0x48;
        temp_r29 = (unsigned int *) (*((u8 *)&lbl_802A2B60 + temp_r0_2));
        phi_r29 = (u32) temp_r29;
        phi_r3 = (u32) &lbl_802A2B60;
        if ((temp_r29 != NULL) && (temp_r3_4 = (u8 *)&lbl_802A2B60 + temp_r0_2, phi_r3 = (u32) temp_r3_4, (((u32) *temp_r29 == (u32) M2C_FIELD(temp_r3_4, u32 *, 4)) != 0))) {

        } else {
            phi_r29 = 0U;
        }
        if (phi_r29 != 0) {
            fn_8003CE84((u32) &lbl_802B2900, phi_r29);
            /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            phi_r3 = fn_8003CFD0((u32) &lbl_802B2900, phi_r29);
        }
    }
    return phi_r3;
}
