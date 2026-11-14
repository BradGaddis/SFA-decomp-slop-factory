#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802DCC50;
extern f32 lbl_80385B08;
extern u32 lbl_803863E8;
extern const f32 lbl_8038A290;
extern const f32 lbl_8038A2C8;

void fn_8010E0CC(void) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 var_ctr;
    u8 *var_r3;
    u8 *var_r4;
    u8 *var_r5;

    var_r4 = (u8 *)&lbl_802DCC50 + 0x3E0;
    var_r5 = (u8 *)&lbl_802DCC50 + 0x260;
    var_r3 = (u8 *)&lbl_802DCC50 + 0x560;
    var_ctr = 8;
loop_1:
    if ((s32) M2C_FIELD(var_r4, s32 *, 0) == 0) {
        goto block_6;
    }
    temp_f1 = M2C_FIELD(var_r4, f32 *, 0x1C);
    if (!(temp_f1 >= lbl_8038A290)) {
        goto block_4;
    }
    M2C_FIELD(var_r4, f32 *, 0x1C) = (f32) (temp_f1 - lbl_80385B08);
block_4:
    if (!(M2C_FIELD(var_r4, f32 *, 0x1C) < lbl_8038A290)) {
        goto block_6;
    }
    M2C_FIELD(var_r4, s32 *, 0) = 0;
block_6:
    if ((s32) M2C_FIELD(var_r5, s32 *, 0) == 0) {
        goto block_11;
    }
    temp_f1_2 = M2C_FIELD(var_r5, f32 *, 0x1C);
    if (!(temp_f1_2 >= lbl_8038A290)) {
        goto block_9;
    }
    M2C_FIELD(var_r5, f32 *, 0x1C) = (f32) (temp_f1_2 - lbl_80385B08);
block_9:
    if (!(M2C_FIELD(var_r5, f32 *, 0x1C) < lbl_8038A290)) {
        goto block_11;
    }
    M2C_FIELD(var_r5, s32 *, 0) = 0;
block_11:
    if ((s32) M2C_FIELD(var_r3, s32 *, 0) == 0) {
        goto block_16;
    }
    temp_f1_3 = M2C_FIELD(var_r3, f32 *, 0x1C);
    if (!(temp_f1_3 >= lbl_8038A290)) {
        goto block_14;
    }
    M2C_FIELD(var_r3, f32 *, 0x1C) = (f32) (temp_f1_3 - lbl_80385B08);
block_14:
    if (!(M2C_FIELD(var_r3, f32 *, 0x1C) < lbl_8038A290)) {
        goto block_16;
    }
    M2C_FIELD(var_r3, s32 *, 0) = 0;
block_16:
    if ((s32) M2C_FIELD(var_r5, s32 *, 0) == 0) {
        goto block_18;
    }
    M2C_FIELD(var_r5, f32 *, 0x14) = (f32) (M2C_FIELD(var_r5, f32 *, 0x14) + lbl_80385B08);
block_18:
    var_r4 += 0x30;
    var_r5 += 0x30;
    var_r3 += 0x30;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
    return;
}

u32 fn_8010E1E4(u32 arg0, u32 arg1, u32 arg2, void *arg3) {
    s32 temp_r7;
    s32 temp_r8;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r10;
    u32 var_r4;
    u8 *var_r6;

    var_r4 = arg1;
    var_r6 = arg3;
    var_r10 = -1;
    if ((u32) lbl_803863E8 != 0U) {
        goto block_2;
    }
    return -1U;
block_2:
    if (arg2 < 4U) {
        goto block_4;
    }
    return -1U;
block_4:
    if (arg2 != 2) {
        goto block_6;
    }
    var_r4 -= 1;
block_6:
    if ((s32) arg2 == 3) {
        goto block_12;
    }
    if ((s32) arg2 >= 3) {
        goto block_14;
    }
    if ((s32) arg2 >= 2) {
        goto block_10;
    }
    goto block_14;
block_10:
    if ((s32) var_r4 >= 1) {
        goto block_14;
    }
    return -1U;
block_12:
    if ((M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) % 10) == 0) {
        goto block_14;
    }
    return -1U;
block_14:
    if ((s32) arg2 == 2) {
        goto block_23;
    }
    if ((s32) arg2 >= 2) {
        goto block_19;
    }
    if ((s32) arg2 == 0) {
        goto block_21;
    }
    if ((s32) arg2 >= 0) {
        goto block_22;
    }
    goto block_25;
block_19:
    if ((s32) arg2 >= 4) {
        goto block_25;
    }
    goto block_24;
block_21:
    var_r6 = (u8 *)&lbl_802DCC50 + 0x260;
    goto block_25;
block_22:
    var_r6 = (u8 *)&lbl_802DCC50 + 0x3E0;
    goto block_25;
block_23:
    var_r6 = (u8 *)&lbl_802DCC50 + 0x560;
    goto block_25;
block_24:
    var_r6 = (u8 *)&lbl_802DCC50 + 0x260;
block_25:
    var_ctr = 8;
loop_26:
    if (var_r10 == 0) {
        goto block_34;
    }
    if ((s32) M2C_FIELD(var_r6, s32 *, 0) != 0) {
        goto block_33;
    }
    if (arg2 != 3) {
        goto block_32;
    }
    var_r0 = 0x1E;
    M2C_FIELD(var_r6, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(var_r6, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(var_r6, f32 *, 0x18) = (f32) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(var_r6, s32 *, 0) = (s32) M2C_FIELD(&lbl_802A2D20, s16 *, 0x14);
    M2C_FIELD(var_r6, f32 *, 0x1C) = (f32) lbl_8038A2C8;
    temp_r8 = M2C_FIELD(var_r6, s32 *, 0);
    M2C_FIELD(var_r6, s32 *, 0x20) = (s32) ((s32) (((u32) temp_r8 >> 0x1FU) + temp_r8) >> 1);
    temp_r7 = M2C_FIELD(var_r6, s32 *, 0x20);
    if (temp_r7 >= 0x1E) {
        goto block_31;
    }
    var_r0 = temp_r7;
block_31:
    M2C_FIELD(var_r6, s32 *, 0x20) = var_r0;
    var_r10 = 0;
    goto block_33;
block_32:
    var_r10 = 0;
    M2C_FIELD(var_r6, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(var_r6, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(var_r6, f32 *, 0x18) = (f32) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(var_r6, s32 *, 0) = (s32) var_r4;
    M2C_FIELD(var_r6, f32 *, 0x1C) = (f32) lbl_8038A2C8;
block_33:
    var_r6 += 0x30;
block_34:
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_26;
    }
    return (u32) var_r10;
}