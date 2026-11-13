#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80194654(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80194930(M2C_UNK);
extern "C" M2C_UNK fn_801952E4(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029C640;
extern "C" s32 lbl_80385C40;
extern "C" s32 lbl_80385C44;

extern "C" u32 fn_8001A71C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_ret;
    s32 var_r27;
    s32 var_r8;
    volatile void *temp_r9;

    if (arg0 != 0) {
        goto block_2;
    }
    return -1U;
block_2:
    if ((s32) lbl_80385C40 < 0x60) {
        goto block_4;
    }
    return -1U;
block_4:
    temp_r3_2 = fn_80194654(arg1, 1U, 0U, 0U, 0U);
    if (temp_r3_2 >= 0) goto block_6;
    var_r8 = 0;
    goto block_7;
block_6:
    var_r8 = fn_801952E4(temp_r3_2);
    fn_80194930((u32) temp_r3_2);
block_7:
    var_r27 = var_r8;
    var_r8 = var_r27;
    if ((s32) arg2 >= var_r27) {
        goto block_9;
    }
    var_r8 = (s32) arg2;
block_9:
    if (0 >= var_r8) {
        goto block_11;
    }
    if (var_r8 <= (s32) arg3) {
        goto block_12;
    }
block_11:
    return -1U;
block_12:
    temp_r3 = lbl_80385C44;
    temp_r9 = (u8 *)&lbl_8029C640 + (lbl_80385C44 * 0x44);
    M2C_FIELD(temp_r9, u32 *, 8) = arg4;
    M2C_FIELD(temp_r9, u32 *, 0) = arg0;
    M2C_FIELD(temp_r9, u32 *, 4) = arg1;
    M2C_FIELD(temp_r9, u32 *, 0xC) = arg3;
    M2C_FIELD(temp_r9, s32 *, 0x10) = -1;
    M2C_FIELD(temp_r9, s32 *, 0x14) = var_r8;
    if (var_r8 > 0x01800000) {
        goto block_14;
    }
    M2C_FIELD(temp_r9, s32 *, 0x20) = var_r8;
    goto block_15;
block_14:
    M2C_FIELD(temp_r9, s32 *, 0x20) = 0x01800000;
block_15:
    M2C_FIELD(temp_r9, s32 *, 0x1C) = 0;
    temp_r0 = lbl_80385C44 + 1;
    M2C_FIELD(temp_r9, s32 *, 0x24) = 0;
    M2C_FIELD(temp_r9, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r9, s32 *, 0x28) = 0;
    M2C_FIELD(temp_r9, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r9, s32 *, 0x34) = 0;
    M2C_FIELD(temp_r9, s32 *, 0x30) = 0;
    M2C_FIELD(temp_r9, s32 *, 0x40) = 0;
    M2C_FIELD(temp_r9, s16 *, 0x38) = 1;
    M2C_FIELD(temp_r9, s16 *, 0x3A) = 0;
    M2C_FIELD(temp_r9, s16 *, 0x3C) = (s16) (arg4 != 0);
    lbl_80385C40 += 1;
    lbl_80385C44 = temp_r0;
    if (temp_r0 < 0x60) {
        goto block_17;
    }
    lbl_80385C44 = 0;
block_17:
    return (u32) temp_r3;
}
