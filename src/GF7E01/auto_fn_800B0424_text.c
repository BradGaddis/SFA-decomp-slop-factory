#include "types.h"

extern u32 lbl_80386070;

u32 fn_800B0424(u32 arg0, u32 arg1) {
    u32 temp_r26;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 var_r29;
    u32 var_r30;
    u32 var_r3;
    u8 temp_r0;
    void *__restrict temp_r27;
    u8 *var_r28;
    u8 *var_r31;

    var_r3 = arg0;
    temp_r26 = var_r3;
    if ((u32) lbl_80386070 == 0U) {
        goto block_22;
    }
    if (arg1 == 0) {
        goto block_3;
    }
    fn_80160030(M2C_FIELD(temp_r26, s32 *, 8));
    var_r3 = fn_80160030(M2C_FIELD(temp_r26, s32 *, 0xC));
block_3:
    var_r28 = M2C_FIELD(temp_r26, void **, 0x20);
    var_r29 = 0U;
    goto loop_21;
block_4:
    temp_r0 = M2C_FIELD(var_r28, u8 *, 0);
    temp_r27 = M2C_FIELD(var_r28, void **, 4);
    if ((s32) temp_r0 == 0xB) {
        goto block_10;
    }
    if ((s32) temp_r0 >= 0xB) {
        goto block_8;
    }
    if ((s32) temp_r0 >= 8) {
        goto block_19;
    }
    goto block_20;
block_8:
    if ((s32) temp_r0 == 0x12) {
        goto block_19;
    }
    goto block_20;
block_10:
    temp_r3 = M2C_FIELD(temp_r27, u32 *, 0x54);
    if (temp_r3 == 0U) {
        goto block_12;
    }
    fn_80160030((s32) temp_r3);
block_12:
    temp_r3_2 = M2C_FIELD(temp_r27, u32 *, 0x58);
    if (temp_r3_2 == 0U) {
        goto block_14;
    }
    fn_80160030((s32) temp_r3_2);
block_14:
    var_r31 = temp_r27;
    var_r30 = 0U;
    goto loop_18;
block_15:
    temp_r3_3 = M2C_FIELD(var_r31, u32 *, 0x10);
    if (temp_r3_3 == 0) {
        goto block_17;
    }
    fn_80160B24(temp_r3_3);
block_17:
    var_r31 += 4;
    var_r30 += 1;
loop_18:
    if (var_r30 < (u32) M2C_FIELD(temp_r27, u32 *, 0xC)) {
        goto block_15;
    }
block_19:
    var_r3 = fn_80160B24(M2C_FIELD(temp_r27, u32 *, 0));
block_20:
    var_r29 += 1;
    var_r28 += 0x30;
loop_21:
    if (var_r29 < (u32) M2C_FIELD(temp_r26, u32 *, 0x10)) {
        goto block_4;
    }
block_22:
    return var_r3;
}
