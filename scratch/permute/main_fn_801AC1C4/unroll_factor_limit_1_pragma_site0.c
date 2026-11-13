#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219A30;

void fn_801AC1C4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u16 s0;
    s16 sp16;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s16 spE;
    s16 spC;
    s16 spA;
    s16 sp8;
    s16 temp_r7;
    s32 temp_cr0_eq;
    s32 temp_r6;
    u32 var_r30_2;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r29_3;
    u32 temp_r3;
    u32 var_r30;
    s32 var_r0;
    u32 var_r30_3;
    void **temp_r3_3;
    void *temp_r4;
    u32 b0;
    void *temp_r3_2;

    temp_cr0_eq = arg0 == 0;
    if (temp_cr0_eq != 0) {
        goto block_24;
    }
    if (!temp_cr0_eq) {
        goto block_3;
    }
    var_r0 = -1;
    goto block_4;
block_3:
    var_r0 = ((u8) M2C_FIELD(arg0, u8 *, 1) >> 1U) & 1;
block_4:
    if ((s32) arg1 == var_r0) {
        goto block_24;
    }
    fn_801AB718();
    if ((s32) arg1 != 1) {
        goto block_12;
    }
    var_r30 = arg0;
    M2C_FIELD(arg0, s32 *, 4) = -1;
    var_r29 = 0;
    goto loop_10;
block_7:
    temp_r3 = M2C_FIELD(var_r30, u32 *, 8);
    if (temp_r3 == 0) {
        goto block_9;
    }
    temp_r6 = M2C_FIELD(var_r30, s32 *, 0x18);
    sp8 = 1;
    temp_r7 = temp_r6 + (M2C_FIELD(arg0, s32 *, 0x20) - 1);
    spA = 0xA;
    spC = (s16) (temp_r6 >> 0x10);
    spE = (s16) temp_r6;
    sp10 = (s16) (temp_r7 >> 0x10);
    sp12 = temp_r7;
    sp14 = (s16) (temp_r6 >> 0x10);
    sp16 = (s16) temp_r6;
    fn_80148980(temp_r3, (u32) &sp8);
    fn_801488D8((void *) M2C_FIELD(var_r30, u32 *, 8), 1);
block_9:
    var_r30 += 4;
    var_r29 += 1;
loop_10:
    if (var_r29 < (s8) M2C_FIELD(arg0, u8 *, 3)) {
        goto block_7;
    }
    M2C_FIELD(arg0, u8 *, 1) = (u8) (M2C_FIELD(arg0, u8 *, 1) | 2);
    goto block_23;
block_12:
    if ((s32) arg1 != 0) {
        goto block_22;
    }
    var_r30_2 = arg0;
    var_r29_2 = 0;
    goto loop_17;
block_14:
    temp_r3_2 = M2C_FIELD(var_r30_2, void **, 8);
    if (temp_r3_2 == NULL) {
        goto block_16;
    }
    fn_801488D8(temp_r3_2, 0);
block_16:
    var_r30_2 += 4;
    var_r29_2 += 1;
loop_17:
    if (var_r29_2 < (s8) M2C_FIELD(arg0, u8 *, 3)) {
        goto block_14;
    }
    *((s32 *) &var_r30_3) = arg0;
    var_r29_3 = 0;
    goto loop_20;
block_19:
    temp_r3_3 = M2C_FIELD(var_r30_3, void ***, 0x38);
    temp_r4 = *temp_r3_3;
    M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0x14)(temp_r3_3, temp_r4);
    var_r30_3 += 4;
    var_r29_3 += 1;
loop_20:
    if (var_r29_3 < (s8) M2C_FIELD(arg0, u8 *, 2)) {
        goto block_19;
    }
    M2C_FIELD(arg0, u8 *, 1) = (u8) (M2C_FIELD(arg0, u8 *, 1) & 1);
    goto block_23;
block_22:
    fn_801AB68C((s32) &lbl_80219A30);
block_23:
    fn_801AB6F8();
block_24:
    return;
}
