#include "types.h"

M2C_UNK fn_801A8CE4();                              /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219228;
__declspec(section ".data") extern M2C_UNK lbl_80219254;

u32 fn_801A93E4(u32 arg0) {
    u32 var_r31;

    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_80219228);
        var_r31 = 0;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_80219254);
        var_r31 = 0;
    } else {
        var_r31 = M2C_FIELD(arg0, u32 *, 8);
    }
    fn_801A8CE4();
    return var_r31;
}
