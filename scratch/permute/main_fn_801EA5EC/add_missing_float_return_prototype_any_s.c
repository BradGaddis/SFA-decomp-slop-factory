#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021C270;

u32 fn_801EA5EC(u32 arg0) {
    u16 s0;
    s8 sp90;
    s32 sp8C;
    M2C_UNK sp8;
    u8 sp50;
    s32 sp4C;
    u8 sp14;
    s8 sp10;
    s32 spC;
    u8 sp54;
    s32 temp_r31;
    u32 var_r30;
    s8 var_r30_2;
    u32 b0;

    if ((u16) M2C_FIELD(arg0, u16 *, 0x1C) <= (u16) M2C_FIELD(arg0, u16 *, 0x20)) {
        goto block_2;
    }
    memset(&sp4C, 0, 0x40);
    sp50 = 0x80;
    sp4C = 0x40;
    sp54 = 0x14;
    fn_801EDF88((s32) &sp4C, 0x40);
    return 0U;
block_2:
    sp90 = 0x80;
    sp8C = 0x468;
    TRKResetBuffer((s32) arg0, 0);
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0x98));
    fn_801E95B0(arg0, (u32) &sp8C, 0x40U);
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0x98));
    var_r30 = fn_801ECEBC(0U, 0x24U, arg0, (u32) &sp8, 1U);
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0xC0));
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0x98));
    if ((s32) var_r30 != 0) {
        goto block_4;
    }
    /* add `extern f32 fn_801EC9B0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r30 = fn_801EC9B0(0U, 0x21U, arg0, (u32) &sp8, 1U);
block_4:
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0xF8));
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0x98));
    if ((s32) var_r30 != 0) {
        goto block_6;
    }
    var_r30 = fn_801EC840(0U, 0x60U, arg0, (u32) &sp8, 1U);
block_6:
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0x120));
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0x98));
    if ((s32) var_r30 != 0) {
        goto block_8;
    }
    var_r30 = fn_801EC408(0U, 0x1FU, arg0, (u32) &sp8, 1U);
block_8:
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0x150));
    MWTRACE(4, (s32) ((u8 *)&lbl_8021C270 + 0x98));
    if ((s32) !var_r30) {
        goto block_26;
    }
    if ((s32) var_r30 == 0x704) {
        goto block_21;
    }
    if ((s32) var_r30 >= 0x704) {
        goto block_15;
    }
    if ((s32) var_r30 == 0x702) {
        goto block_20;
    }
    if ((s32) var_r30 >= 0x702) {
        goto block_18;
    }
    if ((s32) var_r30 >= 0x701) {
        goto block_19;
    }
    goto block_24;
block_15:
    if ((s32) var_r30 == 0x706) {
        goto block_23;
    }
    if ((s32) var_r30 >= 0x706) {
        goto block_24;
    }
    goto block_22;
block_18:
    var_r30_2 = 0x12;
    goto block_25;
block_19:
    var_r30_2 = 0x14;
    goto block_25;
block_20:
    var_r30_2 = 0x15;
    goto block_25;
block_21:
    var_r30_2 = 0x21;
    goto block_25;
block_22:
    var_r30_2 = 0x22;
    goto block_25;
block_23:
    var_r30_2 = 0x20;
    goto block_25;
block_24:
    var_r30_2 = 3;
block_25:
    memset(&spC, 0, 0x40);
    sp10 = 0x80;
    spC = 0x40;
    *((s32 *) &sp14) = var_r30_2;
    fn_801EDF88((s32) &spC, 0x40);
    return 0U;
block_26:
    MWTRACE(1, (s32) ((u8 *)&lbl_8021C270 + 0x60));
    temp_r31 = TRKMessageSend((void *) arg0);
    MWTRACE(1, (s32) ((u8 *)&lbl_8021C270 + 0x80));
    return (u32) temp_r31;
}
