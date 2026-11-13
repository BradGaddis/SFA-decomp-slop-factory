#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029B008;
__declspec(section ".data") extern M2C_UNK lbl_8029B148;
extern s32 lbl_80385BDC;
extern s32 lbl_80385BE4;
extern s32 lbl_80385BE8;
extern s32 lbl_80385BEC;
extern s16 lbl_80385BF4;
extern u16 lbl_80385BF6;
extern u8 *lbl_80385BF8;

extern void *memcpy(...);
s32 fn_800174CC(s32 arg0) {
    M2C_UNK sp8;
    M2C_UNK *var_r10;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 var_ctr_2;
    s32 var_r28_2;
    s32 var_r28_3;
    s32 var_r3_3;
    s32 var_r8;
    u16 temp_r6;
    u32 temp_r0;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_ctr;
    u32 var_r28;
    u32 var_r3;
    u32 var_r3_2;
    void *temp_r28;
    void *temp_r3;
    void *temp_r3_2;
    u8 *temp_r7;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;
    void *temp_r9_5;

    u8 *sp1C;
    u8 *sp40;
    if ((s32) lbl_80385BEC > 0) {
        goto block_2;
    }
    return -1;
block_2:
    temp_r28 = (void *) (lbl_80385BDC + lbl_80385BE4);
    fn_8001A598(arg0, &sp8);
    if ((u32) sp40 != 3) {
        goto block_22;
    }
    if ((s16) lbl_80385BF4 != 0) {
        goto block_13;
    }
    DCFlushRange(temp_r28, sp1C);
    var_r3 = 1;
    temp_r7 = (unsigned char *) (lbl_80385BDC + lbl_80385BE4);
    var_r28_2 = 0x10000;
    M2C_FIELD(&lbl_8029B148, s32 *, 0) = (s32) M2C_FIELD(temp_r7, s32 *, 0);
    M2C_FIELD(&lbl_8029B148, u8 *, 4) = (u8) M2C_FIELD(temp_r7, u8 *, 4);
    M2C_FIELD(&lbl_8029B148, u8 *, 5) = (u8) M2C_FIELD(temp_r7, u8 *, 5);
    temp_r6 = M2C_FIELD(temp_r7, u16 *, 6);
    M2C_FIELD(&lbl_8029B148, u16 *, 6) = temp_r6;
    M2C_STRUCT_COPY(&lbl_8029B148, temp_r7, 0x18);
    lbl_80385BF6 = temp_r6;
    M2C_FIELD(&lbl_8029B148, u16 *, 6) = 1U;
    lbl_80385BF8 = temp_r7 + 0x20;
    lbl_80385BF4 = 1;
    goto loop_9;
block_5:
    if ((s16) lbl_80385BF6 <= 0) {
        goto block_10;
    }
    temp_r3 = lbl_80385BF8 - 0x20;
    M2C_FIELD(lbl_80385BF8, s32 *, -0x20) = (s32) M2C_FIELD(&lbl_8029B148, s32 *, 0);
    M2C_FIELD(temp_r3, u8 *, 4) = (u8) M2C_FIELD(&lbl_8029B148, u8 *, 4);
    M2C_FIELD(temp_r3, u8 *, 5) = (u8) M2C_FIELD(&lbl_8029B148, u8 *, 5);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) M2C_FIELD(&lbl_8029B148, u16 *, 6);
    M2C_STRUCT_COPY(temp_r3, &lbl_8029B148, 0x18);
    temp_ret = fn_8017AF20((u32) temp_r3, 0U, 0U, M2C_FIELD(&lbl_8029B008, s32 *, 0) + 2);
    var_r3 = temp_ret;
    if ((s32) var_r3 != 1) {
        goto block_8;
    }
    lbl_80385BF6 = (s16) lbl_80385BF6 - 1;
    temp_r5 = M2C_FIELD(lbl_80385BF8, s32 *, 0);
    var_r28_2 -= temp_r5;
    lbl_80385BF8 += temp_r5;
    goto loop_9;
