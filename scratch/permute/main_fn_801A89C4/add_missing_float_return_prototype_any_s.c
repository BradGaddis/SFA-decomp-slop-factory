#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218EA8;
__declspec(section ".data") extern M2C_UNK lbl_80218EC0;

u32 fn_801A89C4(u32 arg0) {
    s32 temp_r29;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 var_ctr_2;
    u32 temp_r0;
    u32 temp_r27;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r4_4;
    u32 temp_ret;
    u32 var_ctr;
    u32 var_r28;
    u32 var_r29;
    u32 var_r30;
    u32 var_r31;
    u32 var_r3;
    u32 var_r5;
    u32 var_r6;
    u8 *var_r4;
    u8 temp_r0_2;
    void *temp_r28;
    void *temp_r28_2;
    void *temp_r3;
    void *temp_r3_3;
    void *temp_r7;

    var_r3 = arg0;
    temp_r27 = var_r3;
    if ((s32) M2C_FIELD(var_r3, u8 *, 4) == 1) {
        goto block_35;
    }
    if ((s32) M2C_FIELD(temp_r27, u8 *, 1) != 2) {
        goto block_35;
    }
    if ((s32) M2C_FIELD(temp_r27, s32 *, 0x24) <= 0) {
        goto block_35;
    }
    temp_r4 = M2C_FIELD(temp_r27, s32 *, 0x20) << 5;
    if ((s32) M2C_FIELD((temp_r27 + temp_r4), s32 *, 0x50) != 1) {
        goto block_14;
    }
    temp_r3 = M2C_FIELD(temp_r27, void **, 0x28);
    if (temp_r3 != NULL) {
        goto block_6;
    }
    fn_801A8084((u32) &lbl_80218EA8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_14;
block_6:
    temp_r28 = (void *) (temp_r27 + (temp_r4 + 0x38));
    temp_r3_2 = fn_801A18F8(temp_r3);
    if (temp_r3_2 == 3) {
        goto block_13;
    }
    if (temp_r3_2 >= 3) {
        goto block_10;
    }
    if (temp_r3_2 >= 2) {
        goto block_12;
    }
    goto block_14;
block_10:
    if (temp_r3_2 >= 5) {
        goto block_14;
    }
    M2C_FIELD(temp_r27, u8 *, 1) = 3U;
    goto block_14;
block_12:
    M2C_FIELD(temp_r28, s32 *, 0x1C) = fn_801A18BC(M2C_FIELD(temp_r27, void **, 0x28));
    goto block_14;
block_13:
    M2C_FIELD(temp_r28, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r27, s32 *, 0x2C);
    M2C_FIELD(temp_r28, s32 *, 0x18) = 2;
block_14:
    temp_r4_2 = M2C_FIELD(temp_r27, s32 *, 0x20) << 5;
    if ((s32) M2C_FIELD((temp_r27 + temp_r4_2), s32 *, 0x50) != 2) {
        goto block_22;
    }
    var_r28 = 0;
    var_r29 = 0;
  var_r31 = 0;
     var_r30 = 0;
    if ((void *) M2C_FIELD(temp_r27, void **, 0x28) == NULL) {
        goto block_22;
    }
    if ((s32) M2C_FIELD(temp_r27, u8 *, 3) != 1) {
        goto block_18;
    }
    temp_r3_3 = (void *) (temp_r27 + (temp_r4_2 + 0x38));
    var_r28 = M2C_FIELD(temp_r3_3, u32 *, 4);
    var_r29 = M2C_FIELD(temp_r3_3, u32 *, 0xC);
    var_r30 = M2C_FIELD(temp_r3_3, u32 *, 0x10);
    var_r31 = M2C_FIELD(temp_r3_3, u32 *, 0x14);
block_18:
    M2C_FIELD(temp_r27, s32 *, 0x24) = (s32) (M2C_FIELD(temp_r27, s32 *, 0x24) - 1);
    temp_r3_4 = M2C_FIELD(temp_r27, s32 *, 0x20) + 1;
    temp_r3_5 = temp_r3_4 >> 0x1FU;
    temp_r0 = (temp_r3_4 << 0x1C) - temp_r3_5;
    M2C_FIELD(temp_r27, s32 *, 0x20) = (s32) (((temp_r0 << 4) | (temp_r0 >> 0x1CU)) + temp_r3_5);
    if ((s32) M2C_FIELD(temp_r27, s32 *, 0x24) > 0) {
        goto block_20;
    }
    fn_801A81B8();
    M2C_FIELD(temp_r27, u8 *, 1) = 1U;
block_20:
    if ((s32) M2C_FIELD(temp_r27, u8 *, 3) != 1) {
        goto block_22;
    }
    fn_801A8408(temp_r27, var_r28, var_r29, var_r30, var_r31);
block_22:
    temp_r4_3 = M2C_FIELD(temp_r27, s32 *, 0x20) << 5;
    var_r3 = temp_r27 + temp_r4_3;
    if ((s32) M2C_FIELD(var_r3, s32 *, 0x50) != 0) {
        goto block_35;
    }
    temp_r28_2 = (void *) (temp_r27 + (temp_r4_3 + 0x38));
    if ((s32) M2C_FIELD(temp_r27, s32 *, 0x24) <= 0) {
        goto block_35;
    }
    fn_801A1740(M2C_FIELD(temp_r27, s32 *, 0x28));
    temp_r29 = M2C_FIELD(temp_r28_2, s32 *, 4);
    temp_ret = strlen(temp_r29, (s32) (u32) (u64) fn_801A1A48(M2C_FIELD(temp_r27, s32 *, 0x28)));
    temp_r3_6 = temp_ret;
    var_r6 = 0U;
    var_r5 = 0U;
    if (temp_r3_6 <= 0U) {
        goto block_30;
    }
    temp_r4_4 = temp_r3_6 - 8;
    if (temp_r3_6 <= 8U) {
        goto block_28;
    }
    var_ctr = (u32) (temp_r4_4 + 7) >> 3U;
    if (temp_r4_4 <= 0U) {
        goto block_28;
    }
loop_27:
    temp_r7 = (void *) (temp_r29 + var_r5);
    var_r5 += 8;
    var_r6 = var_r6 + M2C_FIELD(temp_r7, u8 *, 0) + M2C_FIELD(temp_r7, u8 *, 1) + M2C_FIELD(temp_r7, u8 *, 2) + M2C_FIELD(temp_r7, u8 *, 3) + M2C_FIELD(temp_r7, u8 *, 4) + M2C_FIELD(temp_r7, u8 *, 5) + M2C_FIELD(temp_r7, u8 *, 6) + M2C_FIELD(temp_r7, u8 *, 7);
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_27;
    }
block_28:
    var_r4 = (unsigned char *) (temp_r29 + var_r5);
    var_ctr_2 = temp_r3_6 - var_r5;
    if (var_r5 >= temp_r3_6) {
        goto block_30;
    }
loop_29:
    temp_r0_2 = *var_r4;
    var_r4 += 1;
    var_r6 += temp_r0_2;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_29;
    }
