#include "types.h"

M2C_UNK fn_8015D1C4();
M2C_UNK fn_8015D214(void *);

u32 fn_8011D944(u32 arg0) {
    u8 *var_r31;
    s32 var_r30;
    u32 temp_r29;
    u32 var_r3;

    var_r3 = arg0;
    temp_r29 = var_r3;
    if ((s8) M2C_FIELD(var_r3, u8 *, 0xC4) >= 0) {
        var_r31 = M2C_FIELD(temp_r29, void **, 0xC0);
        var_r30 = 0;
        while (var_r30 < (s8) M2C_FIELD(temp_r29, u8 *, 0xC4)) {
            if (((u8) M2C_FIELD(var_r31, u8 *, 0xB0) >> 7U) & 1) {
                fn_8015D214(var_r31 - 0x80);
            } else {
                fn_8015D1C4();
            }
            var_r3 = fn_8003D8A8((u32) (var_r31 + 0x40));
            var_r31 += 0xC0;
            var_r30 += 1;
        }
    }
    return var_r3;
}
