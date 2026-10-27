#include "types.h"

M2C_UNK fn_800139B8(void *, u32, u32, void *);                        /* extern */
M2C_UNK fn_800D5E48(void *);                        /* extern */

void fn_800D631C(u8 *arg0, u32 arg1, u32 arg2) {
    u8 temp_r0;
    u8 *var_r3;

    if (arg1 != 0U) {
        temp_r0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 9);
        if (temp_r0 != 0) {
            var_r3 = arg0 + temp_r0;
            var_r3 = var_r3 + 0x6C;
        } else {
            var_r3 = (u8 *) NULL;
        }
        fn_800139B8(var_r3, arg1, arg2, var_r3 + 0x24);
        fn_800D5E48(arg0);
    }
}
