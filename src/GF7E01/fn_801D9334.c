#include "types.h"

void fn_801D9334(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x34C8);
    if (temp_r3 != NULL) {
        if ((s32) M2C_FIELD(temp_r3, s32 *, 0xDB8) < 0) {
            M2C_FIELD(temp_r3, s32 *, 0xDB8) = arg1;
        }
        if ((s32) M2C_FIELD(temp_r3, s32 *, 0xDBC) < 0) {
            M2C_FIELD(temp_r3, s32 *, 0xDBC) = arg2;
        }
    }
}
