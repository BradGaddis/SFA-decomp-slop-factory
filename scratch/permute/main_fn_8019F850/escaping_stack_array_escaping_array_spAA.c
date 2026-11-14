#include "types.h"

__declspec(section ".data") extern s32 lbl_802971A4;

u32 fn_8019F850(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    M2C_UNK __attribute__((aligned(16))) sp14;
    s32 sp10;
    s16 spAArr[3];    s16 spAArr[2];
    s8 sp8;
    s16 var_r27;
    s32 temp_r0;
    s32 temp_r28;
    s32 temp_r5;
    u32 temp_r31;
    s32 var_r30;
    u32 temp_r3;

    u8 *sp18;
    temp_r31 = strlen(lbl_802971A4, (s32) arg1);
    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, M2C_UNK *), 0x18)(arg1, 0, 0x7FFFFFFF, &sp14);
    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK *), 0x1C)(arg1, 0, &sp14);
    if ((u32) sp18 >= (s32) (M2C_FIELD(arg0, s32 *, 0x48) + (int) 4)) {
        goto block_2;
    }
    return 0U;
block_2:
    spAArr[2] = 0x8000;
    if (fn_801A0D0C((u32) &spAArr[2], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[0] = (s16) M2C_FIELD(arg0, s32 *, 0x48);
    if (fn_801A0D0C((u32) &spAArr[0], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp8 = (s8) M2C_FIELD(arg0, s32 *, 0x4C);
    if (fn_801A0D0C((u32) &sp8, 1U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp8 = (s8) M2C_FIELD(arg0, s32 *, 0x50);
    if (fn_801A0D0C((u32) &sp8, 1U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp8 = (s8) M2C_FIELD(arg0, s32 *, 0x54);
    if (fn_801A0D0C((u32) &sp8, 1U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp8 = (s8) M2C_FIELD(arg0, s32 *, 0x58);
    if (fn_801A0D0C((u32) &sp8, 1U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp10 = M2C_FIELD(arg0, s32 *, 0x5C);
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp10 = M2C_FIELD(arg0, s32 *, 0x60);
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = (s16) M2C_FIELD(arg0, s32 *, 0x64);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp8 = 4;
    if (fn_801A0D0C((u32) &sp8, 1U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp8 = 8 & ~-((M2C_FIELD(arg0, s16 *, 0x2D0) == 0) & 1);
    if (fn_801A0D0C((u32) &sp8, 1U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp10 = 0;
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = M2C_FIELD(arg0, s16 *, 0x2C8);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = M2C_FIELD(arg0, s16 *, 0x2CC);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = M2C_FIELD(arg0, s16 *, 0x2CA);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = M2C_FIELD(arg0, s16 *, 0x2CE);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    var_r30 = 0x1C;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x6C) <= 0) {
        goto block_30;
    }
    spAArr[1] = (s16) M2C_FIELD(arg0, s32 *, 0x68);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = (s16) M2C_FIELD(arg0, s32 *, 0x6C);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    var_r27 = 0;
    var_r30 = 0x20;
    goto loop_29;
block_22:
    *((s32 *) &spAArr[1]) = var_r27;
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = 1;
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp10 = M2C_FIELD(arg0, s32 *, 0x70);
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp10 = M2C_FIELD(arg0, s32 *, 0x74);
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp10 = M2C_FIELD(arg0, s32 *, 0x78);
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp10 = M2C_FIELD(arg0, s32 *, 0x7C);
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    var_r30 += 0x14;
    var_r27 += 1;
loop_29:
    if (var_r27 < (s32) M2C_FIELD(arg0, s32 *, 0x6C)) {
        goto block_22;
    }
block_30:
    if ((s32) M2C_FIELD(arg0, u8 *, 0x2D6) != 1) {
        goto block_42;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x6C) != 0) {
        goto block_34;
    }
    sp10 = 0;
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    var_r30 += 4;
block_34:
    sp10 = 0x41494E46;
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp10 = 0x18;
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    if (fn_801A0D0C(arg0 + 0x2D7, 1U, 0x10U, arg1) != 0x10) {
        goto block_58;
    }
    spAArr[1] = M2C_FIELD(arg0, s16 *, 0x2E8);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = 0;
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = M2C_FIELD(arg0, s16 *, 0x2EA);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    spAArr[1] = M2C_FIELD(arg0, s16 *, 0x2EC);
    if (fn_801A0D0C((u32) &spAArr[1], 2U, 1U, arg1) != 1) {
        goto block_58;
    }
    var_r30 += 0x20;
block_42:
    if ((s32) M2C_FIELD(arg0, u8 *, 0x2EE) != 1) {
        goto block_52;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x6C) != 0) {
        goto block_46;
    }
    sp10 = 0;
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    var_r30 += 4;
block_46:
    sp10 = 0x43494E46;
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    sp10 = M2C_FIELD(arg0, s32 *, 0x2F4);
    if (fn_801A0D0C((u32) &sp10, 4U, 1U, arg1) != 1) {
        goto block_58;
    }
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x2F4);
    var_r30 += 8;
    if (temp_r5 == 0) {
        goto block_52;
    }
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x2F0);
    if (temp_r3 == 0) {
        goto block_52;
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2F4);
    if (temp_r0 != fn_801A0D0C(temp_r3, 1U, (u32) temp_r5, arg1)) {
        goto block_58;
    }
    var_r30 += temp_r0;
block_52:
    sp8 = 0;
    temp_r28 = M2C_FIELD(arg0, s32 *, 0x48) - temp_r31;
    goto loop_55;
block_53:
    if (fn_801A0D0C((u32) &sp8, 1U, 1U, arg1) != 1) {
        goto block_58;
    }
    var_r30 += 1;
loop_55:
    if (var_r30 < temp_r28) {
        goto block_53;
    }
    if ((s32) temp_r31 != fn_801A0D0C((u32) lbl_802971A4, 1U, temp_r31, arg1)) {
        goto block_58;
    }
    return var_r30 + temp_r31 + 4;
block_58:
    return 0U;
}
