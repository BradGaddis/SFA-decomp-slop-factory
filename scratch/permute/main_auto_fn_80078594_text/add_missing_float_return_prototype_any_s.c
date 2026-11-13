#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022BE10;
__declspec(section ".data") extern M2C_UNK lbl_8022BE28;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_80078594(u32 arg0) {
    M2C_UNK *var_r29;
    M2C_UNK *var_r3;
    u32 temp_ret;
    u32 var_r4;
    u8 temp_r3;

    var_r3 = &lbl_802A2B60;
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4) {
        goto block_18;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x1FE) != 0x17) {
        goto block_3;
    }
    M2C_FIELD(arg0, s8 *, 0x364) = -1;
    M2C_FIELD(arg0, s8 *, 0x365) = -1;
    fn_8003CE84((u32) &lbl_802B2900, arg0);
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_3:
    var_r4 = (u32) (u64) fn_80016560(3U, 0U, -1U);
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x1FE);
    if ((s8) temp_r3 == 0) {
        goto block_14;
    }
    if ((s8) temp_r3 == 0x15) {
        goto block_14;
    }
    if ((s8) temp_r3 == 0x17) {
        goto block_14;
    }
    var_r29 = &lbl_8022BE28;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
        goto block_8;
    }
    var_r29 = &lbl_8022BE10;
block_8:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
        goto block_10;
    }
    M2C_FIELD(arg0, s8 *, 0x364) = fn_80092FB8((u32) *(var_r29 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), M2C_FIELD(arg0, u32 *, 0x32C));
    goto block_11;
block_10:
    M2C_FIELD(arg0, s8 *, 0x364) = -1;
block_11:
    /* add `extern f32 fn_80092FB8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_80092FB8((u32) M2C_FIELD((var_r29 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), M2C_FIELD(arg0, u32 *, 0x354));
    var_r4 = (u32) (u64) temp_ret;
    M2C_FIELD(arg0, s8 *, 0x365) = temp_ret;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_13;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) != 0) {
        goto block_15;
    }
block_13:
    var_r4 = (u32) (u64) fn_800A2404(arg0, 0U, (u32) M2C_FIELD(arg0, u8 *, 0xE6), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_15;
block_14:
    M2C_FIELD(arg0, s8 *, 0x364) = -1;
    M2C_FIELD(arg0, s8 *, 0x365) = -1;
block_15:
    if (!(M2C_FIELD(arg0, u16 *, 6) & 2)) {
        goto block_17;
    }
    fn_80025C58(var_r4, arg0);
block_17:
    var_r3 = (int *) (fn_80016388(3U, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
block_18:
    return (u32) var_r3;
}
