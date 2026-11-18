#include "types.h"

extern M2C_UNK fn_80134600();                  /* extern */
extern M2C_UNK lbl_803857A8;

u32 fn_80130C38(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK sp1C;
    u32 sp18;
    u32 sp14;
    M2C_UNK **temp_r3;
    s32 *var_r6;
    s32 temp_r0_2;
    s32 temp_r8;
    s32 var_r31;
    u32 temp_r0;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    u32 var_r4;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_6;
    u8 *temp_r5_7;
    u8 *temp_r6;
    u8 *temp_r6_2;
    u8 *temp_r6_3;
    u8 *temp_r6_4;
    u8 *temp_r6_5;
    u8 *temp_r6_6;
    u8 *var_r5;

    fn_80134600(&sp18, &sp14);
    fn_801F7320((u32) &sp1C, (u32) &lbl_803857A8);
    var_r31 = 0;
    if (arg2 == 0) {
        goto block_6;
    }
    var_r3 = arg2;
    goto loop_5;
block_4:
    var_r3 += 4;
    var_r31 += 1;
loop_5:
    if ((u32) M2C_FIELD(var_r3, M2C_UNK *, 0) != 0U) {
        goto block_4;
    }
block_6:
    temp_r3 = (int **) (fn_8012EE04((var_r31 + 2) * 4, 1U));
    *temp_r3 = &sp1C;
    var_r5 = (unsigned char *) (arg2 + 4);
    var_r6 = (int *) (temp_r3 + 4);
    temp_r8 = var_r31 + 1;
    var_r4 = temp_r8 - 1;
    if (temp_r8 <= 1) {
        goto block_14;
    }
    temp_r0 = var_r4 >> 3U;
    var_ctr = temp_r0;
    if (temp_r0 == 0) {
        goto block_12;
    }
loop_10:
    temp_r5 = var_r5 + 4;
    M2C_FIELD(var_r6, s32 *, 0) = M2C_FIELD(var_r5, s32 *, -4);
    temp_r6 = (unsigned char *) (var_r6 + 4);
    temp_r5_2 = temp_r5 + 4;
    M2C_FIELD(var_r6, s32 *, 4) = (s32) M2C_FIELD(temp_r5, s32 *, -4);
    temp_r6_2 = temp_r6 + 4;
    temp_r5_3 = temp_r5_2 + 4;
    M2C_FIELD(temp_r6, s32 *, 4) = (s32) M2C_FIELD(temp_r5_2, s32 *, -4);
    temp_r6_3 = temp_r6_2 + 4;
    temp_r5_4 = temp_r5_3 + 4;
    M2C_FIELD(temp_r6_2, s32 *, 4) = (s32) M2C_FIELD(temp_r5_3, s32 *, -4);
    temp_r6_4 = temp_r6_3 + 4;
    temp_r5_5 = temp_r5_4 + 4;
    M2C_FIELD(temp_r6_3, s32 *, 4) = (s32) M2C_FIELD(temp_r5_4, s32 *, -4);
    temp_r6_5 = temp_r6_4 + 4;
    temp_r5_6 = temp_r5_5 + 4;
    M2C_FIELD(temp_r6_4, s32 *, 4) = (s32) M2C_FIELD(temp_r5_5, s32 *, -4);
    temp_r6_6 = temp_r6_5 + 4;
    temp_r5_7 = temp_r5_6 + 4;
    M2C_FIELD(temp_r6_5, s32 *, 4) = (s32) M2C_FIELD(temp_r5_6, s32 *, -4);
    var_r5 = temp_r5_7 + 4;
    M2C_FIELD(temp_r6_6, s32 *, 4) = (s32) M2C_FIELD(temp_r5_7, s32 *, -4);
    var_r6 = (int *) (temp_r6_6 + 4 + 4);
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_10;
    }
    var_r4 &= 7;
    if (var_r4 == 0) {
        goto block_14;
    }
block_12:
    var_ctr_2 = var_r4;
loop_13:
    temp_r0_2 = M2C_FIELD(var_r5, s32 *, -4);
    var_r5 += 4;
    *var_r6 = temp_r0_2;
    var_r6 += 4;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_13;
    }
block_14:
    return fn_801307B4(-1U, arg1, sp18, sp14, 0U);
}
