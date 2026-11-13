#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_80387A98;

u32 fn_80058FB0(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_ctr;
    u32 temp_ctr_2;
    u32 temp_r0;
    u32 temp_r5;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;
    u8 *phi_r4;
    u8 *phi_r3;
    u32 phi_ctr;
    u8 *phi_r4_2;
    u8 *phi_r3_2;
    u32 phi_ctr_2;
    u32 phi_r3_3;
    u32 phi_r5;

    phi_r4 = (void *) arg1;
    phi_r3 = (void *) arg0;
    phi_r4_2 = (void *) arg1;
    phi_r3_2 = (void *) arg0;
    phi_r3_3 = arg0;
    phi_r5 = arg2;
    if ((s32) arg2 > 0) {
        temp_r0 = arg2 >> 1U;
        phi_ctr = temp_r0;
        if (temp_r0 != 0) {
            do {
                M2C_FIELD(phi_r3, s32 *, 0x44) = (s32) (M2C_FIELD(phi_r4, s32 *, 0) | 0x10000000);
                M2C_FIELD(phi_r3, f32 *, 0) = (f32) M2C_FIELD(phi_r4, f32 *, 4);
                M2C_FIELD(phi_r3, f32 *, 4) = (f32) M2C_FIELD(phi_r4, f32 *, 8);
                M2C_FIELD(phi_r3, f32 *, 8) = (f32) M2C_FIELD(phi_r4, f32 *, 0xC);
                M2C_FIELD(phi_r3, f32 *, 0x10) = (f32) M2C_FIELD(phi_r4, f32 *, 0x10);
                M2C_FIELD(phi_r3, f32 *, 0x14) = (f32) M2C_FIELD(phi_r4, f32 *, 0x14);
                M2C_FIELD(phi_r3, f32 *, 0x18) = (f32) M2C_FIELD(phi_r4, f32 *, 0x18);
                M2C_FIELD(phi_r3, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r4, f32 *, 0x1C);
                M2C_FIELD(phi_r3, f32 *, 0x20) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, f32 *, 0x24) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, s32 *, 0x28) = 0;
                M2C_FIELD(phi_r3, s32 *, 0x2C) = 4;
                M2C_FIELD(phi_r3, f32 *, 0x30) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, f32 *, 0x34) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, f32 *, 0x38) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, f32 *, 0x3C) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, s32 *, 0x40) = (s32) M2C_ERROR(/* Read from unset register $r6 */);
                M2C_FIELD(phi_r3, s32 *, 0x94) = (s32) (M2C_FIELD(phi_r4, s32 *, 0x20) | 0x10000000);
                M2C_FIELD(phi_r3, f32 *, 0x50) = (f32) M2C_FIELD(phi_r4, f32 *, 0x24);
                M2C_FIELD(phi_r3, f32 *, 0x54) = (f32) M2C_FIELD(phi_r4, f32 *, 0x28);
                M2C_FIELD(phi_r3, f32 *, 0x58) = (f32) M2C_FIELD(phi_r4, f32 *, 0x2C);
                M2C_FIELD(phi_r3, f32 *, 0x60) = (f32) M2C_FIELD(phi_r4, f32 *, 0x30);
                M2C_FIELD(phi_r3, f32 *, 0x64) = (f32) M2C_FIELD(phi_r4, f32 *, 0x34);
                M2C_FIELD(phi_r3, f32 *, 0x68) = (f32) M2C_FIELD(phi_r4, f32 *, 0x38);
                temp_r4 = phi_r4 + 0x40;
                M2C_FIELD(phi_r3, f32 *, 0x6C) = (f32) M2C_FIELD(phi_r4, f32 *, 0x3C);
                M2C_FIELD(phi_r3, f32 *, 0x70) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, f32 *, 0x74) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, s32 *, 0x78) = 0;
                M2C_FIELD(phi_r3, s32 *, 0x7C) = 4;
                M2C_FIELD(phi_r3, f32 *, 0x80) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, f32 *, 0x84) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, f32 *, 0x88) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, f32 *, 0x8C) = (f32) lbl_80387A98;
                M2C_FIELD(phi_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r6 */);
                temp_r3_2 = phi_r3 + 0xA0;
                temp_ctr = phi_ctr - 1;
                phi_r4 = temp_r4;
                phi_r3 = temp_r3_2;
                phi_ctr = temp_ctr;
                phi_r4_2 = temp_r4;
                phi_r3_2 = temp_r3_2;
                phi_r3_3 = (u32) temp_r3_2;
            } while (temp_ctr != 0);
            temp_r5 = arg2 & 1;
            phi_r5 = temp_r5;
            if (temp_r5 != 0) {
                goto block_4;
            }
            /* Duplicate return node #8. Try simplifying control flow for better match */
            return phi_r3_3;
        }
