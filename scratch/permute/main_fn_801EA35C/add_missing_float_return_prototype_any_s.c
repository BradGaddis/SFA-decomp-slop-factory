#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021C2D0;
__declspec(section ".data") extern M2C_UNK lbl_8021C2F0;

u32 fn_801EA35C(u32 arg0) {
    s8 sp94;
    s8 sp90;
    s32 sp8C;
    s8 __attribute__((aligned(16))) sp54;
    s8 sp50;
    s32 sp4C;
    s8 sp14;
    s8 sp10;
    s32 spC;
    M2C_UNK sp8;
    s32 temp_r31;
    s8 var_r31_2;
    u16 temp_r29;
    u16 temp_r30;
    u32 var_r31;
    u8 temp_r31_2;

    temp_r31_2 = M2C_FIELD(arg0, u8 *, 0x18);
    temp_r30 = M2C_FIELD(arg0, u16 *, 0x1C);
    temp_r29 = M2C_FIELD(arg0, u16 *, 0x20);
    TRKSetBufferPosition((s32) arg0, 0);
    if (temp_r29 >= temp_r30) {
        goto block_2;
    }
    memset(&sp4C, 0, 0x40);
    sp50 = 0x80;
    sp4C = 0x40;
    sp54 = 0x14;
    fn_801EDF88((s32) &sp4C, 0x40);
    return 0U;
block_2:
    TRKSetBufferPosition((s32) arg0, 0x40);
    if ((s32) temp_r31_2 == 2) {
        goto block_11;
    }
    if ((s32) temp_r31_2 >= 2) {
        goto block_7;
    }
    if ((s32) temp_r31_2 == 0) {
        goto block_9;
    }
    if ((s32) temp_r31_2 >= 0) {
        goto block_10;
    }
    goto block_13;
block_7:
    if ((s32) temp_r31_2 >= 4) {
        goto block_13;
    }
    goto block_12;
block_9:
    var_r31 = fn_801ECEBC((u32) temp_r30, (u32) temp_r29, arg0, (u32) &sp8, 0U);
    goto block_14;
block_10:
    /* add `extern f32 fn_801EC9B0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r31 = fn_801EC9B0((u32) temp_r30, (u32) temp_r29, arg0, (u32) &sp8, 0U);
    goto block_14;
block_11:
    var_r31 = fn_801EC840((u32) temp_r30, (u32) temp_r29, arg0, (u32) &sp8, 0U);
    goto block_14;
block_12:
    var_r31 = fn_801EC408((u32) temp_r30, (u32) temp_r29, arg0, (u32) &sp8, 0U);
    goto block_14;
block_13:
    var_r31 = 0x703;
block_14:
    TRKResetBuffer((s32) arg0, 0);
    if ((s32) var_r31 != 0) {
        goto block_16;
    }
    memset(&sp8C, 0, 0x40);
    sp8C = 0x40;
    sp90 = 0x80;
    sp94 = (s8) var_r31;
    var_r31 = TRKAppendBuffer((void *) arg0, &sp8C, 0x40);
block_16:
    if ((s32) var_r31 == 0) {
        goto block_36;
    }
    if ((s32) var_r31 == 0x703) {
        goto block_27;
    }
    if ((s32) var_r31 >= 0x703) {
        goto block_23;
    }
    if ((s32) var_r31 == 0x701) {
        goto block_28;
    }
    if ((s32) var_r31 >= 0x701) {
        goto block_30;
    }
    if ((s32) var_r31 == 0x302) {
        goto block_29;
    }
    goto block_34;
block_23:
    if ((s32) var_r31 == 0x706) {
        goto block_33;
    }
    if ((s32) var_r31 >= 0x706) {
        goto block_34;
    }
    if ((s32) var_r31 >= 0x705) {
        goto block_32;
    }
    goto block_31;
block_27:
    var_r31_2 = 0x12;
    goto block_35;
block_28:
    var_r31_2 = 0x14;
    goto block_35;
block_29:
    var_r31_2 = 2;
    goto block_35;
block_30:
    var_r31_2 = 0x15;
    goto block_35;
block_31:
    var_r31_2 = 0x21;
    goto block_35;
block_32:
    var_r31_2 = 0x22;
    goto block_35;
block_33:
    var_r31_2 = 0x20;
    goto block_35;
block_34:
    var_r31_2 = 3;
block_35:
    memset(&spC, 0, 0x40);
    sp10 = 0x80;
    spC = 0x40;
    *((s32 *) &sp14) = var_r31_2;
    fn_801EDF88((s32) &spC, 0x40);
    return 0U;
block_36:
    MWTRACE(1, (s32) &lbl_8021C2D0);
    temp_r31 = TRKMessageSend((void *) arg0);
    MWTRACE(1, (s32) &lbl_8021C2F0);
    return (u32) temp_r31;
}
