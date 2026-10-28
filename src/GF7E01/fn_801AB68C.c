#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80363598;
u32 fn_801AB68C(u32 arg0) {
    u32 var_r3;
    u8 *base;

    base = (u8 *) &lbl_80363598;
    var_r3 = fn_801FA8A0((u32) (base + 8), arg0, 0xFFU);
    if (((u32 (*)(s32, void *)) M2C_FIELD(base, u32 (**)(s32, void *), 0)) != NULL) {
        var_r3 = M2C_FIELD(base, u32 (**)(s32, void *), 0)(M2C_FIELD(base, s32 *, 4), base + 8);
    }
    return var_r3;
}
