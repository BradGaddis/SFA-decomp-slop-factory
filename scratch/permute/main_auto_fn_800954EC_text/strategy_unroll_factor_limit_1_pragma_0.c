#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022F108;
__declspec(section ".data") extern s32 lbl_802CAF00;
__declspec(section ".data") extern M2C_UNK lbl_802CAF78;
__declspec(section ".data") extern M2C_UNK lbl_802CD178;
extern s32 lbl_80385F44;
extern s32 lbl_80385F4C;
extern s32 lbl_80385F50;
extern s32 lbl_80385F58;
extern s32 lbl_80385F74;
extern s32 lbl_80385F78;
extern u8 lbl_80386148;

u32 fn_800954EC(u32 arg0, u32 arg1) {
extern void fn_80095280(void);
    f32 var_f1;
    s32 *var_r3;
    s32 temp_r30;
    s32 temp_r7;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 var_ctr;
    s32 var_r31;
    void *temp_r29;

    if ((s32) lbl_80385F74 >= 0x10) {
        return -1U;
    }
    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x1E)) {
        lbl_80385F44 = 1;
        return -1U;
    }
    if ((s32) lbl_80385F4C >= 0x1E) {
        lbl_80385F44 = 2;
        return -1U;
    }
    var_r3 = &lbl_802CAF00;
    var_ctr = lbl_80385F4C;
    if ((s32) lbl_80385F4C > 0) {
loop_8:
        if ((s32) arg0 == (s32) *var_r3) {
            return 1U;
        }
        var_r3 += 4;
        var_ctr -= 1;
        if (var_ctr == 0) {
            goto block_11;
        }
        goto loop_8;
    }
block_11:
    temp_r29 = (u8 *)&lbl_802CD178 + (lbl_80385F74 * 0x10);
    temp_r30 = lbl_80385F58 - lbl_80385F78;
    if ((s8) lbl_80386148 != 0) {
        temp_ret = fn_800C54D8();
        var_f1 = M2C_BITWISE(f32, temp_ret);
        var_r31 = (temp_ret + 0x1F) & 0xFFFFFFE0;
    } else {
        temp_ret_2 = fn_8001A0C8(*((u8 *)&lbl_8022F108 + (arg1 * 0x78) + (arg0 * 4)));
        var_f1 = M2C_BITWISE(f32, temp_ret_2);
        var_r31 = (temp_ret_2 + 0x1F) & 0xFFFFFFE0;
    }
    if (var_r31 <= 0) {
        return -1U;
    }
    if (temp_r30 <= var_r31) {
        OSReport(var_f1, 0, 0, 0, 0, 0, 0, 0);
        lbl_80385F44 = 0x80;
        return -1U;
    }
    M2C_FIELD(temp_r29, s32 *, 4) = (s32) lbl_80385F78;
    M2C_FIELD(temp_r29, u32 *, 0) = arg0;
    M2C_FIELD(temp_r29, s32 *, 8) = var_r31;
    lbl_80385F74 += 1;
    if ((s8) lbl_80386148 != 0) {
        M2C_FIELD(temp_r29, s32 *, 0xC) = fn_800C53EC(lbl_80385F50 + lbl_80385F78, (s32) fn_80095280);
    } else {
        M2C_FIELD(temp_r29, s32 *, 0xC) = fn_8001A884(lbl_80385F50 + lbl_80385F78, *((u8 *)&lbl_8022F108 + (arg1 * 0x78) + (arg0 * 4)), temp_r30, (s32) fn_80095280);
    }
    temp_r7 = lbl_80385F78 + var_r31;
    lbl_80385F78 = temp_r7;
    (&lbl_802CAF00)[lbl_80385F4C] = (s32) arg0;
    *((u8 *)&lbl_802CAF78 + (lbl_80385F4C * 4)) = lbl_80385F50 + temp_r7;
    lbl_80385F4C += 1;
    return 0U;
}
