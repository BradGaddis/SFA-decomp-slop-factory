#include "types.h"

extern u8 *lbl_80386AA4;
extern s32 fn_8017C434(s32, u32);

void fn_8017B5CC(u32 arg0, u32 *arg1, u32 *arg2, u32 *arg3, u32 *arg4) {
    u32 var_r31;
    u8 *temp_r30;

    temp_r30 = lbl_80386AA4;
    if (arg0 >= 0xFFFFFFF0U) {
        var_r31 = fn_8017C434(M2C_FIELD(temp_r30, s32 *, 0x10) + 0x90, arg0);
    } else {
        var_r31 = fn_8017C434(M2C_FIELD(temp_r30, s32 *, 8) + 0x90, arg0);
    }
    if (var_r31 == 0U) {
        var_r31 = (u32) (temp_r30 + 0x14);
    }
    if ((u32) M2C_FIELD(M2C_FIELD(var_r31, void **, 0), u32 (**)(u32), 0x24)(var_r31) == 0) {
        *arg3 = (s32) M2C_FIELD(var_r31, s32 *, 0x28);
        *arg4 = (s32) M2C_FIELD(var_r31, s32 *, 0x2C);
        *arg1 = (s32) M2C_FIELD(var_r31, u16 *, 0xC);
        *arg2 = (s32) M2C_FIELD(var_r31, u16 *, 0xE);
    }
}
