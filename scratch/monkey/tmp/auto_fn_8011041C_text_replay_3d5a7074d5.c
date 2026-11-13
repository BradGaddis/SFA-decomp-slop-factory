#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern void *lbl_803863F8;

u32 fn_8011041C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 var_r5;
    u16 var_r4;
    u32 var_r3;
    void *temp_r31;
    u8 *temp_r4;
    void *var_r7;

    var_r3 = arg0;
    if ((void *) lbl_803863F8 == NULL) {
        goto block_19;
    }
    if ((u8) var_r3 >= 8U) {
        goto block_19;
    }
    temp_r4 = (u8 *)&lbl_802A2D20 + ((var_r3 * 0x10) & 0xFF0);
    temp_r31 = temp_r4 + 0x24;
    M2C_FIELD(temp_r4, s8 *, 0x24) = 0;
    var_r3 = fn_8010E49C((s32) arg2);
    if ((s32) var_r3 != 0) {
        goto block_4;
    }
    M2C_FIELD(temp_r31, s8 *, 1) = 0;
    M2C_FIELD(temp_r31, s8 *, 2) = 0;
    return var_r3;
block_4:
    if ((s16) M2C_FIELD(temp_r31, s16 *, 4) > 0) {
        goto block_6;
    }
    M2C_FIELD(temp_r31, s8 *, 1) = 1;
    M2C_FIELD(temp_r31, s8 *, 2) = 1;
    return var_r3;
block_6:
    var_r5 = 0;
    if ((void *) lbl_803863F8 != NULL) {
        goto block_8;
    }
    var_r5 = -1;
    goto block_16;
block_8:
    var_r4 = M2C_FIELD(lbl_803863F8, u16 *, 8);
    var_r7 = M2C_FIELD(lbl_803863F8, void **, 0x18);
    if ((s32) var_r4 <= 0) {
        goto block_16;
    }
    goto loop_15;
block_10:
    if ((void *) lbl_803863F8 != (u32) M2C_FIELD(var_r7, u32 *, 0x10)) {
        goto block_14;
    }
    var_r3 = *arg1;
    if (var_r3 != (u32) M2C_FIELD(var_r7, u32 *, 0x1F4)) {
        goto block_13;
    }
    var_r5 += 1;
block_13:
    var_r4 -= 1;
block_14:
    var_r7 = M2C_FIELD(var_r7, void **, 0x18);
loop_15:
    if ((s32) var_r4 > 0) {
        goto block_10;
    }
block_16:
    if (var_r5 == 0) {
        goto block_18;
    }
    M2C_FIELD(temp_r31, s8 *, 1) = 0;
    M2C_FIELD(temp_r31, s8 *, 2) = 1;
    return 0U;
block_18:
    M2C_FIELD(temp_r31, s8 *, 1) = 0;
    M2C_FIELD(temp_r31, s8 *, 2) = 0;
block_19:
    return var_r3;
}