block_4:
        phi_ctr_2 = phi_r5;
        do {
            M2C_FIELD(phi_r3_2, s32 *, 0x44) = (s32) (M2C_FIELD(phi_r4_2, s32 *, 0) | 0x10000000);
            M2C_FIELD(phi_r3_2, f32 *, 0) = (f32) M2C_FIELD(phi_r4_2, f32 *, 4);
            M2C_FIELD(phi_r3_2, f32 *, 4) = (f32) M2C_FIELD(phi_r4_2, f32 *, 8);
            M2C_FIELD(phi_r3_2, f32 *, 8) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0xC);
            M2C_FIELD(phi_r3_2, f32 *, 0x10) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x10);
            M2C_FIELD(phi_r3_2, f32 *, 0x14) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x14);
            M2C_FIELD(phi_r3_2, f32 *, 0x18) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x18);
            M2C_FIELD(phi_r3_2, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r4_2, f32 *, 0x1C);
            M2C_FIELD(phi_r3_2, f32 *, 0x20) = (f32) lbl_80387A98;
            M2C_FIELD(phi_r3_2, f32 *, 0x24) = (f32) lbl_80387A98;
            M2C_FIELD(phi_r3_2, s32 *, 0x28) = 0;
            M2C_FIELD(phi_r3_2, s32 *, 0x2C) = 4;
            M2C_FIELD(phi_r3_2, f32 *, 0x30) = (f32) lbl_80387A98;
            M2C_FIELD(phi_r3_2, f32 *, 0x34) = (f32) lbl_80387A98;
            M2C_FIELD(phi_r3_2, f32 *, 0x38) = (f32) lbl_80387A98;
            M2C_FIELD(phi_r3_2, f32 *, 0x3C) = (f32) lbl_80387A98;
            M2C_FIELD(phi_r3_2, s32 *, 0x40) = (s32) M2C_ERROR(/* Read from unset register $r6 */);
            temp_r3 = phi_r3_2 + 0x50;
            temp_ctr_2 = phi_ctr_2 - 1;
            phi_r4_2 += 0x20;
            phi_r3_2 = temp_r3;
            phi_ctr_2 = temp_ctr_2;
        } while (temp_ctr_2 != 0);
        return (u32) temp_r3;
    }
    return phi_r3_3;
}

u32 fn_80059138(u32 arg0) {
    u8 *temp_r5;
    u8 *temp_r5_2;

    if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0)) && (arg0 & M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10))) {
        return 1U;
    }
    temp_r5 = (u8 *)&lbl_8029A8B0 + 0x98;
    if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2)) && (arg0 & M2C_FIELD(temp_r5, s32 *, 0x10))) {
        return 2U;
    }
    temp_r5_2 = temp_r5 + 0x98;
    if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4)) && (arg0 & M2C_FIELD(temp_r5_2, s32 *, 0x10))) {
        return 3U;
    }
    if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8)) && (arg0 & M2C_FIELD((temp_r5_2 + 0x98), s32 *, 0x10))) {
        return 4U;
    }
    return 0U;
}