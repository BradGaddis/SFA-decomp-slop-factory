#include "types.h"

__declspec(section ".data") extern u8 lbl_80326960[];
__declspec(section ".data") extern M2C_UNK lbl_80326A60;
extern u32 lbl_80385A54;
extern u32 lbl_80386B18;
extern u32 lbl_80386B24;

    extern M2C_UNK fn_8018D624;
u32 fn_8018CF2C(u32 arg0, u32 arg1, u32 arg2) {
    f32 var_f1;
    u16 temp_r4;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r3;

    __typeof__(fn_80145DD8((u32) ((u8 *)&lbl_80326A60 + (temp_r4 << 5)), (u32) temp_r4, 0U, 1U, arg1, lbl_80385A54, (u32) M2C_FIELD(arg0, s32 *, 0xC), (u32) fn_8018D624)) __m2c_bw1;
    if ((u32) (lbl_80385A54 + M2C_FIELD(arg0, s32 *, 0xC)) <= (u32) lbl_80386B18) {
        goto block_2;
    }
    return 0x8000001FU;
block_2:
    if (arg2 != 0) {
        goto block_4;
    }
    return 0x80000000U;
block_4:
    temp_r3 = fn_8018D354(arg0, lbl_80385A54, arg2) >> 0x1FU;
    if (temp_r3 == 0) {
        goto block_6;
    }
    return temp_r3;
block_6:
    lbl_80386B24 = 1U;
    *((u8 *)&lbl_80326960 + (M2C_FIELD(arg2, M2C_UNK *, 0) * 2)) = 2;
    DCFlushRangeNoSync((void *) arg1, M2C_FIELD(arg0, s32 *, 0xC));
    temp_r4 = M2C_FIELD(arg2, M2C_UNK *, 0);
    __m2c_bw1 = (fn_80145DD8((u32) ((u8 *)&lbl_80326A60 + (temp_r4 << 5)), (u32) temp_r4, 0U, 1U, arg1, lbl_80385A54, (u32) M2C_FIELD(arg0, s32 *, 0xC), (u32) fn_8018D624));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    var_r3 = lbl_80385A54;
    lbl_80385A54 = var_r3 + M2C_FIELD(arg0, s32 *, 0xC);
    goto loop_8;
block_7:
    temp_ret = fn_80136388(var_r3);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    var_r3 = temp_ret;
loop_8:
    if ((u32) lbl_80386B24 != 0U) {
        goto block_7;
    }
    fn_8018CE8C(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return 0U;
}
