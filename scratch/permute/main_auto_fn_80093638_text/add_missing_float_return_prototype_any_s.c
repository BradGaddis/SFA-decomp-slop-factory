#include "types.h"

extern u32 fn_8001475C();                          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802C9640;
__declspec(section ".data") extern M2C_UNK lbl_802CBFF0;
__declspec(section ".data") extern M2C_UNK lbl_802CC4F0;
extern f32 lbl_8038864C;
extern const f32 lbl_80388658;

u32 fn_80093638(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    s16 temp_ctr;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r21;
    s16 temp_r25;
    s16 temp_r26;
    s16 temp_r27;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r4_3;
    s16 temp_r4_4;
    s16 temp_r4_5;
    s16 temp_r4_6;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 temp_r5_3;
    s16 temp_r6;
    s16 temp_r7;
    s16 temp_r8;
    s16 temp_r8_2;
    void *temp_r28;
    u8 *phi_r28;
    M2C_UNK *phi_r11;
    M2C_UNK *phi_r10;
    s16 phi_ctr;
    s32 phi_r23;
    M2C_UNK *phi_r21;
    u32 phi_r22;
    u32 phi_r3;

    if (!arg0) {
        return -1U;
    }
    temp_r4 = M2C_FIELD(arg0, s16 *, 0xA);
    if ((u32) *((u8 *)&lbl_802C9640 + (temp_r4 * 4)) == 0U) {
        return -1U;
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x10);
    if ((temp_f1 < lbl_80388658) || (((s32)0), ((temp_f1 == lbl_8038864C) != 0))) {
  phi_r3 = fn_80092630((u32) &lbl_802CBFF0, (u32) temp_r4, (u32) M2C_FIELD(arg0, s16 *, 4), M2C_FIELD(arg0, f32 *, 0x18), farg1, farg2, farg3, farg4, farg5, ((s32)0), ((s32)0));
         temp_r4_2 = M2C_FIELD(arg0, s16 *, 6);
        if (temp_r4_2 >= 0) {
            if (!(M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (temp_r4_2 * 0xC)), s16 *, 0xA) & 1)) {
                M2C_FIELD(&lbl_802CBFF0, f32 *, 0) = (f32) lbl_80388658;
                M2C_FIELD(&lbl_802CBFF0, f32 *, 4) = (f32) lbl_80388658;
                M2C_FIELD(&lbl_802CBFF0, f32 *, 8) = (f32) lbl_80388658;
            }
            if (!(M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (M2C_FIELD(arg0, s16 *, 6) * 0xC)), s16 *, 0xA) & 2)) {
                M2C_FIELD(&lbl_802CBFF0, s16 *, 0xC) = 0;
                M2C_FIELD(&lbl_802CBFF0, s16 *, 0xE) = 0;
                M2C_FIELD(&lbl_802CBFF0, s16 *, 0x10) = 0;
            }
        }
    } else {
        fn_80092630((u32) &lbl_802CC4F0, (u32) temp_r4, (u32) M2C_FIELD(arg0, s16 *, 4), M2C_FIELD(arg0, f32 *, 0x18), farg1, farg2, farg3, farg4, farg5, ((s32)0), ((s32)0));
        temp_r28 = (u8 *)&lbl_802CC4F0 + 0x500;
        temp_r4_3 = M2C_FIELD(arg0, s16 *, 6);
        phi_r28 = temp_r28;
        phi_r3 = fn_80092630((u32) temp_r28, (u32) M2C_FIELD(arg0, s16 *, 0xC), (u32) M2C_FIELD(arg0, s16 *, 4), M2C_FIELD(arg0, f32 *, 0x1C), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if (0 <= temp_r4_3) {
            if (!(M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (temp_r4_3 * 0xC)), s16 *, 0xA) & 1)) {
                M2C_FIELD(&lbl_802CC4F0, f32 *, 0) = (f32) lbl_80388658;
                M2C_FIELD(&lbl_802CC4F0, f32 *, 4) = (f32) lbl_80388658;
                M2C_FIELD(&lbl_802CC4F0, f32 *, 8) = (f32) lbl_80388658;
            }
            if (!(M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (M2C_FIELD(arg0, s16 *, 6) * 0xC)), s16 *, 0xA) & 2)) {
                M2C_FIELD(&lbl_802CC4F0, s16 *, 0xC) = 0;
                M2C_FIELD(&lbl_802CC4F0, s16 *, 0xE) = 0;
                M2C_FIELD(&lbl_802CC4F0, s16 *, 0x10) = 0;
            }
        }
        temp_r4_4 = M2C_FIELD(arg0, s16 *, 8);
        if (temp_r4_4 >= 0) {
            if (!(M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (temp_r4_4 * 0xC)), s16 *, 0xA) & 1)) {
                M2C_FIELD(&lbl_802CC4F0, f32 *, 0x500) = (f32) lbl_80388658;
                M2C_FIELD(&lbl_802CC4F0, f32 *, 0x504) = (f32) lbl_80388658;
                M2C_FIELD(&lbl_802CC4F0, f32 *, 0x508) = (f32) lbl_80388658;
            }
            if (!(M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (M2C_FIELD(arg0, s16 *, 8) * 0xC)), s16 *, 0xA) & 2)) {
                M2C_FIELD(&lbl_802CC4F0, s16 *, 0x50C) = 0;
                M2C_FIELD(&lbl_802CC4F0, s16 *, 0x50E) = 0;
                M2C_FIELD(&lbl_802CC4F0, s16 *, 0x510) = 0;
            }
        }
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x10);
        temp_r0 = M2C_FIELD(arg0, s16 *, 4);
        temp_f0 = lbl_8038864C - temp_f1_2;
        phi_r11 = &lbl_802CC4F0;
        phi_r10 = &lbl_802CBFF0;
        phi_ctr = temp_r0;
        if (temp_r0 > 0) {
            do {
                temp_r26 = M2C_FIELD(phi_r28, s16 *, 0x10);
                temp_r25 = M2C_FIELD(phi_r28, s16 *, 0xC);
                temp_r27 = M2C_FIELD(phi_r28, s16 *, 0xE);
                temp_r0_2 = temp_r26 + 0x8000;
                temp_r5 = 0x8000 - temp_r27;
                temp_r7 = M2C_FIELD(phi_r11, s16 *, 0xE);
                temp_r4_5 = temp_r25 + 0x8000;
                temp_r8 = M2C_FIELD(phi_r11, s16 *, 0x10);
                temp_r4_6 = temp_r7 - temp_r5;
                temp_r6 = temp_r7 - temp_r27;
                temp_r0_3 = temp_r8 - temp_r0_2;
                temp_r21 = M2C_FIELD(phi_r11, s16 *, 0xC);
                temp_r5_2 = temp_r8 - temp_r26;
                temp_r8_2 = temp_r21 - temp_r25;
                temp_r5_3 = temp_r21 - temp_r4_5;
                M2C_FIELD(phi_r10, f32 *, 0) = (f32) ((M2C_FIELD(phi_r28, f32 *, 0) * temp_f0) + (M2C_FIELD(phi_r11, f32 *, 0) * temp_f1_2));
                M2C_FIELD(phi_r10, f32 *, 4) = (f32) ((M2C_FIELD(phi_r28, f32 *, 4) * temp_f0) + (M2C_FIELD(phi_r11, f32 *, 4) * temp_f1_2));
                M2C_FIELD(phi_r10, f32 *, 8) = (f32) ((M2C_FIELD(phi_r28, f32 *, 8) * temp_f0) + (M2C_FIELD(phi_r11, f32 *, 8) * temp_f1_2));
                if ((u32) ((temp_r8_2 * temp_r8_2) + ((temp_r6 * temp_r6) + (temp_r5_2 * temp_r5_2))) < (u32) ((temp_r5_3 * temp_r5_3) + ((temp_r4_6 * temp_r4_6) + (temp_r0_3 * temp_r0_3)))) {
                    M2C_FIELD(phi_r10, s16 *, 0xC) = (s16) (((f32) temp_r8_2 * temp_f1_2) + (f32) temp_r25);
                    M2C_FIELD(phi_r10, s16 *, 0xE) = (s16) (((f32) temp_r6 * temp_f1_2) + (f32) temp_r27);
                    M2C_FIELD(phi_r10, s16 *, 0x10) = (s16) (((f32) temp_r5_2 * temp_f1_2) + (f32) temp_r26);
                } else {
                    M2C_FIELD(phi_r10, s16 *, 0xC) = (s16) (((f32) temp_r5_3 * temp_f1_2) + (f32) temp_r4_5);
                    M2C_FIELD(phi_r10, s16 *, 0xE) = (s16) (((f32) temp_r4_6 * temp_f1_2) + (f32) temp_r5);
                    M2C_FIELD(phi_r10, s16 *, 0x10) = (s16) (((f32) temp_r0_3 * temp_f1_2) + (f32) temp_r0_2);
                }
                temp_ctr = phi_ctr - 1;
                phi_r28 += 0x14;
                phi_r11 += 0x14;
                phi_r10 += 0x14;
                phi_ctr = temp_ctr;
            } while (temp_ctr != 0);
        }
    }
    phi_r23 = 0;
    phi_r21 = &lbl_802CBFF0;
    *((s32 *) &phi_r22) = arg0;
loop_31:
    if (phi_r23 < (s16) M2C_FIELD(arg0, s16 *, 4)) {
        sp10 = M2C_FIELD(phi_r21, f32 *, 0);
        sp14 = M2C_FIELD(phi_r21, f32 *, 4);
        sp18 = M2C_FIELD(phi_r21, f32 *, 8);
        sp8 = M2C_FIELD(phi_r21, s16 *, 0xC);
        spA = M2C_FIELD(phi_r21, s16 *, 0xE);
        spC = M2C_FIELD(phi_r21, s16 *, 0x10);
        fn_800139B8(phi_r22 + 0xDC8, (s32) &sp8, 0, (s32) &sp10);
        if ((s8) M2C_FIELD(arg0 + (phi_r23 + 0x24), M2C_UNK *, 0) >= 0) {
            phi_r3 = fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        } else {
            /* add `extern f32 fn_8001475C(s32);` at file scope if retail shows a bare `bl` with no conversion */
            phi_r3 = fn_8001475C(phi_r22 + 0x708, phi_r22 + 0xDC8);
        }
        phi_r23 += 1;
        phi_r21 += 0x14;
        phi_r22 += 0x30;
        goto loop_31;
    }
    return phi_r3;
}
