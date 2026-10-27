#include "types.h"

u32 fn_801A8CE4();                                  /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
M2C_UNK memset(u32, M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802197E4;
__declspec(section ".data") extern M2C_UNK lbl_80219810;

u32 fn_801AA288(u32 arg0) {
    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_802197E4);
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_80219810);
    } else {
        memset(arg0, 0, 0x40);
        M2C_FIELD(arg0, s32 *, 4) = 0;
    }
    return fn_801A8CE4();
}
