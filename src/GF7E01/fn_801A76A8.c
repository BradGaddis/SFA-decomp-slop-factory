#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218BE0;
__declspec(section ".data") extern M2C_UNK lbl_80218BFC;
__declspec(section ".data") extern u32 (*lbl_80359578)(s32, M2C_UNK *, M2C_UNK);
__declspec(section ".data") extern s32 lbl_8035957C;

void fn_801A76A8(u32 arg0) {
    u32 (*temp_r12)(s32);

    if (arg0 == 0) {
        if (lbl_80359578 != NULL) {
            lbl_80359578(lbl_8035957C, &lbl_80218BE0, 0);
        }
    } else {
        temp_r12 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 (**)(s32), 0x14);
        if (temp_r12 != NULL) {
            temp_r12(M2C_FIELD(arg0, s32 *, 4));
            M2C_FIELD(arg0, s32 *, 4) = 0;
            M2C_FIELD(arg0, void **, 0) = NULL;
        } else if (lbl_80359578 != NULL) {
            lbl_80359578(lbl_8035957C, &lbl_80218BFC, 0);
        }
    }
}
