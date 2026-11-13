#include "types.h"

extern s32 fn_11_38B5C();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_data_1D50;

s32 fn_11_35104(void * __restrict arg0, u32 arg1) {
    void *self = arg0;
    s16 temp_r0;
    s16 temp_r5;
    s32 *temp_r26;
    s32 *var_r30;
    s32 *var_r3;
    s32 temp_r0_2;
    s32 var_ctr;
    s32 var_r24;
    s32 var_r25;
    s32 var_r28;
    s32 var_r29;
    s32 var_r4;
    u32 temp_r3;
    u8 *temp_r23;
    u8 *var_r27;
    u8 *var_r22;

    temp_r3 = fn_80126798(arg1, arg1);
    if (temp_r3 != 0) {
        goto block_2;
    }
    return 0;
block_2:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) != 0) {
        goto block_4;
    }
    return 0;
block_4:
    var_r29 = M2C_FIELD(self, s32 *, 0x244);
    var_r28 = 0;
    var_r25 = 0;
    temp_r26 = M2C_FIELD(self, s32 **, 0x248);
    var_r30 = (int *) (temp_r3 + M2C_FIELD(temp_r3, s32 *, 8));
    var_r27 = (unsigned char *) (temp_r26 + (var_r29 * 0x10));
    goto loop_22;
block_5:
    var_r24 = 0;
    temp_r23 = (unsigned char *) (temp_r3 + *var_r30);
    var_r22 = temp_r23 + 0x20;
    goto loop_20;
block_6:
    temp_r0 = M2C_FIELD(var_r22, s16 *, 0);
    if (temp_r0 == 2) {
        goto block_9;
    }
    if (temp_r0 == 5) {
        goto block_9;
    }
    if (temp_r0 != 1) {
        goto block_19;
    }
block_9:
    temp_r5 = M2C_FIELD(var_r22, s16 *, 4);
    if (0 >= temp_r5) {
        goto block_19;
    }
    if ((s16) M2C_FIELD(var_r22, s16 *, 6) > 1) {
        goto block_19;
    }
    if ((u32) M2C_FIELD(((u8 *)&lbl_11_data_1D50 + (temp_r5 * 0x14)), u32 *, 8) == 0U) {
        goto block_19;
    }
    var_r4 = 0;
    if (var_r29 == 0) {
        goto block_17;
    }
    var_r3 = temp_r26;
    var_ctr = var_r29;
    if (var_r29 <= 0) {
        goto block_17;
    }
loop_14:
    if ((s32) *var_r3 != temp_r5) {
        goto block_16;
    }
    var_r4 = 1;
    goto block_17;
block_16:
    var_r3 += 0x10;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_14;
    }
block_17:
    if (var_r4 != 0) {
        goto block_19;
    }
    M2C_FIELD(var_r27, s32 *, 0) = (s32) temp_r5;
    M2C_FIELD(var_r27, s32 *, 4) = fn_11_38B5C(M2C_FIELD(((u8 *)&lbl_11_data_1D50 + (M2C_FIELD(var_r27, s32 *, 0) * 0x14)), s32 *, 8));
    var_r29 += 1;
    temp_r0_2 = M2C_FIELD(var_r27, s32 *, 4);
    var_r27 += 0x10;
    var_r28 += temp_r0_2;
block_19:
    var_r24 += 1;
    var_r22 += 0x20;
loop_20:
    if (var_r24 < (s16) M2C_FIELD(temp_r23, s16 *, 2)) {
        goto block_6;
    }
    var_r30 += 4;
    var_r25 += 1;
loop_22:
    if (var_r25 < (s32) M2C_FIELD(temp_r3, s32 *, 4)) {
        goto block_5;
    }
    M2C_FIELD(self, s32 *, 0x244) = var_r29;
    return var_r28;
}
