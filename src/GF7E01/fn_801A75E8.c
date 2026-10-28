#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218BAC;
__declspec(section ".data") extern M2C_UNK lbl_80218BC8;
__declspec(section ".data") extern M2C_UNK (*lbl_80359578)(s32, M2C_UNK *, M2C_UNK);
__declspec(section ".data") extern s32 lbl_8035957C;

u32 fn_801A75E8(u32 arg0) {
    u32 (*temp_r12)(s32);
    u32 var_r31;

    if (arg0 == 0) {
        if (((M2C_UNK (*)(s32, M2C_UNK *, M2C_UNK)) lbl_80359578) != NULL) {
            lbl_80359578(lbl_8035957C, &lbl_80218BAC, 0);
        }
        return 0U;
    }
    temp_r12 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 (**)(s32), 0x1C);
    if (temp_r12 != NULL) {
        var_r31 = temp_r12(M2C_FIELD(arg0, s32 *, 4));
    } else {
        var_r31 = 0;
        if (((M2C_UNK (*)(s32, M2C_UNK *, M2C_UNK)) lbl_80359578) != NULL) {
            lbl_80359578(lbl_8035957C, &lbl_80218BC8, 0);
        }
    }
    return var_r31;
}
