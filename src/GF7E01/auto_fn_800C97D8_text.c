#include "types.h"

M2C_UNK fn_8003CFD0(M2C_UNK *, void *);             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void fn_800C97D8(void *arg0) {
    u32 *temp_r4;
    u8 var_r5;

    var_r5 = 0;
    temp_r4 = M2C_FIELD(arg0, u32 **, 0x38);
    if ((temp_r4 != NULL) && ((u32) *temp_r4 == (u32) M2C_FIELD(arg0, u32 *, 0x3C))) {
        var_r5 = 1;
    }
    if (var_r5 == 0) {
        fn_8003CFD0(&lbl_802B2900, arg0);
    }
}
