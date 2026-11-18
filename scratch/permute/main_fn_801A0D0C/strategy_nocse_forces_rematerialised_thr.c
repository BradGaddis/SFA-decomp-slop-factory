#include "types.h"

typedef struct {
    s32 *p;
    s32 n;
} Buf;

extern M2C_UNK memcpy();                    /* extern */

u32 fn_801A0D0C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    Buf sp8;
    s16 temp_r0_3;
    s16 temp_r0_4;
    u8 *var_r6;
    u8 *var_r6_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r29;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r4;
    s32 var_r4_2;
    u32 var_ctr;
    u32 var_ctr_3;
    u8 *var_r5;
    u8 *var_r5_2;
    void *temp_r6_2;
    void *temp_r6;

    temp_r29 = arg1 * arg2;
    M2C_FIELD(M2C_FIELD(arg3, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, s32, Buf *), 0x18)(arg3, 0, temp_r29, &sp8);
    if (sp8.n >= temp_r29) {
        goto block_2;
    }
    temp_r6 = (void *) (M2C_FIELD(arg3, M2C_UNK *, 0));
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, Buf *, void *), 0x1C)(arg3, 0, &sp8, temp_r6);
    return 0U;
block_2:
    if ((s32) arg1 != 4) {
        goto block_10;
    }
    var_r6 = (u8 *) sp8.p;
    var_r5 = (u8 *) arg0;
    var_r4 = 0;
    if ((s32) arg2 <= 0) {
        goto block_21;
    }
    temp_r3 = arg2 - 8;
    if ((s32) arg2 <= 8) {
        goto block_7;
    }
    var_ctr = (u32) (temp_r3 + 7) >> 3U;
    if (!(temp_r3 > 0)) {
        goto block_7;
    }
loop_6:
    var_r4 += 8;
    M2C_FIELD(var_r6, s32 *, 0) = M2C_FIELD(var_r5, s32 *, 0);
    M2C_FIELD(var_r6, s32 *, 4) = (s32) M2C_FIELD(var_r5, s32 *, 4);
    M2C_FIELD(var_r6, s32 *, 8) = (s32) M2C_FIELD(var_r5, s32 *, 8);
    M2C_FIELD(var_r6, s32 *, 0xC) = (s32) M2C_FIELD(var_r5, s32 *, 0xC);
    M2C_FIELD(var_r6, s32 *, 0x10) = (s32) M2C_FIELD(var_r5, s32 *, 0x10);
    M2C_FIELD(var_r6, s32 *, 0x14) = (s32) M2C_FIELD(var_r5, s32 *, 0x14);
    M2C_FIELD(var_r6, s32 *, 0x18) = (s32) M2C_FIELD(var_r5, s32 *, 0x18);
    temp_r0 = M2C_FIELD(var_r5, s32 *, 0x1C);
    var_r5 += 0x20;
    M2C_FIELD(var_r6, s32 *, 0x1C) = temp_r0;
    var_r6 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_6;
    }
block_7:
    var_ctr_2 = arg2 - var_r4;
    if (var_r4 >= (s32) arg2) {
        goto block_21;
    }
loop_8:
    temp_r0_2 = M2C_FIELD(var_r5, M2C_UNK *, 0);
    var_r5 += 4;
    M2C_FIELD(var_r6, s32 *, 0) = temp_r0_2;
    var_r6 += 4;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_8;
    }
    goto block_21;
block_10:
    if ((s32) arg1 != 2) {
        goto block_18;
    }
  var_r5_2 = (u8 *) arg0;
     var_r6_2 = (u8 *) sp8.p;
    var_r4_2 = 0;
    if ((s32) arg2 <= 0) {
        goto block_21;
    }
    temp_r3_2 = arg2 - 8;
    if ((s32) arg2 <= 8) {
        goto block_15;
    }
    var_ctr_3 = (u32) (temp_r3_2 + 7) >> 3U;
    keep the source, add -opt nocse so temp_r3_2 is reloaded per chain {
        goto block_15;
    }
loop_14:
    var_r4_2 += 8;
    M2C_FIELD(var_r6_2, s16 *, 0) = (s16) M2C_FIELD(var_r5_2, s16 *, 0);
    M2C_FIELD(var_r6_2, s16 *, 2) = (s16) M2C_FIELD(var_r5_2, s16 *, 2);
    M2C_FIELD(var_r6_2, s16 *, 4) = (s16) M2C_FIELD(var_r5_2, s16 *, 4);
    M2C_FIELD(var_r6_2, s16 *, 6) = (s16) M2C_FIELD(var_r5_2, s16 *, 6);
    M2C_FIELD(var_r6_2, s16 *, 8) = (s16) M2C_FIELD(var_r5_2, s16 *, 8);
    M2C_FIELD(var_r6_2, s16 *, 0xA) = (s16) M2C_FIELD(var_r5_2, s16 *, 0xA);
    M2C_FIELD(var_r6_2, s16 *, 0xC) = (s16) M2C_FIELD(var_r5_2, s16 *, 0xC);
    temp_r0_3 = M2C_FIELD(var_r5_2, s16 *, 0xE);
    var_r5_2 += 0x10;
    M2C_FIELD(var_r6_2, s16 *, 0xE) = temp_r0_3;
    var_r6_2 += 0x10;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_14;
    }
block_15:
    var_ctr_4 = arg2 - var_r4_2;
    if (var_r4_2 >= (s32) arg2) {
        goto block_21;
    }
loop_16:
    temp_r0_4 = M2C_FIELD(var_r5_2, M2C_UNK *, 0);
    var_r5_2 += 2;
    M2C_FIELD(var_r6_2, s16 *, 0) = temp_r0_4;
    var_r6_2 += 2;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_16;
    }
    goto block_21;
block_18:
    if ((s32) arg1 != 1) {
        goto loop_20;
    }
    memcpy(sp8.p, (void *) arg0, (u16) arg2);
    goto block_21;
loop_20:
    goto loop_20;
block_21:
    temp_r6_2 = (void *) (M2C_FIELD(arg3, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, Buf *, void *), 0x20)(arg3, 1, &sp8, temp_r6_2);
    return arg2;
}
