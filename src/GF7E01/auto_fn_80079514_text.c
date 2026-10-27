#include "types.h"

void *fn_800797EC();                                /* extern */
M2C_UNK fn_800818BC(void *, M2C_UNK);               /* extern */
void fn_80084DB0(void *, u32, u32);                 /* extern */

void *fn_80079514(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6) {
    void *temp_r3;

    temp_r3 = fn_800797EC();
    if ((temp_r3 != NULL) && ((s32) M2C_FIELD(temp_r3, u8 *, 0x1FE) == 1) && (arg6 & 1)) {
        fn_80084DB0(temp_r3, 0x10, 3);
        fn_800818BC(temp_r3, 1);
    }
    return temp_r3;
}
