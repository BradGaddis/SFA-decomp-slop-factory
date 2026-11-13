#include "types.h"

extern u32 memset();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A65A0;

u32 fn_80025EA0(u32 arg0, u32 arg1) {
    u16 s0;
    s16 temp_r3;
    s16 var_r6;
    s32 var_ctr;
    s32 var_r4;

    M2C_FIELD(&lbl_802A65A0, s16 *, 0xC) = 0;
    temp_r3 = M2C_FIELD(&lbl_802A65A0, s16 *, 8) - 1;
    M2C_FIELD(&lbl_802A65A0, s16 *, 0xA) = temp_r3;
    var_r4 = temp_r3 * 0xA0;
    var_r6 = temp_r3;
    var_ctr = temp_r3 + 1;
    if (temp_r3 < 0) {
        goto block_9;
    }
loop_1:
    if ((s8) *(M2C_FIELD(&lbl_802A65A0, u8 ***, 4) + var_r6) != 0) {
        goto block_3;
    }
    *(M2C_FIELD(&lbl_802A65A0, u8 ***, 0) + var_r4) = 0;
block_3:
    if ((u32) *(M2C_FIELD(&lbl_802A65A0, u8 ***, 0) + var_r4) != 0U) {
        goto block_6;
    }
    if ((s16) M2C_FIELD(&lbl_802A65A0, s16 *, 0xA) <= var_r6) {
        goto block_8;
    }
    M2C_FIELD(&lbl_802A65A0, s16 *, 0xA) = var_r6;
    goto block_8;
block_6:
    if ((s16) M2C_FIELD(&lbl_802A65A0, s16 *, 0xC) >= var_r6) {
        goto block_8;
    }
    M2C_FIELD(&lbl_802A65A0, s16 *, 0xC) = var_r6;
block_8:
    var_r4 -= 0xA0;
    var_r6 -= 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
block_9:
    return memset(M2C_FIELD(&lbl_802A65A0, s32 *, 4), 0, M2C_FIELD(&lbl_802A65A0, s16 *, 8));
}
