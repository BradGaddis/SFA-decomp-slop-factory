#include "types.h"
extern u32 fn_801CB4C4();

s32 fn_801CABCC(void *arg0) {
    void *var_r6;
    void *temp_r31;
    void *temp_r30;
    u32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, u32 *, 0x34C8);
    temp_r31 = M2C_FIELD(arg0, void **, 0x1FFC);
    if (temp_r4 == 0U) {
        var_r6 = NULL;
    } else if ((s32) M2C_FIELD(temp_r31, s32 *, 0x40) > 0) {
        var_r6 = NULL;
    } else {
        var_r6 = (void *)(temp_r4 + 0xD0C);
    }
    if (var_r6 == NULL) {
        return 0;
    }
    temp_r30 = M2C_FIELD(temp_r31, void **, 0);
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0x34) != 0) {
        return 0;
    }
    if ((s32) M2C_FIELD(var_r6, s32 *, 0) == 0) {
        return 0;
    }
    fn_8019EB9C(temp_r30, M2C_FIELD(var_r6, s32 *, 0xC), M2C_FIELD(var_r6, s32 *, 0x10), M2C_FIELD(var_r6, s32 *, 0x14));
    fn_801A2278(temp_r30, 0);
    M2C_FIELD(temp_r31, s32 *, 0x34) = 1;
    M2C_FIELD(temp_r31, u32 (**)(u32, u32, u32, u32), 0x3C) = fn_801CB4C4;
    return 0;
}
