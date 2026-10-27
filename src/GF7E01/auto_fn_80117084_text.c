#include "types.h"

s32 fn_8001EEC0(void *);                            /* extern */
M2C_UNK fn_800EB088(s32, u8, M2C_UNK, M2C_UNK);     /* extern */

s32 fn_80117084(void *arg0, void *arg1, s32 arg2) {
    s16 temp_r0;
    s32 temp_r3_2;
    u8 temp_r3;

    temp_r3 = M2C_FIELD(arg0, u8 *, 0xF4);
    if (temp_r3 & 0x60) {
        return 0;
    }
    if (M2C_FIELD(arg0, s16 *, 0xDE) < 0) {
        return 0;
    }
    if (temp_r3 & 0x80) {
        M2C_FIELD(arg0, u8 *, 0xF5) = (u8) M2C_FIELD(arg1, u8 *, 0x2A);
        temp_r3_2 = fn_8001EEC0(arg1);
        temp_r0 = M2C_FIELD(arg0, s16 *, 0xDE);
        if (temp_r3_2 > temp_r0) {
            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        } else {
            M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (temp_r0 - temp_r3_2);
        }
        fn_800EB088(arg2 + 8, M2C_FIELD(arg1, u8 *, 0x2A), 5, 0);
        if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 0x60);
        }
    }
    return 0;
}
