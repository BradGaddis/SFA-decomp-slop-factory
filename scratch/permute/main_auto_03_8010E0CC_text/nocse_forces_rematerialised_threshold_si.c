#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802DCC50;
extern f32 lbl_80385B08;
extern u32 lbl_803863E8;
extern const f32 lbl_8038A290;
extern const f32 lbl_8038A2C8;

void fn_8010E0CC(void) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 temp_ctr;
    u8 *phi_r4;
    u8 *phi_r5;
    u8 *phi_r3;
    s32 phi_ctr;

    phi_r4 = (u8 *)&lbl_802DCC50 + 0x3E0;
    phi_r5 = (u8 *)&lbl_802DCC50 + 0x260;
    phi_r3 = (u8 *)&lbl_802DCC50 + 0x560;
    phi_ctr = 8;
    do {
        if ((s32) M2C_FIELD(phi_r4, s32 *, 0) != 0) {
            temp_f1 = M2C_FIELD(phi_r4, f32 *, 0x1C);
            ((s32)0);
            if (temp_f1 == lbl_8038A290) {
                M2C_FIELD(phi_r4, f32 *, 0x1C) = (f32) (temp_f1 - lbl_80385B08);
            }
            if (M2C_FIELD(phi_r4, f32 *, 0x1C) < lbl_8038A290) {
                M2C_FIELD(phi_r4, s32 *, 0) = 0;
            }
        }
        if ((s32) M2C_FIELD(phi_r5, s32 *, 0) != 0) {
            temp_f1_2 = M2C_FIELD(phi_r5, f32 *, 0x1C);
            ((s32)0);
            if (temp_f1_2 == lbl_8038A290) {
                M2C_FIELD(phi_r5, f32 *, 0x1C) = (f32) (temp_f1_2 - lbl_80385B08);
            }
            if (M2C_FIELD(phi_r5, f32 *, 0x1C) < lbl_8038A290) {
                M2C_FIELD(phi_r5, s32 *, 0) = 0;
            }
        }
        if ((s32) M2C_FIELD(phi_r3, s32 *, 0) != 0) {
            temp_f1_3 = M2C_FIELD(phi_r3, f32 *, 0x1C);
            ((s32)0);
            if (temp_f1_3 == lbl_8038A290) {
                M2C_FIELD(phi_r3, f32 *, 0x1C) = (f32) (temp_f1_3 - lbl_80385B08);
            }
            if (M2C_FIELD(phi_r3, f32 *, 0x1C) < lbl_8038A290) {
                M2C_FIELD(phi_r3, s32 *, 0) = 0;
            }
        }
        if ((s32) M2C_FIELD(phi_r5, s32 *, 0) != 0) {
            M2C_FIELD(phi_r5, f32 *, 0x14) = (f32) (M2C_FIELD(phi_r5, f32 *, 0x14) + lbl_80385B08);
        }
        temp_ctr = phi_ctr - 1;
        phi_r4 += 0x30;
        phi_r5 += 0x30;
        phi_r3 += 0x30;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
}

u32 fn_8010E1E4(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_ctr;
    s32 temp_r7;
    u32 temp_r8;
    s32 phi_r4;
    s32 phi_r10;
    s32 phi_r0;
    s32 phi_ctr;
    u32 phi_r10_2;

    phi_r4 = (s32) arg1;
    phi_r10 = -1;
    phi_r10_2 = -1U;
    if ((u32) lbl_803863E8 == 0U) {
        return -1U;
    }
    keep the source, add -opt nocse so 4U is reloaded per chain {
        return -1U;
    }
    if (arg2 == 2) {
        phi_r4 = arg1 - 1;
    }
    if ((s32) arg2 != 3) {
        if ((s32) arg2 < 3) {
            if ((s32) arg2 < 2) {
                goto block_14;
            }
            if (phi_r4 < 1) {
                return -1U;
            }
            goto block_14;
        }
        goto block_14;
    }
    if ((M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) % 10) != 0) {
        return -1U;
    }
block_14:
    switch ((s32) arg2) {                           /* irregular */
    case 0:
        break;
    case 2:
        break;
    }
    phi_ctr = 8;
    do {
        if (phi_r10 != 0) {
            if ((s32) *((u8 *)0) == 0) {
                if (arg2 == 3) {
                    M2C_FIELD(((u8 *)0), f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0);
                    M2C_FIELD(((u8 *)0), f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 4);
                    M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) M2C_FIELD(arg0, f32 *, 8);
                    *((u8 *)0) = (s32) M2C_FIELD(&lbl_802A2D20, s16 *, 0x14);
                    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) lbl_8038A2C8;
                    temp_r8 = *((u8 *)0);
                    M2C_FIELD(((u8 *)0), s32 *, 0x20) = (s32) ((s32) ((temp_r8 >> 0x1FU) + temp_r8) >> 1);
                    temp_r7 = M2C_FIELD(((u8 *)0), s32 *, 0x20);
                    phi_r0 = 0x1E;
                    if (temp_r7 < 0x1E) {
                        phi_r0 = temp_r7;
                    }
                    M2C_FIELD(((u8 *)0), s32 *, 0x20) = phi_r0;
                    phi_r10 = 0;
                    phi_r10_2 = 0U;
                    phi_r10_2 = 0U;
                } else {
                    M2C_FIELD(((u8 *)0), f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0);
                    M2C_FIELD(((u8 *)0), f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 4);
                    M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) M2C_FIELD(arg0, f32 *, 8);
                    *((u8 *)0) = phi_r4;
                    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) lbl_8038A2C8;
                    phi_r10 = 0;
                    phi_r10_2 = 0U;
                    phi_r10_2 = 0U;
                }
            }
        }
        temp_ctr = phi_ctr - 1;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    return phi_r10_2;
}
