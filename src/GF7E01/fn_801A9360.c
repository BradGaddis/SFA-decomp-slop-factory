#include "types.h"

u32 fn_801A8CE4();                                  /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802191D0;
__declspec(section ".data") extern M2C_UNK lbl_802191FC;

u32 fn_801A9360(u32 arg0, u32 arg1, u32 arg2) {
    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_802191D0);
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_802191FC);
    } else {
        M2C_FIELD(arg0, u32 *, 0x1C) = arg1;
        M2C_FIELD(arg0, u32 *, 0x20) = arg2;
    }
    return fn_801A8CE4();
}
