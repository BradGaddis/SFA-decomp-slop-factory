#include "types.h"


u32 fn_801D08F0(u32 arg0) {
    u16 s0;
    u32 sp18;
    s32 sp14;
    s32 sp10;
    M2C_UNK spC;
    s32 sp8;
    s32 temp_r27_2;
    s32 temp_r3;
    s32 temp_ret;
    s32 var_r29;
    s32 var_r31;
    u32 temp_r24;
    u32 temp_r24_2;
    u32 temp_r27;
    u32 var_r26;
    u32 var_r27;
    u32 var_r28;
    u32 var_r30;
    u32 var_r3;

    u8 *sp24;
    u8 *sp1C;
    u32 saved_reg_r30;
    u32 saved_reg_r28;
    u32 saved_reg_r26;
    *((s32 *) &var_r26) = saved_reg_r26;
    var_r28 = saved_reg_r28;
    var_r30 = saved_reg_r30;
    temp_r27 = fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F84));
    temp_r24 = fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F80));
    if ((s32) (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F88)) & (temp_r27 & temp_r24)) != 1) {
        goto block_2;
    }
    return 0U;
block_2:
    temp_r27_2 = M2C_FIELD[0](arg0, s32 **, 0x1F74);
    temp_r24_2 = fn_801D946C((void *) arg0, 0x56);
    fn_801B1EAC(temp_r27_2, fn_801D946C((void *) arg0, 0x55), (s32) temp_r24_2);
    var_r27 = 0;
    var_r31 = 0;
    var_r29 = 0;
    goto loop_13;
block_3:
    var_r3 = fn_801CD020(arg0, M2C_FIELD(arg0, u32 *, 0x1F7C), (u32) &sp18);
    if ((s32) var_r3 == 0) {
        goto block_5;
    }
    goto block_6;
block_5:
    var_r26 = (unsigned int) (sp1C);
    var_r3 = 0;
    var_r28 = sp18;
    var_r30 = (unsigned int) (var_r26 + sp24);
block_6:
    var_r27 = var_r3;
    if ((s32) var_r3 != 0) {
        goto block_14;
    }
    var_r27 = fn_801D027C(arg0, var_r28, var_r26, (u32) &sp10, (u32) &sp14, var_r30);
    if (var_r27 != 0) {
        goto block_14;
    }
    if (!sp10) {
        goto block_14;
    }
    temp_r3 = fn_801CCCC0(arg0, M2C_FIELD(arg0, u32 *, 0x1F7C), (u32) sp10);
    var_r27 = 0;
    if (temp_r3 == 0) {
        goto block_11;
    }
    var_r27 = (u32) temp_r3;
block_11:
    if ((s32) var_r27 != 0) {
        goto block_14;
    }
    var_r31 += sp14;
    var_r29 += sp10;
loop_13:
    if ((var_r29 < 0x7FFFFFFF) != 0) {
        goto block_3;
    }
block_14:
    fn_801CC770(M2C_FIELD(arg0, u32 *, 0x131C), (u32) &sp8, (u32) &spC);
    temp_ret = fn_801CC744();
    M2C_FIELD(arg0, u32 *, 0x984) = (u32) (u64) temp_ret;
    M2C_FIELD(arg0, s32 *, 0x980) = temp_ret;
    M2C_FIELD(arg0, s32 *, 0x98C) = (s32) (M2C_FIELD(arg0, s32 *, 0x98C) + var_r29);
    M2C_FIELD(arg0, s32 *, 0x988) = (s32) (M2C_FIELD(arg0, s32 *, 0x988) + (var_r29 >> 0x1F) + M2C_CARRY);
    M2C_FIELD(arg0, s32 *, 0x994) = (s32) (M2C_FIELD(arg0, s32 *, 0x994) + var_r31);
    M2C_FIELD(arg0, s32 *, 0x990) = (s32) (M2C_FIELD(arg0, s32 *, 0x990) + (var_r31 >> 0x1F) + M2C_CARRY);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) != 2) {
        goto block_16;
    }
    fn_801CF374((void *) arg0);
block_16:
    return var_r27;
}
