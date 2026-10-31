#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218FC0;
__declspec(section ".data") extern M2C_UNK lbl_80218FEC;

u32 fn_801A8DF0(u32 arg0, u32 arg1, u32 arg2, u32 *arg3) {
    M2C_UNK (*temp_r12)(s32, M2C_UNK);
    s32 temp_r0;
    u32 var_r31;
    u32 var_r31_2;

    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0((s32) &lbl_80218FC0);
        var_r31 = 0;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0((s32) &lbl_80218FEC);
        var_r31 = 0;
    } else {
        if ((s32) arg1 == 0) {
            var_r31_2 = 0;
        } else if ((s32) arg1 == 1) {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
            var_r31_2 = arg2;
            if (temp_r0 < (s32) arg2) {
                var_r31_2 = (u32) temp_r0;
            }
        } else {
            temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x1C);
            var_r31_2 = 0;
            if (temp_r12 != NULL) {
                temp_r12(M2C_FIELD(arg0, s32 *, 0x20), -3);
            }
        }
        *arg3 = var_r31_2;
        if ((s32) var_r31_2 != (s32) arg2) {
            var_r31 = 0;
        } else {
            var_r31 = 1;
        }
    }
    fn_801A8CE4();
    return var_r31;
}
