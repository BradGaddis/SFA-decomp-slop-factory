#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802192E8;

void fn_801A9E28(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK (*temp_r12)(s32, M2C_UNK);
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 var_r0;
    s32 var_r0_2;
    u32 var_r5;

    var_r5 = arg2;
    if (arg0 != 0) {
        goto block_2;
    }
    fn_801AA8A0((s32) ((u8 *)&lbl_802192E8 + 0x320));
    return;
block_2:
    if ((s32) M2C_FIELD(arg0, s32 *, 4) != 0) {
        goto block_4;
    }
    fn_801AA8A0((s32) ((u8 *)&lbl_802192E8 + 0x34C));
    return;
block_4:
    temp_r7 = M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_r7 != 0) {
        goto block_6;
    }
    fn_801AA8A0((s32) ((u8 *)&lbl_802192E8 + 0x378));
    return;
block_6:
    if ((s32) arg1 != 0) {
        goto block_12;
    }
    temp_r7_2 = M2C_FIELD(arg0, s32 *, 0x10);
    var_r0 = M2C_FIELD(arg0, s32 *, 0x24) + (temp_r7 - M2C_FIELD(arg0, s32 *, 0x14));
    if (temp_r7_2 >= var_r0) {
        goto block_9;
    }
    var_r0 = temp_r7_2;
block_9:
    M2C_FIELD(((u8 *)0), s32 *, 4) = var_r0;
    temp_r0 = M2C_FIELD(((u8 *)0), s32 *, 4);
    if (temp_r0 >= (s32) var_r5) {
        goto block_11;
    }
    var_r5 = (u32) temp_r0;
block_11:
    M2C_FIELD(((u8 *)0), u32 *, 4) = var_r5;
    *((u8 *)0) = M2C_FIELD(arg0, s32 *, 0x1C) + M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) ((M2C_FIELD(arg0, s32 *, 0x14) + M2C_FIELD(((u8 *)0), s32 *, 4)) % M2C_FIELD(arg0, s32 *, 0x20));
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - M2C_FIELD(((u8 *)0), s32 *, 4));
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) + M2C_FIELD(((u8 *)0), s32 *, 4));
    return;
block_12:
    if ((s32) arg1 != 1) {
        goto block_18;
    }
    temp_r7_3 = M2C_FIELD(arg0, s32 *, 0xC);
    var_r0_2 = M2C_FIELD(arg0, s32 *, 0x24) + (temp_r7 - M2C_FIELD(arg0, s32 *, 0x18));
    if (temp_r7_3 >= var_r0_2) {
        goto block_15;
    }
    var_r0_2 = temp_r7_3;
block_15:
    M2C_FIELD(((u8 *)0), s32 *, 4) = var_r0_2;
    temp_r0_2 = M2C_FIELD(((u8 *)0), s32 *, 4);
    if (temp_r0_2 >= (s32) var_r5) {
        goto block_17;
    }
    var_r5 = (u32) temp_r0_2;
block_17:
    M2C_FIELD(((u8 *)0), u32 *, 4) = var_r5;
    *((u8 *)0) = M2C_FIELD(arg0, s32 *, 0x1C) + M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) ((M2C_FIELD(arg0, s32 *, 0x18) + M2C_FIELD(((u8 *)0), s32 *, 4)) % M2C_FIELD(arg0, s32 *, 0x20));
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - M2C_FIELD(((u8 *)0), s32 *, 4));
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) + M2C_FIELD(((u8 *)0), s32 *, 4));
    return;
block_18:
    M2C_FIELD(((u8 *)0), s32 *, 4) = 0;
    *((u8 *)0) = 0;
    temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x38);
    if (temp_r12 == NULL) {
        goto block_20;
    }
    temp_r12(M2C_FIELD(arg0, s32 *, 0x3C), -3);
block_20:
    return;
}
