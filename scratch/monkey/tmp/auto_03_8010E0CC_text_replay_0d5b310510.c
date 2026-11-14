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
    do {
        if ((s32) M2C_FIELD(var_r4, s32 *, 0) != 0) {
            temp_f1 = M2C_FIELD(var_r4, f32 *, 0x1C);
            if (temp_f1 >= lbl_8038A290) {
                M2C_FIELD(var_r4, f32 *, 0x1C) = (f32) (temp_f1 - lbl_80385B08);
            }
            if (M2C_FIELD(var_r4, f32 *, 0x1C) < lbl_8038A290) {
                M2C_FIELD(var_r4, s32 *, 0) = 0;
            }
        }
        if ((s32) M2C_FIELD(var_r5, s32 *, 0) != 0) {
            temp_f1_2 = M2C_FIELD(var_r5, f32 *, 0x1C);
            if (temp_f1_2 >= lbl_8038A290) {
                M2C_FIELD(var_r5, f32 *, 0x1C) = (f32) (temp_f1_2 - lbl_80385B08);
            }
            if (M2C_FIELD(var_r5, f32 *, 0x1C) < lbl_8038A290) {
                M2C_FIELD(var_r5, s32 *, 0) = 0;
            }
        }
        if ((s32) M2C_FIELD(var_r3, s32 *, 0) != 0) {
            temp_f1_3 = M2C_FIELD(var_r3, f32 *, 0x1C);
            if (temp_f1_3 >= lbl_8038A290) {
                M2C_FIELD(var_r3, f32 *, 0x1C) = (f32) (temp_f1_3 - lbl_80385B08);
            }
            if (M2C_FIELD(var_r3, f32 *, 0x1C) < lbl_8038A290) {
                M2C_FIELD(var_r3, s32 *, 0) = 0;
            }
        }
        if ((s32) M2C_FIELD(var_r5, s32 *, 0) != 0) {
            M2C_FIELD(var_r5, f32 *, 0x14) = (f32) (M2C_FIELD(var_r5, f32 *, 0x14) + lbl_80385B08);
        }
        var_r4 += 0x30;
        var_r5 += 0x30;
        var_r3 += 0x30;
        var_ctr -= 1;
    } while (var_ctr != 0);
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
    if ((u32) lbl_803863E8 == 0U) {
        return -1U;
    }
    if (arg2 >= 4U) {
        return -1U;
    }
    if (arg2 == 2) {
        var_r4 -= 1;
    }
    if ((s32) arg2 != 3) {
        if ((s32) arg2 < 3) {
            if ((s32) arg2 < 2) {
                goto block_14;
            }
            if ((s32) var_r4 < 1) {
                return -1U;
            }
            goto block_14;
        }
        goto block_14;
    }
    if ((M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) % 10) != 0) {
        return -1U;
    }
block_14:
    switch ((s32) arg2) {                           /* irregular */
    case 0:
        var_r6 = (u8 *)&lbl_802DCC50 + 0x260;
        break;
    case 1:
        var_r6 = (u8 *)&lbl_802DCC50 + 0x3E0;
        break;
    case 2:
        var_r6 = (u8 *)&lbl_802DCC50 + 0x560;
        break;
    case 3:
        var_r6 = (u8 *)&lbl_802DCC50 + 0x260;
        break;
    }
    var_ctr = 8;
    do {
        if (var_r10 != 0) {
            if ((s32) M2C_FIELD(var_r6, s32 *, 0) == 0) {
                if (arg2 == 3) {
                    var_r0 = 0x1E;
                    M2C_FIELD(var_r6, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0);
                    M2C_FIELD(var_r6, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 4);
                    M2C_FIELD(var_r6, f32 *, 0x18) = (f32) M2C_FIELD(arg0, f32 *, 8);
                    M2C_FIELD(var_r6, s32 *, 0) = (s32) M2C_FIELD(&lbl_802A2D20, s16 *, 0x14);
                    M2C_FIELD(var_r6, f32 *, 0x1C) = (f32) lbl_8038A2C8;
                    temp_r8 = M2C_FIELD(var_r6, s32 *, 0);
                    M2C_FIELD(var_r6, s32 *, 0x20) = (s32) ((s32) (((u32) temp_r8 >> 0x1FU) + temp_r8) >> 1);
                    temp_r7 = M2C_FIELD(var_r6, s32 *, 0x20);
                    if (temp_r7 < 0x1E) {
                        var_r0 = temp_r7;
                    }
                    M2C_FIELD(var_r6, s32 *, 0x20) = var_r0;
                    var_r10 = 0;
                } else {
                    var_r10 = 0;
                    M2C_FIELD(var_r6, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0);
                    M2C_FIELD(var_r6, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 4);
                    M2C_FIELD(var_r6, f32 *, 0x18) = (f32) M2C_FIELD(arg0, f32 *, 8);
                    M2C_FIELD(var_r6, s32 *, 0) = (s32) var_r4;
                    M2C_FIELD(var_r6, f32 *, 0x1C) = (f32) lbl_8038A2C8;
                }
            }
            var_r6 += 0x30;
        }
        var_ctr -= 1;
    } while (var_ctr != 0);
    return (u32) var_r10;
}