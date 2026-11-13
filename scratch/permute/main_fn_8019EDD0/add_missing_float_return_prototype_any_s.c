#include "types.h"


u32 fn_8019EDD0(u32 arg0) {
    s16 *spC;
    s16 spA;
    s16 sp8;
    f32 var_f1;
    s16 temp_r0_2;
    s32 var_r28_2;
    s32 var_r30;
    s32 var_r4;
    u32 temp_r29;
    u32 temp_r31;
    u32 temp_ret;
    u32 var_r27;
    u32 var_r27_2;
    u32 var_r28;
    u32 var_r3;
    u32 var_r3_2;
    u8 temp_r0;
    void **temp_r3;
    void **temp_r3_2;
    void *temp_r29_2;
    void *temp_r6;
    void *temp_r7;

    u8 *sp10;
    var_r3 = arg0;
    temp_r31 = var_r3;
    temp_r0 = M2C_FIELD(var_r3, u8 *, 1);
    if ((s8) temp_r0 != 1) {
        goto block_14;
    }
    temp_r29 = M2C_FIELD(temp_r31, u32 *, 0xC);
    var_r28 = temp_r31;
    var_r27 = temp_r31;
    var_r30 = 0;
    goto loop_4;
block_2:
    temp_r3 = M2C_FIELD(var_r28, void ***, 4);
    temp_r7 = *temp_r3;
    var_r3 = M2C_FIELD(temp_r7, u32 (**)(void **, M2C_UNK, M2C_UNK, s16 **, void *), 0x18)(temp_r3, 1, 2, &spC, temp_r7);
    if (sp10 == 0) {
        goto block_5;
    }
    temp_r0_2 = *spC;
    M2C_FIELD(var_r27, s16 *, 0x2CC) = temp_r0_2;
    M2C_FIELD(var_r27, s16 *, 0x2C8) = temp_r0_2;
    temp_r3_2 = M2C_FIELD(var_r28, void ***, 4);
    temp_r6 = *temp_r3_2;
    var_r3 = M2C_FIELD(temp_r6, u32 (**)(void **, M2C_UNK, s16 **, void *), 0x1C)(temp_r3_2, 1, &spC, temp_r6);
    var_r28 += 4;
    var_r27 += 2;
    var_r30 += 1;
loop_4:
    if (var_r30 < (s32) M2C_FIELD(temp_r31, s32 *, 0x58)) {
        goto block_2;
    }
block_5:
    if (var_r30 < (s32) M2C_FIELD(temp_r31, s32 *, 0x58)) {
        goto block_16;
    }
    *((s32 *) &var_r3_2) = temp_r31;
    var_r4 = 0;
    goto loop_8;
block_7:
    var_r4 += 1;
    M2C_FIELD(var_r3_2, s16 *, 0x88) = (s16) M2C_FIELD(var_r3_2, s16 *, 0x2C8);
    M2C_FIELD(var_r3_2, s16 *, 0x8C) = (s16) M2C_FIELD(var_r3_2, s16 *, 0x2CC);
    var_r3_2 += 2;
loop_8:
    if (var_r4 < (s32) M2C_FIELD(temp_r31, s32 *, 0x58)) {
        goto block_7;
    }
  var_f1 = M2C_BITS_F32(temp_ret);
     temp_ret = fn_8019F850(temp_r31, temp_r29, ((s32)0), ((s32)0), ((s32)0));
    var_r3 = temp_ret;
    if ((s32) var_r3 == 0) {
        goto block_16;
    }
    var_r27_2 = temp_r31;
    var_r28_2 = 0;
    M2C_FIELD(temp_r31, s32 *, 0x2C) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x2C) + var_r3);
    goto loop_12;
block_11:
    temp_r29_2 = M2C_FIELD(var_r27_2, void **, 0x80);
    var_f1 = M2C_BITS_F32(fn_8019E244((u32) (s16) M2C_FIELD(temp_r31, s32 *, 0x64), M2C_FIELD(temp_r31, u32 *, 0x5C), (u32) &sp8, (u32) &spA, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    var_r27_2 += 4;
    var_r28_2 += 1;
    M2C_FIELD(temp_r29_2, s16 *, 4) = sp8;
    M2C_FIELD(temp_r29_2, s16 *, 6) = spA;
    var_r3 = M2C_FIELD(temp_r29_2, u32 *, 0x88);
    M2C_FIELD(var_r3, s16 *, 4) = sp8;
    M2C_FIELD(var_r3, s16 *, 6) = spA;
loop_12:
    if (var_r28_2 < (s32) M2C_FIELD(temp_r31, s32 *, 0x58)) {
        goto block_11;
    }
    M2C_FIELD(temp_r31, s8 *, 1) = 2;
    return var_r3;
block_14:
    if ((s8) temp_r0 != 2) {
        goto block_16;
    }
    /* add `extern f32 fn_8019EF60(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8019EF60((s32) var_r3);
block_16:
    return var_r3;
}