block_8:
    fn_8001747C((*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r3 = -1U;
    lbl_80385BE8 = 4;
    goto block_10;
loop_9:
    if (var_r28_2 > 0) {
        goto block_5;
    }
block_10:
    if ((s16) lbl_80385BF6 > 0) {
        goto block_12;
    }
    var_r3 = 0;
    lbl_80385BF4 = 0;
block_12:
    var_r28 = var_r3;
    goto block_23;
block_13:
    var_r3_2 = 1;
    lbl_80385BF4 = 1;
    var_r28_3 = 0x10000;
    goto loop_18;
block_14:
    if ((s16) lbl_80385BF6 <= 0) {
        goto block_19;
    }
    temp_r3_2 = lbl_80385BF8 - 0x20;
    M2C_FIELD(lbl_80385BF8, s32 *, -0x20) = (s32) M2C_FIELD(&lbl_8029B148, s32 *, 0);
    M2C_FIELD(temp_r3_2, u8 *, 4) = (u8) M2C_FIELD(&lbl_8029B148, u8 *, 4);
    M2C_FIELD(temp_r3_2, u8 *, 5) = (u8) M2C_FIELD(&lbl_8029B148, u8 *, 5);
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) M2C_FIELD(&lbl_8029B148, u16 *, 6);
    M2C_STRUCT_COPY(temp_r3_2, &lbl_8029B148, 0x18);
    temp_ret_2 = fn_8017AF20((u32) temp_r3_2, 0U, 0U, M2C_FIELD(&lbl_8029B008, s32 *, 0) + 2);
    var_r3_2 = temp_ret_2;
    if ((s32) var_r3_2 != 1) {
        goto block_17;
    }
    lbl_80385BF6 = (s16) lbl_80385BF6 - 1;
    temp_r5_2 = M2C_FIELD(lbl_80385BF8, s32 *, 0);
    var_r28_3 -= temp_r5_2;
    lbl_80385BF8 += temp_r5_2;
    goto loop_18;
block_17:
    fn_8001747C((*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r3_2 = -1U;
    lbl_80385BE8 = 4;
    goto block_19;
loop_18:
    if (var_r28_3 > 0) {
        goto block_14;
    }
block_19:
    if ((s16) lbl_80385BF6 > 0) {
        goto block_21;
    }
    var_r3_2 = 0;
    lbl_80385BF4 = 0;
block_21:
    var_r28 = var_r3_2;
    goto block_23;
block_22:
    var_r28 = -1U;
    lbl_80385BE8 = 0x10;
block_23:
    if ((s32) var_r28 >= 0) {
        goto block_32;
    }
    fn_8001A658(M2C_FIELD(&lbl_8029B008, s32 *, 0x10), ((s32)0));
    if ((s32) lbl_80385BEC <= 0) {
        goto block_32;
    }
    temp_r4 = lbl_80385BEC - 1;
    var_r8 = 0;
    var_r10 = &lbl_8029B008;
    var_r3_3 = temp_r4;
    if (temp_r4 <= 0) {
        goto block_31;
    }
    temp_r0 = (u32) temp_r4 >> 2U;
    var_ctr = temp_r0;
    if (temp_r0 == 0) {
        goto block_29;
    }
loop_27:
    temp_r9 = (u8 *)&lbl_8029B008 + ((var_r8 + 1) * 0x14);
    M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9, s32 *, 0);
    M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9, s32 *, 4);
    M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9, s32 *, 8);
    M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9, s32 *, 0xC);
    temp_r9_2 = (u8 *)&lbl_8029B008 + ((var_r8 + 2) * 0x14);
    temp_r5_3 = (var_r8 + 3) * 0x14;
    temp_r6_2 = var_r8 + 4;
    M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9, s32 *, 0x10);
    var_r8 += 4;
    M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0);
    M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9_2, s32 *, 4);
    M2C_FIELD(var_r10, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 8);
    M2C_FIELD(var_r10, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0xC);
    temp_r9_3 = (u8 *)&lbl_8029B008 + temp_r5_3;
    M2C_FIELD(var_r10, s32 *, 0x24) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x10);
    M2C_FIELD(var_r10, s32 *, 0x28) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0);
    M2C_FIELD(var_r10, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r9_3, s32 *, 4);
    M2C_FIELD(var_r10, s32 *, 0x30) = (s32) M2C_FIELD(temp_r9_3, s32 *, 8);
    M2C_FIELD(var_r10, s32 *, 0x34) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0xC);
    temp_r9_4 = (u8 *)&lbl_8029B008 + (temp_r6_2 * 0x14);
    M2C_FIELD(var_r10, s32 *, 0x38) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x10);
    M2C_FIELD(var_r10, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0);
    M2C_FIELD(var_r10, s32 *, 0x40) = (s32) M2C_FIELD(temp_r9_4, s32 *, 4);
    M2C_FIELD(var_r10, s32 *, 0x44) = (s32) M2C_FIELD(temp_r9_4, s32 *, 8);
    M2C_FIELD(var_r10, s32 *, 0x48) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0xC);
    M2C_FIELD(var_r10, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0x10);
    var_r10 += 0x50;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_27;
    }
    var_r3_3 &= 3;
    if (var_r3_3 == 0) {
        goto block_31;
    }
block_29:
    var_ctr_2 = var_r3_3;
loop_30:
    temp_r6_3 = var_r8 + 1;
    var_r8 += 1;
    temp_r9_5 = (u8 *)&lbl_8029B008 + (temp_r6_3 * 0x14);
    M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0);
    M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9_5, s32 *, 4);
    M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9_5, s32 *, 8);
    M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0xC);
    M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0x10);
    var_r10 += 0x14;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_30;
    }
block_31:
    lbl_80385BEC = temp_r4;
block_32:
    return (s32) var_r28;
}
