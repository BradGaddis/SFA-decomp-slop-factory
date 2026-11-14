#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FCB48;
__declspec(section ".data") extern M2C_UNK lbl_802FCF48;

u32 fn_80189BA8(u32 arg0) {
    s32 *temp_r27;
    s32 temp_ctr;
    s32 phi_ctr;
    void *temp_r26;
    u8 *temp_r6;
    u8 *temp_r6_2;
    M2C_UNK *phi_r29;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u32 phi_r4;
    s32 *phi_r28;
    u8 *temp_r6_3;
    u8 phi_r27;
    u8 *temp_r7_3;
    u8 *phi_r7;
    s32 temp_r27_2;
    M2C_UNK *phi_r6;

    temp_r27 = (int *) (fn_80190A48());
    temp_r26 = (void *) (fn_80190A54());
    phi_r28 = temp_r27;
    phi_r29 = &lbl_802FCB48;
    phi_r27 = 0U;
    phi_r4 = (u32) &lbl_802FCB48;
    do {
        if ((u32) *phi_r28 != 0U) {
            M2C_FIELD(phi_r29, s8 *, 0xC) = 1;
            M2C_FIELD(phi_r29, s32 **, 0) = phi_r28;
            phi_r4 = (u32) (u64) fn_80189CF8((u32) phi_r27, phi_r4);
        } else {
            M2C_FIELD(phi_r29, s8 *, 0xC) = 0;
            if (M2C_FIELD(phi_r29, s8 *, 0xC)) M2C_FIELD(phi_r29, s32 **, 0) = NULL;
        }
        temp_r27_2 = phi_r27 + 1;
        M2C_FIELD(phi_r29, s32 *, 0x1C) = 1;
        phi_r28 += 0x10;
        phi_r29 += 0x20;
        phi_r27 = (u8) temp_r27_2;
    } while (temp_r27_2 < 0x20);
    phi_r7 = temp_r26;
    phi_r6 = &lbl_802FCF48;
    phi_ctr = 8;
    do {
        if ((u32) M2C_FIELD(phi_r7, u32 *, 0) != 0U) {
            M2C_FIELD(phi_r6, void **, 0) = phi_r7;
            M2C_FIELD(phi_r6, s32 *, 4) = 1;
        } else {
            M2C_FIELD(phi_r6, void **, 0) = NULL;
            M2C_FIELD(phi_r6, s32 *, 4) = 0;
        }
        temp_r7 = phi_r7 + 0x88;
        temp_r6 = (unsigned char *) (phi_r6 + 8);
        if ((u32) M2C_FIELD(phi_r7, u32 *, 0x88) != 0U) {
            M2C_FIELD(phi_r6, void **, 8) = temp_r7;
            M2C_FIELD(temp_r6, s32 *, 4) = 1;
        } else {
            M2C_FIELD(phi_r6, void **, 8) = NULL;
            M2C_FIELD(temp_r6, s32 *, 4) = 0;
        }
        temp_r7_2 = temp_r7 + 0x88;
        temp_r6_2 = temp_r6 + 8;
        if ((u32) M2C_FIELD(temp_r7, u32 *, 0x88) != 0U) {
            M2C_FIELD(temp_r6, void **, 8) = temp_r7_2;
            M2C_FIELD(temp_r6_2, s32 *, 4) = 1;
        } else {
            M2C_FIELD(temp_r6, void **, 8) = NULL;
            M2C_FIELD(temp_r6_2, s32 *, 4) = 0;
        }
        temp_r7_3 = temp_r7_2 + 0x88;
        temp_r6_3 = temp_r6_2 + 8;
        if ((u32) M2C_FIELD(temp_r7_2, u32 *, 0x88) != 0U) {
            M2C_FIELD(temp_r6_2, void **, 8) = temp_r7_3;
            M2C_FIELD(temp_r6_3, s32 *, 4) = 1;
        } else {
            M2C_FIELD(temp_r6_2, void **, 8) = NULL;
            M2C_FIELD(temp_r6_3, s32 *, 4) = 0;
        }
        temp_ctr = phi_ctr - 1;
        phi_r7 = temp_r7_3 + 0x88;
        phi_r6 = (int *) (temp_r6_3 + 8);
        *((s32 *) &phi_ctr) = temp_ctr;
    } while (temp_ctr != 0);
    return 0U;
}
