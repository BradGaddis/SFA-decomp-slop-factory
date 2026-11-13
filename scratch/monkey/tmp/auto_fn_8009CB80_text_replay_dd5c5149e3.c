#include "types.h"

extern M2C_UNK fn_80014854();                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020B888;
__declspec(section ".data") extern M2C_UNK lbl_8020B8A4;
__declspec(section ".data") extern M2C_UNK lbl_802346F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern s16 lbl_802BD0A0;
extern M2C_UNK lbl_80385478;
extern s8 lbl_80385E10;
extern u32 lbl_80385F8C;
extern u32 lbl_80385FA8;
extern const f32 lbl_803888B8;
extern const f32 lbl_803888BC;
extern const f32 lbl_80388958;

u32 fn_8009CB80(u32 arg0) {
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 temp_r29;
    s32 temp_r31;
    u32 temp_r3;
    u32 temp_r3_2;
    void *temp_r6;
    s32 phi_r27;
    s32 phi_r28;
    s32 phi_r29;
    u32 phi_r27_2;
    s32 phi_r29_2;
    s32 phi_r28_2;
    s32 phi_r31;
    u32 phi_r27_3;
    u8 *phi_r28_3;
    s32 phi_r29_3;

    if ((u32) lbl_80385FA8 != 0) {
        fn_8003CE84((u32) &lbl_802B2900, lbl_80385FA8);
        fn_8003CFD0((u32) &lbl_802B2900, lbl_80385FA8);
        lbl_80385FA8 = 0;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        return 0U;
    }
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x210;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B8A4;
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_8009BC40;
        M2C_FIELD(temp_r3, void (**)(), 0x24) = fn_8009BC3C;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = fn_8009B9E8;
        M2C_FIELD(temp_r3, void (**)(), 0x28) = fn_8009B9D8;
        M2C_FIELD(temp_r3, f32 *, 0x144) = (f32) lbl_803888B8;
        M2C_FIELD(temp_r3, s16 *, 0x142) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x14E) = 0;
        phi_r29 = 1;
        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0xC) {
            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 0xC) {
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 0xB) {
                    goto block_14;
                }
                M2C_FIELD(temp_r3, s16 *, 0xD0) = 1;
                M2C_FIELD(temp_r3, s16 *, 0xC8) = 1;
                M2C_FIELD(temp_r3, s16 *, 0xCA) = 1;
                M2C_FIELD(temp_r3, s16 *, 0x138) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x14C) = 3;
                lbl_802BD0A0 |= 0x800;
            } else if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 0xE) {
                M2C_FIELD(temp_r3, s16 *, 0xD0) = 0;
                M2C_FIELD(temp_r3, s16 *, 0xC8) = 0;
                M2C_FIELD(temp_r3, s16 *, 0xCA) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x138) = 1;
                fn_80089B70(0U, lbl_80388958, lbl_803888B8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_8008C074(0U, 0U, 0U, (u32) ((u8 *)&lbl_802346F0 + 0x598), lbl_803888B8);
                lbl_802BD0A0 |= 0x800;
            } else {
block_14:
                M2C_FIELD(temp_r3, s16 *, 0xD0) = 0;
                M2C_FIELD(temp_r3, s16 *, 0xC8) = 0;
                M2C_FIELD(temp_r3, s16 *, 0xCA) = 0;
                M2C_FIELD(temp_r3, s16 *, 0x138) = 0;
                fn_80089B70(0U, lbl_80388958, lbl_803888B8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_8008C074(0U, 0U, 0U, (u32) ((u8 *)&lbl_802346F0 + 0x598), lbl_803888B8);
                lbl_802BD0A0 |= 0x800;
                phi_r29 = 0;
            }
        } else {
            M2C_FIELD(temp_r3, s16 *, 0xD0) = 1;
            M2C_FIELD(temp_r3, s16 *, 0xC8) = 1;
            M2C_FIELD(temp_r3, s16 *, 0xCA) = 0;
            M2C_FIELD(temp_r3, s16 *, 0x138) = 0;
            M2C_FIELD(temp_r3, s16 *, 0x14C) = 0;
            lbl_802BD0A0 &= 0xFFFFF7FF;
        }
        M2C_FIELD(temp_r3, s8 *, 0x148) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x149) = 0;
        sp8 = 0;
        spA = 0;
        spC = 0;
        phi_r27 = 0;
        phi_r28 = (s32) &lbl_802346F0;
