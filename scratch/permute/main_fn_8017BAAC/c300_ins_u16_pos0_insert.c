#include "types.h"

extern s32 lbl_80386AA0;
extern void *lbl_80386AA4;

void fn_8017BAAC(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    u32 var_r31;
    u32 var_r3;
    u8 *temp_r30;
    void *temp_r3;

    var_r3 = arg0;
    if (var_r3 < 0x10000000U) {
        var_r3 += lbl_80386AA0;
    }
    temp_r30 = lbl_80386AA4;
    if (var_r3 >= -0x10U) {
        var_r31 = fn_8017C434(M2C_FIELD(temp_r30, s32 *, 0x10) + 0x90);
    } else {
        var_r31 = fn_8017C434(M2C_FIELD(temp_r30, s32 *, 8) + 0x90);
    }
    if (var_r31 == 0) {
        var_r31 = (u32) (temp_r30 + 0x14);
    }
    if (M2C_FIELD(M2C_FIELD(var_r31, void **, 0), u32 (**)(u32), 0x24)(var_r31) != 0U) {
        if (arg1 != 0) {
            M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
        }
        if (arg2 != 0) {
            M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
        }
    } else {
        if (arg1 != 0) {
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) M2C_FIELD(var_r31, u8 ***, 0x1C);
        }
        if (arg2 != 0) {
            temp_r3 = M2C_FIELD(var_r31, void **, 0x24);
            if (M2C_FIELD(M2C_FIELD(temp_r3, void **, 0), u32 (**)(void *), 0x24)(temp_r3) == 0U) {
                M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(M2C_FIELD(var_r31, void **, 0x24), s32 *, 0x1C);
            }
        }
    }
}
