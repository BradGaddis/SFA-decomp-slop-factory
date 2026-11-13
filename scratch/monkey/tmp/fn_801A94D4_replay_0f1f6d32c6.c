#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218F00;
__declspec(section ".data") extern M2C_UNK lbl_802971E0;
__declspec(section ".data") extern M2C_UNK lbl_8035E22C;

u32 fn_801A94D4(u32 arg0, u32 arg1) {
    s32 temp_ctr;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_8;
    void *temp_r28;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    M2C_UNK *phi_r4;
    s32 phi_ctr;
    s32 phi_r3;
    u32 phi_r28;
    s32 phi_r3_2;

    fn_801A8D30();
    phi_r4 = &lbl_8035E22C;
    phi_ctr = 4;
    phi_r3 = 0;
    phi_r3_2 = 0;
loop_1:
    if ((s32) M2C_FIELD(phi_r4, s32 *, 4) != 0) {
        temp_r3 = phi_r3_2 + 1;
        temp_r4 = phi_r4 + 0x24;
        phi_r3 = temp_r3;
        if ((s32) M2C_FIELD(phi_r4, s32 *, 0x28) != 0) {
            temp_r3_2 = temp_r3 + 1;
            temp_r4_2 = temp_r4 + 0x24;
            phi_r3 = temp_r3_2;
            if ((s32) M2C_FIELD(temp_r4, s32 *, 0x28) != 0) {
                temp_r3_3 = temp_r3_2 + 1;
                temp_r4_3 = temp_r4_2 + 0x24;
                phi_r3 = temp_r3_3;
                if ((s32) M2C_FIELD(temp_r4_2, s32 *, 0x28) != 0) {
                    temp_r3_4 = temp_r3_3 + 1;
                    temp_r4_4 = temp_r4_3 + 0x24;
                    phi_r3 = temp_r3_4;
                    if ((s32) M2C_FIELD(temp_r4_3, s32 *, 0x28) != 0) {
                        temp_r3_5 = temp_r3_4 + 1;
                        temp_r4_5 = temp_r4_4 + 0x24;
                        phi_r3 = temp_r3_5;
                        if ((s32) M2C_FIELD(temp_r4_4, s32 *, 0x28) != 0) {
                            temp_r3_6 = temp_r3_5 + 1;
                            temp_r4_6 = temp_r4_5 + 0x24;
                            phi_r3 = temp_r3_6;
                            if ((s32) M2C_FIELD(temp_r4_5, s32 *, 0x28) != 0) {
                                temp_r3_7 = temp_r3_6 + 1;
                                phi_r3 = temp_r3_7;
                                if ((s32) M2C_FIELD(temp_r4_6, s32 *, 0x28) != 0) {
                                    temp_r3_8 = temp_r3_7 + 1;
                                    temp_ctr = phi_ctr - 1;
                                    phi_r4 = temp_r4_6 + 0x24 + 0x24;
                                    phi_ctr = temp_ctr;
                                    phi_r3 = temp_r3_8;
                                    phi_r3 = temp_r3_8;
                                    phi_r3_2 = temp_r3_8;
                                    if (temp_ctr != 0) {
                                        goto loop_1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (phi_r3 == 0x20) {
        phi_r28 = 0U;
    } else {
        temp_r28 = (u8 *)&lbl_8035E22C + (phi_r3 * 0x24);
        M2C_FIELD(temp_r28, s32 *, 4) = 1;
        M2C_FIELD(temp_r28, M2C_UNK **, 0) = &lbl_802971E0;
        M2C_FIELD(temp_r28, u32 *, 0x14) = arg0;
        M2C_FIELD(temp_r28, u32 *, 0x18) = arg1;
        M2C_FIELD(temp_r28, M2C_UNK **, 8) = &lbl_80218F00;
        M2C_FIELD(temp_r28, void (**)(), 0x1C) = fn_801A971C;
        M2C_FIELD(temp_r28, void **, 0x20) = temp_r28;
        phi_r28 = (u32) temp_r28;
        if (temp_r28 == NULL) {
            fn_801AA8A0((s32) ((u8 *)&lbl_80218F00 + 0x278));
        } else if ((s32) M2C_FIELD(temp_r28, s32 *, 4) == 0) {
            fn_801AA8A0((s32) ((u8 *)&lbl_80218F00 + 0x2A4));
        } else {
            M2C_FIELD(temp_r28, u32 *, 0xC) = (u32) M2C_FIELD(temp_r28, u32 *, 0x18);
            M2C_FIELD(temp_r28, s32 *, 0x10) = 0;
        }
    }
    fn_801A8CE4();
    return phi_r28;
}