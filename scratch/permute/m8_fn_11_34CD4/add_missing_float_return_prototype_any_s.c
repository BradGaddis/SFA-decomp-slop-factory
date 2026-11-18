#include "types.h"

void *fn_11_3438C(u8);                              /* extern */
extern s32 fn_11_34BCC();                               /* extern */
extern M2C_UNK fn_11_3E684();        /* extern */

s32 fn_11_34CD4(void *arg0, s32 arg1) {
    u16 s0;
    s32 spC;
    s32 sp8;
    s16 *var_r3;
    s16 *var_r3_2;
    s16 *var_r6;
    s16 temp_r25;
    s16 temp_r29;
    s32 *temp_r3_3;
    s32 *temp_r3_5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r29_2;
    s32 temp_r3_7;
    s32 var_r26;
    s32 var_r30;
    s32 var_r7;
    s8 var_ctr;
    s8 var_ctr_2;
    s8 var_ctr_3;
    u8 temp_r5_3;
    u8 temp_r6;
    u8 temp_r6_2;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_4;
    void *temp_r3_6;
    void *temp_r3_8;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *temp_r5_2;
    void *temp_r9;
    u8 *var_r4;
    u8 *var_r4_2;

    temp_r3 = fn_11_3438C(M2C_FIELD(arg0, u8 *, 0xE));
    if (temp_r3 != NULL) {
        goto block_2;
    }
    return -1;
block_2:
    temp_r29 = M2C_FIELD(arg0, s16 *, 0xA);
    if (&spC == NULL) {
        goto block_4;
    }
    spC = -1;
block_4:
    if (&sp8 == NULL) {
        goto block_6;
    }
    sp8 = 0;
block_6:
    /* add `extern f32 fn_11_3438C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_11_3438C(M2C_FIELD(arg0, u8 *, 0xE));
    if (temp_r3_2 != NULL) {
        goto block_8;
    }
    var_r30 = -1;
    goto block_21;
block_8:
    temp_r5 = M2C_FIELD(temp_r3_2, void **, 4);
    temp_r0 = M2C_FIELD(temp_r5, s32 *, 0x10);
    if (temp_r0 != 0) {
        goto block_10;
    }
    var_r30 = -1;
    goto block_21;
block_10:
    temp_r3_3 = (int *) (temp_r5 + temp_r0);
    var_r30 = 0;
    var_r4 = (unsigned char *) (temp_r3_3 + 0x10);
    goto loop_19;
block_11:
    temp_r6 = M2C_FIELD(var_r4, u8 *, 4);
    var_r3 = (short *) (temp_r5 + M2C_FIELD(var_r4, s32 *, 0));
    var_ctr = (s8) temp_r6;
    if ((s8) temp_r6 <= 0) {
        goto block_18;
    }
loop_12:
    if (temp_r29 != (s16) *var_r3) {
        goto block_17;
    }
    if (&spC == NULL) {
        goto block_15;
    }
    spC = (s32) (s8) M2C_FIELD(var_r4, u8 *, 5);
block_15:
    if (&sp8 == NULL) {
        goto block_21;
    }
    sp8 = (s32) (s8) M2C_FIELD(var_r4, u8 *, 6);
    goto block_21;
block_17:
    var_r3 += 2;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_12;
    }
block_18:
    var_r30 += 1;
    var_r4 += 8;
loop_19:
    if (var_r30 < (s32) *temp_r3_3) {
        goto block_11;
    }
    var_r30 = -1;
block_21:
    if ((var_r30 >= 0) != 0) {
        goto block_23;
    }
    return -1;
block_23:
    if (spC >= 0) {
        goto block_25;
    }
    return -1;
block_25:
    if (fn_11_34BCC(sp8) >= 0) {
        goto block_27;
    }
    return -1;
block_27:
    temp_r29_2 = 1 << var_r30;
    if (!(M2C_FIELD(temp_r3, s32 *, 0x14) & temp_r29_2)) {
        goto block_29;
    }
    return -1;
block_29:
    var_r26 = var_r30;
    if ((var_r30 >= 0) != 0) {
        goto block_44;
    }
    temp_r25 = M2C_FIELD(arg0, s16 *, 0xA);
    temp_r3_4 = fn_11_3438C(M2C_FIELD(arg0, u8 *, 0xE));
    if (temp_r3_4 != NULL) {
        goto block_32;
    }
    var_r26 = -1;
    goto block_42;
block_32:
    temp_r5_2 = M2C_FIELD(temp_r3_4, void **, 4);
    temp_r0_2 = M2C_FIELD(temp_r5_2, s32 *, 0x10);
    if (temp_r0_2 != 0) {
        goto block_34;
    }
    var_r26 = -1;
    goto block_42;
block_34:
    temp_r3_5 = (int *) (temp_r5_2 + temp_r0_2);
    var_r26 = 0;
    var_r4_2 = (unsigned char *) (temp_r3_5 + 0x10);
    goto loop_40;
block_35:
    temp_r6_2 = M2C_FIELD(var_r4_2, u8 *, 4);
    var_r3_2 = (short *) (temp_r5_2 + M2C_FIELD(var_r4_2, s32 *, 0));
    var_ctr_2 = (s8) temp_r6_2;
    if ((s8) temp_r6_2 <= 0) {
        goto block_39;
    }
loop_36:
    if (temp_r25 != (s16) *var_r3_2) {
        goto block_38;
    }
    goto block_42;
block_38:
    var_r3_2 += 2;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_36;
    }
block_39:
    var_r26 += 1;
    var_r4_2 += 8;
loop_40:
    if (var_r26 < (s32) *temp_r3_5) {
        goto block_35;
    }
    var_r26 = -1;
block_42:
    if (var_r26 >= 0) {
        goto block_44;
    }
    var_r7 = -1;
    goto block_53;
block_44:
    temp_r3_6 = fn_11_3438C(M2C_FIELD(arg0, u8 *, 0xE));
    if (temp_r3_6 != NULL) {
        goto block_46;
    }
    var_r7 = -1;
    goto block_53;
block_46:
    temp_r4 = M2C_FIELD(temp_r3_6, void **, 4);
    temp_r3_7 = M2C_FIELD(temp_r4, s32 *, 0x10);
    if (temp_r3_7 != 0) {
        goto block_48;
    }
    var_r7 = -1;
    goto block_53;
block_48:
    var_r7 = 0;
    temp_r3_8 = temp_r4 + (temp_r3_7 + 0x10 + (var_r26 * 8));
    temp_r5_3 = M2C_FIELD(temp_r3_8, u8 *, 4);
    var_r6 = (short *) (temp_r4 + M2C_FIELD(temp_r3_8, s32 *, 0));
    var_ctr_3 = (s8) temp_r5_3;
    if ((s8) temp_r5_3 <= 0) {
        goto block_53;
    }
loop_49:
    temp_r9 = (void *) (M2C_FIELD(temp_r3_6, s32 *, 8) + (*var_r6 * 0xC));
    if (!(M2C_FIELD(temp_r9, u8 *, 4) & 4)) {
        goto block_51;
    }
    var_r7 += (M2C_FIELD(temp_r9, s16 *, 0) + (s8) M2C_FIELD(temp_r9, u8 *, 0xA)) - ((s8) M2C_FIELD(temp_r9, u8 *, 8) + (s8) M2C_FIELD(temp_r9, u8 *, 9));
    goto block_52;
block_51:
    var_r7 += 1;
block_52:
    var_r6 += 2;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_49;
    }
block_53:
    if (var_r7 == 0) {
        goto block_55;
    }
    return -1;
block_55:
    M2C_FIELD(temp_r3, s32 *, 0x14) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x14) | temp_r29_2);
    fn_11_3E684(arg1, spC, 0, var_r30);
    return 0;
}
