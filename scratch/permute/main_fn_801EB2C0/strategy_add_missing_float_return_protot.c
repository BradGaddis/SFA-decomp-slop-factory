#include "types.h"

extern s32 fn_801E9BFC();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021C458;

u32 fn_801EB2C0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r3;
    s32 temp_ret;
    s32 var_r24;
    u8 var_r26;
    s32 var_r30;
    s32 var_r27;
    u32 var_r28;
    u32 var_r29;
    u32 var_r4;
    u8 var_r25;
    u32 temp_r3_2;

    u32 saved_reg_r29;
    u32 saved_reg_r28;
    u32 saved_reg_r26;

    *((s32 *) &var_r26) = saved_reg_r26;
    var_r28 = saved_reg_r28;
    var_r29 = saved_reg_r29;
    var_r27 = 1 + arg3;
    var_r30 = 0;
    var_r24 = 1;
    M2C_FIELD(arg1, M2C_UNK *, 0) = -1;
        goto loop_4;
block_1:
    MWTRACE(1, (s32) &lbl_8021C458);
    var_r30 = TRKMessageSend((void *) arg0);
    if (var_r30 != 0) {
        goto block_24;
    }
    if ((s32) arg4 == 0) {
        goto loop_4;
    }
    var_r28 = 0U;
loop_4:
    /* add `extern f32 fn_801E9BFC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_801E9BFC();
    var_r4 = (u32) (u64) temp_ret;
    M2C_FIELD(arg1, M2C_UNK *, 0) = temp_ret;
    temp_r3 = M2C_FIELD(arg1, M2C_UNK *, 0);
    if (temp_r3 != -1) {
    goto loop_25;
    }
    if ((s32) arg4 == 0) {
        goto loop_4;
    }
    var_r4 = 0x04C50000;
    var_r28 += 1;
    if (0x04C4B3ECU > var_r28) {
        goto block_7;
    }
block_7:
    if (temp_r3 == -1) {
        goto block_10;
    }
    var_r24 = 0;
    temp_r3_2 = TRKGetBuffer(temp_r3, (s32) var_r4);
    var_r29 = temp_r3_2;
    TRKSetBufferPosition((s32) temp_r3_2, 0);
    OutputData(var_r29 + 0x10, M2C_FIELD(var_r29, s32 *, 8));
    var_r26 = M2C_FIELD(var_r29, u8 *, 0x14);
    MWTRACE(1, (s32) ((u8 *)&lbl_8021C458 + 0x18));
    if (var_r26 >= 0x80U) {
        goto block_10;
    }
    TRKProcessInput(M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(arg1, M2C_UNK *, 0) = -1;
    goto loop_4;
block_10:
    if ((s32) M2C_FIELD(arg1, M2C_UNK *, 0) == -1) {
        goto block_24;
    }
    if ((u32) M2C_FIELD(var_r29, u32 *, 8) >= 0x40U) {
        goto block_13;
    }
    var_r24 = 1;
block_13:
    if (var_r30 != 0) {
        goto block_16;
    }
    if (var_r24 != 0) {
        goto block_16;
    }
    var_r25 = M2C_FIELD(var_r29, u8 *, 0x18);
    MWTRACE(1, (s32) ((u8 *)&lbl_8021C458 + 0x40));
block_16:
    if (var_r30 != 0) {
        goto block_21;
    }
    if (var_r24 != 0) {
        goto block_21;
    }
    if ((s32) var_r26 != 0x80) {
        goto block_20;
    }
    if ((s32) var_r25 == 0) {
        goto block_21;
    }
block_20:
    MWTRACE(8, (s32) ((u8 *)&lbl_8021C458 + 0x54));
    var_r24 = 1;
block_21:
    if (var_r30 != 0) {
        goto block_23;
    }
    if (var_r24 == 0) {
        goto block_24;
    }
block_23:
    TRKReleaseBuffer(M2C_FIELD(arg1, M2C_UNK *, 0), ((s32)0));
    M2C_FIELD(arg1, M2C_UNK *, 0) = -1;
block_24:
    var_r27 -= 1;
loop_25:
    if (var_r27 == 0) {
        goto block_28;
    }
    if ((s32) M2C_FIELD(arg1, M2C_UNK *, 0) != -1) {
        goto block_28;
    }
    if (var_r30 == 0) {
        goto block_1;
    }
block_28:
    if ((s32) M2C_FIELD(arg1, M2C_UNK *, 0) != -1) {
        goto block_30;
    }
    var_r30 = 0x800;
block_30:
    return (u32) var_r30;
}
