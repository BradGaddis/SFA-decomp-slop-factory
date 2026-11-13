#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern u8 lbl_80326960[];
__declspec(section ".data") extern M2C_UNK lbl_80326A60;
extern u32 lbl_80385A54;
extern u32 lbl_80386B18;
extern u32 lbl_80386B24;

    extern M2C_UNK fn_8018D624;
u32 fn_8018CF2C(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_r3_2;
    u16 temp_r4;
    f32 phi_f1;
    f32 temp_f1;
    u32 temp_ret;
    u32 phi_r3;
    u32 temp_r3;

    __typeof__(fn_80145DD8((u32) ((u8 *)&lbl_80326A60 + (temp_r4 << 5)), (u32) temp_r4, 0U, 1U, arg1, lbl_80385A54, (u32) M2C_FIELD(arg0, s32 *, 0xC), (u32) fn_8018D624)) __m2c_bw1;
    if ((u32) (lbl_80385A54 + M2C_FIELD(arg0, s32 *, 0xC)) > (u32) lbl_80386B18) {
        return 0x8000001FU;
    }
    if (arg2 == 0) {
        return 0x80000000U;
    }
    temp_r3 = fn_8018D354(arg0, lbl_80385A54, arg2) >> 0x1FU;
    if (temp_r3 != 0) {
        return temp_r3;
    }
    lbl_80386B24 = 1U;
    *((u8 *)&lbl_80326960 + (M2C_FIELD(arg2, M2C_UNK *, 0) * 2)) = 2;
    DCFlushRangeNoSync((void *) arg1, M2C_FIELD(arg0, s32 *, 0xC));
    temp_r4 = M2C_FIELD(arg2, M2C_UNK *, 0);
    __m2c_bw1 = (fn_80145DD8((u32) ((u8 *)&lbl_80326A60 + (temp_r4 << 5)), (u32) temp_r4, 0U, 1U, arg1, lbl_80385A54, (u32) M2C_FIELD(arg0, s32 *, 0xC), (u32) fn_8018D624));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    temp_r3_2 = lbl_80385A54;
    lbl_80385A54 = temp_r3_2 + M2C_FIELD(arg0, s32 *, 0xC);
    phi_r3 = temp_r3_2;
    phi_f1 = temp_f1;
loop_8:
    if ((u32) lbl_80386B24 != 0U) {
        temp_ret = fn_80136388(phi_r3);
        phi_r3 = temp_ret;
        phi_f1 = (*( f32 *)(void *)&(temp_ret));
        goto loop_8;
    }
    fn_8018CE8C(phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return 0U;
}
