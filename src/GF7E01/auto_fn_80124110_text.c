#include "types.h"

M2C_UNK fn_8015D214(void *);                        /* extern */
u32 fn_8015EAE8(u32, u32);                          /* extern */

u32 fn_80124110(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_r3;
    void *temp_r31;

    temp_r31 = (void *)(arg2 + 0x40);
    fn_8015D214(temp_r31);
    temp_r3 = fn_8015EAE8(arg0, arg1);
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + M2C_FIELD(temp_r31, f32 *, 0x30));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + M2C_FIELD(temp_r31, f32 *, 0x34));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + M2C_FIELD(temp_r31, f32 *, 0x38));
    return temp_r3;
}
