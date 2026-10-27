#include "types.h"

M2C_UNK fn_80067B58(s32);                           /* extern */
M2C_UNK fn_80160030(s32 *);                         /* extern */

void fn_80121664(void *arg0) {
    u8 *var_r30;
    s32 var_r29;

    if ((s8) M2C_FIELD(arg0, u8 *, 0xC4) >= 0) {
        var_r30 = M2C_FIELD(arg0, u8 **, 0xC0);
        var_r29 = 0;
        while (var_r29 < (s8) M2C_FIELD(arg0, u8 *, 0xC4)) {
            if ((s32) M2C_FIELD(var_r30, s32 *, 0x34) >= 0) {
                fn_80067B58(M2C_FIELD(var_r30, s32 *, 0x34));
            }
            var_r29 += 1;
            var_r30 += 0xC0;
            *M2C_FIELD(arg0, s32 **, 0xC0) = -1;
        }
        fn_80160030(M2C_FIELD(arg0, s32 **, 0xC0));
    }
}
