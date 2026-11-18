#include "types.h"
extern u32 sp10;
extern u32 spC;

__declspec(section ".data") extern M2C_UNK lbl_802272B8;
__declspec(section ".data") extern M2C_UNK lbl_802B2BC0;
extern f32 lbl_80385B00;
extern s32 lbl_80385D60;
extern const f32 lbl_80387660;
extern const f32 lbl_80387664;

u32 fn_80043784(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp1C;
    s32 sp18;
    u32 sp14;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    s32 temp_r6;
    u32 temp_r3;
    u32 temp_r3_2;
    u8 *temp_r31;
    f32 phi_f0;
    f32 phi_f2;
    f32 phi_f0_2;
    f32 phi_f7;
    f32 phi_f0_3;
    f32 phi_f7_2;
    u32 phi_r3;

    f32 __m2c_bw1;
    /* add `extern f32 fn_80040EE0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80040EE0((void *) arg0);
    phi_r3 = temp_r3;
    if (temp_r3 != 0) {
        temp_r31 = M2C_FIELD(arg0, void **, 0x80);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x74) != 0U) {
            M2C_FIELD(arg0, f32 *, 0x2E8) = (f32) M2C_FIELD(temp_r31, f32 *, 0x2D8);
            M2C_FIELD(arg0, f32 *, 0x2EC) = (f32) M2C_FIELD(temp_r31, f32 *, 0x2DC);
            M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) M2C_FIELD(temp_r31, f32 *, 0x2DC);
            M2C_FIELD(arg0, s32 *, 0x2F4) = -1;
            M2C_FIELD(arg0, s32 *, 0x300) = -2;
            M2C_FIELD(arg0, u32 *, 0x74) = 0U;
        }
        if (M2C_FIELD(arg0, f32 *, 0x170) >= lbl_80387660) {
            temp_r6 = M2C_FIELD(arg0, s32 *, 0x2F4);
            if (temp_r6 >= 0) {
                if (temp_r6 < 5) {
                    fn_80040C8C(arg0 + 0x110, (u8 *)&lbl_802272B8 + (lbl_80385D60 * 0xA0) + (temp_r6 << 5), M2C_FIELD(arg0, s32 *, 0x2FC));
                } else {
                    fn_80040C8C(arg0 + 0x110, &lbl_802B2BC0, M2C_FIELD(arg0, s32 *, 0x2FC));
                }
                M2C_FIELD(arg0, s32 *, 0x300) = (s32) M2C_FIELD(arg0, s32 *, 0x2F4);
                M2C_FIELD(arg0, s32 *, 0x2F4) = -1;
            }
        }
        fn_80040BC0(arg0 + 0x110, 0);
        temp_r3_2 = arg0 + 0x2B8;
        __m2c_bw1 = (fn_8004059C(arg0 + 0x17C, 0U));
        fn_80040898(temp_r3_2, temp_r3_2, (u32) (temp_r31 + 0x2C0), arg0 + 0x17C, (*( f32 *)(void *)&__m2c_bw1));
        temp_f4 = M2C_FIELD(arg0, f32 *, 0x2E8);
        temp_f5 = M2C_FIELD(arg0, f32 *, 0x2D0) * lbl_80385B00;
        temp_f2 = -temp_f5;
        temp_f1 = lbl_80385B00 * (M2C_FIELD(arg0, f32 *, 0x2C4) * (M2C_FIELD(temp_r31, f32 *, 0x2D8) - temp_f4));
        phi_f2 = temp_f2;
        if (temp_f2 > temp_f1) {
            phi_f0 = temp_f2;
        } else {
            phi_f0 = temp_f1;
        }
        if (phi_f0 > temp_f5) {
            phi_f2 = temp_f5;
        } else if (temp_f2 > temp_f1) {

        } else {
            phi_f2 = temp_f1;
        }
        M2C_FIELD(arg0, f32 *, 0x2E8) = (f32) (temp_f4 + phi_f2);
        temp_f6 = M2C_FIELD(arg0, f32 *, 0x2EC);
        temp_f7 = M2C_FIELD(arg0, f32 *, 0x2D4) * lbl_80385B00;
        temp_f5_2 = -temp_f7;
        temp_f2_2 = lbl_80385B00 * (M2C_FIELD(arg0, f32 *, 0x2C8) * (M2C_FIELD(temp_r31, f32 *, 0x2DC) - temp_f6));
        phi_f7 = temp_f7;
        if (temp_f2_2 < temp_f5_2) {
            phi_f0_2 = temp_f5_2;
        } else {
            phi_f0_2 = temp_f2_2;
        }
        if (phi_f0_2 > temp_f7) {

        } else if (temp_f5_2 > temp_f2_2) {
            phi_f7 = temp_f5_2;
        } else {
            phi_f7 = temp_f2_2;
        }
        M2C_FIELD(arg0, f32 *, 0x2EC) = (f32) (temp_f6 + phi_f7);
        temp_f6_2 = M2C_FIELD(arg0, f32 *, 0x2F0);
        temp_f7_2 = M2C_FIELD(arg0, f32 *, 0x2D8) * lbl_80385B00;
        temp_f2_3 = -temp_f7_2;
        temp_f1_2 = lbl_80385B00 * (M2C_FIELD(arg0, f32 *, 0x2CC) * ((M2C_FIELD(temp_r31, f32 *, 0x2DC) * (lbl_80387660 - M2C_FIELD(temp_r31, f32 *, 0x2E4))) - temp_f6_2));
        phi_f7_2 = temp_f7_2;
        if (temp_f2_3 > temp_f1_2) {
            phi_f0_3 = temp_f2_3;
        } else {
            phi_f0_3 = temp_f1_2;
        }
        if (phi_f0_3 > temp_f7_2) {

        } else if (temp_f2_3 > temp_f1_2) {
            phi_f7_2 = temp_f2_3;
        } else {
            phi_f7_2 = temp_f1_2;
        }
        M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) (temp_f6_2 + phi_f7_2);
        temp_f31 = M2C_FIELD(arg0, f32 *, 0x2F0) * M2C_FIELD(arg0, f32 *, 0x2E4);
        sp14 = M2C_FIELD(arg0, s32 *, 0x11C) - (s32) (lbl_80387664 * (M2C_FIELD(arg0, f32 *, 0x2EC) * M2C_FIELD(arg0, f32 *, 0x2E0)));
        sp18 = M2C_FIELD(arg0, s32 *, 0x120) + (s32) (lbl_80387664 * (M2C_FIELD(arg0, f32 *, 0x2E8) * M2C_FIELD(arg0, f32 *, 0x2DC)));
        sp1C = M2C_FIELD(arg0, f32 *, 0x124);
        fn_8003C754(&sp8, &sp14);
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + (sp8 + M2C_FIELD(arg0, f32 *, 0x2B8)));
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + (spC + M2C_FIELD(arg0, f32 *, 0x2BC)));
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) + (sp10 + M2C_FIELD(arg0, f32 *, 0x2C0)));
        M2C_FIELD(arg0, s32 *, 0x50) = (s32) -sp18;
        M2C_FIELD(arg0, u32 *, 0x54) = sp14;
        M2C_FIELD(arg0, s32 *, 0x58) = (s32) -(s32) (lbl_80387664 * temp_f31);
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
        phi_r3 = sp14;
    }
    return phi_r3;
}
