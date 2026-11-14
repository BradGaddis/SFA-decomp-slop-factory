#include "types.h"

extern u8 *lbl_802B2B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387540;
extern const f32 lbl_80387544;

u32 fn_8003E580(u32 arg0, u32 arg1, f32 farg0) {
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r7;
    void *temp_r3_2;
    void *temp_r4;
    u8 *temp_r6;

    if ((s32) arg0 < 5) {
        temp_r6 = (unsigned char *) (*((u8 *)&lbl_802B2B00 + (arg0 * 4)));
        if (temp_r6 != NULL) {
            temp_r0 = M2C_FIELD(temp_r6, s32 *, 0x170);
            if (temp_r0 > (s32) arg1) {
                ((s32)0);
                if (lbl_80385B08 == farg0) {
                    if (((s32) arg0 < 5) && (temp_r6 != NULL) && (temp_r0 > (s32) arg1)) {
                        ((s32)0);
                        if (lbl_80385B08 == farg0) {
                            M2C_FIELD(temp_r6, f32 *, 0x1B4) = (f32) lbl_80387540;
                            M2C_FIELD(temp_r6, f32 *, 0x1B8) = (f32) lbl_80387544;
                            if (M2C_FIELD(temp_r6, f32 *, 0x1B8)) M2C_FIELD(temp_r6, u32 *, 0x1C4) = arg1;
                            M2C_FIELD(temp_r6, u32 *, 0x1B0) = arg1;
                            temp_r3_2 = M2C_FIELD((temp_r6 + (arg1 * 4)), void **, 0x1D4);
                            M2C_FIELD(temp_r3_2, s32 *, 0x74) = 1;
                            M2C_FIELD(temp_r6, s32 *, 0x1F4) = 0;
                            return (u32) temp_r3_2;
                        }
                        M2C_FIELD(temp_r6, f32 *, 0x1C8) = (f32) lbl_80387544;
                        M2C_FIELD(temp_r6, f32 *, 0x1CC) = (f32) (lbl_80385B08 / farg0);
                        M2C_FIELD(temp_r6, s32 *, 0x1D0) = (s32) ((s32)0);
                        M2C_FIELD(temp_r6, u32 *, 0x1C4) = arg1;
                        M2C_FIELD(temp_r6, s32 *, 0x1C0) = 1;
                        return arg0;
                    }
                    /* Duplicate return node #13. Try simplifying control flow for better match */
                    return arg0;
                }
                temp_r7 = M2C_FIELD(temp_r6, s32 *, 0x1F4);
                if (temp_r7 < 1) {
                    M2C_FIELD((temp_r6 + (temp_r7 * 4)), u32 *, 0x1F8) = arg1;
                    temp_r4 = temp_r6 + (temp_r7 * 0xC);
                    M2C_FIELD(temp_r4, f32 *, 0x1FC) = (f32) lbl_80387544;
                    M2C_FIELD(temp_r4, f32 *, 0x200) = (f32) (lbl_80385B08 / farg0);
                    M2C_FIELD(temp_r4, s32 *, 0x204) = (s32) ((s32)0);
                    M2C_FIELD(M2C_FIELD((temp_r6 + (arg1 * 4)), void **, 0x1D4), s32 *, 0x74) = 1;
                    temp_r3 = M2C_FIELD(temp_r6, s32 *, 0x1F4);
                    M2C_FIELD(temp_r6, s32 *, 0x1F4) = (s32) (temp_r3 + 1);
                    return (u32) temp_r3;
                }
                /* Duplicate return node #13. Try simplifying control flow for better match */
                return arg0;
            }
        }
    }
    return arg0;
}

u32 fn_8003E69C(u32 arg0, u32 arg1, f32 farg0) {
    u8 *temp_r3;
    u8 *temp_r6;
    u32 phi_r3;

    phi_r3 = arg0;
    if ((s32) arg0 < 5) {
        temp_r6 = (unsigned char *) (*((u8 *)&lbl_802B2B00 + (arg0 * 4)));
        phi_r3 = (u32) &lbl_802B2B00;
        if ((temp_r6 != NULL) && ((s32) M2C_FIELD(temp_r6, s32 *, 0x170) > (s32) arg1)) {
            ((s32)0);
            if (lbl_80385B08 == farg0) {
                M2C_FIELD(temp_r6, f32 *, 0x1B4) = (f32) lbl_80387540;
                M2C_FIELD(temp_r6, f32 *, 0x1B8) = (f32) lbl_80387544;
                M2C_FIELD(temp_r6, u32 *, 0x1C4) = arg1;
                M2C_FIELD(temp_r6, u32 *, 0x1B0) = arg1;
                temp_r3 = M2C_FIELD((temp_r6 + (arg1 * 4)), void **, 0x1D4);
                M2C_FIELD(temp_r3, s32 *, 0x74) = 1;
                M2C_FIELD(temp_r6, s32 *, 0x1F4) = 0;
                return (u32) temp_r3;
            }
            M2C_FIELD(temp_r6, f32 *, 0x1C8) = (f32) lbl_80387544;
            M2C_FIELD(temp_r6, f32 *, 0x1CC) = (f32) (lbl_80385B08 / farg0);
            M2C_FIELD(temp_r6, s32 *, 0x1D0) = (s32) ((s32)0);
            M2C_FIELD(temp_r6, u32 *, 0x1C4) = arg1;
            M2C_FIELD(temp_r6, s32 *, 0x1C0) = 1;
            return (u32) &lbl_802B2B00;
        }
    }
    return phi_r3;
}