block_30:
    if (var_r6 == (u32) M2C_FIELD(temp_r28_2, u32 *, 8)) {
        goto block_32;
    }
    return fn_801A8084((u32) &lbl_80218EC0, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_32:
    fn_801A1ADC(M2C_FIELD(temp_r27, s32 *, 0x28), M2C_FIELD(temp_r28_2, s32 *, 4), M2C_FIELD(temp_r28_2, s32 *, 0xC), M2C_FIELD(temp_r28_2, s32 *, 0x10), M2C_FIELD(temp_r28_2, s32 *, 0x14));
    fn_801A1654(M2C_FIELD(temp_r27, s32 *, 0x28), M2C_FIELD(temp_r28_2, s32 *, 0x14));
    var_r3 = (u32) M2C_FIELD(temp_r28_2, s32 *, 0x14);
    M2C_FIELD(temp_r27, u32 *, 0x2C) = var_r3;
    M2C_FIELD(temp_r28_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r27, u8 *, 2) = 0U;
    if ((s8) M2C_FIELD(temp_r27, u8 *, 2) != 0) {
        goto block_34;
    }
    fn_801A0FE0((void *) M2C_FIELD(temp_r27, s32 *, 0x28), M2C_FIELD(temp_r27, s32 *, 0x14), M2C_FIELD(temp_r27, s32 *, 0x18));
    fn_801A18D8((void *) M2C_FIELD(temp_r27, s32 *, 0x28), 0);
    /* add `extern f32 fn_801A1838(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_801A1838(M2C_FIELD(temp_r27, s32 *, 0x28));
    M2C_FIELD(temp_r27, u8 *, 2) = 1U;
block_34:
    M2C_FIELD(temp_r28_2, s32 *, 0x18) = 1;
block_35:
    return var_r3;
}
