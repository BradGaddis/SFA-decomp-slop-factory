#include "types.h"

u32 fn_801A8CE4();                                  /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219734;
__declspec(section ".data") extern M2C_UNK lbl_80219760;

u32 fn_801AA190(u32 arg0, u32 arg1, u32 arg2) {
    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_80219734);
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_80219760);
    } else {
        M2C_FIELD(arg0, u32 *, 0x38) = arg1;
        M2C_FIELD(arg0, u32 *, 0x3C) = arg2;
    }
    return fn_801A8CE4();
}
