#include "types.h"

extern f32 fn_80011C68();                 /* extern */
extern f32 fn_8001475C();                    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BFD8;
__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802BF908;
extern void *lbl_80385190;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;
extern const f32 lbl_803881D8;
extern const f32 lbl_803881DC;
extern const f32 lbl_803881E0;
extern const f32 lbl_803881E4;
extern const f32 lbl_803881E8;
extern const f32 lbl_803881EC;
extern const f32 lbl_803881F0;
extern const f32 lbl_80388238;

u32 fn_8007FE88(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK spAC;
    M2C_UNK sp7C;
    M2C_UNK sp4C;
    M2C_UNK sp1C;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 (*temp_r12)(u32);
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f4;
    s16 temp_r0;
    s16 temp_r10;
    s16 temp_r3;
    s16 temp_r3_2;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r26;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_5;
    s32 temp_r7;
    s32 temp_r7_3;
    s32 temp_r8;
    u32 *temp_r4_2;
    u32 temp_r3_6;
    u32 temp_ret;
    u8 temp_r3_4;
    u8 *temp_r27;
    void *temp_r3_3;
    u8 *temp_r3_5;
    void *temp_r4;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    void *temp_r5_5;
    u8 *temp_r5_6;
    u8 *temp_r5_7;
    void *temp_r5_8;
    void *temp_r6_4;
    void *temp_r7_2;
    void *temp_r8_2;
    void *temp_r9;
    s32 phi_r3;
    s32 phi_ctr;
    f32 phi_f1;
    M2C_UNK *phi_r3_2;
    u8 *phi_r4;
    u8 *phi_r5;
    s32 phi_ctr_2;
    s32 phi_r31;
    s32 phi_r29;
    s32 phi_r27;
    s32 phi_r26;
    s32 phi_r4_2;
    u32 phi_r3_3;

    phi_f1 = farg0;
    __typeof__(fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_800135E8((s32) &sp7C, arg0 + 0x324, 4, arg0 + 0x318)) __m2c_bw2;
    __typeof__(fn_80093B80((u32) ((u8 *)&lbl_802BF908 + 0x5C0), (u32) ((u8 *)&lbl_802BF908 + 0x260), M2C_FIELD(arg0, u32 *, 0x32C), phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))) __m2c_bw3;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) != 0)) {
        fn_800139B8((s32) &spAC, arg0 + 0x1E6, 4, 0);
        __m2c_bw1 = (fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        fn_80013454((*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
        sp8 = 0;
        spA = 0;
        spC = 0;
        fn_800135E8((s32) &spAC, (s32) &sp8, 4, 0);
        temp_r10 = spA + 0x8000;
        spA = temp_r10;
        temp_r27 = (u8 *)&lbl_8029B2F0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0xBC);
        M2C_FIELD(temp_r27, f32 *, 0) = sp10;
        M2C_FIELD(temp_r27, f32 *, 4) = sp14;
        M2C_FIELD(temp_r27, f32 *, 8) = sp18;
        M2C_FIELD(temp_r27, s16 *, 0xC) = sp8;
        M2C_FIELD(temp_r27, s16 *, 0xE) = temp_r10;
        M2C_FIELD(temp_r27, s16 *, 0x10) = spC;
        M2C_FIELD(temp_r27, s16 *, 0x12) = 4;
        fn_800139B8((s32) (temp_r27 + 0x2C), (s32) &sp8, 4, (s32) &sp10);
        fn_800138A0((u32) (temp_r27 + 0x5C), (u32) &sp8, 4U, (u32) &sp10, M2C_ERROR(/* Read from unset register $r7 */));
        M2C_FIELD(temp_r27, s16 *, 0x14) = 0x2AAA;
        M2C_FIELD(temp_r27, f32 *, 0x18) = (f32) lbl_803881D8;
        M2C_FIELD(temp_r27, f32 *, 0x1C) = (f32) lbl_803881DC;
        M2C_FIELD(temp_r27, f32 *, 0x24) = (f32) lbl_803881E0;
        M2C_FIELD(temp_r27, f32 *, 0x28) = (f32) lbl_803881E4;
        M2C_FIELD(temp_r27, f32 *, 0x20) = (f32) lbl_803881E8;
        temp_f31 = fn_8015F068((s16) M2C_FIELD(temp_r27, s16 *, 0x14) >> 1);
        temp_f1 = fn_8015EFD0((s16) M2C_FIELD(temp_r27, s16 *, 0x14) >> 1);
        temp_f2 = __fres(temp_f31);
        temp_f0 = __fres(temp_f1);
        temp_f4 = (lbl_803881E0 * temp_f1) / temp_f31;
        temp_f3 = __fres(temp_f4);
        M2C_FIELD(temp_r27, f32 *, 0x8C) = temp_f4;
        M2C_FIELD(temp_r27, f32 *, 0x90) = temp_f3;
        M2C_FIELD(temp_r27, f32 *, 0x94) = temp_f31;
        M2C_FIELD(temp_r27, f32 *, 0x98) = temp_f1;
        M2C_FIELD(temp_r27, f32 *, 0x9C) = temp_f2;
        M2C_FIELD(temp_r27, f32 *, 0xA0) = temp_f0;
        M2C_FIELD(lbl_80385190, s16 *, 0xB8) = (s16) (s8) M2C_FIELD(arg0, u8 *, 0x1FA);
        M2C_FIELD(lbl_80385190, s16 *, 0xBA) = (s16) (s8) M2C_FIELD(arg0, u8 *, 0x1FA);
        phi_f1 = temp_f1;
    }
    temp_r4 = (u8 *)&lbl_802BF908 + 0x9F8;
    M2C_FIELD(&lbl_802BF908, f32 *, 0x9F8) = (f32) M2C_FIELD(arg0, f32 *, 0x13C);
    M2C_FIELD(temp_r4, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x140);
    M2C_FIELD(temp_r4, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x144);
    if ((M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x20) || ((s8) M2C_FIELD(arg0, u8 *, 0x3A3) != 0)) {
        M2C_FIELD(arg0, s8 *, 0x10C) = 0;
        M2C_FIELD(arg0, s8 *, 0x10D) = 0;
        M2C_FIELD(arg0, s8 *, 0x10E) = 0;
        M2C_FIELD(arg0, s8 *, 0x10F) = 0;
        M2C_FIELD(arg0, s8 *, 0x110) = 0;
        M2C_FIELD(arg0, s8 *, 0x111) = 0;
        M2C_FIELD(arg0, s8 *, 0x112) = 0;
        M2C_FIELD(arg0, s8 *, 0x113) = 0;
        M2C_FIELD(arg0, s8 *, 0x114) = 0;
        M2C_FIELD(arg0, s8 *, 0x115) = 0;
        M2C_FIELD(arg0, s8 *, 0x128) = 0;
        M2C_FIELD(arg0, s8 *, 0x116) = 0;
        M2C_FIELD(arg0, s8 *, 0x117) = 0;
        M2C_FIELD(arg0, s8 *, 0x118) = 0;
        M2C_FIELD(arg0, s8 *, 0x119) = 0;
        M2C_FIELD(arg0, s8 *, 0x11A) = 0;
        M2C_FIELD(arg0, s8 *, 0x11B) = 0;
        M2C_FIELD(arg0, s8 *, 0x11C) = 0;
        M2C_FIELD(arg0, s8 *, 0x11D) = 0;
        M2C_FIELD(arg0, s16 *, 0x11E) = 0;
        M2C_FIELD(arg0, s16 *, 0x120) = 0;
        M2C_FIELD(arg0, s16 *, 0x122) = 0;
        M2C_FIELD(arg0, s16 *, 0x124) = 0;
        M2C_FIELD(arg0, s16 *, 0x126) = 0;
        M2C_FIELD(arg0, s16 *, 0x12C) = 0;
        M2C_FIELD(arg0, s8 *, 0x12B) = 0;
        M2C_FIELD(arg0, s8 *, 0x129) = 0;
        M2C_FIELD(arg0, s8 *, 0x12A) = 0;
    } else {
        temp_r6 = (s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x98;
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x11E);
        phi_f1 = *((u8 *)&lbl_8022BFD8 + 0x1A0 + ((s8) M2C_FIELD(arg0, u8 *, 0x136) * 4))(arg0, (u8 *)&lbl_8029A8B0 + temp_r6, &lbl_8029A8B0, temp_r6);
        if (temp_r0 > 0xEC) {
            M2C_FIELD(arg0, s16 *, 0x11E) = 0xEC;
        } else if (temp_r0 < -0xC0) {
            M2C_FIELD(arg0, s16 *, 0x11E) = -0xC0;
        }
        temp_r5 = (u8 *)&lbl_8029A8B0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x98);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x136) >= 3) {
            M2C_FIELD(arg0, s8 *, 0x118) = 0;
            M2C_FIELD(arg0, s8 *, 0x119) = 0;
        } else if ((M2C_FIELD(temp_r5, s16 *, 0x70) | (M2C_FIELD(temp_r5, s16 *, 0x6E) | (M2C_FIELD(temp_r5, s16 *, 0x58) | (M2C_FIELD(temp_r5, s16 *, 0x56) | (M2C_FIELD(temp_r5, s16 *, 0x5A) | M2C_FIELD(temp_r5, s16 *, 0x5C)))))) == 0) {
            if ((s32) M2C_FIELD(temp_r5, s32 *, 8) == 0) {
                M2C_FIELD(arg0, s8 *, 0x118) = 1;
            } else {
                M2C_FIELD(arg0, s8 *, 0x118) = 0;
            }
            if (!(M2C_FIELD(temp_r5, s32 *, 8) & 0xFFEF)) {
                M2C_FIELD(arg0, s8 *, 0x119) = 1;
            } else {
                M2C_FIELD(arg0, s8 *, 0x119) = 0;
            }
        } else {
            M2C_FIELD(arg0, s8 *, 0x118) = 0;
            M2C_FIELD(arg0, s8 *, 0x119) = 0;
        }
    }
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) != 5)) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) != 0) {
            M2C_FIELD(arg0, s8 *, 0x116) = 1;
        } else {
            M2C_FIELD(arg0, s8 *, 0x116) = 0;
        }
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x32C) != (u32) M2C_FIELD(arg0, u32 *, 0x354)) {
        phi_r3 = 0;
        phi_ctr = 6;
        do {
            temp_r6_2 = phi_r3 + 0x708;
            temp_r8 = phi_r3 + 0x738;
            temp_r5_2 = M2C_FIELD(arg0, u32 *, 0x32C) + temp_r6_2;
            temp_r7 = phi_r3 + 0x768;
            temp_r9 = M2C_FIELD(arg0, u32 *, 0x354) + temp_r6_2;
            temp_r6_3 = phi_r3 + 0x798;
            M2C_FIELD(temp_r9, s32 *, 0) = (s32) M2C_FIELD(temp_r5_2, s32 *, 0);
            M2C_FIELD(temp_r9, s32 *, 4) = (s32) M2C_FIELD(temp_r5_2, s32 *, 4);
            M2C_STRUCT_COPY(temp_r9, temp_r5_2, 0x28);
            temp_r5_3 = M2C_FIELD(arg0, u32 *, 0x32C) + temp_r8;
            temp_r8_2 = M2C_FIELD(arg0, u32 *, 0x354) + temp_r8;
            M2C_FIELD(temp_r8_2, s32 *, 0) = (s32) M2C_FIELD(temp_r5_3, s32 *, 0);
            M2C_FIELD(temp_r8_2, s32 *, 4) = (s32) M2C_FIELD(temp_r5_3, s32 *, 4);
            M2C_STRUCT_COPY(temp_r8_2, temp_r5_3, 0x28);
            temp_r5_4 = M2C_FIELD(arg0, u32 *, 0x32C) + temp_r7;
            temp_r7_2 = M2C_FIELD(arg0, u32 *, 0x354) + temp_r7;
            M2C_FIELD(temp_r7_2, s32 *, 0) = (s32) M2C_FIELD(temp_r5_4, s32 *, 0);
            M2C_FIELD(temp_r7_2, s32 *, 4) = (s32) M2C_FIELD(temp_r5_4, s32 *, 4);
            M2C_STRUCT_COPY(temp_r7_2, temp_r5_4, 0x28);
            temp_r5_5 = M2C_FIELD(arg0, u32 *, 0x32C) + temp_r6_3;
            temp_r6_4 = M2C_FIELD(arg0, u32 *, 0x354) + temp_r6_3;
            M2C_FIELD(temp_r6_4, s32 *, 0) = (s32) M2C_FIELD(temp_r5_5, s32 *, 0);
            M2C_FIELD(temp_r6_4, s32 *, 4) = (s32) M2C_FIELD(temp_r5_5, s32 *, 4);
            M2C_STRUCT_COPY(temp_r6_4, temp_r5_5, 0x28);
            temp_r7_3 = phi_r3 + 0x7C8;
            temp_r6_5 = phi_r3 + 0x7F8;
            M2C_STRUCT_COPY(M2C_FIELD(arg0, u32 *, 0x354) + temp_r7_3, M2C_FIELD(arg0, u32 *, 0x32C) + temp_r7_3, 0x30);
            M2C_STRUCT_COPY(M2C_FIELD(arg0, u32 *, 0x354) + temp_r6_5, M2C_FIELD(arg0, u32 *, 0x32C) + temp_r6_5, 0x30);
            temp_ctr = phi_ctr - 1;
            phi_r3 += 0x120;
            phi_ctr = temp_ctr;
        } while (temp_ctr != 0);
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x1FE) != 0xA) {
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x104);
        if (temp_r3_3 != NULL) {
            M2C_FIELD(temp_r3_3, f32 *, 0x218) = (f32) lbl_80388238;
        }
    }
    temp_r4_2 = M2C_FIELD(arg0, u32 **, 0x2D4);
    if ((temp_r4_2 != NULL) && ((u32) *temp_r4_2 == (u32) M2C_FIELD(arg0, u32 *, 0x2D8))) {
        fn_80014538(fn_80011C68(&sp1C, temp_r4_2 + 0x40), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
        temp_f31_2 = M2C_FIELD(arg0, f32 *, 0x13C);
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x140);
        temp_f29 = M2C_FIELD(arg0, f32 *, 0x144);
        __m2c_bw2 = (fn_800135E8((s32) &sp7C, arg0 + 0x324, 4, arg0 + 0x318));
        fn_800134B4((*( f32 *)(void *)&__m2c_bw2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_800135E8(arg0 + 0x274, arg0 + 0x154, 4, arg0 + 0x13C);
        temp_f31_3 = M2C_FIELD(arg0, f32 *, 0x13C) - temp_f31_2;
        temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x140) - temp_f30;
        temp_f29_2 = M2C_FIELD(arg0, f32 *, 0x144) - temp_f29;
        fn_800139B8((s32) &sp4C, arg0 + 0x1E0, 4, 0);
        fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_800135E8((s32) &sp4C, arg0 + 0x1E0, 4, 0);
        temp_f1_2 = fn_8001475C(arg0 + 0x2DC, &sp1C);
        M2C_FIELD(arg0, f32 *, 0x378) = (f32) (temp_f31_3 * lbl_80385AF8);
        M2C_FIELD(arg0, f32 *, 0x37C) = (f32) (temp_f30_2 * lbl_80385AF8);
        M2C_FIELD(arg0, f32 *, 0x380) = (f32) (temp_f29_2 * lbl_80385AF8);
        M2C_FIELD(arg0, f32 *, 0x318) = temp_f31_3;
        M2C_FIELD(arg0, f32 *, 0x31C) = temp_f30_2;
        M2C_FIELD(arg0, f32 *, 0x320) = temp_f29_2;
        phi_f1 = temp_f1_2;
    } else {
        M2C_FIELD(arg0, s8 *, 0x3A4) = 0;
        M2C_FIELD(arg0, f32 *, 0x378) = (f32) lbl_803881EC;
        M2C_FIELD(arg0, f32 *, 0x37C) = (f32) lbl_803881EC;
        M2C_FIELD(arg0, f32 *, 0x380) = (f32) lbl_803881EC;
    }
    temp_r12 = *((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC));
    if (temp_r12 != NULL) {
        phi_f1 = temp_r12(arg0);
    }
    temp_r3_4 = M2C_FIELD(arg0, u8 *, 0x1FE);
    phi_r3_3 = (u32) temp_r3_4;
    if (((s8) temp_r3_4 != 0) && ((s8) temp_r3_4 != 0x15)) {
        __m2c_bw3 = (fn_80093B80((u32) ((u8 *)&lbl_802BF908 + 0x5C0), (u32) ((u8 *)&lbl_802BF908 + 0x260), M2C_FIELD(arg0, u32 *, 0x32C), phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
        temp_f1_3 = (*( f32 *)(void *)&__m2c_bw3);
        if ((s16) M2C_FIELD(arg0, s16 *, 0x336) != 0) {
            fn_80093B80((u32) ((u8 *)&lbl_802BF908 + 0x5C0 + 0xD8), (u32) ((u8 *)&lbl_802BF908 + 0x260 + 0x1B0), arg0 + 0x330, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            phi_r3_2 = &lbl_8022BFD8;
            phi_r4 = (u8 *)&lbl_802BF908 + 0x5C0;
            phi_r5 = (u8 *)&lbl_802BF908 + 0x260;
            phi_ctr_2 = 0xC;
            do {
                if ((s8) M2C_FIELD(phi_r3_2, u8 *, 0) != 0) {
                    M2C_FIELD(phi_r4, s16 *, 0) = (s16) M2C_FIELD(phi_r4, s16 *, 0xD8);
                    M2C_FIELD(phi_r5, f32 *, 0) = (f32) M2C_FIELD(phi_r5, f32 *, 0x1B0);
                    M2C_FIELD(phi_r4, s16 *, 2) = (s16) M2C_FIELD(phi_r4, s16 *, 0xDA);
                    M2C_FIELD(phi_r5, f32 *, 4) = (f32) M2C_FIELD(phi_r5, f32 *, 0x1B4);
                    M2C_FIELD(phi_r4, s16 *, 4) = (s16) M2C_FIELD(phi_r4, s16 *, 0xDC);
                    M2C_FIELD(phi_r5, f32 *, 8) = (f32) M2C_FIELD(phi_r5, f32 *, 0x1B8);
                }
                temp_r3_5 = phi_r3_2 + 1;
                temp_r4_3 = phi_r4 + 6;
                temp_r5_6 = phi_r5 + 0xC;
                if ((s8) M2C_FIELD(phi_r3_2, u8 *, 1) != 0) {
                    M2C_FIELD(phi_r4, s16 *, 6) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0xD8);
                    M2C_FIELD(phi_r5, f32 *, 0xC) = (f32) M2C_FIELD(temp_r5_6, f32 *, 0x1B0);
                    M2C_FIELD(temp_r4_3, s16 *, 2) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0xDA);
                    M2C_FIELD(temp_r5_6, f32 *, 4) = (f32) M2C_FIELD(temp_r5_6, f32 *, 0x1B4);
                    M2C_FIELD(temp_r4_3, s16 *, 4) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0xDC);
                    M2C_FIELD(temp_r5_6, f32 *, 8) = (f32) M2C_FIELD(temp_r5_6, f32 *, 0x1B8);
                }
                temp_r4_4 = temp_r4_3 + 6;
                temp_r5_7 = temp_r5_6 + 0xC;
                if ((s8) M2C_FIELD(temp_r3_5, u8 *, 1) != 0) {
                    M2C_FIELD(temp_r4_3, s16 *, 6) = (s16) M2C_FIELD(temp_r4_4, s16 *, 0xD8);
                    M2C_FIELD(temp_r5_6, f32 *, 0xC) = (f32) M2C_FIELD(temp_r5_7, f32 *, 0x1B0);
                    M2C_FIELD(temp_r4_4, s16 *, 2) = (s16) M2C_FIELD(temp_r4_4, s16 *, 0xDA);
                    M2C_FIELD(temp_r5_7, f32 *, 4) = (f32) M2C_FIELD(temp_r5_7, f32 *, 0x1B4);
                    M2C_FIELD(temp_r4_4, s16 *, 4) = (s16) M2C_FIELD(temp_r4_4, s16 *, 0xDC);
                    M2C_FIELD(temp_r5_7, f32 *, 8) = (f32) M2C_FIELD(temp_r5_7, f32 *, 0x1B8);
                }
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r3_2 = temp_r3_5 + 1 + 1;
                phi_r4 = temp_r4_4 + 6;
                phi_r5 = temp_r5_7 + 0xC;
                phi_ctr_2 = temp_ctr_2;
            } while (temp_ctr_2 != 0);
        }
        if (((s8) M2C_FIELD(arg0, u8 *, 0x217) != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) == 0)) {
            temp_r5_8 = (u8 *)&lbl_802BF908 + 0x5C0;
            M2C_FIELD(temp_r5_8, s16 *, 0xC) = (s16) (M2C_FIELD(temp_r5_8, s16 *, 0xC) + M2C_FIELD(arg0, s16 *, 0x1F6));
            M2C_FIELD(temp_r5_8, s16 *, 0x10) = (s16) (M2C_FIELD(temp_r5_8, s16 *, 0x10) + M2C_FIELD(arg0, s16 *, 0x1F8));
        }
        phi_r31 = 0;
        phi_r29 = (s32) ((u8 *)&lbl_802BF908 + 0x5C0);
        phi_r27 = (s32) ((u8 *)&lbl_802BF908 + 0x260);
        phi_r26 = 0;
        do {
            fn_800139B8(M2C_FIELD(arg0, u32 *, 0x32C) + (phi_r31 + 0xDC8), phi_r29, 0, phi_r27);
            temp_r26 = phi_r26 + 1;
            phi_r31 += 0x30;
            phi_r29 += 6;
            phi_r27 += 0xC;
            phi_r26 = temp_r26;
        } while (temp_r26 < 0x24);
        temp_ret = fn_8007A8F8(arg0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
        temp_f1_4 = (*( f32 *)(void *)&(temp_ret));
        temp_r3_6 = M2C_FIELD(arg0, u32 *, 0x108);
        phi_r4_2 = (s32) (u32) (u64) temp_ret;
        if (temp_r3_6 != 0) {
            phi_r4_2 = (s32) (u32) (u64) fn_8007F82C(temp_r3_6, arg0, temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        }
        fn_8007A608(arg0, (u32) (u64) fn_800934F4((s32) M2C_FIELD(arg0, u32 *, 0x32C), phi_r4_2, M2C_ERROR(/* Read from unset register $r5 */)), M2C_ERROR(/* Read from unset register $r5 */));
        if (((s32) M2C_FIELD(arg0, u8 *, 0x1FE) != 9) || (M2C_ERROR(/* unknown instruction: cror eq, lt, eq */), ((M2C_FIELD(arg0, f32 *, 0x260) == lbl_803881EC) != 0))) {
            fn_80094624((s32) M2C_FIELD(arg0, u32 *, 0x32C));
            phi_r3_3 = fn_80094654(M2C_FIELD(arg0, f32 *, 0x35C), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        } else {
            fn_80094624((s32) M2C_FIELD(arg0, u32 *, 0x32C));
            phi_r3_3 = fn_80094654(lbl_803881EC, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x217) != 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x218) != 0) {
                temp_r3_2 = M2C_FIELD(arg0, s16 *, 0xEE);
                M2C_FIELD(arg0, s16 *, 0xEE) = (s16) -((lbl_803881F0 * lbl_80385B00) - (f32) temp_r3_2);
                phi_r3_3 = (u32) temp_r3_2;
                if ((s16) M2C_FIELD(arg0, s16 *, 0xEE) <= 0) {
                    M2C_FIELD(arg0, s16 *, 0xEE) = 0;
                    M2C_FIELD(arg0, u8 *, 0x218) = 0U;
                    return (u32) temp_r3_2;
                }
                /* Duplicate return node #66. Try simplifying control flow for better match */
                return phi_r3_3;
            }
            temp_r3 = M2C_FIELD(arg0, s16 *, 0xEE);
            M2C_FIELD(arg0, s16 *, 0xEE) = (s16) ((lbl_803881F0 * lbl_80385B00) + (f32) temp_r3);
            phi_r3_3 = (u32) temp_r3;
            if ((s16) M2C_FIELD(arg0, s16 *, 0xEE) > 0x400) {
                M2C_FIELD(arg0, s16 *, 0xEE) = 0x400;
                return (u32) temp_r3;
            }
            /* Duplicate return node #66. Try simplifying control flow for better match */
            return phi_r3_3;
        }
        M2C_FIELD(arg0, s16 *, 0xEE) = 0;
        /* Duplicate return node #66. Try simplifying control flow for better match */
        return phi_r3_3;
    }
    return phi_r3_3;
}