#include "types.h"

M2C_UNK fn_8018DB88(s16);                           /* extern */
M2C_UNK fn_8018E1B8(s16, u32);                      /* extern */
M2C_UNK fn_8018E7A8(s16);                           /* extern */

s32 fn_80090060(void *arg0, s32 arg1) {
    s16 temp_r0;

    if (arg0 != NULL) {
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x3E);
        if (temp_r0 == 5) {
            if (arg1 <= 0) {
                fn_8018E7A8(M2C_FIELD(arg0, s16 *, 0x38));
                fn_8018DB88(M2C_FIELD(arg0, s16 *, 0x38));
                M2C_FIELD(arg0, s16 *, 0x3E) = 0;
            } else {
                fn_8018E1B8(M2C_FIELD(arg0, s16 *, 0x38), (arg1 * 0x3E8) / 60);
                M2C_FIELD(arg0, s16 *, 0x3E) = 7;
                M2C_FIELD(arg0, s32 *, 0x44) = (s32) (arg1 * 0x444);
            }
            return 0;
        }
        if (temp_r0 == 7) {
            if (arg1 <= 0) {
                fn_8018E7A8(M2C_FIELD(arg0, s16 *, 0x38));
                fn_8018DB88(M2C_FIELD(arg0, s16 *, 0x38));
                M2C_FIELD(arg0, s16 *, 0x3E) = 0;
            }
            return 0;
        }
        if (arg0 != NULL) {
            M2C_FIELD(arg0, s16 *, 0x3E) = 0;
        }
        return 0;
    }
    return -1;
}
