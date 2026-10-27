#include "types.h"

M2C_UNK fn_800885C4(void *, u32);                   /* extern */

void fn_8007F254(void *arg0, void *arg1) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;

    if (((u32) M2C_FIELD(arg0, u32 *, 0x130) != 0U) && ((fn_800885C4(arg0, M2C_FIELD(arg0, u32 *, 0x130)), M2C_FIELD(arg0, s8 *, 0x11A) = 0, M2C_FIELD(arg0, s8 *, 0x11B) = 0, M2C_FIELD(arg0, s8 *, 0x11C) = 0, temp_r3 = M2C_FIELD(arg1, s32 *, 8), (((temp_r3 & 0xC) == 0) != 0)) || !(temp_r3 & 3))) {
        temp_r3_2 = M2C_FIELD(arg1, s32 *, 0x10);
        if (temp_r3_2 & 2) {
            M2C_FIELD(arg0, s8 *, 0x11B) = 1;
        } else if (temp_r3_2 & 1) {
            M2C_FIELD(arg0, s8 *, 0x11B) = -1;
        }
        temp_r3_3 = M2C_FIELD(arg1, s32 *, 0x10);
        if (temp_r3_3 & 4) {
            M2C_FIELD(arg0, s8 *, 0x11C) = -1;
            return;
        }
        if (temp_r3_3 & 8) {
            M2C_FIELD(arg0, s8 *, 0x11C) = 1;
        }
    }
}
