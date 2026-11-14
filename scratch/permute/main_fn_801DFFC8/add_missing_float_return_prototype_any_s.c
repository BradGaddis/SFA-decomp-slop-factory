#include "types.h"

extern M2C_UNK memcpy();                      /* extern */
extern M2C_UNK memset();                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A9B8;

void fn_801DFFC8(u32 arg0, u32 arg1) {
    void *sp10;
    s32 spC;
    u32 sp8;
    s32 temp_r0_2;
    s32 temp_r26;
    s32 temp_r28;
    s32 temp_r3_3;
    s32 var_r27;
    s32 var_r28;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r27;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r3;
    void *temp_r3;
    void *temp_r3_2;

    temp_ret = fn_801E5250((s32) arg0);
    if (temp_ret != 0) {
        goto block_2;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021A9B8 + 0x16C), (s32) (u32) (u64) temp_ret);
    M2C_FIELD(arg1, s32 *, 0) = 0;
    return;
block_2:
    temp_r3 = (void *) (fn_801E52E4((s32) arg0));
    fn_801D6B08(temp_r3, &sp10);
    if (sp10 == NULL) {
        goto block_11;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x58) != 0) {
        goto block_11;
    }
    temp_r26 = M2C_FIELD(arg0, s32 *, 0x1C);
    var_r28 = 0;
    goto loop_10;
