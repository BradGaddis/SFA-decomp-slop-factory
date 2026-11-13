#include "types.h"

extern M2C_UNK fn_80011CCC();                      /* extern */
extern M2C_UNK memset(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021D220;
extern void *lbl_802344D0;
__declspec(section ".data") extern M2C_UNK lbl_80234658;
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385448;
extern M2C_UNK lbl_80385450;
extern M2C_UNK lbl_80385458;
extern M2C_UNK lbl_8038545C;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern u8 lbl_80385C90;
extern s16 lbl_80385F94;
extern s16 lbl_80385F96;
extern const f32 lbl_803887A8;
extern const f32 lbl_803887AC;
extern const f32 lbl_803887B4;
extern const f32 lbl_803887C8;
extern const f32 lbl_803887D0;
extern const f64 lbl_803887E0;
extern const f32 lbl_803887E8;
extern const f32 lbl_803887F8;
extern f32 lbl_80388818;
extern f32 lbl_8038881C;
extern f32 lbl_80388820;
extern const f32 lbl_80388824;
extern const f32 lbl_80388828;
extern f32 lbl_8038882C;
extern f32 lbl_80388830;
extern f64 lbl_80388838;
extern const f32 lbl_80388840;
extern const f32 lbl_80388844;
extern const f32 lbl_80388848;
extern f32 lbl_8038884C;
extern const f32 lbl_80388850;
extern f32 lbl_80388854;
extern const f32 lbl_80388858;
extern const f32 lbl_8038885C;
extern const f32 lbl_80388860;
extern f32 lbl_80388864;

u32 fn_80098D60(u32 arg0) {
    M2C_UNK spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    M2C_UNK sp8C;
    s8 sp8A;
    s16 sp88;
    s32 sp84;
    s8 sp80;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    u32 sp60;
    s8 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    u32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp24;
    f32 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f23_4;
    f32 temp_f23_5;
    f32 temp_f23_6;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f25_4;
    f32 temp_f25_5;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    s16 temp_r0;
    s16 temp_r31;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r3_5;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r4_3;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r0_2;
    s32 temp_r27;
    s32 temp_r3_6;
    u32 temp_r3;
    u8 temp_r0_3;
    u8 temp_r0_4;
    void *temp_r28;
    M2C_UNK *phi_r27;
    f32 phi_f23;
    f32 phi_f25;
    f32 phi_f23_2;
    f64 phi_f0;
    void **phi_r29;
    s32 phi_r27_2;
    u32 phi_r6;
    s32 phi_r5;
    u8 *phi_r6_2;
    s32 phi_ctr;
    s8 phi_r29_2;
    s32 phi_r5_2;
    u8 *phi_r6_3;
    s32 phi_ctr_2;
    s32 phi_r29_3;
    f32 phi_f28;
    f32 phi_f27;
    f32 phi_f4;
    f32 phi_f5;
    f32 phi_f4_2;
    u32 phi_f1;
    s32 phi_r4;
    s32 phi_r4_2;
    f32 phi_f4_3;

    temp_f26 = lbl_80385B00;
    temp_f24 = temp_f26 * temp_f26;
    temp_r3 = fn_8001DBB8(0U);
    phi_r27 = &lbl_8021D220;
    __typeof__(fn_800135E8((s32) &sp8C, (s32) &sp10, 4, (s32) &sp30)) __m2c_bw1;
    f32 __m2c_bw2;
    __typeof__(fn_8003CFD0((u32) &lbl_802B2900, arg0)) __m2c_bw3;
    f32 __m2c_bw4;
    __typeof__(fn_8003CFD0((u32) &lbl_802B2900, arg0)) __m2c_bw5;
    f32 __m2c_bw6;
    f32 __m2c_bw7;
    __typeof__(fn_800FE83C((s32) M2C_FIELD(arg0, s16 *, 0x11A), 0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */))) __m2c_bw8;
    f32 __m2c_bw9;
    __typeof__(fn_8003CFD0((u32) &lbl_802B2900, arg0)) __m2c_bw10;
    if (temp_r3 != 0) {
        phi_r27 = temp_r3 + 0x13C;
    }
    temp_f30 = M2C_FIELD(phi_r27, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x104);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x100);
    temp_f31 = M2C_FIELD(phi_r27, f32 *, 0) - temp_f1;
    temp_f4 = M2C_FIELD(phi_r27, f32 *, 8);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x108);
    temp_f28 = temp_f1 - M2C_FIELD(arg0, f32 *, 0x154);
    temp_f29 = temp_f4 - temp_f3;
    temp_f27 = temp_f3 - M2C_FIELD(arg0, f32 *, 0x15C);
    temp_f2 = (temp_f29 * temp_f29) + ((temp_f31 * temp_f31) + (temp_f30 * temp_f30));
    temp_f1_2 = (temp_f28 * temp_f28) + (temp_f27 * temp_f27);
    temp_f3_2 = (f32) __frsqrte(temp_f2);
    temp_f23 = temp_f2 * temp_f3_2;
    temp_f31_2 = temp_f31 * temp_f3_2;
    temp_f30_2 = temp_f30 * temp_f3_2;
    temp_f29_2 = temp_f29 * temp_f3_2;
    if (temp_f1_2 > lbl_803887AC) {
        temp_f0 = (f32) __frsqrte(temp_f1_2);
        phi_f28 = temp_f28 * temp_f0;
        phi_f27 = temp_f27 * temp_f0;
    } else {
        phi_f28 = lbl_803887AC;
        phi_f27 = lbl_803887A8;
    }
    fn_80089D18((u32) &sp24, arg0 + 0x100, temp_f1_2, temp_f2, temp_f3_2, temp_f4);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x17A);
    if ((u32) temp_r0 <= 8U) {
        switch (temp_r0) {
        case 0:
            temp_f23_2 = lbl_803887B4 * temp_f24 * M2C_FIELD(arg0, f32 *, 0x168);
            phi_f23 = temp_f23_2;
            if (M2C_FIELD(arg0, s32 *, 0) & 1) {
                phi_f23 = -temp_f23_2;
            }
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((phi_f23 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 2)) + M2C_FIELD(arg0, f32 *, 0x10C));
            temp_f23_3 = lbl_80388818 * temp_f24;
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((phi_f23 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 2)) + M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f23_3 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x170) * 4)) + M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_8038881C * temp_f24 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 3)) + M2C_FIELD(arg0, f32 *, 0x110));
            if ((s32) M2C_FIELD(arg0, s32 *, 0x16C) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x11E) = (s16) ((fn_80015AFC(3) - 0x80) * 8);
                M2C_FIELD(arg0, s16 *, 0x120) = (s16) ((fn_80015AFC(3) - 0x80) * 0x10);
                M2C_FIELD(arg0, s16 *, 0x122) = (s16) ((fn_80015AFC(3) - 0x80) * 4);
                if ((s16) M2C_FIELD(arg0, s16 *, 0x178) == 0) {
                    M2C_FIELD(arg0, s16 *, 0x17A) = 1;
                } else {
                    M2C_FIELD(arg0, s16 *, 0x17A) = 4;
                }
                M2C_FIELD(arg0, s32 *, 0x16C) = 0x70800;
                fn_8001F4C0((void *) arg0, (s32) (u16) M2C_FIELD(((u8 *)&lbl_80234658 + (M2C_FIELD(arg0, s16 *, 0x176) * 8)), s32 *, 4));
            }
            goto block_75;
        case 1:
            temp_f25 = lbl_803887C8 * temp_f24 * M2C_FIELD(arg0, f32 *, 0x168);
            phi_f25 = temp_f25;
            if (M2C_FIELD(arg0, s32 *, 0) & 1) {
                phi_f25 = -temp_f25;
            }
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((phi_f25 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 2)) + M2C_FIELD(arg0, f32 *, 0x10C));
            temp_f25_2 = lbl_803887B4 * temp_f24;
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((phi_f25 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 2)) + M2C_FIELD(arg0, f32 *, 0x114));
            temp_f25_3 = lbl_80388820 * temp_f24;
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f25_2 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x170) * 4)) + M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f25_3 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 3)) + M2C_FIELD(arg0, f32 *, 0x110));
            temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x182);
            M2C_FIELD(arg0, s16 *, 0x182) = (s16) ((M2C_FIELD(arg0, f32 *, 0x168) * (lbl_80385B00 * (lbl_803887B4 * ((lbl_80388824 * (lbl_803887A8 + fn_8015F068(M2C_FIELD(arg0, s32 *, 0x170) * 2))) - (f32) temp_r3_2)))) + (f32) temp_r3_2);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x16C) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x17A) = 6;
                M2C_FIELD(arg0, s16 *, 0xC8) = 0;
                M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
                M2C_FIELD(arg0, s32 *, 0x16C) = 0x3C00;
            } else {
                temp_f25_4 = (M2C_FIELD(&lbl_8029B2F0, f32 *, 0x4C) * temp_f29_2) + ((M2C_FIELD(&lbl_8029B2F0, f32 *, 0x44) * temp_f31_2) + (M2C_FIELD(&lbl_8029B2F0, f32 *, 0x48) * temp_f30_2));
                if ((temp_f25_4 > fn_8015EFD0((s16) M2C_FIELD(&lbl_8029B2F0, s16 *, 0x14) >> 1)) && (temp_f23 > lbl_80388828) && (temp_f23 < lbl_8038882C)) {
                    M2C_FIELD(arg0, s16 *, 0x11E) = 0;
                    M2C_FIELD(arg0, s16 *, 0x120) = 0;
                    M2C_FIELD(arg0, s16 *, 0x122) = 0;
                    M2C_FIELD(arg0, s16 *, 0x17A) = 3;
                }
            }
            goto block_75;
        case 2:
            temp_f23_4 = lbl_803887C8 * temp_f24 * M2C_FIELD(arg0, f32 *, 0x168);
            phi_f23_2 = temp_f23_4;
            if (M2C_FIELD(arg0, s32 *, 0) & 1) {
                phi_f23_2 = -temp_f23_4;
            }
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((phi_f23_2 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 2)) + M2C_FIELD(arg0, f32 *, 0x10C));
            temp_f23_5 = lbl_803887B4 * temp_f24;
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((phi_f23_2 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 2)) + M2C_FIELD(arg0, f32 *, 0x114));
            temp_f23_6 = lbl_80388820 * temp_f24;
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f23_5 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x170) * 4)) + M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f23_6 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 3)) + M2C_FIELD(arg0, f32 *, 0x110));
            temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x182);
            M2C_FIELD(arg0, s16 *, 0x182) = (s16) ((M2C_FIELD(arg0, f32 *, 0x168) * (lbl_80385B00 * (lbl_803887B4 * ((lbl_80388824 * (lbl_803887A8 + fn_8015F068(M2C_FIELD(arg0, s32 *, 0x170) * 2))) - (f32) temp_r3_3)))) + (f32) temp_r3_3);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x16C) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x17A) = 6;
                M2C_FIELD(arg0, s16 *, 0xC8) = 0;
                M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
                M2C_FIELD(arg0, s32 *, 0x16C) = 0x3C00;
            }
            goto block_75;
        case 3:
            temp_f25_5 = lbl_80388820 * temp_f24;
            temp_f2_2 = lbl_80388830 * temp_f24 * M2C_FIELD(arg0, f32 *, 0x168);
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f31_2 * temp_f2_2) + M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f30_2 * temp_f2_2) + M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((temp_f29_2 * temp_f2_2) + M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f25_5 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 2)) + M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f25_5 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 3)) + M2C_FIELD(arg0, f32 *, 0x110));
            temp_f3_3 = (temp_f31_2 * temp_f31_2) + (temp_f29_2 * temp_f29_2);
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((temp_f25_5 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 2)) + M2C_FIELD(arg0, f32 *, 0x114));
            if (lbl_803887AC == temp_f3_3) {
                phi_f0 = lbl_80388838;
            } else {
                phi_f0 = (f64) temp_f3_3 * __frsqrte(temp_f3_3);
            }
            M2C_FIELD(arg0, s16 *, 0x11E) = (s16) (M2C_FIELD(arg0, f32 *, 0x168) * (temp_f24 * (lbl_803887B4 * (f32) (s16) (fn_8015F1BC(-temp_f30_2, (f32) phi_f0, temp_f3_3) - M2C_FIELD(arg0, s16 *, 0x118)))));
            M2C_FIELD(arg0, s16 *, 0x120) = (s16) (M2C_FIELD(arg0, f32 *, 0x168) * (temp_f24 * (lbl_803887B4 * (f32) (s16) (fn_8015F1BC(temp_f31_2, temp_f29_2, (f32) lbl_803887E0) - M2C_FIELD(arg0, s16 *, 0x11A)))));
            temp_r4 = M2C_FIELD(arg0, s16 *, 0x182);
            M2C_FIELD(arg0, s16 *, 0x182) = (s16) ((M2C_FIELD(arg0, f32 *, 0x168) * (lbl_80385B00 * (lbl_803887B4 * (((lbl_80388844 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x170) * 0x10)) + lbl_80388840) - (f32) temp_r4)))) + (f32) temp_r4);
            if (((((M2C_FIELD(&lbl_8029B2F0, f32 *, 0x4C) * temp_f29_2) + ((M2C_FIELD(&lbl_8029B2F0, f32 *, 0x44) * temp_f31_2) + (M2C_FIELD(&lbl_8029B2F0, f32 *, 0x48) * temp_f30_2))) * temp_f23) < lbl_80388848) || (temp_f23 < M2C_FIELD(arg0, f32 *, 0x164)) || (temp_f23 > lbl_8038884C)) {
                if (temp_f23 < M2C_FIELD(arg0, f32 *, 0x164)) {
                    fn_8001F670(arg0, (u32) *((u8 *)&lbl_80385448 + (M2C_FIELD(arg0, s16 *, 0x176) * 2)));
                }
                M2C_FIELD(arg0, s16 *, 0x11E) = (s16) ((fn_80015AFC(3) - 0x80) * 8);
                M2C_FIELD(arg0, s16 *, 0x120) = (s16) ((fn_80015AFC(3) - 0x80) * 0x10);
                M2C_FIELD(arg0, s16 *, 0x122) = (s16) ((fn_80015AFC(3) - 0x80) * 4);
                M2C_FIELD(arg0, s16 *, 0x17A) = 1;
            }
            goto block_75;
        case 4:
            temp_f1_3 = lbl_803887F8 * temp_f24 * M2C_FIELD(arg0, f32 *, 0x168);
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f31_2 * temp_f1_3) + M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f30_2 * temp_f1_3) + M2C_FIELD(arg0, f32 *, 0x110));
            if (temp_f23 < M2C_FIELD(arg0, f32 *, 0x164)) {
                fn_8001F670(arg0, (u32) *((u8 *)&lbl_80385448 + (M2C_FIELD(arg0, s16 *, 0x176) * 2)));
                M2C_FIELD(arg0, s16 *, 0x17A) = 5;
            }
            phi_r29 = &lbl_802344D0;
            phi_r27_2 = 0;
            do {
                temp_r28 = *phi_r29;
                if (temp_r28 != NULL) {
                    temp_f0_2 = M2C_FIELD(temp_r28, f32 *, 0x70) - M2C_FIELD(arg0, f32 *, 0x100);
                    sp30 = temp_f0_2;
                    temp_f0_3 = M2C_FIELD(temp_r28, f32 *, 0x74) - M2C_FIELD(arg0, f32 *, 0x104);
                    sp34 = temp_f0_3;
                    temp_f1_4 = M2C_FIELD(temp_r28, f32 *, 0x78) - M2C_FIELD(arg0, f32 *, 0x108);
                    sp38 = temp_f1_4;
                    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x164);
                    if (((temp_f1_4 * temp_f1_4) + ((temp_f0_2 * temp_f0_2) + (temp_f0_3 * temp_f0_3))) < (temp_f2_3 * temp_f2_3)) {
                        temp_r31 = *((u8 *)&lbl_80385448 + (M2C_FIELD(arg0, s16 *, 0x176) * 2));
                        if (temp_r28 != NULL) {
                            memset(&sp60, 0, 0x2C);
                            sp84 = 0x70;
                            sp60 = arg0;
                            sp80 = 1;
                            sp64 = M2C_FIELD(arg0, f32 *, 0x70);
                            sp68 = M2C_FIELD(arg0, f32 *, 0x74);
                            temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x78);
                            sp6C = temp_f1_5;
                            sp70 = lbl_803887A8;
                            sp88 = temp_r31;
                            sp8A = 5;
                            memset(&sp3C, 0, 0x24, 1, temp_f1_5);
                            sp3C = (u32) temp_r28;
                            sp40 = lbl_803887A8;
                            sp44 = M2C_FIELD(arg0, f32 *, 0x70);
                            sp48 = M2C_FIELD(arg0, f32 *, 0x74);
                            sp4C = M2C_FIELD(arg0, f32 *, 0x78);
                            sp50 = lbl_803887AC;
                            sp54 = lbl_803887A8;
                            sp58 = lbl_803887AC;
                            sp5C = 0x1E;
                            fn_80025960((s32) &sp60, (s32) &sp3C);
                        }
                    }
                }
                temp_r27 = phi_r27_2 + 1;
                phi_r29 += 4;
                phi_r27_2 = temp_r27;
            } while (temp_r27 < 4);
            goto block_75;
        case 7:
            if (((s32) M2C_FIELD(arg0, s32 *, 0x16C) > 0) && ((s16) M2C_FIELD(arg0, s16 *, 0x17E) > 0)) {
                if ((s16) lbl_80385F96 < 0x32) {
                    sp10 = 0;
                    sp12 = 0;
                    sp14 = 0;
                    fn_800139B8((s32) &sp8C, (s32) ((u8 *)&lbl_80234658 + 0x44 + (M2C_FIELD(arg0, s16 *, 0x180) * 6)), 0, 0);
                    fn_80013454(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                    spB0 = sp18;
                    spB4 = sp1C;
                    spB8 = sp20;
                    fn_800134B4(sp1C, sp18, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    __m2c_bw1 = (fn_800135E8((s32) &sp8C, (s32) &sp10, 4, (s32) &sp30));
                    fn_80099F6C(M2C_FIELD(arg0, u32 *, 0x10), (u32) &sp30, (u32) &sp10, arg0 + 0x10C, M2C_FIELD(arg0, s16 *, 0x176) + 1, (*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                }
                M2C_FIELD(arg0, s16 *, 0x17E) = (s16) (M2C_FIELD(arg0, s16 *, 0x17E) - 1);
                M2C_FIELD(arg0, s16 *, 0x180) = (s16) (M2C_FIELD(arg0, s16 *, 0x180) + 1);
            }
            /* fallthrough */
        case 8:
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x16C);
            if (temp_r0_2 > 0) {
                if (temp_r0_2 == 0x3C00) {
                    phi_r6 = 0xB4U;
                    if ((s16) M2C_FIELD(arg0, s16 *, 0x17A) == 7) {
                        phi_r6 = 0xB3U;
                    }
                    fn_800D335C((u32) &sp8, 0U, 0U, phi_r6, arg0 + 0x100, 0U, 0U, 1U, lbl_803887E8);
                    fn_8009145C(0x38U, arg0 + 0x100, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803887A8, lbl_803887AC);
                }
                goto block_75;
            }
            if (((s16) M2C_FIELD(arg0, s16 *, 0x17A) != 7) || ((s16) M2C_FIELD(arg0, s16 *, 0x176) == 2)) {
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1E) {
                    temp_r4_2 = lbl_80385F94 + 1;
                    lbl_80385F94 = temp_r4_2;
                    phi_r29_2 = -1;
                    if (temp_r4_2 >= (s8) *((u8 *)&lbl_80385458 + lbl_80385C90)) {
                        phi_r5 = (s32) fn_80015AFC(3);
                        phi_r6_2 = (u8 *)&lbl_80234658 + 0x24 + (lbl_80385C90 * 5);
                        phi_ctr = 5;
                        phi_r4 = 0;
loop_59:
                        temp_r0_3 = *phi_r6_2;
                        if (phi_r5 < (s8) temp_r0_3) {
                            phi_r29_2 = (s8) *((u8 *)&lbl_80385450 + phi_r4);
                        } else {
                            temp_ctr = phi_ctr - 1;
                            phi_r5 -= (s8) temp_r0_3;
                            phi_r6_2 += 1;
                            phi_ctr = temp_ctr;
                            phi_r4 += 1;
                            if (temp_ctr != 0) {
                                goto loop_59;
                            }
                        }
                    }
                    if (phi_r29_2 > 0) {
                        fn_80022D38(arg0 + 0x80, (s32) (u8) phi_r29_2);
                        lbl_80385F94 = 0;
                    }
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1F) {
                    temp_r4_3 = lbl_80385F94 + 1;
                    lbl_80385F94 = temp_r4_3;
                    phi_r29_3 = -1;
                    if (temp_r4_3 >= (s8) *((u8 *)&lbl_8038545C + lbl_80385C90)) {
                        phi_r5_2 = (s32) fn_80015AFC(3);
                        phi_r6_3 = (u8 *)&lbl_80234658 + 0x24 + (lbl_80385C90 * 5);
                        phi_ctr_2 = 5;
                        phi_r4_2 = 0;
loop_67:
                        temp_r0_4 = *phi_r6_3;
                        if (phi_r5_2 < (s8) temp_r0_4) {
                            phi_r29_3 = (s32) (s8) *((u8 *)&lbl_80385450 + phi_r4_2);
                        } else {
                            temp_ctr_2 = phi_ctr_2 - 1;
                            phi_r5_2 -= (s8) temp_r0_4;
                            phi_r6_3 += 1;
                            phi_ctr_2 = temp_ctr_2;
                            phi_r4_2 += 1;
                            if (temp_ctr_2 != 0) {
                                goto loop_67;
                            }
                        }
                    }
                    if (phi_r29_3 > 0) {
                        fn_8005E564((s32) M2C_FIELD(arg0, u32 *, 0x10), arg0 + 0x80, phi_r29_3);
                        lbl_80385F94 = 0;
                    }
                }
            }
            __m2c_bw3 = (fn_8003CFD0((u32) &lbl_802B2900, arg0));
            __m2c_bw2 = ((*( f32 *)(void *)&__m2c_bw3));
            return (*( u32 *)(void *)&__m2c_bw2);
        case 6:
            if ((s32) M2C_FIELD(arg0, s32 *, 0x16C) <= 0) {
                __m2c_bw5 = (fn_8003CFD0((u32) &lbl_802B2900, arg0));
                __m2c_bw4 = ((*( f32 *)(void *)&__m2c_bw5));
                return (*( u32 *)(void *)&__m2c_bw4);
            }
            goto block_75;
        }
    } else {
    case 5:
block_75:
        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
            if ((s16) M2C_FIELD(arg0, s16 *, 0x178) == 0) {
                temp_f2_4 = lbl_8038881C * -M2C_FIELD(arg0, f32 *, 0x168) * temp_f24;
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((phi_f28 * temp_f2_4) + M2C_FIELD(arg0, f32 *, 0x10C));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((phi_f27 * temp_f2_4) + M2C_FIELD(arg0, f32 *, 0x114));
                temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x104);
                phi_f4 = lbl_803887AC;
                if (temp_f1_6 > lbl_80388850) {
                    phi_f4 = lbl_803887B4 * (lbl_80388850 - temp_f1_6) * temp_f26;
                } else if (temp_f1_6 < lbl_80388854) {
                    temp_f4_2 = lbl_803887B4 * (lbl_80388854 - temp_f1_6);
                    phi_f4_3 = temp_f4_2;
                    if (temp_f4_2 > lbl_803887C8) {
                        phi_f4_3 = lbl_803887C8;
                    }
                    phi_f4 = phi_f4_3 * temp_f26;
                }
                temp_f3_4 = lbl_8038885C * temp_f26;
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + phi_f4);
                temp_f2_5 = lbl_80388858 * M2C_FIELD(arg0, f32 *, 0x168) * temp_f26;
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((sp24 * temp_f2_5) + M2C_FIELD(arg0, f32 *, 0x10C));
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((sp28 * temp_f2_5) + M2C_FIELD(arg0, f32 *, 0x110));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((sp2C * temp_f2_5) + M2C_FIELD(arg0, f32 *, 0x114));
                temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x10C);
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f0_4 * temp_f3_4) + temp_f0_4);
                temp_f0_5 = M2C_FIELD(arg0, f32 *, 0x110);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f0_5 * temp_f3_4) + temp_f0_5);
                temp_f0_6 = M2C_FIELD(arg0, f32 *, 0x114);
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((temp_f0_6 * temp_f3_4) + temp_f0_6);
            } else {
                temp_f2_6 = M2C_FIELD(arg0, f32 *, 0x100) - M2C_FIELD(arg0, f32 *, 0x154);
                sp30 = temp_f2_6;
                sp34 = M2C_FIELD(arg0, f32 *, 0x104) - M2C_FIELD(arg0, f32 *, 0x158);
                sp38 = M2C_FIELD(arg0, f32 *, 0x108) - M2C_FIELD(arg0, f32 *, 0x15C);
                temp_f0_7 = M2C_FIELD(arg0, f32 *, 0x160);
                phi_f5 = lbl_803887AC;
                if (temp_f2_6 > temp_f0_7) {
                    phi_f5 = temp_f26 * (lbl_80388860 * (temp_f0_7 - temp_f2_6));
                } else {
                    temp_f0_8 = -temp_f0_7;
                    if (temp_f2_6 < temp_f0_8) {
                        phi_f5 = temp_f26 * (lbl_80388860 * (temp_f0_8 - temp_f2_6));
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) (M2C_FIELD(arg0, f32 *, 0x10C) + (phi_f5 * (lbl_803887A8 + (f32) lbl_80385C90)));
                temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x160);
                phi_f4_2 = lbl_803887AC;
                if (sp34 > temp_f1_7) {
                    phi_f4_2 = temp_f26 * (lbl_80388860 * (temp_f1_7 - sp34));
                } else {
                    temp_f1_8 = -temp_f1_7;
                    if (sp34 < temp_f1_8) {
                        phi_f4_2 = temp_f26 * (lbl_80388860 * (temp_f1_8 - sp34));
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + (phi_f4_2 * (lbl_803887A8 + (f32) lbl_80385C90)));
                if ((s16) M2C_FIELD(arg0, s16 *, 0x17A) == 0) {
                    sp30 = M2C_FIELD(arg0, f32 *, 0x10C);
                    sp34 = M2C_FIELD(arg0, f32 *, 0x110);
                    sp38 = M2C_FIELD(arg0, f32 *, 0x114);
                } else {
                    temp_f4_3 = lbl_80388858 * temp_f26;
                    sp30 = -((sp24 * temp_f4_3) - M2C_FIELD(arg0, f32 *, 0x10C));
                    sp34 = -((sp28 * temp_f4_3) - M2C_FIELD(arg0, f32 *, 0x110));
                    sp38 = -((sp2C * temp_f4_3) - M2C_FIELD(arg0, f32 *, 0x114));
                }
                temp_f2_7 = lbl_803887D0 * M2C_FIELD(arg0, f32 *, 0x168) * temp_f26;
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((sp30 * temp_f2_7) + M2C_FIELD(arg0, f32 *, 0x10C));
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((sp34 * temp_f2_7) + M2C_FIELD(arg0, f32 *, 0x110));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((sp38 * temp_f2_7) + M2C_FIELD(arg0, f32 *, 0x114));
            }
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x108) = (f32) (M2C_FIELD(arg0, f32 *, 0x108) + M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, s16 *, 0x118) = (s16) (M2C_FIELD(arg0, s16 *, 0x118) + M2C_FIELD(arg0, s16 *, 0x11E));
            M2C_FIELD(arg0, s16 *, 0x11A) = (s16) (M2C_FIELD(arg0, s16 *, 0x11A) + M2C_FIELD(arg0, s16 *, 0x120));
            M2C_FIELD(arg0, s16 *, 0x11C) = (s16) (M2C_FIELD(arg0, s16 *, 0x11C) + M2C_FIELD(arg0, s16 *, 0x122));
        }
        fn_800139B8(arg0 + 0x124, arg0 + 0x118, 4, arg0 + 0x100);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x108);
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s16 *, 0x118);
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s16 *, 0x11A);
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s16 *, 0x11C);
        fn_80011CCC(arg0 + 0x40, arg0 + 0x124);
        __m2c_bw6 = (fn_80065284(arg0 + 0x100, (u32) &spBC, 0U, 0x20U, M2C_FIELD(arg0, f32 *, 0x164)));
        temp_f1_9 = (*( f32 *)(void *)&__m2c_bw6);
        phi_f1 = (*( u32 *)(void *)&(temp_f1_9));
        if (temp_f1_9 > lbl_803887AC) {
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) ((spC4 * temp_f1_9) + M2C_FIELD(arg0, f32 *, 0x100));
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) ((spC8 * temp_f1_9) + M2C_FIELD(arg0, f32 *, 0x104));
            M2C_FIELD(arg0, f32 *, 0x108) = (f32) ((spCC * temp_f1_9) + M2C_FIELD(arg0, f32 *, 0x108));
            temp_f5 = M2C_FIELD(arg0, f32 *, 0x10C);
            temp_f2_8 = (M2C_FIELD(arg0, f32 *, 0x114) * spCC) + ((temp_f5 * spC4) + (M2C_FIELD(arg0, f32 *, 0x110) * spC8));
            phi_f1 = (*( u32 *)(void *)&(spCC));
            if (temp_f2_8 < lbl_803887AC) {
                temp_f2_9 = temp_f2_8 * lbl_80388864;
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((spC4 * temp_f2_9) + temp_f5);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((spC8 * temp_f2_9) + M2C_FIELD(arg0, f32 *, 0x110));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((spCC * temp_f2_9) + M2C_FIELD(arg0, f32 *, 0x114));
                phi_f1 = (*( u32 *)(void *)&(spCC));
            }
        }
        temp_r3_4 = M2C_FIELD(arg0, s16 *, 0x174);
        if (temp_r3_4 > 0) {
            M2C_FIELD(arg0, s16 *, 0x174) = (s16) (temp_r3_4 - ((s32) lbl_80385AFC >> 8));
            if ((s16) M2C_FIELD(arg0, s16 *, 0x174) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x174) = 0;
            }
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x17A) < 7) {
            __m2c_bw8 = (fn_800FE83C((s32) M2C_FIELD(arg0, s16 *, 0x11A), 0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)));
            __m2c_bw7 = ((*( f32 *)(void *)&__m2c_bw8));
            phi_f1 = (*( u32 *)(void *)&__m2c_bw7);
        }
        temp_r3_5 = M2C_FIELD(arg0, s16 *, 0x17C);
        if (temp_r3_5 > 0) {
            M2C_FIELD(arg0, s16 *, 0x17C) = (s16) (temp_r3_5 - lbl_80385AFC);
            if ((s16) M2C_FIELD(arg0, s16 *, 0x17C) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x17C) = 0;
            }
        }
        temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x16C);
        if (temp_r3_6 > 0) {
            M2C_FIELD(arg0, s32 *, 0x16C) = (s32) (temp_r3_6 - lbl_80385AFC);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x16C) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x16C) = 0;
            }
        }
        M2C_FIELD(arg0, s32 *, 0x170) = (s32) (M2C_FIELD(arg0, s32 *, 0x170) + lbl_80385AFC);
        if ((s16) M2C_FIELD(arg0, s16 *, 0x178) == 1) {
            sp30 = M2C_FIELD(arg0, f32 *, 0x100) - M2C_FIELD(&lbl_8029B2F0, f32 *, 0x50);
            sp34 = M2C_FIELD(arg0, f32 *, 0x104) - M2C_FIELD(&lbl_8029B2F0, f32 *, 0x54);
            sp38 = M2C_FIELD(arg0, f32 *, 0x108) - M2C_FIELD(&lbl_8029B2F0, f32 *, 0x58);
            fn_80013160(&sp30, &sp30, (u8 *)&lbl_8029B2F0 + 0x2C);
            phi_f1 = (*( u32 *)(void *)&(sp38));
            if (sp38 > lbl_8038882C) {
                __m2c_bw10 = (fn_8003CFD0((u32) &lbl_802B2900, arg0));
                __m2c_bw9 = ((*( f32 *)(void *)&__m2c_bw10));
                phi_f1 = (*( u32 *)(void *)&__m2c_bw9);
            }
        }
        return phi_f1;
    }
}