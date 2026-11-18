#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK memset();              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802199F0;

void fn_801AC364(u32 arg0, u32 arg1) {
    s32 temp_cr0_eq;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r8;
    s32 temp_r8_2;
    void **temp_r3;
    void *temp_r4;
    s32 phi_r0;
    s32 phi_r8_3;
    u8 *phi_r30;
    u32 phi_r29;
    u32 phi_r28;
    s32 phi_r7;
    u8 *phi_r4;
    s32 phi_ctr;
    s32 phi_r8;
    s32 phi_r8_2;
    s32 phi_ctr_2;
    s32 phi_r27;
    s32 phi_r8_4;

    temp_cr0_eq = arg0 == 0;
    if (temp_cr0_eq != 0) {
        if (temp_cr0_eq != 0) {
            phi_r0 = -1;
        } else {
            phi_r0 = M2C_FIELD(arg0, u8 *, 1) & 1;
        }
        if ((s32) arg1 != phi_r0) {
            if ((s32) arg1 == 1) {
                fn_801AB718();
                phi_r27 = 0;
                phi_r30 = (void *) arg0;
                phi_r29 = arg0;
                phi_r28 = arg0;
loop_8:
                if (phi_r27 < (s8) M2C_FIELD(arg0, u8 *, 3)) {
                    temp_r3 = M2C_FIELD(phi_r30, void ***, 0x38);
                    temp_r4 = *temp_r3;
                    M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0x14)(temp_r3, temp_r4);
                    memset(phi_r29 + 0x40, 0, 8);
                    memset(phi_r29 + 0x50, 0, 8);
                    memset(phi_r28 + 0xA8, 0, 0x20);
                    M2C_FIELD(phi_r30, s32 *, 0x60) = 0;
                    phi_r27 += 1;
                    phi_r30 += 4;
                    phi_r29 += 8;
                    phi_r28 += 0x20;
                    goto loop_8;
                }
                M2C_FIELD(arg0, s32 *, 0x68) = 0;
                M2C_FIELD(arg0, s32 *, 0x6C) = 0;
                M2C_FIELD(arg0, s32 *, 0x78) = 0;
                M2C_FIELD(arg0, s32 *, 0x7C) = 0;
                M2C_FIELD(arg0, s32 *, 4) = -1;
                M2C_FIELD(arg0, u8 *, 1) = (u8) (M2C_FIELD(arg0, u8 *, 1) | 1);
                fn_801AB6F8();
                return;
            }
            if ((s32) arg1 == 0) {
                phi_r7 = 0;
                phi_r4 = (void *) arg0;
loop_29:
                if (phi_r7 >= (s8) M2C_FIELD(arg0, u8 *, 3)) {
                    M2C_FIELD(arg0, u8 *, 1) = (u8) (M2C_FIELD(arg0, u8 *, 1) & 2);
                    return;
                }
                phi_r8 = 0;
                phi_r8_2 = 0;
loop_13:
                if ((s32) M2C_FIELD(phi_r4, s32 *, 0x60) != 0) {
                    if (0 < 0x186A0) {
                        phi_ctr = 0x30D4;
                        if (0x186A0 > 0) {
                            do {
                                temp_ctr = phi_ctr - 1;
                                phi_ctr = temp_ctr;
                            } while (temp_ctr != 0);
                        }
                    }
                    temp_r8 = phi_r8 + 1;
                    phi_r8 = temp_r8;
                    phi_r8_2 = temp_r8;
                    phi_r8_2 = temp_r8;
                    if (temp_r8 < 0xC8) {
                        goto loop_13;
                    }
                }
                if (phi_r8_2 == 0xC8) {
                    fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x64));
                    return;
                }
                phi_r8_3 = 0;
                phi_r8_4 = 0;
loop_21:
                if ((s32) M2C_FIELD(phi_r4, s32 *, 0x70) != 0) {
                    if (0 < 0x186A0) {
                        phi_ctr_2 = 0x30D4;
                        if (0x186A0 > 0) {
                            do {
                                temp_ctr_2 = phi_ctr_2 - 1;
                                phi_ctr_2 = temp_ctr_2;
                            } while (temp_ctr_2 != 0);
                        }
                    }
                    temp_r8_2 = phi_r8_3 + 1;
                    phi_r8_3 = temp_r8_2;
                    phi_r8_4 = temp_r8_2;
                    phi_r8_4 = temp_r8_2;
                    if (temp_r8_2 < 0xC8) {
                        goto loop_21;
                    }
                }
                if (phi_r8_4 == 0xC8) {
                    fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x9C));
                    return;
                }
                phi_r7 += 1;
                phi_r4 += 4;
                goto loop_29;
            }
            fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0xD4));
        }
    }
}
