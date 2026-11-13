#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FCB48;

u32 fn_80189CF8(u32 arg0, u32 arg1) {
    M2C_UNK *var_r23;
    M2C_UNK *var_r27;
    M2C_UNK *var_r28;
    M2C_UNK *var_r29;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r4;
    u8 var_r24;
    u8 var_r25;
    u8 var_r30;
    u8 var_r31;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;

    var_r4 = arg1;
    if ((arg0 & 0xFF) != 0xFF) {
        goto block_30;
    }
    var_r25 = 0;
    var_r27 = &lbl_802FCB48;
loop_2:
    if ((s8) M2C_FIELD(var_r27, u8 *, 0xC) == 0) {
        goto block_28;
    }
    if (var_r25 != 0xFF) {
        goto block_25;
    }
    var_r31 = 0;
    var_r28 = &lbl_802FCB48;
loop_5:
    if ((s8) M2C_FIELD(var_r28, u8 *, 0xC) == 0) {
        goto block_23;
    }
    if (var_r31 != 0xFF) {
        goto block_20;
    }
    var_r30 = 0;
    var_r29 = &lbl_802FCB48;
loop_8:
    if ((s8) M2C_FIELD(var_r29, u8 *, 0xC) == 0) {
        goto block_18;
    }
    if (var_r30 != 0xFF) {
        goto block_15;
    }
    var_r24 = 0;
    var_r23 = &lbl_802FCB48;
loop_11:
    if ((s8) M2C_FIELD(var_r23, u8 *, 0xC) == 0) {
        goto block_13;
    }
    var_r4 = (u32) (u64) fn_80189CF8((u32) var_r24, var_r4);
block_13:
    var_r24 += 1;
    var_r23 += 0x20;
    if ((s32) var_r24 < 0x20) {
        goto loop_11;
    }
    goto block_18;
block_15:
    temp_ret = fn_8018A220((s32) var_r30);
    var_r4 = (u32) (u64) temp_ret;
    if (temp_ret == 0) {
        goto block_18;
    }
    temp_r6 = (u8 *)&lbl_802FCB48 + ((var_r30 << 5) & 0x1FE0);
    M2C_FIELD(temp_r6, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r6, void **, 0), f32 *, 8);
    M2C_FIELD(temp_r6, s16 *, 8) = (s16) M2C_FIELD(M2C_FIELD(temp_r6, void **, 0), s16 *, 0xC);
    M2C_FIELD(temp_r6, s8 *, 0xC) = 1;
    var_r4 = (u32) M2C_FIELD(temp_r6, s16 *, 0xA);
    if ((s32) var_r4 == (s16) M2C_FIELD(M2C_FIELD(temp_r6, void **, 0), s16 *, 0xE)) {
        goto block_18;
    }
    M2C_FIELD(temp_r6, s32 *, 0x1C) = 1;
    M2C_FIELD(temp_r6, s16 *, 0xA) = (s16) M2C_FIELD(M2C_FIELD(temp_r6, void **, 0), s16 *, 0xE);
block_18:
    var_r30 += 1;
    var_r29 += 0x20;
    if ((s32) var_r30 < 0x20) {
        goto loop_8;
    }
    goto block_23;
block_20:
    temp_ret_2 = fn_8018A220((s32) var_r31);
    var_r4 = (u32) (u64) temp_ret_2;
    if (temp_ret_2 == 0) {
        goto block_23;
    }
    temp_r6_2 = (u8 *)&lbl_802FCB48 + ((var_r31 << 5) & 0x1FE0);
    M2C_FIELD(temp_r6_2, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r6_2, void **, 0), f32 *, 8);
    M2C_FIELD(temp_r6_2, s16 *, 8) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_2, void **, 0), s16 *, 0xC);
    M2C_FIELD(temp_r6_2, s8 *, 0xC) = 1;
    var_r4 = (u32) M2C_FIELD(temp_r6_2, s16 *, 0xA);
    if ((s32) var_r4 == (s16) M2C_FIELD(M2C_FIELD(temp_r6_2, void **, 0), s16 *, 0xE)) {
        goto block_23;
    }
    M2C_FIELD(temp_r6_2, s32 *, 0x1C) = 1;
    M2C_FIELD(temp_r6_2, s16 *, 0xA) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_2, void **, 0), s16 *, 0xE);
block_23:
    var_r31 += 1;
    var_r28 += 0x20;
    if ((s32) var_r31 < 0x20) {
        goto loop_5;
    }
    goto block_28;
block_25:
    temp_ret_3 = fn_8018A220((s32) var_r25);
    var_r4 = (u32) (u64) temp_ret_3;
    if (!temp_ret_3) {
        goto block_28;
    }
    temp_r6_3 = (u8 *)&lbl_802FCB48 + ((var_r25 << 5) & 0x1FE0);
    M2C_FIELD(temp_r6_3, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r6_3, void **, 0), f32 *, 8);
    M2C_FIELD(temp_r6_3, s16 *, 8) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_3, void **, 0), s16 *, 0xC);
    M2C_FIELD(temp_r6_3, s8 *, 0xC) = 1;
    var_r4 = (u32) M2C_FIELD(temp_r6_3, s16 *, 0xA);
    if ((s32) var_r4 == (s16) M2C_FIELD(M2C_FIELD(temp_r6_3, void **, 0), s16 *, 0xE)) {
        goto block_28;
    }
    M2C_FIELD(temp_r6_3, s32 *, 0x1C) = 1;
    M2C_FIELD(temp_r6_3, s16 *, 0xA) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_3, void **, 0), s16 *, 0xE);
block_28:
    var_r25 += 1;
    var_r27 += 0x20;
    if ((s32) var_r25 < 0x20) {
        goto loop_2;
    }
    return 0U;
block_30:
    if (fn_8018A220((s32) (u8) arg0) != 0) {
        goto block_32;
    }
    return 0x80000007U;
block_32:
    temp_r6_4 = (u8 *)&lbl_802FCB48 + ((arg0 << 5) & 0x1FE0);
    M2C_FIELD(temp_r6_4, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r6_4, void **, 0), f32 *, 8);
    M2C_FIELD(temp_r6_4, s16 *, 8) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_4, void **, 0), s16 *, 0xC);
    M2C_FIELD(temp_r6_4, s8 *, 0xC) = 1;
    if ((s16) M2C_FIELD(temp_r6_4, s16 *, 0xA) == (s16) M2C_FIELD(M2C_FIELD(temp_r6_4, void **, 0), s16 *, 0xE)) {
        goto block_34;
    }
    M2C_FIELD(temp_r6_4, s32 *, 0x1C) = 1;
    M2C_FIELD(temp_r6_4, s16 *, 0xA) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_4, void **, 0), s16 *, 0xE);
block_34:
    return 0U;
}
