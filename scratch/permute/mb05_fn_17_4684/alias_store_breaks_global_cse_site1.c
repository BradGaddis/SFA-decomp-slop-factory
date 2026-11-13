#include "types.h"

extern void fn_17_494C();
extern void fn_17_4A94();
extern void fn_17_4B2C();
extern void fn_17_4B78();
extern void fn_17_4BB8();
extern void fn_17_B548();
extern void *lbl_17_bss_268;
__declspec(section ".data") extern M2C_UNK lbl_17_data_E8;
__declspec(section ".data") extern const f32 lbl_17_rodata_C0;
extern M2C_UNK lbl_802B2900;

void fn_17_4684(s32 arg0) {
    u16 s0;
    s16 temp_r31;
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    s32 *temp_r5;
    s32 *temp_r5_2;
    s32 *temp_r5_3;
    s32 *temp_r5_4;
    s32 *temp_r5_5;
    s32 temp_ctr;
    u32 temp_r3;
    u32 temp_ret;
    s32 phi_r0;
    s32 phi_r3;
    u8 *phi_r4;
    s32 phi_r0_2;
    s32 phi_r0_3;
    s32 phi_r0_4;
    s32 phi_r0_5;
    s32 phi_ctr;
    u32 b0;
    s32 phi_r0_6;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x190);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        fn_8001F4C0((void *) temp_r3, (s32) (u16) M2C_FIELD(lbl_17_bss_268, s16 *, 0x20));
        M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) M2C_FIELD(lbl_17_bss_268, s16 *, 0x22);
        temp_r31 = M2C_FIELD(temp_r3, s16 *, 0xDE);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_17_494C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_17_4BB8);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_17_4B78);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_17_4B2C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_17_4A94);
        if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x12C) >= 0) {
            M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x12C);
        } else {
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = NULL;
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
        }
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x134);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x138);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x13C);
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
        if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x130) >= 0) {
            M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x130), temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
        }
        M2C_FIELD(temp_r3, s8 *, 0xCC) = 7;
        M2C_FIELD(temp_r3, s8 *, 0xCC) = 0x1E;
        M2C_FIELD(temp_r3, void **, 0x100) = (void *) M2C_FIELD(temp_r3, void **, 0x10);
        M2C_FIELD(temp_r3, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), s32 *, 0xC8);
        M2C_FIELD(temp_r3, s32 *, 0x108) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x10C) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_17_rodata_C0;
        M2C_FIELD(temp_r3, s32 *, 0x114) = 0;
        M2C_FIELD(temp_r3, s32 **, 0x118) = NULL;
        temp_r3_2 = M2C_FIELD(temp_r3, s32 **, 0x118);
        if (temp_r3_2 != NULL) {
            phi_r0 = *temp_r3_2;
        } else {
            phi_r0 = -1;
        }
        M2C_FIELD(temp_r3, s32 *, 0x11C) = phi_r0;
        M2C_FIELD(temp_r3, s32 **, 0x120) = NULL;
        temp_r3_3 = M2C_FIELD(temp_r3, s32 **, 0x120);
        if (temp_r3_3 != NULL) {
            phi_r3 = *temp_r3_3;
        } else {
            phi_r3 = -1;
        }
        M2C_FIELD(temp_r3, s32 *, 0x124) = phi_r3;
        phi_r4 = (void *) temp_r3;
        phi_ctr = 2;
        do {
            M2C_FIELD(phi_r4, s32 **, 0x128) = NULL;
            temp_r5 = M2C_FIELD(phi_r4, s32 **, 0x128);
            if (temp_r5 != NULL) {
                phi_r0_2 = *temp_r5;
            } else {
                phi_r0_2 = -1;
            }
            M2C_FIELD(phi_r4, s32 *, 0x12C) = phi_r0_2;
            M2C_FIELD(phi_r4, s32 **, 0x130) = NULL;
            temp_r5_2 = M2C_FIELD(phi_r4, s32 **, 0x130);
            if (temp_r5_2 != NULL) {
                phi_r0_3 = *temp_r5_2;
            } else {
                phi_r0_3 = -1;
            }
            M2C_FIELD(phi_r4, s32 *, 0x134) = phi_r0_3;
            M2C_FIELD(phi_r4, s32 **, 0x138) = NULL;
            temp_r5_3 = M2C_FIELD(phi_r4, s32 **, 0x138);
            if (temp_r5_3 != NULL) {
                phi_r0_4 = *temp_r5_3;
            } else {
                phi_r0_4 = -1;
            }
            M2C_FIELD(phi_r4, s32 *, 0x13C) = phi_r0_4;
            M2C_FIELD(phi_r4, s32 **, 0x140) = NULL;
            temp_r5_4 = M2C_FIELD(phi_r4, s32 **, 0x140);
            if (temp_r5_4 != NULL) {
                phi_r0_5 = *temp_r5_4;
            } else {
                phi_r0_5 = -1;
            }
            M2C_FIELD(phi_r4, s32 *, 0x144) = phi_r0_5;
            M2C_FIELD(phi_r4, s32 **, 0x148) = NULL;
            temp_r5_5 = M2C_FIELD(phi_r4, s32 **, 0x148);
            if (temp_r5_5 != NULL) {
                phi_r0_6 = *temp_r5_5;
            } else {
                phi_r0_6 = -1;
            }
            M2C_FIELD(phi_r4, s32 *, 0x14C) = phi_r0_6;
            temp_ctr = phi_ctr - 1;
            phi_r4 += 0x28;
            *((s32 *) &phi_ctr) = temp_ctr;
        } while (temp_ctr);
        M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), s32 *, 0x208) = (s32) temp_r31;
        M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), s32 *, 0x200) = (s32) temp_r31;
    }
}
