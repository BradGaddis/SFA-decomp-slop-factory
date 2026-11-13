#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80297404;

void fn_801AB768(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r30;
    u32 temp_r3_2;
    u32 var_r0;
    u32 var_r31;
    void *__restrict temp_r3;
    u32 b0;

    if ((arg0 != 0) && ((s32) arg1 < (s8) M2C_FIELD(arg0, u8 *, 2))) {
        var_r0 = 0xF;
        if ((s32) arg2 < 0xF) {
            var_r0 = arg2;
        }
        var_r31 = -0xFU;
        if ((s32) var_r0 > -0xF) {
            var_r31 = var_r0;
        }
        temp_r30 = arg1 * 4;
        temp_r3 = (void *)(temp_r30 + arg0);
        if ((s32) var_r31 != (s32) M2C_FIELD(temp_r3, s32 *, 0x88)) {
            M2C_FIELD(temp_r3, s32 *, 0x88) = (s32) var_r31;
            fn_801AB718();
            temp_r3_2 = M2C_FIELD((arg0 + temp_r30), u32 *, 8);
            if (temp_r3_2 != 0) {
                fn_8014CBD0(temp_r3_2, M2C_FIELD(((u8 *)&lbl_80297404 + (var_r31 * 4)), u32 *, 0x3C), M2C_ERROR(/* Read from unset register $r5 */));
            }
            fn_801AB6F8();
        }
    }
}
