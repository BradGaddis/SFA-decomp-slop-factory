#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223CE8;
__declspec(section ".data") extern M2C_UNK lbl_802A65A0;

u32 fn_80024BB0(u32 arg0, u32 arg1) {
    u32 var_r4;

    var_r4 = arg1;
    if ((s32) var_r4 >= 0) {
        goto block_3;
    }
    if ((s32) var_r4 < 0xD8) {
        goto block_3;
    }
    var_r4 = 0;
block_3:
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s16 *, 8) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0x1E;
    M2C_FIELD(arg0, void **, 0) = (void *) ((u8 *)&lbl_80223CE8 + (var_r4 << 5));
    return var_r4;
}

s32 fn_80024BF4(s32 *arg0) {
    s32 temp_cr0_lt;
    s32 var_ctr;
    s32 var_r7;
    u32 *temp_r6;
    u8 *var_r5;

    var_r7 = *arg0;
    if (var_r7 < 0) {
        goto block_2;
    }
    temp_cr0_lt = var_r7 < (s16) M2C_FIELD(&lbl_802A65A0, s16 *, 8);
    if (temp_cr0_lt != 0) {
        goto block_9;
    }
block_2:
    return 0;
block_3:
    var_ctr = M2C_FIELD(&lbl_802A65A0, s16 *, 8) - var_r7;
    if (!temp_cr0_lt) {
        goto block_8;
    }
loop_4:
    temp_r6 = M2C_FIELD(var_r5, u32 **, 0);
    if (temp_r6 == NULL) {
        goto block_7;
    }
    if ((u32) M2C_FIELD(var_r5, u32 *, 4) != (u32) *temp_r6) {
        goto block_7;
    }
    *arg0 = var_r7 + 1;
    return M2C_FIELD(&lbl_802A65A0, s32 *, 0) + (var_r7 * 0xA0);
block_7:
    var_r5 += 0xA0;
    var_r7 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_4;
    }
block_8:
    return 0;
block_9:
    var_r5 = (unsigned char *) (M2C_FIELD(&lbl_802A65A0, s32 *, 0) + (var_r7 * 0xA0));
    goto block_3;
}

void fn_80024C88(void) {
    return;
}
