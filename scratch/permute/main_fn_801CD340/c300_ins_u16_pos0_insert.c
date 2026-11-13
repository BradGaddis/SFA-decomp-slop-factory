#include "types.h"

u32 fn_801CD340(u32 arg0, u32 arg1) {
    u16 s0;
    M2C_UNK sp8;
    s32 temp_r30;
    s32 var_r0;
    s32 var_r0_2;
    u8 *temp_r29;
    u8 *temp_r28;

    if ((u32) M2C_FIELD(arg1, u32 *, 4) == 0U) {
        var_r0 = -1;
    } else if ((s32) M2C_FIELD(arg1, s32 *, 0) == 0) {
        if ((u32) M2C_FIELD(arg1, u32 *, 8) == 0U) {
            var_r0 = -1;
        } else if ((s32) M2C_FIELD(arg1, s32 *, 0xC) <= 0) {
            var_r0 = -1;
        } else if ((s32) M2C_FIELD(arg1, s32 *, 0x14) > 0) {
            var_r0 = -1;
        } else {
            goto block_9;
        }
    } else {
block_9:
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return fn_801CEB3C((s32) arg0, -0xFFFBF8);
    }
    if (fn_801DB13C((s32) arg0, 1) != 0) {
        var_r0_2 = 0;
    } else if (fn_801DB13C((s32) arg0, 2) != 0) {
        var_r0_2 = 1;
    } else if (fn_801DB13C((s32) arg0, 3) != 0) {
        var_r0_2 = 2;
    } else {
        var_r0_2 = 0;
    }
    temp_r28 = (unsigned char *)(arg0 + (var_r0_2 * 0x74));
    temp_r29 = temp_r28 + 0x1318;
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0x1308) != 4) {
        return fn_801CEB3C((s32) arg0, -0xFFFBF7);
    }
    temp_r30 = M2C_FIELD(arg1, u32 *, 4) != 0U;
    fn_801CEA24();
    M2C_FIELD(temp_r28, s32 *, 0x130C) = temp_r30;
    M2C_STRUCT_COPY(temp_r29, arg1, 0x18);
    M2C_FIELD(temp_r29, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r29, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r29, s32 *, 0x20) = 0;
    M2C_FIELD(temp_r29, s32 *, 0x24) = 0;
    fn_801D8B74(temp_r29 + 0x28);
    fn_801CEA04();
    return 0U;
}
