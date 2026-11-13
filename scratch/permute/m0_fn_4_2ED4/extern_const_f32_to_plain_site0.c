#include "types.h"

extern s32 fn_4_376C();                                    /* extern */
extern u16 fn_4_37BC();                                    /* extern */
extern M2C_UNK fn_4_4050();                       /* extern */
extern void fn_4_26E4();
extern void fn_4_2C7C();
extern void fn_4_2EC0();
__declspec(section ".data") extern f32 lbl_4_rodata_11C;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2E40;
extern M2C_UNK lbl_802A2E54;
extern M2C_UNK lbl_802B2900;

void fn_4_2ED4(s32 arg0) {
    u16 s0;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r3;
    s32 temp_r4;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    void *temp_r24_2;
    s32 *phi_r25;
    s32 phi_r24;
    s32 phi_r28;
    s32 *phi_r29;
    u32 b0;

    sp8 = 0;
    spC = 1;
    sp10 = 2;
    sp14 = 3;
    phi_r25 = &sp8;
    phi_r24 = 0;
    phi_r29 = &sp8;
    do {
        temp_r3 = fn_800203E4(3);
        temp_r24 = phi_r24 + 1;
        temp_r4 = *phi_r25;
        *phi_r25 = (&sp8)[temp_r3];
        (&sp8)[temp_r3] = temp_r4;
        phi_r25 += 4;
        phi_r24 = temp_r24;
    } while (temp_r24 < 4);
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    if (temp_r3_2) {
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_4_2EC0);
        if ((M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 1) && ((u8) M2C_FIELD(&lbl_802A2E40, u8 *, 5) != 0) && (M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 0xE)) {
            temp_r25 = fn_4_376C();
            M2C_FIELD(temp_r3_2, u16 *, 0x9E) = fn_4_37BC();
            if ((u16) M2C_FIELD(temp_r3_2, u16 *, 0x9E) > 0x20U) {
                M2C_FIELD(temp_r3_2, u16 *, 0x9E) = 0x20U;
            }
            M2C_FIELD(temp_r3_2, u16 *, 0x9C) = (u16) M2C_FIELD(&lbl_802A2E40, u8 *, 5);
            if ((s32) M2C_FIELD(temp_r3_2, u16 *, 0x9C) > temp_r25) {
                M2C_FIELD(temp_r3_2, u16 *, 0x9C) = (u16) temp_r25;
            }
            if (((u16) M2C_FIELD(temp_r3_2, u16 *, 0x9E) != 0) && ((u16) M2C_FIELD(temp_r3_2, u16 *, 0x9C) != 0)) {
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_4_2C7C);
            }
        }
        M2C_FIELD(temp_r3_2, f32 *, 0x98) = (f32) lbl_4_rodata_11C;
        M2C_FIELD(temp_r3_2, u16 *, 0xA0) = (u16) M2C_FIELD(temp_r3_2, u16 *, 0x9E);
    }
    M2C_FIELD(&lbl_802A2B60, u32 *, 0x188) = temp_r3_2;
    fn_4_4050(&lbl_802A2B60);
    phi_r28 = 0;
    do {
        temp_r27 = *phi_r29;
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << temp_r27)) {
            temp_r24_2 = &lbl_802A2B60 + (temp_r27 * 0x48);
            M2C_FIELD(temp_r24_2, s32 *, 0) = 0;
            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
            temp_r3_3 = temp_ret;
            if (temp_r3_3 != 0) {
                M2C_FIELD(temp_r3_3, s32 *, 0x38) = temp_r27;
                M2C_FIELD(temp_r3_3, s32 *, 0x3C) = 0;
                fn_8001D458(temp_r27, (s32) (u32) (u64) temp_ret, ((s32)0));
                M2C_FIELD(temp_r24_2, u8 *, 0x15) = (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 4);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_4_26E4);
            }
        }
        temp_r28 = phi_r28 + 1;
        phi_r29 += 4;
        phi_r28 = temp_r28;
    } while (temp_r28 < 4);
}
