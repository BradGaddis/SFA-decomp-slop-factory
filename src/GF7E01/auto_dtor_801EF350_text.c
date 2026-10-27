#include "types.h"

M2C_UNK fn_801778A0(void *);                        /* extern */

void *dtor_801EF350(void *arg0, s16 arg1) {
    s32 var_r31;
    u32 temp_r4;

    if (arg0 != NULL) {
        temp_r4 = M2C_FIELD(arg0, u32 *, 0x10);
        if ((temp_r4 < (u32) M2C_FIELD(arg0, u32 *, 8)) && (((M2C_UNK (*)(s32, M2C_UNK)) M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0xC)) != NULL)) {
            var_r31 = M2C_FIELD(arg0, s32 *, 0) + (M2C_FIELD(arg0, s32 *, 4) * temp_r4);
            while ((u32) M2C_FIELD(arg0, u32 *, 0x10) != 0U) {
                var_r31 -= M2C_FIELD(arg0, s32 *, 4);
                M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0xC)(var_r31, -1);
                M2C_FIELD(arg0, u32 *, 0x10) = (u32) (M2C_FIELD(arg0, u32 *, 0x10) - 1);
            }
        }
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}
