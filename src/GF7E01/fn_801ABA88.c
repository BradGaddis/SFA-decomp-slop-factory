#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u32 ptr;
    s32 len;
} LocalBuf;

extern void *lbl_803636A4;
extern M2C_UNK fn_801ABF80(M2C_UNK);
extern void fn_801AA83C(void *, M2C_UNK, void *, void *);
extern M2C_UNK DCFlushRange(M2C_UNK, M2C_UNK);
extern M2C_UNK fn_80145DD8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, void *);
extern void fn_801ABEA4(void);
extern void fn_801ABDD8(void);

u32 fn_801ABA88(u32 arg0) {
    LocalBuf sp30;
    LocalBuf sp28;
    LocalBuf sp20;
    LocalBuf sp18;
    LocalBuf sp10;
    LocalBuf sp8;
    s32 temp_cr0_eq;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r3_2;
    s32 len18;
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

    var_r3 = arg0;
    temp_r31 = var_r3;
    if (temp_r31 == 0) {
        goto block_35;
    }
    if (temp_r31 != 0) {
        var_r0 = ((u8) M2C_FIELD(temp_r31, u8 *, 1) >> 1U) & 1;
    } else {
        var_r0 = -1;
    }
    goto block_4;
block_4:
    if (var_r0 != 1) {
        goto block_6;
    }
    var_r3 = fn_801ABF80(temp_r31);
block_6:
    if (temp_r31 == 0) {
        var_r0_2 = -1;
        goto block_9;
    } else {
        var_r0_2 = M2C_FIELD(temp_r31, u8 *, 1) & 1;
    }
block_9:
    if (var_r0_2 != 1) {
        goto block_23;
    }
    var_r27 = temp_r31;
    var_r28 = temp_r31;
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
    M2C_FIELD(temp_r7, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, LocalBuf *, void *), 0x18)(temp_r3, 0, 0x2000, &sp28, temp_r7);
    temp_r3_2 = M2C_FIELD(var_r28, void ***, 0x30);
    temp_r7_2 = *temp_r3_2;
    M2C_FIELD(temp_r7_2, M2C_UNK (**)(void **, M2C_UNK, s32, LocalBuf *, void *), 0x18)(temp_r3_2, 1, sp28.len, &sp18, temp_r7_2);
    var_r3_2 = sp28.len;
    if (sp18.len >= var_r3_2) {
        goto block_15;
    }
    var_r3_2 = sp18.len;
block_15:
    temp_r30 = (var_r3_2 / 32) * 32;
    fn_801AA83C(&sp28, temp_r30, &sp28, &sp30);
    temp_r3_3 = M2C_FIELD(var_r28, void ***, 0x38);
    temp_r6 = *temp_r3_3;
    M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, LocalBuf *, void *), 0x1C)(temp_r3_3, 0, &sp30, temp_r6);
    fn_801AA83C(&sp18, temp_r30, &sp18, &sp20);
    temp_r3_4 = M2C_FIELD(var_r28, void ***, 0x30);
    temp_r6_2 = *temp_r3_4;
    var_r3 = M2C_FIELD(temp_r6_2, u32 (**)(void **, M2C_UNK, LocalBuf *, void *), 0x1C)(temp_r3_4, 1, &sp20, temp_r6_2);
    if (temp_r30 == 0) {
        goto block_35;
    }
    len18 = sp18.len;
    if (len18 == sp28.len) {
        goto block_18;
    }
loop_17:
    goto loop_17;
block_18:
    M2C_FIELD(var_r27, void **, 0x40) = (void *) sp18.ptr;
    M2C_FIELD(var_r27, s32 *, 0x44) = len18;
    M2C_FIELD(var_r27, void **, 0x50) = (void *) sp28.ptr;
    M2C_FIELD(var_r27, s32 *, 0x54) = sp28.len;
    M2C_FIELD(temp_r31, u32 *, 0x68) = (u32) ((u32) temp_r30 >> 1U);
    DCFlushRange((M2C_UNK) M2C_FIELD(var_r27, void **, 0x40), M2C_FIELD(var_r27, s32 *, 0x44));
    M2C_FIELD(var_r28, s32 *, 0x60) = 1;
    var_r3 = fn_80145DD8(var_r26 + 0xA8, M2C_FIELD(var_r28, u32 *, 0x28), 0U, 1U, (u32) sp18.ptr, (u32) sp28.ptr, (u32) temp_r30, fn_801ABEA4);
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
    }
    return var_r3;
block_23:
    if (temp_r31 == 0) {
        var_r0_3 = -1;
        goto block_26;
    } else {
        var_r0_3 = ((u8) M2C_FIELD(temp_r31, u8 *, 1) & 2U) >> 1U;
    }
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
    M2C_FIELD(temp_r7_3, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, LocalBuf *, void *), 0x18)(temp_r3_5, 0, 0x2000, &sp8, temp_r7_3);
    temp_r30_2 = (sp8.len / 32) * 32;
    fn_801AA83C(&sp8, temp_r30_2, &sp8, &sp10);
    temp_r3_6 = M2C_FIELD(var_r26_2, void ***, 0x38);
    temp_r6_3 = *temp_r3_6;
    var_r3 = M2C_FIELD(temp_r6_3, u32 (**)(void **, M2C_UNK, LocalBuf *, void *), 0x1C)(temp_r3_6, 0, &sp10, temp_r6_3);
    if (temp_r30_2 == 0) {
        goto block_35;
    }
    M2C_FIELD(var_r27_2, void **, 0x50) = (void *) sp8.ptr;
    M2C_FIELD(var_r27_2, s32 *, 0x54) = sp8.len;
    M2C_FIELD(temp_r31, u32 *, 0x78) = (u32) ((u32) temp_r30_2 >> 1U);
    DCFlushRange((M2C_UNK) lbl_803636A4, 0x1000);
    M2C_FIELD(var_r26_2, s32 *, 0x70) = 1;
    var_r3 = fn_80145DD8(var_r28_2 + 0xA8, M2C_FIELD(var_r26_2, u32 *, 0x28), 0U, 1U, (u32) lbl_803636A4, (u32) sp8.ptr, (u32) temp_r30_2, fn_801ABDD8);
loop_32:
    if ((s32) M2C_FIELD(var_r26_2, volatile s32 *, 0x70) != 0) {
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
