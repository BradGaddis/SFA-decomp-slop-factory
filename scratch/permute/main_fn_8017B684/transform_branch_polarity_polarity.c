#include "types.h"

extern u8 *lbl_80386AA4;
extern s32 fn_8017C434(s32, u32);

u32 fn_8017B684(u32 arg0, u32 *arg1, u32 *arg2, u32 *arg3) {
    s32 var_r31;
    u32 temp_r3;
    u8 *temp_r30;

    temp_r30 = lbl_80386AA4;
    if (!(arg0 >= 0xFFFFFFF0U)) {
        return temp_r3;
    }
        var_r31 = fn_8017C434(M2C_FIELD(temp_r30, s32 *, 0x10) + 0x90, arg0);
        } else {
        var_r31 = fn_8017C434(M2C_FIELD(temp_r30, s32 *, 8) + 0x90, arg0);
        }
        if (var_r31 == 0) {
        var_r31 = (s32) (temp_r30 + 0x14);
        }
        temp_r3 = M2C_FIELD(M2C_FIELD(var_r31, void **, 0), u32 (**)(u32), 0x24)(var_r31);
        if (temp_r3 == 0) {
        if (arg3 != 0) {
        *arg3 = (s32) M2C_FIELD(var_r31, s32 *, 4);
        }
        if ((arg1 != 0) && (arg2 != 0)) {
        *arg1 = (s32) M2C_FIELD(var_r31, u16 *, 0xC);
        *arg2 = (s32) M2C_FIELD(var_r31, u16 *, 0xE);
        }
}
