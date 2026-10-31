#include "types.h"

M2C_UNK __begin_critical_region(M2C_UNK);           /* extern */
u32 __end_critical_region(M2C_UNK);                 /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80384DD0;
extern u8 lbl_80386BD8;

u32 fn_801F1A5C(u32 arg0) {
    __begin_critical_region(1);
    if ((u8) lbl_80386BD8 == 0) {
        memset(&lbl_80384DD0, 0, 0x34);
        lbl_80386BD8 = 1;
    }
    fn_801F1B48((u32) &lbl_80384DD0, arg0);
    return __end_critical_region(1);
}
