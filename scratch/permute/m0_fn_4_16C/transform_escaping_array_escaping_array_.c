#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_4_bss_0;
__declspec(section ".data") extern M2C_UNK lbl_4_data_0;
__declspec(section ".data") extern s32 lbl_4_rodata_70;
__declspec(section ".data") extern f32 lbl_4_rodata_74;
__declspec(section ".data") extern f32 lbl_4_rodata_78;
__declspec(section ".data") extern f32 lbl_4_rodata_7C;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2E54;
extern volatile f32 lbl_80385B08;

s32 fn_4_16C(void) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14Arr[2]; sp14Arr[1];
    u8 spC;
    s32 sp8;
    f32 temp_f0;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_ctr_3;
    s32 temp_ctr_4;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r20;
    s32 temp_r28;
    s32 temp_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r8;
    u8 *temp_r5;
    u8 *temp_r5_2;
    void *temp_r5_3;
    u8 *temp_r6;
    u8 *temp_r6_2;
    u8 *temp_r6_3;
    u8 *temp_r6_4;
    void *temp_r6_5;
    u8 *temp_r6_6;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *temp_r8_2;
    u8 *phi_r26;
    u32 phi_r20;
    M2C_UNK *phi_r25;
    M2C_UNK *phi_r24;
    M2C_UNK *phi_r23;
    M2C_UNK *phi_r22;
    s32 phi_r3;
    u8 *phi_r21;
    M2C_UNK *phi_r8;
    s32 phi_r10;
    s32 phi_r10_2;
    s32 phi_ctr;
    s32 phi_r7;
    M2C_UNK *phi_r4;
    M2C_UNK *phi_r5;
    M2C_UNK *phi_r6;
    s32 phi_ctr_2;
    s32 *phi_r4_2;
    s32 phi_ctr_3;
    s32 phi_r3_2;
    s32 phi_r4_3;
    s32 phi_r5_2;
    s32 phi_ctr_4;
    s32 phi_r28;
    M2C_UNK *phi_r6_2;
    M2C_UNK *phi_r7_2;
    s32 phi_r28_2;

    sp20 = 0;
    sp24 = 0;
    sp28 = 0;
    sp2C = 0;
    phi_r24 = &lbl_802A2E54;
    phi_r23 = &lbl_802A2E54;
    *((s32 *) &sp8) = lbl_4_rodata_70;
    phi_r26 = &spC;
    phi_r20 = 0U;
    phi_r25 = &lbl_802A2B60;
    phi_r22 = &lbl_802A2E54;
    phi_r21 = &spC;
    phi_r28 = 0;
    phi_r28_2 = 0;
    do {
        *phi_r26 = 0;
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << phi_r20)) {
            if ((s8) M2C_FIELD(phi_r25, u8 *, 0x15) <= 0) {
                if (M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 1) {
                    if (M2C_FIELD(phi_r25, s16 *, 0x18) > 0) {
                        goto block_7;
                    }
                } else if (M2C_FIELD(phi_r25, s16 *, 0x1C) > 0) {
block_7:
                    if (fn_8001DBB8(phi_r20) != 0) {
                        goto block_8;
                    }
                }
            } else {
block_8:
                temp_r8 = M2C_FIELD(phi_r24, u8 *, 0x14);
                *phi_r26 = 1;
                if ((s8) *(&sp8 + temp_r8) == 0) {
                    temp_r28 = phi_r28_2 + 1;
                    phi_r28 = temp_r28;
                    phi_r28 = temp_r28;
                    phi_r28_2 = temp_r28;
                }
                *(&temp_r8 + sp8) = *(&temp_r8 + sp8) + 1;
                (&sp20)[temp_r8] += M2C_FIELD(phi_r23, u16 *, 0x28);
                M2C_FIELD(phi_r22, f32 *, 0x18) = (f32) M2C_FIELD(&lbl_802A2B60, f32 *, 0x160);
            }
        }
        temp_r20 = phi_r20 + 1;
        phi_r26 += 1;
        phi_r20 = (u32) temp_r20;
        phi_r25 += 0x48;
        phi_r24 += 1;
        phi_r23 += 0x74;
        phi_r22 += 4;
    } while (temp_r20 < 4);
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0)) {
        M2C_FIELD(&lbl_802A2B60, s16 *, 0x24) = (s16) (&sp20)[M2C_FIELD(&lbl_802A2E54, u8 *, 0x14)];
    }
    temp_r6 = (unsigned char *) (&lbl_802A2E54 + 1);
    temp_r7 = (unsigned char *) (&lbl_802A2B60 + 0x48);
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2)) {
        M2C_FIELD(temp_r7, s16 *, 0x24) = (s16) (&sp20)[M2C_FIELD(temp_r6, u8 *, 0x14)];
    }
    temp_r7_2 = temp_r7 + 0x48;
    temp_r6_2 = temp_r6 + 1;
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4)) {
        M2C_FIELD(temp_r7_2, s16 *, 0x24) = (s16) (&sp20)[M2C_FIELD(temp_r6_2, u8 *, 0x14)];
    }
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8)) {
        M2C_FIELD((temp_r7_2 + 0x48), s16 *, 0x24) = (s16) (&sp20)[M2C_FIELD((temp_r6_2 + 1), u8 *, 0x14)];
    }
    if (M2C_FIELD(&lbl_802A2E54, u8 *, 1) & 1) {
        if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0)) && ((s32) (M2C_FIELD(&lbl_802A2E54, u8 *, 3) - M2C_FIELD(&lbl_802A2B60, s16 *, 0x24)) <= 1)) {
            M2C_FIELD(&lbl_802A2B60, s8 *, 0x17) = 1;
        }
        temp_r6_3 = (unsigned char *) (&lbl_802A2B60 + 0x48);
        if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2)) && ((s32) (M2C_FIELD(&lbl_802A2E54, u8 *, 3) - M2C_FIELD(temp_r6_3, s16 *, 0x24)) <= 1)) {
            M2C_FIELD(temp_r6_3, s8 *, 0x17) = 1;
        }
        temp_r6_4 = temp_r6_3 + 0x48;
        if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4)) && ((s32) (M2C_FIELD(&lbl_802A2E54, u8 *, 3) - M2C_FIELD(temp_r6_4, s16 *, 0x24)) <= 1)) {
            M2C_FIELD(temp_r6_4, s8 *, 0x17) = 1;
        }
        temp_r6_5 = temp_r6_4 + 0x48;
        if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8)) && ((s32) (M2C_FIELD(&lbl_802A2E54, u8 *, 3) - M2C_FIELD(temp_r6_5, s16 *, 0x24)) <= 1)) {
            M2C_FIELD(temp_r6_5, s8 *, 0x17) = 1;
        }
    }
    if (M2C_FIELD(&lbl_802A2E54, u8 *, 1) & 4) {
        sp20 = 0;
        sp24 = 0;
        sp28 = 0;
        sp2C = 0;
        phi_r3 = 0;
        phi_r8 = &lbl_802A2E54;
        phi_ctr = 2;
        phi_r6_2 = &lbl_802A2E54;
        phi_r7_2 = &lbl_802A2E54;
        do {
            if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << phi_r3)) {
                temp_r10 = (s32) ((lbl_4_rodata_78 * M2C_FIELD(phi_r6_2, f32 *, 0x18)) + lbl_4_rodata_74) + M2C_FIELD(phi_r7_2, u16 *, 0x28);
                phi_r10 = temp_r10;
                if ((s8) M2C_FIELD(phi_r21, u8 *, 0) != 0) {
                    phi_r10 = temp_r10 + 0x3E8;
                }
                temp_r0 = M2C_FIELD(phi_r8, u8 *, 0x14);
                if ((s32) (&sp20)[temp_r0] < phi_r10) {
                    (&sp20)[temp_r0] = phi_r10;
                }
            }
            temp_r3 = phi_r3 + 1;
            temp_r7_3 = (unsigned char *) (phi_r7_2 + 0x74);
            temp_r8_2 = (unsigned char *) (phi_r8 + 1);
            temp_r6_6 = (unsigned char *) (phi_r6_2 + 4);
            if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << temp_r3)) {
                temp_r10_2 = (s32) ((lbl_4_rodata_78 * M2C_FIELD(temp_r6_6, f32 *, 0x18)) + lbl_4_rodata_74) + M2C_FIELD(temp_r7_3, u16 *, 0x28);
                phi_r10_2 = temp_r10_2;
                if ((s8) M2C_FIELD(phi_r21, u8 *, 1) != 0) {
                    phi_r10_2 = temp_r10_2 + 0x3E8;
                }
                temp_r0_2 = M2C_FIELD(temp_r8_2, u8 *, 0x14);
                if ((s32) (&sp20)[temp_r0_2] < phi_r10_2) {
                    (&sp20)[temp_r0_2] = phi_r10_2;
                }
            }
            temp_ctr = phi_ctr - 1;
            phi_r3 = temp_r3 + 1;
            phi_r21 += 2;
            phi_r8 = (int *) (temp_r8_2 + 1);
            phi_ctr = temp_ctr;
            phi_r6_2 = (int *) (temp_r6_6 + 4);
            phi_r7_2 = (int *) (temp_r7_3 + 0x74);
        } while (temp_ctr != 0);
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) {

    } else {
        if ((u8) M2C_FIELD(&lbl_4_bss_0, u8 *, 0x264) != (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 8)) {
            M2C_FIELD(&lbl_4_bss_0, u8 *, 0x264) = (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 8);
            if ((u8) M2C_FIELD(&lbl_4_bss_0, u8 *, 0x265) >= 6U) {
                M2C_FIELD(&lbl_4_bss_0, u8 *, 0x265) = 5U;
            }
            M2C_FIELD(&lbl_4_bss_0, f32 *, 0x260) = (f32) lbl_4_rodata_7C;
            temp_f0 = (f32) *((u8 *)&lbl_4_data_0 + M2C_FIELD(&lbl_4_bss_0, u8 *, 0x265));
            M2C_FIELD(&lbl_4_bss_0, u8 *, 0x265) = (u8) (M2C_FIELD(&lbl_4_bss_0, u8 *, 0x265) + 1);
            M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = temp_f0;
        }
        sp20 = 0;
        sp24 = 0;
        sp28 = 0;
        sp2C = 0;
        phi_r7 = 0;
        phi_r4 = &lbl_802A2B60;
        phi_r5 = &lbl_802A2E54;
        phi_r6 = &lbl_802A2E54;
        phi_ctr_2 = 4;
        do {
            if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << phi_r7)) {
                if (phi_r7 == (s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8)) {
                    M2C_FIELD(phi_r4, s16 *, 0x24) = 1;
                    M2C_FIELD(phi_r5, f32 *, 0x98) = (f32) (M2C_FIELD(phi_r5, f32 *, 0x98) + lbl_80385B08);
                    temp_r0_3 = M2C_FIELD(phi_r6, u8 *, 0x14);
                    (&sp20)[temp_r0_3] += 0x2A30;
                } else {
                    temp_r0_4 = M2C_FIELD(phi_r6, u8 *, 0x14);
                    M2C_FIELD(phi_r4, s16 *, 0x24) = 0;
                    (&sp20)[temp_r0_4] += (s32) M2C_FIELD(phi_r5, f32 *, 0x98);
                }
            }
            temp_ctr_2 = phi_ctr_2 - 1;
            phi_r7 += 1;
            phi_r4 += 0x48;
            phi_r5 += 0x74;
            phi_r6 += 1;
            phi_ctr_2 = temp_ctr_2;
        } while (temp_ctr_2 != 0);
    }
    memset(&sp14Arr[1], 0, 0x10);
    phi_r4_2 = &sp20;
    phi_ctr_3 = 4;
    do {
        if ((s32) phi_r4_2[0] > sp20) {
            sp14Arr[1] += 1;
        }
        if ((s32) *phi_r4_2 > sp24) {
            sp14Arr[0] += 1;
        }
        if ((s32) *phi_r4_2 > (s32) M2C_FIELD(&sp20, s32 *, 8)) {
            sp18 += 1;
        }
        if ((s32) phi_r4_2[0] > (s32) M2C_FIELD(&sp20, s32 *, 0xC)) {
            sp1C += 1;
        }
        temp_ctr_3 = phi_ctr_3 - 1;
        phi_r4_2 += 4;
        phi_ctr_3 = temp_ctr_3;
    } while (temp_ctr_3);
    phi_r3_2 = 0;
    phi_r4_3 = 0;
    phi_ctr_4 = 4;
    do {
        phi_r5_2 = 0;
        if (phi_r3_2 == sp14Arr[1]) {
            sp14Arr[1] = phi_r4_3;
            phi_r5_2 = 1;
        }
        if (phi_r3_2 == sp14Arr[0]) {
            *((s32 *) &sp14Arr[0]) = phi_r4_3;
            phi_r5_2 = 1;
        }
        if (phi_r3_2 == sp18) {
            sp18 = phi_r4_3;
            phi_r5_2 = 1;
        }
        if (phi_r3_2 == sp1C) {
            *((s32 *) &sp1C) = phi_r4_3;
            phi_r5_2 = 1;
        }
        if (phi_r5_2) {
            phi_r4_3 += 1;
        }
        temp_ctr_4 = phi_ctr_4 - 1;
        phi_r3_2 += 1;
        phi_ctr_4 = temp_ctr_4;
    } while (temp_ctr_4 != 0);
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0)) {
        M2C_FIELD(&lbl_802A2E54, s8 *, 0x10) = (s8) (&sp14Arr[1])[M2C_FIELD(&lbl_802A2E54, u8 *, 0x14)];
    }
    temp_r5 = (unsigned char *) (&lbl_802A2E54 + 1);
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2)) {
        M2C_FIELD(temp_r5, s8 *, 0x10) = (s8) (&sp14Arr[1])[M2C_FIELD(temp_r5, u8 *, 0x14)];
    }
    temp_r5_2 = temp_r5 + 1;
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4)) {
        M2C_FIELD(temp_r5_2, s8 *, 0x10) = (s8) (&sp14Arr[1])[M2C_FIELD(temp_r5_2, u8 *, 0x14)];
    }
    temp_r5_3 = temp_r5_2 + 1;
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8)) {
        M2C_FIELD(temp_r5_3, s8 *, 0x10) = (s8) (&sp14Arr[1])[M2C_FIELD(temp_r5_3, u8 *, 0x14)];
    }
    return phi_r28;
}
