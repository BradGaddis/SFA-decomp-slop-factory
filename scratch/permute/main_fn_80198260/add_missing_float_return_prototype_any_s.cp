#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8019870C(void *);
extern "C" M2C_UNK fn_80198B1C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8019BBFC(void *);
extern "C" M2C_UNK fn_8019C1D4(void *);
extern "C" M2C_UNK fn_8019C1DC(void *);
extern "C" M2C_UNK fn_8019C1E4(M2C_UNK);
extern "C" M2C_UNK fn_8019C30C(void *);
extern "C" M2C_UNK fn_8019C404(void *);
extern "C" M2C_UNK fn_8019C480(void *);
extern "C" M2C_UNK fn_8019DBB0();
extern "C" M2C_UNK fn_8019DBD0();
extern "C" M2C_UNK fn_801AA83C(M2C_UNK, M2C_UNK, void *, void *);

extern "C" M2C_UNK memset(M2C_UNK, M2C_UNK, M2C_UNK);                  /* extern */

extern "C" void fn_80198260(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp20;
    M2C_UNK sp18;
    M2C_UNK sp10;
    s32 sp8;
    u8 *sp1C;
    u8 *spC;
    u8 *sp24;
    M2C_UNK (*temp_r12)(s32, s32, s32, s32);
    s16 temp_r3_8;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r27_3;
    s32 temp_r27_4;
    s32 temp_r28_2;
    s32 temp_r29;
    s32 temp_r3_5;
    s32 temp_r3_9;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r24;
    s32 var_r25_2;
    s32 var_r26_3;
    s32 var_r27;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r4;
    u32 var_r23;
    u32 var_r23_2;
    u32 var_r24_2;
    u32 var_r25;
    u32 var_r26;
    u32 var_r26_2;
    u8 temp_r0;
    void **temp_r26;
    void **temp_r3;
    void **temp_r3_10;
    void **temp_r3_11;
    void **temp_r3_12;
    void **temp_r3_13;
    void **temp_r3_2;
    void **temp_r3_3;
    void **temp_r3_4;
    void **temp_r3_6;
    void **temp_r3_7;
    void *temp_r26_2;
    void *temp_r28;
    void *temp_r30;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;
    void *temp_r6_5;
    void *temp_r6_6;
    void *temp_r6_7;
    void *temp_r6_8;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r7_3;
    void *temp_r7_4;

    if ((s32) M2C_FIELD(arg0, s32 *, 0xA0) <= 0) {
        goto block_12;
    }
    fn_8019DBD0();
    var_r26 = arg0;
    var_r29 = 0;
    var_r28 = M2C_FIELD(arg0, s32 *, 0xA0) * 2;
    goto loop_5;
block_2:
    temp_r3 = M2C_FIELD(var_r26, void ***, 0xC);
    temp_r7 = *temp_r3;
    M2C_FIELD(temp_r7, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s32 *, void *), 0x18)(temp_r3, 0, 0x7FFFFFFF, &sp20, temp_r7);
    var_r0 = (int) (sp24);
    if (var_r28 >= var_r0) {
        goto block_4;
    }
    *((s32 *) &var_r0) = var_r28;
block_4:
    temp_r3_2 = M2C_FIELD(var_r26, void ***, 0xC);
    var_r28 = var_r0;
    temp_r6 = *temp_r3_2;
    M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x1C)(temp_r3_2, 0, &sp20, temp_r6);
    var_r26 += 4;
    var_r29 += 1;
loop_5:
    if (var_r29 < (s8) M2C_FIELD(arg0, u8 *, 2)) {
        goto block_2;
    }
    temp_r27 = (s32) (((u32) var_r28 >> 0x1FU) + var_r28) >> 1;
    temp_r23 = temp_r27 * 2;
    if ((temp_r23 <= 0) != 0) {
        goto block_11;
    }
    var_r26_2 = arg0;
    var_r24 = 0;
    goto loop_9;
