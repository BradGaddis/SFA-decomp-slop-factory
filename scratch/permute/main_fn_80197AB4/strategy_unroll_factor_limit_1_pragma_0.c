#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80296F80;
extern u32 (*lbl_80386B8C)(void *, s32, s32);
extern s32 lbl_80386B90;

u32 fn_80197AB4(u32 arg0) {
    s32 temp_r5;
    u32 var_r3;

    var_r3 = fn_80152860(M2C_FIELD(arg0, u32 *, 0), arg0 + 0x20, arg0 + 0x24);
    if ((s32) var_r3 != -1) {
        if ((s32) var_r3 < -1) {
            if ((s32) var_r3 != -3) {
                if ((s32) var_r3 < -3) {
                                }
                if ((s8) M2C_FIELD(arg0, u8 *, 4) == 0) {
                    var_r3 = 1;
                    M2C_FIELD(arg0, u8 *, 4) = 1U;
                    M2C_FIELD(arg0, s8 *, 6) = 1;
                    M2C_FIELD(arg0, s8 *, 8) = 0;
                    M2C_FIELD(arg0, s8 *, 7) = 0;
                    M2C_FIELD(arg0, s8 *, 9) = 1;
                    M2C_FIELD(arg0, s8 *, 5) = 0;
                }
                /* Duplicate return node #13. Try simplifying control flow for better match */
                        }
            if ((s32) M2C_FIELD(arg0, u8 *, 4) == 1) {
                var_r3 = 0;
                M2C_FIELD(arg0, s8 *, 0xA) = 0;
                M2C_FIELD(arg0, s8 *, 0xC) = 0;
                M2C_FIELD(arg0, u8 *, 4) = 0U;
                M2C_FIELD(arg0, s8 *, 6) = 1;
                M2C_FIELD(arg0, s8 *, 8) = 0;
                M2C_FIELD(arg0, s8 *, 7) = 0;
                M2C_FIELD(arg0, s8 *, 9) = 0;
                M2C_FIELD(arg0, s8 *, 5) = 0;
                M2C_FIELD(arg0, s8 *, 0xB) = 1;
                M2C_FIELD(arg0, s32 *, 0x20) = 0;
                M2C_FIELD(arg0, s32 *, 0x24) = 0;
                M2C_FIELD(arg0, s32 *, 0x28) = 0;
                M2C_FIELD(arg0, s32 *, 0x2C) = 0;
                if (((u32 (*)(void *, s32, s32)) lbl_80386B8C) != NULL) {
                    temp_r5 = M2C_FIELD(arg0, u32 *, 0) * 8;
                    return lbl_80386B8C((u8 *)&lbl_80296F80 + temp_r5, lbl_80386B90, temp_r5);
                }
            }
            /* Duplicate return node #13. Try simplifying control flow for better match */
                }
        if (((s32) var_r3 < 1) && ((s8) M2C_FIELD(arg0, u8 *, 4) == 0)) {
            M2C_FIELD(arg0, u8 *, 4) = 1U;
                }
        /* Duplicate return node #13. Try simplifying control flow for better match */
        }
}
