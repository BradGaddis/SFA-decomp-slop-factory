#include "types.h"

extern void *lbl_6_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_6_data_4C;

s32 fn_6_9954(void *arg0, u32 arg6, u32 arg7) {
    s32 temp_r27;
    s32 temp_r28_2;
    s32 temp_r30;
    u8 var_r4_4;
    u32 temp_r28;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r4;
    u32 var_r4_2;
    u32 var_r4_3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r29;
    u8 temp_r3_2;
    u8 temp_r3_4;
    u8 temp_r3_6;
    u8 temp_r4;
    u8 temp_r4_3;
    u8 temp_r4_2;

    temp_r29 = M2C_FIELD(arg0, u8 *, 0x13D);
    temp_r30 = (s8) M2C_FIELD(arg0, u8 *, 0x142) * 8;
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x141) / 12;
    temp_r28 = M2C_FIELD(arg0, u8 *, 0x141) / 12;
    temp_r27 = M2C_FIELD(arg0, u8 *, 0x141) % 12;
    temp_ret = fn_800A0984((u32) (s8) temp_r29, 1U, (u32) (M2C_FIELD(arg0, u8 *, 0x141) / 12) >> 0x1FU, temp_r6, temp_r6 >> 0x1FU, (u32) M2C_FIELD(arg0, u8 *, 0x141), arg6, arg7);
    temp_r3 = temp_ret;
    var_r4 = (u32) (u64) temp_ret;
    if (!temp_r3) {
        goto block_2;
    }
    var_r4 = (u32) lbl_6_bss_260;
    M2C_FIELD(var_r4, s32 *, 0xB0) = 0;
block_2:
    if (temp_r3 == 0) {
        goto block_16;
    }
    temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x141);
    if (temp_r3_2 >= 0x64U) {
        goto block_9;
    }
    if (!temp_r27) {
        goto block_6;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_2 - 1);
    goto block_65;
block_6:
    temp_r4 = M2C_FIELD(arg0, u8 *, 0x141);
    temp_r0 = temp_r4 + 0xB;
    if (temp_r0 >= (u32) (strlen(*((u8 *)&lbl_6_data_4C + temp_r30), (s32) var_r4) / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B))) {
        goto block_8;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = temp_r0;
    goto block_65;
block_8:
    M2C_FIELD(arg0, u8 *, 0x141) = (u8) ((strlen(*((u8 *)&lbl_6_data_4C + temp_r30), (s32) temp_r4) / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B)) - 1);
    goto block_65;
block_9:
    if ((temp_r3_2 >= 0xC8U) != 0) {
        goto block_13;
    }
    if (temp_r3_2 < 0x67U) {
        goto block_12;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_2 - 1);
    goto block_65;
block_12:
    return -1;
block_13:
    if (temp_r3_2 < 0xC9U) {
        goto block_15;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_2 - 1);
    goto block_65;
block_15:
    M2C_FIELD(arg0, u8 *, 0x141) = 0x67U;
    goto block_65;