block_8:
    temp_r3_3 = M2C_FIELD(var_r26_2, void ***, 0xC);
    temp_r7_2 = *temp_r3_3;
    M2C_FIELD(temp_r7_2, M2C_UNK (**)(void **, M2C_UNK, s32, s32 *, void *), 0x18)(temp_r3_3, 0, temp_r23, &sp20, temp_r7_2);
    memset(sp20, 0, temp_r23);
    temp_r3_4 = M2C_FIELD(var_r26_2, void ***, 0xC);
    temp_r6_2 = *temp_r3_4;
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r3_4, 1, &sp20, temp_r6_2);
    var_r26_2 += 4;
    var_r24 += 1;
loop_9:
    if (var_r24 < (s8) M2C_FIELD(arg0, u8 *, 2)) {
        goto block_8;
    }
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) (M2C_FIELD(arg0, s32 *, 0xA0) - temp_r27);
block_11:
    fn_8019DBB0();
block_12:
    temp_r0 = M2C_FIELD(arg0, u8 *, 1);
    if ((s8) temp_r0 != 2) {
        goto block_31;
    }
    temp_r30 = M2C_FIELD(arg0, void **, 4);
    if (fn_8019C30C( (void *)(M2C_UNK)(temp_r30) ) != 0) {
        goto block_15;
    }
    fn_8019870C((void *) arg0);
