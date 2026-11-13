#include "types.h"

u8 fn_801ED3F0(M2C_UNK, M2C_UNK, s32 *, u32);       /* extern */

u32 fn_801EE4FC(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp8;
    s32 temp_cr0_eq;
    s32 temp_cr0_lt;
    u8 temp_r0;
    u8 temp_r3;

    if (fn_801EE3A0() == 0) {
        return 1U;
    }
    if (fn_801EAEF4() == 0) {
        return 1U;
    }
    sp8 = M2C_FIELD(arg2, M2C_UNK *, 0);
    temp_r3 = fn_801ED3F0(0xD1, 0, &sp8, arg1);
    temp_r0 = temp_r3;
    temp_cr0_eq = (s32) temp_r0 == 1;
    temp_cr0_lt = (s32) temp_r0 < 1;
    M2C_FIELD(arg2, M2C_UNK *, 0) = sp8;
    if (!(temp_cr0_eq == 0)) {
                return 0U;
            }
                if (temp_cr0_lt != 0) {
                if ((s32) temp_r0 < 0) {
                goto block_12;
        }
        if ((s32) temp_r0 < 3) {
            return 2U;
        }
        goto block_12;
    }
block_12:
    return 1U;
}
