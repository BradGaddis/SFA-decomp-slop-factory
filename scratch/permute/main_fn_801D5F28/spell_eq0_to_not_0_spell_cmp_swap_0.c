#include "types.h"


u32 fn_801D5F28(u32 arg0) {
    M2C_UNK sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r7_4;
    s32 temp_r7_5;
    s32 temp_r7_6;
    s32 temp_r7_7;
    s32 temp_r7_8;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r3;
    u32 temp_ret;
    u8 *temp_r6;
    void *var_r31;
    u8 *var_r4;
    void *var_r5;

    fn_801CEA24();
    temp_r6 = M2C_FIELD(arg0, void **, 0x1FB8);
    var_r31 = NULL;
    var_r5 = NULL;
    var_r3 = 0;
    temp_r0 = M2C_FIELD(temp_r6, s32 *, 0x178);
    var_r4 = temp_r6 + 0x180;
    var_ctr = temp_r0;
    if (0 >= temp_r0) {
        goto block_50;
    }
loop_1:
    temp_r0_2 = M2C_FIELD(var_r4, s32 *, 0);
    if (temp_r0_2 == 2) {
        goto block_3;
    }
    if (temp_r0_2 != 4) {
        goto block_49;
    }
block_3:
    var_r3 += 1;
    if (var_r5 != NULL) {
        goto block_5;
    }
    var_r0 = 1;
    goto block_24;
block_5:
    temp_r7 = M2C_FIELD(var_r4, s32 *, 0x48);
    temp_r0_3 = M2C_FIELD(var_r5, s32 *, 0x48);
    if (temp_r7 >= temp_r0_3) {
        goto block_7;
    }
    var_r0 = 1;
    goto block_24;
block_7:
    if (temp_r7 <= temp_r0_3) {
        goto block_9;
    }
    var_r0 = 0;
    goto block_24;
block_9:
    temp_r7_2 = M2C_FIELD(var_r4, s32 *, 0x8C);
    temp_r0_4 = M2C_FIELD(var_r5, s32 *, 0x8C);
    if (temp_r7_2 >= temp_r0_4) {
        goto block_11;
    }
    var_r0 = 1;
    goto block_24;
block_11:
    if (temp_r7_2 <= temp_r0_4) {
        goto block_13;
    }
    var_r0 = 0;
    goto block_24;
block_13:
    temp_r7_3 = M2C_FIELD(var_r4, s32 *, 0x88);
    temp_r0_5 = M2C_FIELD(var_r5, s32 *, 0x88);
    if (temp_r7_3 >= temp_r0_5) {
        goto block_15;
    }
    var_r0 = 1;
    goto block_24;
block_15:
    if (temp_r7_3 <= temp_r0_5) {
        goto block_17;
    }
    var_r0 = 0;
    goto block_24;
block_17:
    temp_r8 = M2C_FIELD(var_r5, s32 *, 0x6C);
    temp_r7_4 = M2C_FIELD(var_r4, s32 *, 0x6C);
    if ((s32) (temp_r7_4 - temp_r8) <= 0x200) {
        goto block_19;
    }
    var_r0 = 1;
    goto block_24;
block_19:
    if ((s32) (temp_r8 - temp_r7_4) <= 0x200) {
        goto block_21;
    }
    var_r0 = 0;
    goto block_24;
block_21:
    if (temp_r7_4 >= temp_r8) {
        goto block_23;
    }
    var_r0 = 1;
    goto block_24;
block_23:
    var_r0 = 0;
block_24:
    if (!var_r0) {
        goto block_26;
    }
    var_r31 = var_r5;
    var_r5 = var_r4;
    goto block_49;
block_26:
    if (var_r31 != NULL) {
        goto block_28;
    }
    var_r0_2 = 1;
    goto block_47;
block_28:
    temp_r7_5 = M2C_FIELD(var_r4, s32 *, 0x48);
    temp_r0_6 = M2C_FIELD(var_r31, s32 *, 0x48);
    if (temp_r7_5 >= temp_r0_6) {
        goto block_30;
    }
    var_r0_2 = 1;
    goto block_47;
block_30:
    if (temp_r7_5 <= temp_r0_6) {
        goto block_32;
    }
    var_r0_2 = 0;
    goto block_47;
block_32:
    temp_r7_6 = M2C_FIELD(var_r4, s32 *, 0x8C);
    temp_r0_7 = M2C_FIELD(var_r31, s32 *, 0x8C);
    if (temp_r7_6 >= temp_r0_7) {
        goto block_34;
    }
    var_r0_2 = 1;
    goto block_47;
block_34:
    if (temp_r7_6 <= temp_r0_7) {
        goto block_36;
    }
    var_r0_2 = 0;
    goto block_47;
block_36:
    temp_r7_7 = M2C_FIELD(var_r4, s32 *, 0x88);
    temp_r0_8 = M2C_FIELD(var_r31, s32 *, 0x88);
    if (temp_r7_7 >= temp_r0_8) {
        goto block_38;
    }
    var_r0_2 = 1;
    goto block_47;
block_38:
    if (temp_r7_7 <= temp_r0_8) {
        goto block_40;
    }
    var_r0_2 = 0;
    goto block_47;
block_40:
    temp_r8_2 = M2C_FIELD(var_r31, s32 *, 0x6C);
    temp_r7_8 = M2C_FIELD(var_r4, s32 *, 0x6C);
    if ((s32) (temp_r7_8 - temp_r8_2) <= 0x200) {
        goto block_42;
    }
    var_r0_2 = 1;
    goto block_47;
block_42:
    if ((s32) (temp_r8_2 - temp_r7_8) <= 0x200) {
        goto block_44;
    }
    var_r0_2 = 0;
    goto block_47;
block_44:
    if (temp_r7_8 >= temp_r8_2) {
        goto block_46;
    }
    var_r0_2 = 1;
    goto block_47;
block_46:
    var_r0_2 = 0;
block_47:
    if (var_r0_2 == 0) {
        goto block_49;
    }
    var_r31 = var_r4;
block_49:
    var_r4 += 0xE0;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
block_50:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) == 4) {
        goto block_52;
    }
    var_r0_3 = 0;
    goto block_62;
block_52:
    if (var_r3 > 1) {
        goto block_54;
    }
    var_r0_3 = 0;
    goto block_62;
block_54:
    if (var_r3 != 2) {
        goto block_57;
    }
    if ((s32) M2C_FIELD(temp_r6, s32 *, 0x7C) != 0) {
        goto block_57;
    }
    var_r0_3 = 0;
    goto block_62;
block_57:
    temp_ret = fn_801D946C((void *) arg0, 0xF);
    if (temp_ret != 0) {
        goto block_59;
    }
    var_r0_3 = 1;
    goto block_62;
block_59:
    if (fn_801D987C(arg0, M2C_FIELD(var_r31, u32 *, 0x38), M2C_FIELD(var_r31, u32 *, 0x3C), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)) == 0) {
        goto block_61;
    }
    var_r0_3 = 1;
    goto block_62;
block_61:
    var_r0_3 = 0;
block_62:
    if (var_r0_3 != 0) {
        goto block_64;
    }
    var_r31 = NULL;
block_64:
    fn_801CEA04();
    return (u32) var_r31;
}