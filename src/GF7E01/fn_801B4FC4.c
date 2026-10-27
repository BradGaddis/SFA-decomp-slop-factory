#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036A590;

u32 fn_801B4FC4(u32 arg0, u32 arg1) {
    M2C_UNK (*temp_r12)(s32);

    if (arg0 == 0) {
        M2C_FIELD(&lbl_8036A590, u32 *, 8) = arg1;
        if (((s32) arg1 != 0) && (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_8036A590, M2C_UNK (**)(s32), 0)) != NULL)) {
            M2C_FIELD(&lbl_8036A590, M2C_UNK (**)(s32), 0)(M2C_FIELD(&lbl_8036A590, s32 *, 4));
        }
    } else {
        M2C_FIELD(arg0, u32 *, 0x258) = arg1;
        if ((s32) arg1 != 0) {
            temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x250);
            if (temp_r12 != NULL) {
                temp_r12(M2C_FIELD(arg0, s32 *, 0x254));
            }
        }
    }
    return arg1;
}
