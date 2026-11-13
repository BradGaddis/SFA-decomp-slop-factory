#include "types.h"


u32 fn_8017E0C0(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    s32 temp_r3;
    s32 var_r30;
    s32 var_r3_2;
    u32 var_r31;
    u32 var_r3;

    if (arg1 >= -0x10U) {
        var_r31 = fn_8017C434(M2C_FIELD(arg0, s32 *, 0x10) + 0x90);
    } else {
        var_r31 = fn_8017C434(M2C_FIELD(arg0, s32 *, 8) + 0x90);
    }
    if (var_r31 == 0) {
        var_r31 = arg0 + 0x14;
    }
    var_r3 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK *, 0), u32 (**)(u32), 0x24)(var_r31);
    if (var_r3 == 0) {
        var_r3_2 = fn_8017C340(M2C_FIELD(arg0, s32 *, 0xC) + 0x70);
        if ((u32) var_r3_2 == 0U) {
            var_r3_2 = arg0 + 0x4C;
        }
        var_r30 = var_r3_2;
        if (M2C_FIELD(M2C_FIELD(var_r3_2, M2C_UNK *, 0), u32 (**)(), 0x24)() != 0U) {
            temp_r3 = fn_8017DE44(arg0, arg1);
            var_r30 = temp_r3;
            M2C_FIELD(var_r30, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r3, s16 *, 0x20) - 1);
            if ((s16) M2C_FIELD(var_r30, s16 *, 0x20) < 0) {
                M2C_FIELD(var_r30, s16 *, 0x20) = 0;
            }
        }
        var_r3 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK *, 0), u32 (**)(u32, s32), 0x1C)(var_r31, var_r30);
    }
    return var_r3;
}
