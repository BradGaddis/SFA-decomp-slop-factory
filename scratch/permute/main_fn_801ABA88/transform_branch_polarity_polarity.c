#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *lbl_803636A4;

    extern M2C_UNK fn_801ABEA4;
    extern M2C_UNK fn_801ABDD8;
u32 fn_801ABA88(u32 arg0) {
    M2C_UNK sp30;
    void *sp18;
    M2C_UNK sp20;
    u32 sp28;
    M2C_UNK sp10;
    u32 sp8;
    s32 temp_cr0_eq;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r3_2;
    u32 temp_r31;
    u32 var_r26;
    u32 var_r26_2;
    u32 var_r27;
    u32 var_r27_2;
    u32 var_r28;
    u32 var_r28_2;
    u32 var_r3;
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r3_3;
    void **temp_r3_4;
    void **temp_r3_5;
    void **temp_r3_6;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r7_3;

    u8 *spC;
    u8 *sp1C;
    u8 *sp2C;
    var_r3 = arg0;
    temp_r31 = var_r3;
    temp_cr0_eq = !temp_r31;
    if (!(temp_cr0_eq != 0)) {
        return var_r3;
    }
        goto block_35;
        }
        if ((!temp_cr0_eq)) {
        goto block_3;
        }
        var_r0 = -1;
        goto block_4;
        block_3:
        var_r0 = ((u8) M2C_FIELD(temp_r31, u8 *, 1) >> 1U) & 1;
        block_4:
        if (var_r0 != 1) {
        goto block_6;
        }
        var_r3 = fn_801ABF80(temp_r31);
        block_6:
        if (temp_r31 != 0) {
        goto block_8;
        }
        var_r0_2 = -1;
        goto block_9;
        block_8:
        var_r0_2 = M2C_FIELD(temp_r31, u8 *, 1) & 1;
        block_9:
        if (var_r0_2 != 1) {
        goto block_23;
        }
        var_r28 = temp_r31;
        var_r27 = temp_r31;
        var_r26 = temp_r31;
        var_r29 = 0;
        goto loop_21;
        block_11:
        if ((u32) M2C_FIELD(var_r28, u32 *, 8) == 0U) {
        goto block_20;
        }
        if ((s32) M2C_FIELD(var_r28, s32 *, 0x60) != 0) {
        goto block_20;
        }
        temp_r3 = M2C_FIELD(var_r28, void ***, 0x38);
        temp_r7 = *temp_r3;
        M2C_FIELD(temp_r7, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(temp_r3, 0, 0x2000, &sp28, temp_r7);
        temp_r3_2 = M2C_FIELD(var_r28, void ***, 0x30);
        temp_r7_2 = *temp_r3_2;
        M2C_FIELD(temp_r7_2, M2C_UNK (**)(void **, M2C_UNK, s32, void **, void *), 0x18)(temp_r3_2, 1, (int) sp2C, &sp18, temp_r7_2);
        var_r3_2 = (int) (sp2C);
        if ((u32) sp1C >= (int) var_r3_2) {
        goto block_15;
        }
        var_r3_2 = (int) (sp1C);
        block_15:
        temp_r30 = (var_r3_2 / 32) << 5;
        fn_801AA83C(&sp28, temp_r30, &sp28, &sp30);
        temp_r3_3 = M2C_FIELD(var_r28, void ***, 0x38);
        temp_r6 = *temp_r3_3;
        M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r3_3, 0, &sp30, temp_r6);
        fn_801AA83C(&sp18, temp_r30, &sp18, &sp20);
        temp_r3_4 = M2C_FIELD(var_r28, void ***, 0x30);
        temp_r6_2 = *temp_r3_4;
        var_r3 = M2C_FIELD(temp_r6_2, u32 (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r3_4, 1, &sp20, temp_r6_2);
        if (temp_r30 == 0) {
        goto block_35;
        }
        if (sp1C == sp2C) {
        goto block_18;
        }
        loop_17:
        goto loop_17;
        block_18:
        M2C_FIELD(var_r27, void **, 0x40) = sp18;
        M2C_FIELD(var_r27, s32 *, 0x44) = (int) (sp1C);
        M2C_FIELD(var_r27, u32 *, 0x50) = sp28;
        M2C_FIELD(var_r27, s32 *, 0x54) = (int) (sp2C);
        M2C_FIELD(temp_r31, u32 *, 0x68) = (u32) ((u32) temp_r30 >> 1U);
        DCFlushRange(M2C_FIELD(var_r27, void **, 0x40), M2C_FIELD(var_r27, s32 *, 0x44));
        M2C_FIELD(var_r28, s32 *, 0x60) = 1;
        var_r3 = fn_80145DD8(var_r26 + 0xA8, M2C_FIELD(var_r28, u32 *, 0x28), 0U, 1U, (u32) sp18, sp28, (u32) temp_r30, (u32) fn_801ABEA4);
        loop_19:
        if ((s32) M2C_FIELD(var_r28, s32 *, 0x60) != 0) {
        goto loop_19;
        }
        block_20:
        var_r28 += 4;
        var_r27 += 8;
        var_r26 += 0x20;
        var_r29 += 1;
        loop_21:
        if (var_r29 < (s8) M2C_FIELD(temp_r31, u8 *, 3)) {
        goto block_11;
block_23:
    if (temp_r31 != 0) {
        goto block_25;
    }
    var_r0_3 = -1;
    goto block_26;
block_25:
    var_r0_3 = ((u8) M2C_FIELD(temp_r31, u8 *, 1) >> 1U) & 1;
block_26:
    if (var_r0_3 != 1) {
        goto block_35;
    }
    var_r3 = M2C_FIELD(temp_r31, u32 *, 0x7C);
    if ((s32) var_r3 >= (s32) M2C_FIELD(temp_r31, s32 *, 0x20)) {
        goto block_35;
    }
    var_r26_2 = temp_r31;
    var_r27_2 = temp_r31;
    var_r28_2 = temp_r31;
    var_r29_2 = 0;
    goto loop_34;
block_29:
    if ((s32) M2C_FIELD(var_r26_2, s32 *, 0x70) != 0) {
        goto block_33;
    }
    temp_r3_5 = M2C_FIELD(var_r26_2, void ***, 0x38);
    temp_r7_3 = *temp_r3_5;
    M2C_FIELD(temp_r7_3, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(temp_r3_5, 0, 0x2000, &sp8, temp_r7_3);
    temp_r30_2 = ((u32) spC / 32) << 5;
    fn_801AA83C(&sp8, temp_r30_2, &sp8, &sp10);
    temp_r3_6 = M2C_FIELD(var_r26_2, void ***, 0x38);
    temp_r6_3 = *temp_r3_6;
    var_r3 = M2C_FIELD(temp_r6_3, u32 (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r3_6, 0, &sp10, temp_r6_3);
    if (temp_r30_2 == 0) {
        goto block_35;
    }
    M2C_FIELD(var_r27_2, u32 *, 0x50) = sp8;
    M2C_FIELD(var_r27_2, s32 *, 0x54) = (int) (spC);
    M2C_FIELD(temp_r31, u32 *, 0x78) = (u32) ((u32) temp_r30_2 >> 1U);
    DCFlushRange(lbl_803636A4, 0x1000);
    M2C_FIELD(var_r26_2, s32 *, 0x70) = 1;
    var_r3 = fn_80145DD8(var_r28_2 + 0xA8, M2C_FIELD(var_r26_2, u32 *, 0x28), 0U, 1U, (u32) lbl_803636A4, sp8, (u32) temp_r30_2, (u32) fn_801ABDD8);
loop_32:
    if ((s32) M2C_FIELD(var_r26_2, s32 *, 0x70) != 0) {
        goto loop_32;
    }
block_33:
    var_r26_2 += 4;
    var_r27_2 += 8;
    var_r28_2 += 0x20;
    var_r29_2 += 1;
loop_34:
    if (var_r29_2 < (s8) M2C_FIELD(temp_r31, u8 *, 3)) {
        goto block_29;
    }
block_35:
    return var_r3;
}
