#include "types.h"

__declspec(section ".data") extern u32 lbl_8021CA18;

u32 fn_801F1D4C(u32 arg0, u32 arg1) {
    u32 sp8;
    s32 temp_r4_2;
    s32 var_ctr_2;
    s32 var_r5_2;
    s32 var_r6;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r26;
    u32 temp_r28;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r6;
    u32 temp_r7;
    u32 temp_r8;
    void *temp_r9;
    u32 var_r27;
    u32 var_r3;
    u32 var_r5_3;
    void *temp_r0_10;
    u8 *temp_r0_2;
    u8 *temp_r0_3;
    u8 *temp_r0_4;
    u8 *temp_r0_5;
    u8 *temp_r0_6;
    u8 *temp_r0_7;
    u8 *temp_r0_8;
    void *temp_r0_9;
    void *temp_r29;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r4_6;
    u8 *temp_r5;
    u32 var_ctr;
    u8 *var_r10;
    u32 b0;

    var_r3 = arg0;
    var_r6 = 0;
    var_r5 = &lbl_8021CA18;
    temp_r28 = var_r3;
    goto loop_2;
block_1:
    var_r5 += 4;
    var_r6 += 1;
loop_2:
    if (arg1 > (u32) *var_r5) {
        goto block_1;
    }
    temp_r29 = (void *) (temp_r28 + ((var_r6 * 8) + 4));
    temp_r4 = M2C_FIELD(temp_r29, void **, 4);
    if (!(temp_r4 == NULL)) {
        return 0U;
    }
        goto block_5;
        }
        if ((void *) M2C_FIELD(temp_r4, void **, 0xC) != NULL) {
        goto block_29;
        }
        block_5:
        var_r27 = 0xFECU / (u32) ((&lbl_8021CA18)[var_r6] + 4);
        if (var_r27 <= 0x100U) {
        goto block_7;
        }
        var_r27 = 0x100;
        block_7:
        temp_r26 = var_r27;
        goto loop_12;
        block_8:
        var_r3 = fn_801F22B0((void *) temp_r28, (var_r27 * ((&lbl_8021CA18)[var_r6] + 4)) + 0x14, &sp8);
        if (var_r3 != 0) {
        goto block_13;
        }
        if (sp8 <= 0x14U) {
        goto block_11;
        }
        var_r27 = (u32) (sp8 - 0x14) / (u32) ((&lbl_8021CA18)[var_r6] + 4);
        goto loop_12;
        block_11:
        var_r27 = 0;
        loop_12:
        if (var_r27 >= 0xAU) {
        goto block_8;
        }
        block_13:
        if (var_r3 != 0) {
        goto block_17;
        }
        if (var_r27 >= temp_r26) {
        goto block_17;
        }
        var_r3 = fn_801F2388((void *) temp_r28, (temp_r26 * ((&lbl_8021CA18)[var_r6] + 4)) + 0x14);
        if (var_r3 != 0) {
        goto block_17;
block_17:
    temp_r4_2 = M2C_FIELD(var_r3, s32 *, -4);
    if (temp_r4_2 & 1) {
        goto block_19;
    }
    var_r5_2 = M2C_FIELD(temp_r4_2, s32 *, 8);
    goto block_20;
block_19:
    var_r5_2 = (M2C_FIELD(var_r3, s32 *, -8) & 0xFFFFFFF8) - 8;
block_20:
    if ((void *) M2C_FIELD(temp_r29, void **, 4) != NULL) {
        goto block_22;
    }
    M2C_FIELD(temp_r29, void **, 4) = (void *) var_r3;
    M2C_FIELD(temp_r29, u32 *, 0) = var_r3;
block_22:
    temp_r4_3 = (&lbl_8021CA18)[var_r6];
    temp_r9 = M2C_FIELD(temp_r29, void **, 4);
    var_r10 = (unsigned char *) (var_r3 + 0x14);
    temp_r7 = temp_r4_3 + 4;
    temp_r8 = M2C_FIELD(temp_r29, u32 *, 0);
    temp_r6 = (u32) (var_r5_2 - 0x14) / temp_r7;
    var_r5_3 = 0U;
    M2C_FIELD(var_r3, u32 *, 0) = temp_r8;
    M2C_FIELD(var_r3, void **, 4) = temp_r9;
    M2C_FIELD(temp_r8, u32 *, 4) = var_r3;
    M2C_FIELD(temp_r9, u32 *, 0) = var_r3;
    temp_r0 = temp_r6 - 1;
    M2C_FIELD(var_r3, u32 *, 8) = temp_r4_3;
    if (temp_r0 <= 0U) {
        goto block_28;
    }
    temp_r4_4 = temp_r6 - 9;
    if (temp_r0 <= 8U) {
        goto block_26;
    }
    var_ctr = (u32) (temp_r4_4 + 7) >> 3U;
    if (temp_r4_4 <= 0U) {
        goto block_26;
    }
loop_25:
    M2C_FIELD(var_r10, u32 *, 0) = var_r3;
    temp_r0_2 = var_r10 + temp_r7;
    var_r5_3 += 8;
    M2C_FIELD(var_r10, void **, 4) = temp_r0_2;
    temp_r0_3 = temp_r0_2 + temp_r7;
    M2C_FIELD(temp_r0_2, u32 *, 0) = var_r3;
    M2C_FIELD(temp_r0_2, void **, 4) = temp_r0_3;
    temp_r0_4 = temp_r0_3 + temp_r7;
    M2C_FIELD(temp_r0_3, u32 *, 0) = var_r3;
    M2C_FIELD(temp_r0_3, void **, 4) = temp_r0_4;
    temp_r0_5 = temp_r0_4 + temp_r7;
    M2C_FIELD(temp_r0_4, u32 *, 0) = var_r3;
    M2C_FIELD(temp_r0_4, void **, 4) = temp_r0_5;
    temp_r0_6 = temp_r0_5 + temp_r7;
    M2C_FIELD(temp_r0_5, u32 *, 0) = var_r3;
    M2C_FIELD(temp_r0_5, void **, 4) = temp_r0_6;
    temp_r0_7 = temp_r0_6 + temp_r7;
    M2C_FIELD(temp_r0_6, u32 *, 0) = var_r3;
    M2C_FIELD(temp_r0_6, void **, 4) = temp_r0_7;
    temp_r0_8 = temp_r0_7 + temp_r7;
    M2C_FIELD(temp_r0_7, u32 *, 0) = var_r3;
    M2C_FIELD(temp_r0_7, void **, 4) = temp_r0_8;
    temp_r0_9 = temp_r0_8 + temp_r7;
    var_r10 = temp_r0_9;
    M2C_FIELD(temp_r0_8, u32 *, 0) = var_r3;
    M2C_FIELD(temp_r0_8, void **, 4) = temp_r0_9;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_25;
    }
