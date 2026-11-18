#include "types.h"

extern M2C_UNK memcpy();     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern u8 lbl_802D26D0;
extern void lbl_80386140[];
extern const u8 lbl_80389188;
extern const u8 lbl_80389190;

void fn_800C44BC(u32 arg0) {
    u8 *phi_r19_2;
    s32 temp_ctr;
    s32 temp_r8;
    s32 phi_r23;
    s32 phi_r0;
    s32 temp_r8_2;
    s32 temp_r19_4;
    u8 *temp_r19_5;
    u8 *temp_r19_6;
    s32 temp_r19_3;
    s32 phi_ctr;
    s32 temp_r0;
    s32 temp_r3_2;
    s32 phi_r0_2;
    s32 temp_r20_2;
    s32 temp_r21;
    s32 temp_r19;
    u32 temp_r22;
    u8 *temp_r18;
    s32 temp_r3;
    M2C_UNK *phi_r24;
    s32 temp_r0_2;
    s32 temp_r8_3;
    u8 *temp_r18_2;
    s32 temp_r19_2;
    u8 *phi_r19;
    s32 temp_r20;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *), 0)(lbl_80386140);
        M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *, s32, M2C_UNK, s32, s32), 0xC)(M2C_FIELD(arg0, void **, 0x3C), M2C_FIELD(arg0, s32 *, 0x40), 0, M2C_FIELD(arg0, s32 *, 0x68), M2C_FIELD(arg0, s32 *, 0x6C));
        memcpy(&lbl_802D26D0, (u8 *)&lbl_8029E460 + 0xC8, 0x10);
        if ((u8) (lbl_802D26D0 == 0)) {
            lbl_802D26D0 = 1;
            memcpy((u8 *)&lbl_802D26D0 + 1, &lbl_80389188, 8);
            memcpy((u8 *)&lbl_802D26D0 + 9, &lbl_80389190, 7);
        }
        M2C_FIELD(arg0, s32 *, 0x44) = 0;
        if (M2C_FIELD(arg0, s32 *, 0x44)) M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        return;
    default:                                        /* switch 1 */
    case 1:                                         /* switch 1 */
  phi_r23 = 0;
   phi_r24 = &lbl_8029A8B0;
        phi_ctr = 4;
        do {
  temp_r8 = temp_r22 & ~0xFFFBFFFB;
             temp_r22 = M2C_FIELD(phi_r24, u32 *, 8);
            temp_r20 = temp_r22 & 0x810;
            temp_r21 = temp_r22 & 0x80008;
            temp_r19 = temp_r22 & 0x10001;
            temp_r8_2 = temp_r22 & 0x20002;
            temp_r8_3 = (0x10000000 & -((temp_r22 >> 0xCU) & 1)) | ((0x20000000 & ((s32) (-temp_r20 | temp_r20) >> 0x1F)) | ((0x80000000 & -((temp_r22 >> 8U) & 1)) | ((0x40000000 & -((temp_r22 >> 9U) & 1)) | ((0x01000000 & ((s32) (-temp_r8_2 | temp_r8_2) >> 0x1F)) | ((0x02000000 & ((s32) (-temp_r19 | temp_r19) >> 0x1F)) | ((0x08000000 & ((s32) (-temp_r21 | temp_r21) >> 0x1F)) | (0x04000000 & ((s32) (-temp_r8 | temp_r8) >> 0x1F))))))));
            switch (phi_r23) {                      /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s32 *, 0x20) = temp_r8_3;
                break;
            case 1:                                 /* switch 2 */
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s32 *, 0x28) = temp_r8_3;
                break;
            case 2:                                 /* switch 2 */
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s32 *, 0x24) = temp_r8_3;
                break;
            case 3:                                 /* switch 2 */
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s32 *, 0x2C) = temp_r8_3;
                break;
            }
            temp_ctr = phi_ctr - 1;
            phi_r23 += 1;
            phi_r24 += 0x98;
            phi_ctr = temp_ctr;
        } while (temp_ctr != 0);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x70) != 0) {
            memcpy((u8 *)&lbl_8029E460 + 0xC8, &lbl_802D26D0, 0x10, &lbl_8029E460);
            fn_8003CE84((u32) &lbl_802B2900, arg0);
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
            return;
        }
        if ((s32) (M2C_FIELD(&lbl_8029A8B0, s32 *, 8) & 0x60) == 0x60) {
            M2C_FIELD(arg0, s32 *, 0x74) = (s32) (M2C_FIELD(arg0, s32 *, 0x74) + 1);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x74) >= 0x1E) {
                M2C_FIELD(arg0, s32 *, 0x70) = 1;
                M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *), 4)(lbl_80386140);
            }
        } else {
            M2C_FIELD(arg0, s32 *, 0x74) = 0;
        }
        if ((s32) (M2C_FIELD(&lbl_8029A8B0, s32 *, 8) & 0x20) == 0x20) {
            M2C_FIELD(arg0, s32 *, 0x78) = (s32) (M2C_FIELD(arg0, s32 *, 0x78) + 1);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x78) > 0x23) {
                M2C_FIELD(lbl_80386140, M2C_UNK (**)(s32, void *), 0x14)(M2C_FIELD(arg0, s32 *, 0x40), lbl_80386140);
                fn_80141770(1);
                M2C_FIELD(arg0, s32 *, 0x7C) = 5;
            }
        } else {
            M2C_FIELD(arg0, s32 *, 0x78) = 0;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x7C) == 0) {
            fn_80141770(0);
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x70) == 0) {
            M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *, s32, M2C_UNK), 0x10)(M2C_FIELD(arg0, void **, 0x3C), M2C_FIELD(arg0, s32 *, 0x40), 0);
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x38);
            switch (temp_r0_2) {                    /* switch 3; irregular */
            case 1:                                 /* switch 3 */
                temp_r19_2 = M2C_FIELD(arg0, s32 *, 0x40);
                if (((s32) M2C_FIELD(arg0, s32 *, 0x44) == 0) && (memcmp(temp_r19_2 + 0x4B, &lbl_80389188, 8) == 0)) {
                    M2C_FIELD(arg0, s32 *, 0x44) = 1;
                    memcpy(temp_r19_2 + 0x4B, (u8 *)&lbl_802D26D0 + 1, 8);
                    phi_r0 = 1;
                } else {
                    phi_r0 = 0;
                }
                if (phi_r0 != 0) {
                    M2C_FIELD(lbl_80386140, M2C_UNK (**)(s32, void *), 0x14)(M2C_FIELD(arg0, s32 *, 0x40), lbl_80386140);
                }
                temp_r19_3 = M2C_FIELD(arg0, s32 *, 0x40);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x44) != 0) {
                    temp_r18 = (u8 *)&lbl_802D26D0 + 1;
                    temp_r3 = memcmp(temp_r18, temp_r19_3 + 0x4B, 8);
                    if (0 > temp_r3) {
                        memcpy(temp_r18, temp_r19_3 + 0x4B, 8);
                        return;
                    }
                    if ((temp_r3 > 0) != 0) {
                        memcpy(temp_r19_3 + 0x4B, temp_r18, 8);
                        return;
                    }
                }
                break;
            case 0:                                 /* switch 3 */
                temp_r19_4 = M2C_FIELD(arg0, s32 *, 0x40);
                if (((s32) M2C_FIELD(arg0, s32 *, 0x44) == 0) && (memcmp(temp_r19_4 + 0x3D, &lbl_80389190, 7) == 0)) {
                    M2C_FIELD(arg0, s32 *, 0x44) = 1;
                    memcpy(temp_r19_4 + 0x3D, (u8 *)&lbl_802D26D0 + 9, 7);
                    phi_r0_2 = 1;
                } else {
                    phi_r0_2 = 0;
                }
                if (phi_r0_2 != 0) {
                    M2C_FIELD(lbl_80386140, M2C_UNK (**)(s32, void *), 0x14)(M2C_FIELD(arg0, s32 *, 0x40), lbl_80386140);
                }
                temp_r20_2 = M2C_FIELD(arg0, s32 *, 0x40);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x44) != 0) {
                    if (memcmp(temp_r20_2 + 0x15, temp_r20_2 + 0x1D, 7) < 0) {
  phi_r19 = temp_r19_5;
                         temp_r19_5 = (unsigned char *) (temp_r20_2 + 0x1D);
                        phi_r19_2 = temp_r19_5;
                    } else {
                        temp_r19_6 = (unsigned char *) (temp_r20_2 + 0x15);
                        phi_r19 = temp_r19_6;
                        phi_r19_2 = temp_r19_6;
                    }
                    if (memcmp(phi_r19, temp_r20_2 + 0x3D, 7) < 0) {
                        phi_r19_2 = (unsigned char *) (temp_r20_2 + 0x3D);
                    }
                    temp_r18_2 = (u8 *)&lbl_802D26D0 + 9;
                    temp_r3_2 = memcmp(temp_r18_2, phi_r19_2, 7);
                    if (temp_r3_2 < 0) {
                        memcpy(temp_r18_2, phi_r19_2, 7);
                        return;
                    }
                    if ((temp_r3_2 > 0) != 0) {
                        memcpy(phi_r19_2, temp_r18_2, 7);
                    }
                }
                break;
            }
        } else {
            return;
        }
        break;
    }
}
