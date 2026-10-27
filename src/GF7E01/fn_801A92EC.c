#include "types.h"

u32 fn_801A8CE4();                                  /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219178;
__declspec(section ".data") extern M2C_UNK lbl_802191A4;

u32 fn_801A92EC(u32 arg0) {
    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_80219178);
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_802191A4);
    } else {
        M2C_FIELD(arg0, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
    }
    return fn_801A8CE4();
}
