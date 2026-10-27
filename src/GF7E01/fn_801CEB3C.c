#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

u32 fn_801CEB3C(u32 arg0, u32 arg1) {
    M2C_UNK (*temp_r12)(s32, u32);
    s32 temp_r0;

    if (arg1 == 0) {
        return 0U;
    }
    if (arg0 == 0) {
        if ((s32) M2C_FIELD(&lbl_8036C3E8, s32 *, 0x1A4) == 0) {
            M2C_FIELD(&lbl_8036C3E8, s32 *, 0x1A4) = (s32) arg1;
        }
        if (((s32) arg1 != 0) && (((M2C_UNK (*)(s32, u32)) M2C_FIELD(&lbl_8036C3E8, M2C_UNK (**)(s32, u32), 0x19C)) != NULL)) {
            M2C_FIELD(&lbl_8036C3E8, M2C_UNK (**)(s32, u32), 0x19C)(M2C_FIELD(&lbl_8036C3E8, s32 *, 0x1A0), arg1);
        }
    } else {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x9F8) == 0) {
            M2C_FIELD(arg0, s32 *, 0x9F8) = (s32) arg1;
        }
        if ((s32) arg1 != 0) {
            temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, u32), 0x9F0);
            if (temp_r12 != NULL) {
                temp_r12(M2C_FIELD(arg0, s32 *, 0x9F4), arg1);
            }
        }
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x48);
        if (temp_r0 > 0) {
            M2C_FIELD(arg0, s32 *, 0x48) = (s32) -temp_r0;
        }
    }
    return arg1;
}
