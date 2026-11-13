#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021B998;

void fn_801E4398(u32 arg0, u32 arg1) {
    s32 sp8;
    u32 temp_ret;
    void *temp_r30;
    void *var_r4;

    temp_ret = fn_801E5250((s32) arg0);
    if (temp_ret == 0) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0xF4), (s32) (u32) (u64) temp_ret);
        return;
    }
    temp_r30 = M2C_FIELD(arg0, void **, 0x40);
    if (((s8) M2C_FIELD(arg0, u8 *, 0x76) != 0) || ((s32) arg1 != 0)) {
        if ((fn_801E3ED8() == 1) && ((s32) M2C_FIELD(arg0, s32 *, 0xC) == 1)) {
            if (fn_801D947C(temp_r30, 6, &sp8) == 0) {
                if (sp8 == 1) {
                    fn_801E5338((s32) arg0);
                }
            } else {
                fn_801E5338((s32) arg0);
            }
        }
        if (fn_801D6858((u32) temp_r30, arg1) != 0) {
            fn_801E3E14(-0x136);
            var_r4 = (u8 *)&lbl_8021B998 + 0x144;
            if ((s32) arg1 == 1) {
                var_r4 = (u8 *)&lbl_8021B998 + 0x140;
            }
            fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x11C), (s32) var_r4);
        }
        fn_801E5FEC(arg0 + 0x294);
        M2C_FIELD(arg0, u8 *, 0x76) = (arg1 & 0xFF);
    }
}
