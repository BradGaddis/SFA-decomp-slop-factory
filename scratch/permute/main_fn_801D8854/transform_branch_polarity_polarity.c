#include "types.h"


u32 fn_801D8854(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_cr0_lt;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r12;
    s32 temp_r29;
    s32 temp_r31;
    s32 var_ctr;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r8;
    u32 temp_r0_2;
    u32 temp_r10;
    u32 temp_r11;
    u32 temp_r30;
    u32 temp_r3;
    u32 var_r5;
    void *temp_r3_2;
    void *temp_r9;
    void *temp_r7;

    var_r5 = arg2;
    M2C_FIELD(((u8 *)0), s32 *, 4) = -1;
    *((u8 *)0) = -1;
    temp_r7 = (void *) (arg0 + (arg1 * 0x74));
    temp_r11 = M2C_FIELD(temp_r7, u32 *, 0x1340);
    temp_r30 = M2C_FIELD(temp_r7, u32 *, 0x1320);
    temp_r29 = M2C_FIELD(temp_r7, s32 *, 0x1324);
    if (!(temp_r11 != 0U)) {
        return 0U;
    }
        goto block_2;
block_2:
    temp_r10 = temp_r30 + temp_r29;
    if (var_r5 < temp_r10) {
        goto block_4;
    }
    var_r5 -= temp_r29;
block_4:
    temp_r0 = M2C_FIELD(temp_r7, s32 *, 0x1348);
    if (temp_r0 == 0) {
        goto block_23;
    }
    temp_r12 = M2C_FIELD(temp_r7, s32 *, 0x1350);
    var_r8 = 0;
    temp_r31 = M2C_FIELD(temp_r7, s32 *, 0x1344);
    var_r4 = temp_r12;
    var_ctr = temp_r0;
    if (temp_r0 <= 0) {
        goto block_18;
    }
loop_6:
    temp_r9 = (void *) (temp_r11 + (var_r4 * 0x10));
    temp_r3 = M2C_FIELD(temp_r9, u32 *, 8);
    temp_r0_2 = temp_r3 + M2C_FIELD(temp_r9, s32 *, 0xC);
    if (temp_r0_2 > temp_r10) {
        goto block_10;
    }
    if (var_r5 < temp_r3) {
        goto block_15;
    }
    if (var_r5 >= temp_r0_2) {
        goto block_15;
    }
    goto block_19;
block_10:
    if (temp_r3 > var_r5) {
        goto block_12;
    }
    if (var_r5 < temp_r10) {
        goto block_19;
    }
block_12:
    if (temp_r30 > var_r5) {
        goto block_15;
    }
    if (var_r5 >= (u32) (temp_r0_2 - temp_r29)) {
        goto block_15;
    }
    goto block_19;
block_15:
    temp_r0_3 = var_r4 + 1;
    temp_cr0_lt = temp_r0_3 < temp_r31;
    var_r4 = temp_r0_3 - temp_r31;
    if (temp_cr0_lt == 0) {
        goto block_17;
    }
    var_r4 = temp_r0_3;
block_17:
    var_r8 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_6;
    }
block_18:
    var_r8 = -1;
block_19:
    if (var_r8 == -1) {
        goto block_23;
    }
    temp_r0_4 = temp_r12 + var_r8;
    var_r4_2 = temp_r0_4 - temp_r31;
    if (temp_r0_4 >= temp_r31) {
        goto block_22;
    }
    var_r4_2 = temp_r0_4;
block_22:
    M2C_FIELD(temp_r7, s32 *, 0x1348) = (s32) (M2C_FIELD(temp_r7, s32 *, 0x1348) - var_r8);
    M2C_FIELD(temp_r7, s32 *, 0x1350) = var_r4_2;
    temp_r3_2 = (void *) (M2C_FIELD(temp_r7, u32 *, 0x1340) + (var_r4_2 * 0x10));
    *((u8 *)0) = M2C_FIELD(temp_r3_2, f64 *, 0);
    M2C_FIELD(((u8 *)0), f64 *, 8) = (f64) M2C_FIELD(temp_r3_2, f64 *, 8);
block_23:
    return 0U;
}