block_26:
    temp_r4_5 = temp_r6 - 1;
    var_ctr_2 = temp_r4_5 - var_r5_3;
    if (var_r5_3 >= temp_r4_5) {
        goto block_28;
    }
loop_27:
    M2C_FIELD(var_r10, u32 *, 0) = var_r3;
    temp_r0_10 = temp_r7 + var_r10;
    M2C_FIELD(var_r10, void **, 4) = temp_r0_10;
    var_r10 = temp_r0_10;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_27;
    }
block_28:
    M2C_FIELD(var_r10, u32 *, 0) = var_r3;
    M2C_FIELD(var_r10, s32 *, 4) = 0;
    M2C_FIELD(var_r3, s32 *, 0xC) = (s32) (var_r3 + 0x14);
    M2C_FIELD(var_r3, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r29, void **, 4) = (void *) var_r3;
block_29:
    temp_r3 = M2C_FIELD(temp_r29, void **, 4);
    temp_r5 = M2C_FIELD(temp_r3, void **, 0xC);
    M2C_FIELD(temp_r3, void **, 0xC) = (void *) M2C_FIELD(temp_r5, void **, 4);
    temp_r4_6 = M2C_FIELD(temp_r29, void **, 4);
    M2C_FIELD(temp_r4_6, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4_6, s32 *, 0x10) + 1);
    temp_r3_2 = M2C_FIELD(temp_r29, void **, 4);
    if ((void *) M2C_FIELD(temp_r3_2, void **, 0xC) != NULL) {
        goto block_31;
    }
    M2C_FIELD(temp_r29, void **, 4) = (void *) M2C_FIELD(temp_r3_2, void **, 4);
    M2C_FIELD(temp_r29, u32 *, 0) = (u32) M2C_FIELD(M2C_FIELD(temp_r29, u32 *, 0), u32 *, 4);
block_31:
    return (u32) (temp_r5 + 4);
}