block_15:
    fn_8019BBFC( (void *)(M2C_UNK)(temp_r30) );
    if (fn_8019C30C( (void *)(M2C_UNK)(temp_r30) ) != 3) {
        goto block_24;
    }
    temp_r28 = M2C_FIELD(arg0, void **, 4);
    temp_r26 = M2C_FIELD(arg0, void ***, 8);
    temp_r27_2 = fn_8019C404( (void *)(M2C_UNK)(temp_r28) );
    /* add `extern f32 fn_8019C1DC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r29 = fn_8019C1DC( (void *)(M2C_UNK)(temp_r28) );
    temp_r3_5 = fn_8019C1D4( (void *)(M2C_UNK)(temp_r28) );
    var_r27 = temp_r27_2 - M2C_FIELD(arg0, s32 *, 0x34);
    if ((temp_r3_5 >= var_r27) != 0) {
        goto block_18;
    }
    var_r27 = temp_r3_5;
block_18:
    fn_801AA83C(arg0 + 0x14, temp_r29, &sp8, &sp10);
    temp_r6_3 = *temp_r26;
    M2C_FIELD(temp_r6_3, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r26, 0, &sp8, temp_r6_3);
    temp_r6_4 = *temp_r26;
    M2C_FIELD(temp_r6_4, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r26, 1, &sp10, temp_r6_4);
    var_r25 = arg0;
    *((s32 *) &var_r24_2) = arg0;
    var_r26_3 = 0;
    goto loop_22;
block_19:
    fn_801AA83C(var_r25 + 0x1C, var_r27 * 2, &sp8, &sp10);
    temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, s32, s32, s32), 0x50);
    if (!temp_r12) {
        goto block_21;
    }
    temp_r12(M2C_FIELD(arg0, s32 *, 0x54), var_r26_3, sp8, (int) spC);
block_21:
    temp_r3_6 = M2C_FIELD(var_r24_2, void ***, 0xC);
    temp_r6_5 = *temp_r3_6;
    M2C_FIELD(temp_r6_5, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r3_6, 1, &sp8, temp_r6_5);
    temp_r3_7 = M2C_FIELD(var_r24_2, void ***, 0xC);
    temp_r6_6 = *temp_r3_7;
    M2C_FIELD(temp_r6_6, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r3_7, 0, &sp10, temp_r6_6);
    var_r25 += 8;
    var_r24_2 += 4;
    var_r26_3 += 1;
loop_22:
    if (var_r26_3 < fn_8019C480(M2C_FIELD(arg0, void **, 4))) {
        goto block_19;
    }
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (M2C_FIELD(arg0, s32 *, 0x2C) + var_r27);
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) + temp_r29);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + var_r27);
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) + var_r27);
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) + temp_r29);
    fn_8019C1E4((s32) temp_r28);
block_24:
    temp_r3_8 = M2C_FIELD(temp_r30, s16 *, 0x98);
    if (temp_r3_8 == 0xA) {
        goto block_28;
    }
    if (temp_r3_8 == 0x14) {
        goto block_28;
    }
    if ((u16) (temp_r3_8 - 0xB) <= 1U) {
        goto block_28;
    }
    if (temp_r3_8 != 0xF) {
        goto block_33;
    }
block_28:
    temp_r26_2 = M2C_FIELD(arg0, void **, 4);
    temp_r28_2 = fn_8019C404( (void *)(M2C_UNK)(temp_r26_2) );
    temp_r27_3 = fn_8019C1DC( (void *)(M2C_UNK)(temp_r26_2) );
    temp_r3_9 = fn_8019C1D4( (void *)(M2C_UNK)(temp_r26_2) );
    var_r4 = temp_r28_2 - M2C_FIELD(arg0, s32 *, 0x34);
    if ((temp_r3_9 >= var_r4) != 0) {
        goto block_30;
    }
    var_r4 = temp_r3_9;
block_30:
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (M2C_FIELD(arg0, s32 *, 0x2C) + var_r4);
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) + temp_r27_3);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + var_r4);
    goto block_33;
block_31:
    if ((s8) temp_r0 != 1) {
        goto block_33;
    }
    fn_80198B1C(arg0, ((s32)0), ((s32)0));
block_33:
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA4) <= 0) {
        goto block_45;
    }
    fn_8019DBD0();
    var_r23 = arg0;
    var_r29_2 = 0;
    var_r28_2 = M2C_FIELD(arg0, s32 *, 0xA4) * 2;
    goto loop_38;
block_35:
    temp_r3_10 = M2C_FIELD(var_r23, void ***, 0xC);
    temp_r7_3 = *temp_r3_10;
    M2C_FIELD(temp_r7_3, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, M2C_UNK *, void *), 0x18)(temp_r3_10, 1, 0x7FFFFFFF, &sp18, temp_r7_3);
    var_r0_2 = (int) (sp1C);
    if ((var_r28_2 >= var_r0_2) != 0) {
        goto block_37;
    }
    *((s32 *) &var_r0_2) = var_r28_2;
block_37:
    temp_r3_11 = M2C_FIELD(var_r23, void ***, 0xC);
    var_r28_2 = var_r0_2;
    temp_r6_7 = *temp_r3_11;
    M2C_FIELD(temp_r6_7, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r3_11, 1, &sp18, temp_r6_7);
    var_r23 += 4;
    var_r29_2 += 1;
loop_38:
    if (var_r29_2 < (s8) M2C_FIELD(arg0, u8 *, 2)) {
        goto block_35;
    }
    temp_r27_4 = (s32) (((u32) var_r28_2 >> 0x1FU) + var_r28_2) >> 1;
    temp_r24 = temp_r27_4 * 2;
    if (0 >= temp_r24) {
        goto block_44;
    }
    var_r23_2 = arg0;
    var_r25_2 = 0;
    goto loop_42;
block_41:
    temp_r3_12 = M2C_FIELD(var_r23_2, void ***, 0xC);
    temp_r7_4 = *temp_r3_12;
    M2C_FIELD(temp_r7_4, M2C_UNK (**)(void **, M2C_UNK, s32, M2C_UNK *, void *), 0x18)(temp_r3_12, 1, temp_r24, &sp18, temp_r7_4);
    temp_r3_13 = M2C_FIELD(var_r23_2, void ***, 0xC);
    temp_r6_8 = *temp_r3_13;
    M2C_FIELD(temp_r6_8, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x20)(temp_r3_13, 0, &sp18, temp_r6_8);
    var_r23_2 += 4;
    var_r25_2 += 1;
loop_42:
    if (var_r25_2 < (s8) M2C_FIELD(arg0, u8 *, 2)) {
        goto block_41;
    }
    M2C_FIELD(arg0, s32 *, 0xA4) = (s32) (M2C_FIELD(arg0, s32 *, 0xA4) - temp_r27_4);
block_44:
    fn_8019DBB0();
block_45:
    return;
}
