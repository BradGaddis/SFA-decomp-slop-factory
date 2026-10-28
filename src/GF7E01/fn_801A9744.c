#include "types.h"

M2C_UNK fn_801A8CE4();                              /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219324;
__declspec(section ".data") extern M2C_UNK lbl_80219350;

u32 fn_801A9744(u32 arg0, u32 arg1, u32 arg2) {
    u32 var_r31;

    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_80219324);
        var_r31 = 0;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_80219350);
        var_r31 = 0;
    } else {
        u8 *p = (u8 *) arg0 + (arg1 * 8);
        p = p + (arg2 * 4);
        var_r31 = M2C_FIELD(p, u32 *, 0x28);
    }
    fn_801A8CE4();
    return var_r31;
}