u32 fn_8003E738(u32 arg0) {
    u8 *temp_r3;
    u32 phi_r3;

    phi_r3 = arg0;
    if ((s32) arg0 < 5) {
        temp_r3 = (unsigned char *) (*((u8 *)&lbl_802B2B00 + (4 * arg0)));
        phi_r3 = (u32) temp_r3;
        if (temp_r3 != NULL) {
            M2C_FIELD(temp_r3, s32 *, 0x110) = (s32) ((s32)0);
            return (u32) temp_r3;
        }
    }
    return phi_r3;
}

s32 fn_8003E760(void) {
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_2;
    u8 *temp_r5;
    u8 *temp_r5_2;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r7_3;
    s32 phi_r3;
    s32 phi_r3_2;
    s32 phi_r3_3;
    s32 phi_r3_4;

    phi_r3 = 0;
    phi_r3_2 = 0;
    phi_r3_3 = 0;
    phi_r3_4 = 0;
    if (((void *) M2C_FIELD(&lbl_802B2B00, void **, 0) != NULL) && (M2C_FIELD(M2C_FIELD(&lbl_802B2B00, void **, 0), u16 *, 6) & 1)) {
  phi_r3 = temp_r0;
         temp_r0 = 1 << 0;
        phi_r3_2 = temp_r0;
        phi_r3_3 = temp_r0;
        phi_r3_4 = temp_r0;
    }
    temp_r5 = (u8 *)&lbl_802B2B00 + 4;
    if (((void *) M2C_FIELD(&lbl_802B2B00, void **, 4) != NULL) && (M2C_FIELD(M2C_FIELD(&lbl_802B2B00, void **, 4), u16 *, 6) & 1)) {
        temp_r3 = phi_r3_4 | (1 * 2);
        phi_r3 = temp_r3;
        phi_r3_2 = temp_r3;
        phi_r3_3 = temp_r3;
    }
    temp_r7 = M2C_FIELD(temp_r5, void **, 4);
    temp_r5_2 = temp_r5 + 4;
    if ((temp_r7 != NULL) && (M2C_FIELD(temp_r7, u16 *, 6) & 1)) {
        temp_r3_2 = phi_r3_3 | (1 * 4);
        phi_r3 = temp_r3_2;
        phi_r3_2 = temp_r3_2;
    }
    temp_r7_2 = M2C_FIELD(temp_r5_2, void **, 4);
    if ((temp_r7_2 != NULL) && (M2C_FIELD(temp_r7_2, u16 *, 6) & 1)) {
        phi_r3 = phi_r3_2 | (1 * 8);
    }
    temp_r7_3 = M2C_FIELD((temp_r5_2 + 4), void **, 4);
    if ((temp_r7_3 != NULL) && (M2C_FIELD(temp_r7_3, u16 *, 6) & 1)) {
        return phi_r3 | (1 * 0x10);
    }
    return phi_r3;
}

u32 fn_8003E828(u32 arg0) {
    s32 temp_ctr;
    u32 temp_r3;
    u8 *temp_r5;
    void **phi_r4;
    u32 phi_r3;
    s32 phi_ctr;

    phi_r4 = (void **) (&lbl_802B2B00);
    phi_r3 = arg0;
    phi_ctr = 5;
    do {
        temp_r5 = *phi_r4;
        if (temp_r5 != NULL) {
            if (phi_r3 & 1) {
                M2C_FIELD(temp_r5, u16 *, 6) = (u16) (M2C_FIELD(temp_r5, u16 *, 6) | 1);
            } else {
                M2C_FIELD(temp_r5, u16 *, 6) = (u16) (M2C_FIELD(temp_r5, u16 *, 6) & 0xFFFE);
            }
        }
        temp_r3 = phi_r3 >> 1U;
        temp_ctr = phi_ctr - 1;
        phi_r4 += 4;
        phi_r3 = temp_r3;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    return temp_r3;
}