block_16:
    /* add `extern f32 fn_800A0984(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_800A0984((u32) (s8) temp_r29, 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    temp_r3_3 = temp_ret_2;
    var_r4_2 = (u32) (u64) temp_ret_2;
    if (temp_r3_3 == 0) {
        goto block_18;
    }
    var_r4_2 = (u32) lbl_6_bss_260;
    M2C_FIELD(var_r4_2, s32 *, 0xB0) = 0;
block_18:
    if (temp_r3_3 == 0) {
        goto block_32;
    }
    temp_r3_4 = M2C_FIELD(arg0, u8 *, 0x141);
    if (temp_r3_4 >= 0x64U) {
        goto block_25;
    }
    if (temp_r27 != 0xB) {
        goto block_22;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_4 - 0xB);
    goto block_65;
block_22:
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x141) + 1;
    if (temp_r0_2 >= (u32) (strlen(*((u8 *)&lbl_6_data_4C + temp_r30), (s32) var_r4_2) / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B))) {
        goto block_24;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = temp_r0_2;
    goto block_65;
block_24:
    M2C_FIELD(arg0, u8 *, 0x141) = (u8) ((M2C_FIELD(arg0, u8 *, 0x141) / 12) * 0xC);
    goto block_65;
block_25:
    if (temp_r3_4 >= 0xC8U) {
        goto block_29;
    }
    if (temp_r3_4 > 0x66U) {
        goto block_28;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_4 + 1);
    goto block_65;
block_28:
    M2C_FIELD(arg0, u8 *, 0x141) = 0xC8U;
    goto block_65;
block_29:
    if (temp_r3_4 > 0xC8U) {
        goto block_31;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_4 + 1);
    goto block_65;
block_31:
    return -1;
block_32:
    temp_r3_5 = fn_800A0984((u32) (s8) temp_r29, 8U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    if (temp_r3_5 == 0) {
        goto block_34;
    }
    M2C_FIELD(lbl_6_bss_260, s32 *, 0xB0) = 0;
block_34:
    if (temp_r3_5 == 0) {
        goto block_50;
    }
    temp_r3_6 = M2C_FIELD(arg0, u8 *, 0x141);
    if (temp_r3_6 != 0x64) {
        goto block_37;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = 0x31U;
    goto block_65;
block_37:
    if (temp_r3_6 != 0x65) {
        goto block_39;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = 0x32U;
    goto block_65;
block_39:
    if (temp_r3_6 != 0x66) {
        goto block_41;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = 0x32U;
    goto block_65;
block_41:
    if (temp_r3_6 != 0x67) {
        goto block_43;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = 0x34U;
    goto block_65;
block_43:
    if (temp_r3_6 != 0xC8) {
        goto block_45;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = 0x37U;
    goto block_65;
block_45:
    if (temp_r3_6 != 0xC9) {
        goto block_47;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = 0x3AU;
    goto block_65;
block_47:
    if ((s32) temp_r28 == 0) {
        goto block_49;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_6 - 0xC);
    goto block_65;
block_49:
    return -1;
block_50:
    temp_ret_3 = fn_800A0984((u32) (s8) temp_r29, 4U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    temp_r3_7 = temp_ret_3;
    var_r4_3 = (u32) (u64) temp_ret_3;
    if (!temp_r3_7) {
        goto block_52;
    }
    var_r4_3 = (u32) lbl_6_bss_260;
    M2C_FIELD(var_r4_3, s32 *, 0xB0) = 0;
block_52:
    if (temp_r3_7 == 0) {
        goto block_64;
    }
  temp_r0_3 = temp_r4_2 + 0xC;
     temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x141);
    if (temp_r0_3 >= (u32) (strlen(*((u8 *)&lbl_6_data_4C + temp_r30), (s32) var_r4_3) / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B))) {
        goto block_55;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = temp_r0_3;
    goto block_65;
block_55:
    if (temp_r4_2 < 0x64U) {
        goto block_57;
    }
    return -1;
block_57:
    if (temp_r27 > 2) {
        goto block_59;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = 0x66U;
    goto block_65;
block_59:
    if (temp_r27 > 5) {
        goto block_61;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = 0x67U;
    goto block_65;
block_61:
    if (temp_r27 > 8) {
        goto block_63;
    }
    M2C_FIELD(arg0, u8 *, 0x141) = 0xC8U;
    goto block_65;
block_63:
    M2C_FIELD(arg0, u8 *, 0x141) = 0xC9U;
    goto block_65;
block_64:
    return 0;
block_65:
    temp_r4_3 = M2C_FIELD(arg0, u8 *, 0x142);
    temp_r28_2 = (s8) temp_r4_3 * 8;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x141) >= 0x64U) {
        goto block_68;
    }
    var_r4_4 = (s8) M2C_FIELD(arg0, u8 *, 0x14B);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x141) < (u32) (strlen(*((u8 *)&lbl_6_data_4C + temp_r28_2), (s32) temp_r4_3) / (u32) var_r4_4)) {
        goto block_68;
    }
loop_67:
  var_r4_4 = (s8) M2C_FIELD(arg0, u8 *, 0x141);
     temp_r3_8 = strlen(*((u8 *)&lbl_6_data_4C + temp_r28_2), (s32) var_r4_4);
    temp_r0_4 = var_r4_4 - 0xC;
    M2C_FIELD(arg0, u8 *, 0x141) = temp_r0_4;
    if (temp_r0_4 >= (u32) (temp_r3_8 / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B))) {
        goto loop_67;
    }
block_68:
    return 1;
}