loop_17:
        if (phi_r27 < (s16) M2C_FIELD(temp_r3, s16 *, 0x14C)) {
            fn_8009C9B0(phi_r27, (s32) temp_r3, phi_r28, (s32) &sp8);
            phi_r27 += 1;
            phi_r28 += 0xC;
            goto loop_17;
        }
        M2C_FIELD(temp_r3, u32 *, 0x200) = 0U;
        if (phi_r29 != 0) {
            temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
            if (temp_r3_2 != 0) {
                M2C_FIELD(temp_r3_2, s16 *, 0xE) = 0xD0;
                temp_r6 = (u8 *)&lbl_802346F0 + 0x5A8;
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x1C) = &lbl_8020B888;
                M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
                M2C_FIELD(temp_r3_2, void (**)(s32), 0x2C) = fn_8009B3C0;
                M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_802346F0, f32 *, 0x5A8);
                M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(temp_r6, f32 *, 4);
                M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(temp_r6, f32 *, 8);
                M2C_FIELD(temp_r3_2, s32 *, 0x90) = (s32) M2C_FIELD(&lbl_80385478, s16 *, 0);
                M2C_FIELD(temp_r3_2, s32 *, 0x94) = (s32) M2C_FIELD(&lbl_80385478, s16 *, 2);
                M2C_FIELD(temp_r3_2, s32 *, 0x98) = (s32) M2C_FIELD(&lbl_80385478, s16 *, 4);
                fn_80014E84(temp_r3_2 + 0x40, (u32) &lbl_80385478, 4U, (u32) temp_r6);
                M2C_FIELD(temp_r3_2, s16 *, 0xC0) = fn_80067D2C(0x84U, temp_r3_2, 0U, temp_r3_2 + 0x40, 0x21FFU);
            }
            M2C_FIELD(temp_r3, u32 *, 0x200) = temp_r3_2;
        }
        lbl_80385E10 = (s8) M2C_FIELD(temp_r3, s16 *, 0x14C);
        phi_r27_2 = temp_r3;
        phi_r29_2 = (s32) ((u8 *)&lbl_802346F0 + 0x3C);
        phi_r28_2 = (s32) ((u8 *)&lbl_802346F0 + 0x24);
        phi_r31 = 0;
        do {
            fn_800139B8(phi_r27_2 + 0xD4, phi_r29_2, 4, phi_r28_2);
            temp_r31 = phi_r31 + 1;
            phi_r27_2 += 0x30;
            phi_r29_2 += 6;
            phi_r28_2 += 0xC;
            phi_r31 = temp_r31;
        } while (temp_r31 < 2);
        M2C_FIELD(temp_r3, s16 *, 0x150) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x152) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x15C) = 0;
        fn_80014854(temp_r3 + 0x1D0);
        M2C_FIELD(temp_r3, s16 *, 0xCC) = fn_80067D2C(0x14CU, temp_r3, temp_r3 + 0x1D0, 0U, 0x11FFU);
        M2C_FIELD(temp_r3, s16 *, 0xCE) = fn_80067D2C(0x14DU, temp_r3, temp_r3 + 0x1D0, 0U, 0x11FFU);
        phi_r27_3 = temp_r3;
        phi_r28_3 = (void *) temp_r3;
        phi_r29_3 = 0;
        do {
            temp_r29 = phi_r29_3 + 1;
            M2C_FIELD(phi_r28_3, s16 *, 0x13C) = fn_80067D2C(0x150U, temp_r3, phi_r27_3 + 0xD4, 0U, 0x11FFU);
            phi_r27_3 += 0x30;
            phi_r28_3 += 2;
            phi_r29_3 = temp_r29;
        } while (temp_r29 < 2);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) lbl_803888B8;
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) lbl_803888B8;
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) lbl_803888B8;
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        fn_80015A30(temp_r3 + 0x40);
        if ((s16) M2C_FIELD(temp_r3, s16 *, 0x138) != 0) {
            M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) lbl_803888BC;
        } else {
            M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) lbl_803888B8;
            fn_80067A14((u32) M2C_FIELD(temp_r3, s16 *, 0x13E), (u32) (u64) fn_80067A14((u32) M2C_FIELD(temp_r3, s16 *, 0x13C), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */)), M2C_ERROR(/* Read from unset register $r5 */));
        }
        if ((s16) M2C_FIELD(temp_r3, s16 *, 0xC8) != 0) {
            M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_803888BC;
        } else {
            M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_803888B8;
            fn_80067A14((u32) M2C_FIELD(temp_r3, s16 *, 0xCC), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        }
        if ((s16) M2C_FIELD(temp_r3, s16 *, 0xCA) != 0) {
            M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803888BC;
        } else {
            M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803888B8;
            fn_80067A14((u32) M2C_FIELD(temp_r3, s16 *, 0xCE), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        }
        M2C_FIELD(temp_r3, s16 *, 0x140) = -1;
        M2C_FIELD(temp_r3, s8 *, 0x14A) = 0;
        lbl_80385FA8 = temp_r3;
    }
    lbl_80385F8C = lbl_80385FA8;
    return temp_r3;
}