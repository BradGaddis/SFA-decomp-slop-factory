#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BE28;

u32 fn_801E5904(u32 arg0) {
    s32 temp_r0;
    s32 temp_r28_2;
    s32 temp_r30;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 var_r3;
    u32 temp_r28;
    void **temp_r3;
    void **temp_r3_3;
    void *temp_r27;
    void *temp_r4;
    void *temp_r5;

    temp_r0 = M2C_FIELD(arg0, s32 *, 8);
    switch (temp_r0) {                              /* irregular */
    case 0:
        break;
    case 1:
        temp_r30 = M2C_FIELD(arg0, s32 *, 0x40);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x1C0) == 1) {
            fn_801E07B8();
            if ((s32) ((s32)0) == 2) {
                var_r3 = -1;
            } else {
                temp_r3 = M2C_FIELD(arg0, void ***, 0x1D0);
                if (temp_r3 != NULL) {
                    temp_r4 = *temp_r3;
                    M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0x14)(temp_r4);
                }
                fn_801E082C(M2C_FIELD(arg0, s32 *, 0x44), M2C_FIELD(arg0, s32 *, 0x1B8), M2C_FIELD(arg0, s32 *, 0x1C4), M2C_FIELD(arg0, s32 *, 0x1C8), M2C_FIELD(arg0, s32 *, 0x1CC));
                fn_801E080C(M2C_FIELD(arg0, s32 *, 0x44));
                if ((s32) ((s32)0) == -1) {
                    M2C_FIELD(arg0, s32 *, 8) = 4;
                    fn_801E3E14(-0x66);
                    fn_801E0538((s32) ((u8 *)&lbl_8021BE28 + 0x5C), M2C_FIELD(arg0, s32 *, 0x1B8));
                    var_r3 = -1;
                    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
                } else {
                    fn_801E3908((void *) arg0);
                    var_r3 = 1;
                }
            }
            if (var_r3 == 1) {
                M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
            }
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x294) == 1) {
            temp_r27 = (void *) (arg0 + 0x294);
            temp_r28 = fn_801D979C(M2C_FIELD(arg0, s32 *, 0x40));
            temp_r3_2 = fn_801E6078(temp_r27);
            if (((s32) temp_r28 == 3) && ((temp_r3_2 == 2) || (temp_r3_3 = M2C_FIELD(temp_r27, void ***, 0xC), temp_r5 = *temp_r3_3, ((M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r3_3, 1, temp_r5) == 0) != 0)))) {
                fn_801E4E98((void *) arg0);
                if ((s8) M2C_FIELD(arg0, u8 *, 0x76) == 0) {
                    fn_801E4398(arg0, 0U);
                }
                if (((s32) M2C_FIELD(arg0, u8 *, 0x74) == 1) && (fn_801CDF60(M2C_FIELD(arg0, s32 *, 0x40)) != 0)) {
                    fn_801E0538((s32) ((u8 *)&lbl_8021BE28 + 0x88));
                }
                if ((s8) M2C_FIELD(arg0, u8 *, 0x76) == 0) {
                    fn_801E5FEC(temp_r27);
                }
            }
        } else if (fn_801D979C(M2C_FIELD(arg0, s32 *, 0x40)) == 3) {
            fn_801E4E98((void *) arg0);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x76) == 0) {
                fn_801E4398(arg0, 0U);
            }
            if (((s32) M2C_FIELD(arg0, u8 *, 0x74) == 1) && (fn_801CDF60(M2C_FIELD(arg0, s32 *, 0x40)) != 0)) {
                fn_801E0538((s32) ((u8 *)&lbl_8021BE28 + 0x88));
            }
        }
        temp_r3_4 = fn_801D979C(temp_r30);
        if ((temp_r3_4 == 4) || (temp_r3_4 == 6)) {
            M2C_FIELD(arg0, s32 *, 8) = 2;
            fn_801E0940((s32) arg0);
        }
        break;
    case 2:
        temp_r28_2 = M2C_FIELD(arg0, s32 *, 0x40);
        if ((s32) M2C_FIELD(arg0, u8 *, 0x75) == 1) {
            if (fn_801A825C(M2C_FIELD(arg0, s32 *, 0x4C)) == 0) {
                if (fn_801D6BC0(temp_r28_2) != 0) {
                    fn_801E0538((s32) ((u8 *)&lbl_8021BE28 + 0xB4));
                }
                M2C_FIELD(arg0, u8 *, 0x75) = 0U;
            }
        } else {
            fn_801E4218((void *) arg0);
        }
        if (fn_801D979C(temp_r28_2) == 6) {
            M2C_FIELD(arg0, s32 *, 8) = 3;
        }
        break;
    }
    temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x44);
    if (((u32) temp_r3_5 != 0U) && (fn_801E08F8(temp_r3_5) != 0)) {
        M2C_FIELD(arg0, s32 *, 8) = 4;
    }
    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (((u32) temp_r3_6 != 0U) && (fn_801E04E8(temp_r3_6) == 1)) {
        M2C_FIELD(arg0, s32 *, 8) = 4;
    }
    fn_801E0934();
    return 0U;
}
