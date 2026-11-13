#include "types.h"

extern M2C_UNK fn_80014854();     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022F2F8;
extern void *lbl_80385DD0;
extern f32 lbl_80385DD4;
extern u8 lbl_80385E3C[];
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern f32 lbl_80387E08;
extern f32 lbl_80387E14;
extern const f32 lbl_80387E18;
extern const f32 lbl_80387E40;

void fn_8006E2A8(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    M2C_UNK sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 var_f30;
    f32 var_f3;
    s16 temp_r0;
    s16 var_r28;
    s32 temp_r5;
    s32 var_r19;
    s32 var_r20;
    s32 var_r25;
    s32 var_r29;
    s32 var_r30;
    u32 temp_r0_2;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r27;
    u8 temp_r3_2;
    void *temp_r23;
    void *temp_r24;
    u8 *var_r26;

    if ((void *) lbl_80385DD0 == NULL) {
        goto block_39;
    }
    temp_r24 = (void *) (M2C_FIELD(lbl_80385DD0, s32 *, 8) + (arg0 * 0x30));
    var_r26 = M2C_FIELD(temp_r24, void **, 0x14);
    var_r27 = M2C_FIELD(temp_r24, u32 *, 0x18);
    if (var_r26 == NULL) {
        goto block_39;
    }
    temp_r5 = arg1 * 0xD4;
    temp_r23 = (u8 *)&lbl_8022F2F8 + temp_r5;
    var_r30 = 0;
    var_r20 = 0;
    var_r19 = 0;
    fn_80014854(&sp14, &lbl_8022F2F8, temp_r5);
    goto loop_38;
block_3:
    temp_r3 = M2C_FIELD(temp_r24, u32 *, 0x20);
    if (temp_r3 == 0U) {
        goto block_5;
    }
    var_r28 = M2C_FIELD(temp_r3 + var_r19, M2C_UNK *, 0);
    goto block_6;
block_5:
    *((s32 *) &var_r28) = temp_r0;
block_6:
    temp_r0_2 = M2C_FIELD(temp_r24, u32 *, 0x1C);
    if (temp_r0_2 == 0U) {
        goto block_11;
    }
    if (fn_80068ABC(temp_r0_2 + var_r20, 0, ((s32)0), ((s32)0)) != 0) {
        goto block_11;
    }
    var_r26 += var_r28 * 0xC;
    if (var_r27 == 0U) {
        goto block_10;
    }
    var_r27 += var_r28 * 6;
block_10:
    var_r30 += var_r28;
    var_r20 += 0x10;
    var_r19 += 2;
    goto loop_38;
block_11:
    temp_f31 = lbl_80387DEC;
    var_r29 = 0;
    goto loop_36;
block_12:
    if (var_r27 == 0U) {
        goto block_14;
    }
    fn_800139B8((s32) &sp14, (s32) var_r27, 2, (s32) var_r26);
    goto block_15;
block_14:
    sp38 = M2C_FIELD(var_r26, f32 *, 0);
    sp3C = M2C_FIELD(var_r26, f32 *, 4);
    sp40 = M2C_FIELD(var_r26, f32 *, 8);
block_15:
    sp8 = temp_f31;
    spC = M2C_FIELD(temp_r23, f32 *, 0xCC);
    sp10 = temp_f31;
    fn_80013454(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    /* add `extern f32 fn_80068C7C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_80068C7C((u32) &sp8, 0U, M2C_FIELD(temp_r23, f32 *, 0xD0), lbl_80385DD4 * M2C_FIELD(temp_r24, f32 *, 0x24));
    temp_f1 = (*( f32 *)(void *)&(temp_ret));
    ((s32)0);
    if (temp_f1 != temp_f31) {
        goto block_33;
    }
    if (!(M2C_FIELD(temp_r24, f32 *, 0x24) > temp_f31)) {
        goto block_26;
    }
    if (!(temp_f1 < temp_f31)) {
        goto block_19;
    }
    var_f3 = temp_f31;
    goto block_23;
block_19:
    var_f3 = lbl_80387DE8;
    ((s32)0);
    if (temp_f1 != var_f3) {
        goto block_21;
    }
    var_f3 = temp_f31;
    goto block_23;
block_21:
    ((s32)0);
    if (temp_f1 != lbl_80387E14) {
        goto block_23;
    }
    var_f3 = lbl_80387E18 * (var_f3 - temp_f1);
block_23:
    var_f30 = var_f3;
    temp_f1_2 = lbl_80387E08 * temp_f1;
    if ((lbl_80387DEC > temp_f1_2) != 0) {
        goto block_27;
    }
    ((s32)0);
    if (temp_f1_2 == lbl_80387DE8) {
        goto block_27;
    }
    goto block_27;
block_26:
    var_f30 = lbl_80387DE8;
block_27:
    var_r25 = 0;
    if ((u32) lbl_80385E3C == 0U) {
        goto block_31;
    }
    temp_r3_2 = M2C_FIELD(lbl_80385E3C + var_r30, M2C_UNK *, 0);
    var_r25 = 1;
    if (temp_r3_2 <= 0x80U) {
        goto block_30;
    }
    fn_8008ABF4((s32) &sp38, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0));
    goto block_31;
block_30:
    var_f30 *= (f32) temp_r3_2 * lbl_80387E40;
block_31:
    fn_800958A8((arg1 + var_r30) - ((var_r30 / (s32) arg2) * arg2), (u32) &sp14, ((s32)0), ((s32)0), ((s32)0), var_f30, var_f30, ((s32)0), ((s32)0), ((s32)0));
    if (var_r25 == 0) {
        goto block_33;
    }
    fn_8008ABB4();
block_33:
    var_r26 += 0xC;
    if (var_r27 == 0U) {
        goto block_35;
    }
    var_r27 += 6;
block_35:
    var_r30 += 1;
    var_r29 += 1;
loop_36:
    if (var_r29 < var_r28) {
        goto block_12;
    }
    var_r20 += 0x10;
    var_r19 += 2;
loop_38:
    temp_r0 = M2C_FIELD(temp_r24, s16 *, 0x12);
    if (var_r30 < temp_r0) {
        goto block_3;
    }
block_39:
    return;
}
