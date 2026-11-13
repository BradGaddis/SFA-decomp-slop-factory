#include "types.h"
extern u32 saved_reg_lr;

u32 fn_8017D7F8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s32 arg_sp8, s32 arg_spC) {
    u32 var_r21;
    void *__restrict temp_r3;

    if (!(arg1 >= -0x10U)) {
        return 0U;
    }
        var_r21 = fn_8017C434(M2C_FIELD(arg0, s32 *, 0x10) + 0x90);
        } else {
        var_r21 = fn_8017C434(M2C_FIELD(arg0, s32 *, 8) + 0x90);
        }
        if (var_r21 == 0) {
        var_r21 = arg0 + 0x14;
        }
        if (M2C_FIELD(M2C_FIELD(var_r21, void **, 0), u32 (**)(u32), 0x24)(var_r21) == 0U) {
        M2C_FIELD(var_r21, s16 *, 0x20) = (s16) (M2C_FIELD(var_r21, s16 *, 0x20) + 1);
        return var_r21;
        }
        temp_r3 = (void *)(fn_8017D924(arg0, arg1));
        M2C_FIELD(M2C_FIELD(temp_r3, void **, 0), M2C_UNK (**)(u32, u32), 0x18)(arg4, arg5);
        M2C_FIELD(temp_r3, u32 *, 0x28) = arg6;
        M2C_FIELD(temp_r3, u32 *, 0x2C) = arg7;
        M2C_FIELD(M2C_FIELD(temp_r3, void **, 0), M2C_UNK (**)(void *, u32), 0x14)(temp_r3, arg2);
        M2C_FIELD(temp_r3, u32 *, 0x30) = arg3;
        M2C_FIELD(temp_r3, s32 *, 0x10) = arg_sp8;
        M2C_FIELD(temp_r3, s32 *, 0x14) = arg_spC;
        if (fn_8017C938(M2C_FIELD(arg0, s32 *, 4), (s32) temp_r3) != 0) {
        return (u32) temp_r3;
}