block_5:
    /* add `extern f32 fn_801E5250(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_801E5250((s32) arg0);
    if (temp_ret_2 != 0) {
        goto block_7;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021A9B8 + 0x68), (s32) (u32) (u64) temp_ret_2);
    var_r3 = 0;
    goto block_8;
block_7:
    var_r3 = fn_801D5B28(fn_801E52E4((s32) arg0));
block_8:
    if ((s32) var_r3 != 1) {
        goto block_11;
    }
    fn_801D6A94((s32) temp_r3, (s32) sp10);
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (M2C_FIELD(arg0, s32 *, 0x88) + 1);
    fn_801D6B08(temp_r3, &sp10);
    var_r28 += 1;
loop_10:
    if (var_r28 < temp_r26) {
        goto block_5;
    }
block_11:
    if (sp10 == NULL) {
        goto block_50;
    }
    M2C_FIELD(arg0, s32 *, 0x80) = (s32) (M2C_FIELD(arg0, s32 *, 0x80) + 1);
    M2C_FIELD(arg0, void **, 0x7C) = sp10;
    M2C_FIELD(arg0, s32 *, 0x8C) = (s32) M2C_FIELD(sp10, s32 *, 0x58);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(sp10, s32 *, 0x5C);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (s8) M2C_FIELD(sp10, u8 *, 0x6C);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (s8) M2C_FIELD(sp10, u8 *, 0x6D);
    M2C_FIELD(arg0, s32 *, 0x9C) = (s32) (s8) M2C_FIELD(sp10, u8 *, 0x6E);
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) M2C_FIELD(sp10, s32 *, 0x3C);
    M2C_FIELD(arg0, s32 *, 0xA4) = (s32) M2C_FIELD(sp10, s32 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0xA8) = 0;
    fn_801DFDBC((s32) arg0, (s32) sp10, (s32) arg1);
    temp_r3_2 = M2C_FIELD(sp10, void **, 0x38);
    temp_r27 = M2C_FIELD(temp_r3_2, u32 *, 0);
    temp_r28 = M2C_FIELD(temp_r3_2, s32 *, 4);
    if (fn_801E3EE8() != 1) {
        goto block_29;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x180) == 0U) {
        goto block_25;
    }
    if (temp_r27 == 0U) {
        goto block_17;
    }
    if (!(temp_r28 > 4)) {
        goto block_17;
    }
    fn_801AD398(temp_r27 + 4, temp_r28 - 4, &sp8, &spC);
    goto block_18;
block_17:
    sp8 = 0U;
    spC = 0;
block_18:
    if (sp8 == 0U) {
        goto block_23;
    }
    if (!(spC > 0)) {
        goto block_23;
    }
    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x184);
    if (!(spC > temp_r3_3)) {
        goto block_22;
    }
    spC = temp_r3_3;
block_22:
    memset(M2C_FIELD(arg0, u32 *, 0x180), 0, M2C_FIELD(arg0, s32 *, 0x184));
    memcpy(M2C_FIELD(arg0, u32 *, 0x180), sp8, spC);
    M2C_FIELD(arg0, u32 *, 0x188) = (u32) M2C_FIELD(arg0, u32 *, 0x180);
    M2C_FIELD(arg0, s32 *, 0x18C) = spC;
    goto block_24;
block_23:
    M2C_FIELD(arg0, u32 *, 0x188) = 0U;
    M2C_FIELD(arg0, s32 *, 0x18C) = 0;
block_24:
    fn_801E09E4((void *) arg0);
block_25:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1A4) >= (s32) M2C_FIELD(arg1, s32 *, 0x2C)) {
        goto block_27;
    }
    fn_801E0B94(arg0);
block_27:
    M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) M2C_FIELD(arg1, s32 *, 0x2C);
    temp_r3_4 = M2C_FIELD(arg0, u32 *, 0xBC);
    temp_r3_5 = temp_r3_4 >> 0x1FU;
    temp_r0 = (temp_r3_4 << 0x1D) - temp_r3_5;
    if ((s32) M2C_FIELD((arg0 + ((((temp_r0 << 3) | (temp_r0 >> 0x1DU)) + temp_r3_5) * 0x14)), s32 *, 0xC4) != 0) {
        goto block_25;
    }
    goto block_30;
block_29:
block_30:
    if ((s32) (M2C_FIELD(arg0, u32 *, 0x188) != 0U) != 1) {
        goto block_34;
    }
    fn_801E09C0((void *) arg0);
    if ((s32) ((s32)0) != 1) {
        goto block_48;
    }
    goto block_34;
block_33:
block_34:
    fn_801E0E74((void *) arg0);
    var_r27 = 0;
    temp_r0_2 = M2C_FIELD(sp10, s32 *, 0x58);
    if (temp_r0_2 == 3) {
        goto block_39;
    }
    if (temp_r0_2 >= 3) {
        goto block_42;
    }
    if (temp_r0_2 == 0) {
        goto block_42;
    }
    if (temp_r0_2 >= 0) {
        goto block_41;
    }
    goto block_42;
block_39:
    if ((s8) M2C_FIELD(sp10, u8 *, 0x6C) != 0) {
        goto block_43;
    }
    var_r27 = 2;
    goto block_43;
block_41:
    var_r27 = 2;
    goto block_43;
block_42:
    fn_801E0538((s32) ((u8 *)&lbl_8021A9B8 + 0xF0), ((s32)0));
block_43:
    if (fn_801E3EE8() != 1) {
        goto block_46;
    }
    fn_801E099C((void *) arg0);
    if ((s32) ((s32)0) != 1) {
        goto block_46;
    }
    var_r27 = 2;
block_46:
    M2C_FIELD(arg1, s32 *, 0x48) = var_r27;
    M2C_FIELD(arg0, u32 *, 0xBC) = (u32) M2C_FIELD(arg1, s32 *, 0x2C);
    temp_r3_6 = M2C_FIELD(arg0, u32 *, 0xBC);
    temp_r3_7 = temp_r3_6 >> 0x1FU;
    temp_r0_3 = (temp_r3_6 << 0x1D) - temp_r3_7;
    if ((s32) M2C_FIELD((arg0 + ((((temp_r0_3 << 3) | (temp_r0_3 >> 0x1DU)) + temp_r3_7) * 0x14)), s32 *, 0xC4) != 0) {
        goto block_33;
    }
    goto block_49;
block_48:
block_49:
    fn_801E0EBC((void *) arg0);
    return;
block_50:
    M2C_FIELD(arg1, s32 *, 0) = 0;
    return;
}
