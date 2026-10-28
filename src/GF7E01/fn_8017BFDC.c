#include "types.h"

extern u32 fn_8017C0E0();

__declspec(section ".data") extern M2C_UNK lbl_80295AFC;
__declspec(section ".data") extern M2C_UNK lbl_80295B6C;
__declspec(section ".data") extern M2C_UNK lbl_80295BC0;

u32 fn_8017BFDC(u32 arg0, u32 arg1) {
    u32 temp_r0;
    u32 temp_r0_2;
    void *temp_r3;

    if (arg0 != 0) {
        M2C_FIELD(arg0, M2C_UNK **, 0x6C) = &lbl_80295BC0;
        if (((arg0 + 0x70) != 0) && ((u32) M2C_FIELD(arg0, u32 *, 0x70) != 0U)) {
            fn_8017C2FC(arg0 + 0x70);
        }
        if (arg0 != 0) {
            temp_r3 = M2C_FIELD(arg0, void **, 0);
            if (temp_r3 != NULL) {
                if (temp_r3 != NULL) {
                    fn_801EF160(temp_r3, fn_8017C0E0);
                }
                M2C_FIELD(arg0, void **, 0) = NULL;
                M2C_FIELD(arg0, s32 *, 0x64) = 0;
            }
            if ((arg0 + 0x34) != 0) {
                temp_r0 = arg0 + 0x3C;
                if (temp_r0 != 0U) {
                    M2C_FIELD(arg0, M2C_UNK **, 0x3C) = &lbl_80295AFC;
                    if (temp_r0 != 0U) {
                        M2C_FIELD(arg0, M2C_UNK **, 0x3C) = &lbl_80295B6C;
                    }
                }
            }
            if ((arg0 + 4) != 0) {
                temp_r0_2 = arg0 + 0xC;
                if (temp_r0_2 != 0U) {
                    M2C_FIELD(arg0, M2C_UNK **, 0xC) = &lbl_80295AFC;
                    if (temp_r0_2 != 0U) {
                        M2C_FIELD(arg0, M2C_UNK **, 0xC) = &lbl_80295B6C;
                    }
                }
            }
        }
        if ((s16) arg1 > 0) {
            fn_801778A0((void *) arg0);
        }
    }
    return arg0;
}
