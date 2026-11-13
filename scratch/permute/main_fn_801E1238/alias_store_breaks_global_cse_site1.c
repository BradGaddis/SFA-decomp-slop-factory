#include "types.h"

extern M2C_UNK memset();              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021B234;
__declspec(section ".data") extern M2C_UNK lbl_8021B254;
__declspec(section ".data") extern M2C_UNK lbl_802981A8;

u32 fn_801E1238(u32 arg0) {
    s32 *temp_r3_7;
    s32 temp_r27;
    s32 temp_r28;
    u32 temp_r29;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_6;
    u32 temp_r4_3;
    void **temp_r3_4;
    void **temp_r3_5;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r4_2;
    s32 phi_r28;
    u32 phi_r3;
    s32 phi_r4;

    phi_r3 = arg0;
    if (arg0 != 0) {
        fn_801E4588((void *) arg0);
        M2C_FIELD(arg0, s32 *, 4) = 0;
        fn_801E0D0C((void *) arg0);
        temp_r3 = M2C_FIELD(arg0, u32 *, 0xAC);
        if (temp_r3 != 0U) {
            fn_801E1178((s32) temp_r3);
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 0x4C);
        if (temp_r3_2 != NULL) {
            fn_801A8644(temp_r3_2);
        }
        temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x44);
        if (temp_r3_3 != 0U) {
            fn_801E088C((s32) temp_r3_3);
        }
        temp_r3_4 = M2C_FIELD(arg0, void ***, 0x1D4);
        if (temp_r3_4 != NULL) {
            temp_r4 = *temp_r3_4;
            M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0xC)(temp_r4);
        }
        temp_r3_5 = M2C_FIELD(arg0, void ***, 0x1F4);
        if (temp_r3_5 != NULL) {
            temp_r4_2 = *temp_r3_5;
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *), 0xC)(temp_r4_2);
        }
        temp_r3_6 = M2C_FIELD(arg0, u32 *, 0x40);
        if ((temp_r3_6 != 0) && (fn_801D71A0(temp_r3_6) != 0)) {
            fn_801E0538((s32) &lbl_8021B234, (s32) (u32) (u64) fn_801E3E14(-0x132));
        }
        phi_r28 = 0;
        phi_r4 = (s32) (u32) (u64) fn_801E5BFC(arg0 + 0x294);
        do {
            temp_r27 = ((0x1F - phi_r28) * 4) + 0x214;
            temp_r29 = M2C_FIELD(temp_r27 + arg0, M2C_UNK *, 0);
            if (temp_r29 != 0U) {
                if ((u32) M2C_FIELD(arg0, u32 *, 0x200) == 0U) {
                    temp_r3_7 = (int *) (fn_801E420C());
                    temp_r4_3 = (u32) M2C_FIELD(temp_r3_7, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_7, s32 *, 0x30), temp_r29);
                    phi_r4 = (s32) temp_r4_3;
                    phi_r4 = (s32) temp_r4_3;
                }
                M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) - 1);
                M2C_FIELD(arg0 + temp_r27, M2C_UNK *, 0) = 0;
            }
            temp_r28 = phi_r28 + 1;
            *((s32 *) &phi_r28) = temp_r28;
        } while (temp_r28 < 0x20);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x210) != 0) {
            fn_801E0538((s32) &lbl_8021B254, phi_r4);
        }
        memset(arg0, 0, 0x2B8);
        M2C_FIELD(arg0, s32 *, 4) = 0;
        M2C_FIELD(arg0, M2C_UNK **, 0) = &lbl_802981A8;
        phi_r3 = (u32) &lbl_802981A8;
    }
    return phi_r3;
}
