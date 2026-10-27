#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

u32 fn_8003AB80(u32 arg0, u32 arg1, u32 arg2) {
    if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188) != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    if ((s32) arg2 == 2) {
        goto block_10;
    }
    if ((s32) arg2 >= 2) {
        goto block_7;
    }
    if ((s32) arg2 == 0) {
        goto block_12;
    }
    if ((s32) arg2 >= 0) {
        goto block_9;
    }
    goto block_12;
block_7:
    if ((s32) arg2 >= 4) {
        goto block_12;
    }
    goto block_11;
block_9:
    return fn_8004A790(M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), arg0, (u32) (s16) M2C_FIELD(arg1, s32 *, 4), 0U);
block_10:
    return fn_8004A790(M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), arg0, (u32) (s16) M2C_FIELD(arg1, s32 *, 4), 1U);
block_11:
    return fn_8002C0E8(M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), arg0, (u32) (s16) M2C_FIELD(arg1, s32 *, 4), 1U);
block_12:
    return 0U;
}
