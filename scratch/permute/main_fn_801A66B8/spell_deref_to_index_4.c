#include "types.h"

M2C_UNK memset(u32, M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80217D2C;
__declspec(section ".data") extern M2C_UNK lbl_80217D50;
__declspec(section ".data") extern u32 lbl_80358C08;
__declspec(section ".data") extern M2C_UNK lbl_80358C0C;
__declspec(section ".data") extern M2C_UNK lbl_80358C2C;
__declspec(section ".data") extern s32 lbl_80358D2C;

u32 fn_801A66B8(u32 arg0) {
    u16 temp_r5;
    u16 temp_r5_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r29;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r6;
    u32 temp_r6_2;
    u32 temp_r6_3;
    u32 temp_r7;
    u32 temp_r7_3;
    u32 temp_r8;
    u32 temp_r8_2;
    u32 temp_r8_3;
    u32 temp_r8_4;
    u32 var_r3;
    u8 temp_r0_3;
    void **temp_r3_3;
    void *__restrict temp_r10;
    void *__restrict temp_r4;
    void *__restrict temp_r7_2;
    void *__restrict temp_r7_4;
    void __restrict[0] temp_r9;

    temp_r3 = (u32) lbl_80358C08 >> 0x1FU;
    temp_r0 = (lbl_80358C08 << 0x1C) - temp_r3;
    temp_r5 = M2C_FIELD(&lbl_80358C0C, u16 *, 6) + 1;
    temp_r6 = ((temp_r0 << 4) | (temp_r0 >> 0x1CU)) + temp_r3;
    M2C_FIELD(&lbl_80358C0C, u16 *, 6) = temp_r5;
    temp_r10 = (u8 *)&lbl_80358C2C + (temp_r6 * 0x10);
    lbl_80358C08 = temp_r6;
    var_r3 = temp_r6 + 1;
    M2C_FIELD(temp_r10, s8 *, 0) = 3;
    M2C_FIELD(temp_r10, s8 *, 1) = 0;
    M2C_FIELD(temp_r10, u16 *, 2) = temp_r5;
    M2C_FIELD(temp_r10, u32 *, 4) = arg0;
    M2C_FIELD(temp_r10, s32 *, 8) = -1;
    M2C_FIELD(temp_r10, s32 *, 0xC) = -1;
    lbl_80358C08 = var_r3;
    if (arg0 != 0) {
        if ((s32) M2C_FIELD(arg0, u8 *, 1) == 2) {
            temp_r6_2 = var_r3 >> 0x1FU;
            temp_r0_2 = (var_r3 << 0x1C) - temp_r6_2;
            temp_r6_3 = ((temp_r0_2 << 4) | (temp_r0_2 >> 0x1CU)) + temp_r6_2;
            temp_r5_2 = M2C_FIELD(&lbl_80358C0C, u16 *, 0xA) + 1;
            lbl_80358C08 = temp_r6_3;
            temp_r9 = (u8 *)&lbl_80358C2C + (temp_r6_3 * 0x10);
            M2C_FIELD(temp_r9, s8 *, 0) = 5;
            M2C_FIELD(temp_r9, s8 *, 1) = 0;
            M2C_FIELD(temp_r9, u16 *, 2) = temp_r5_2;
            M2C_FIELD(temp_r9, u32 *, 4) = arg0;
            M2C_FIELD(temp_r9, s32 *, 8) = -1;
            M2C_FIELD(&lbl_80358C0C, u16 *, 0xA) = temp_r5_2;
            M2C_FIELD(temp_r9, s32 *, 0xC) = -1;
            lbl_80358C08 = temp_r6_3 + 1;
            if (arg0 == 0) {
                fn_8019EA08((u32) &lbl_80217D2C);
            } else {
                temp_r0_3 = M2C_FIELD(arg0, u8 *, 1);
                if ((s8) temp_r0_3 != 1) {
                    if ((s8) temp_r0_3 == 3) {
                        M2C_FIELD(arg0, u8 *, 1) = 1U;
                    } else {
                        temp_r3_2 = M2C_FIELD(arg0, u32 *, 4);
                        if (temp_r3_2 == 0) {
                            fn_8019EA08((u32) &lbl_80217D50);
                        } else {
                            fn_801A167C(temp_r3_2);
                            fn_8019DBD0();
                            M2C_FIELD(arg0, s32 *, 0x20) = (s32) (fn_801A18BC((void *) M2C_FIELD(arg0, u32 *, 4)) - M2C_FIELD(arg0, s32 *, 0x14));
                            if (((void **) M2C_FIELD(arg0, void ***, 8) != NULL) && ((s8) M2C_FIELD(arg0, u8 *, 2) == 0)) {
                                if ((s32) lbl_80358D2C == 1) {
                                    fn_801A5F40(M2C_FIELD(arg0, s32 *, 0x24), M2C_FIELD(arg0, s32 *, 0x28), M2C_ERROR(/* Read from unset register $r5 */));
                                }
                                temp_r3_3 = M2C_FIELD(arg0, void ***, 8);
                                M2C_FIELD(arg0, void ***, 8) = NULL;
                                temp_r4 = *temp_r3_3;
                                M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0xC)(temp_r3_3, temp_r4);
                            }
                            M2C_FIELD(arg0, u8 *, 1) = 1U;
                            fn_8019DBB0();
                            temp_r8 = (u32) lbl_80358C08 >> 0x1FU;
                            temp_r7 = (lbl_80358C08 << 0x1C) - temp_r8;
                            temp_r8_2 = ((temp_r7 << 4) | (temp_r7 >> 0x1CU)) + temp_r8;
                            lbl_80358C08 = temp_r8_2;
                            temp_r7_2 = (u8 *)&lbl_80358C2C + (temp_r8_2 * 0x10);
                            M2C_FIELD(temp_r7_2, s8 *, 0) = 5;
                            M2C_FIELD(temp_r7_2, s8 *, 1) = 1;
                            M2C_FIELD(temp_r7_2, u16 *, 2) = (u16) M2C_FIELD(&lbl_80358C0C, u16 *, 0xA);
                            M2C_FIELD(temp_r7_2, u32 *, 4) = arg0;
                            M2C_FIELD(temp_r7_2, s32 *, 8) = -1;
                            M2C_FIELD(temp_r7_2, s32 *, 0xC) = -1;
                            lbl_80358C08 = temp_r8_2 + 1;
                        }
                    }
                }
            }
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 4) != 0) {
            M2C_FIELD(arg0, s8 *, 0) = 0;
            temp_r29 = M2C_FIELD(arg0, u32 *, 4);
            M2C_FIELD(arg0, u32 *, 4) = 0U;
            fn_801A1904(temp_r29);
            fn_801A1B3C(temp_r29);
        }
        memset(arg0, 0, 0x44);
        temp_r8_3 = (u32) lbl_80358C08 >> 0x1FU;
        temp_r7_3 = (lbl_80358C08 << 0x1C) - temp_r8_3;
        var_r3 = -1U;
        temp_r8_4 = ((temp_r7_3 << 4) | (temp_r7_3 >> 0x1CU)) + temp_r8_3;
        lbl_80358C08 = temp_r8_4;
        temp_r7_4 = (u8 *)&lbl_80358C2C + (temp_r8_4 * 0x10);
        M2C_FIELD(temp_r7_4, s8 *, 0) = 3;
        M2C_FIELD(temp_r7_4, s8 *, 1) = 1;
        M2C_FIELD(temp_r7_4, u16 *, 2) = (u16) M2C_FIELD(&lbl_80358C0C, u16 *, 6);
        M2C_FIELD(temp_r7_4, u32 *, 4) = arg0;
        M2C_FIELD(temp_r7_4, s32 *, 8) = -1;
        M2C_FIELD(temp_r7_4, s32 *, 0xC) = -1;
        lbl_80358C08 = temp_r8_4 + 1;
    }
    return var_r3;
}
