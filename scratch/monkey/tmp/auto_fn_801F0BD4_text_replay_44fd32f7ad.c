#include "types.h"


u32 fn_801F0BD4(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK (*temp_r12)(M2C_UNK);
    M2C_UNK (*temp_r24)(void *, M2C_UNK);
    M2C_UNK (*var_r25_2)(void *, M2C_UNK);
    s16 var_r0_3;
    s32 var_r0;
    s32 var_r26;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r5;
    s8 var_r0_2;
    s8 var_r0_4;
    u16 temp_r26;
    u16 var_r25;
    u32 temp_r0;
    u8 temp_r30;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 *temp_r31;
    void *temp_r3;
    u8 *var_r24;
    u8 *var_r26_2;
    void *var_r3_5;

loop_1:
    temp_r31 = M2C_FIELD(arg1, void **, 8);
    if (temp_r31 != NULL) {
        goto block_8;
    }
    fn_801F14E8(fn_801F10E0(arg0));
    if ((u16 *) M2C_FIELD(arg1, u16 **, 0) != NULL) {
        goto block_4;
    }
    fn_801EF760();
block_4:
    if (!(((u16) *M2C_FIELD(arg1, u16 **, 0) >> 4U) & 1)) {
        goto block_6;
    }
    var_r0 = M2C_FIELD(arg0, s32 *, 0x27C);
    goto block_7;
block_6:
    var_r0 = M2C_FIELD(arg0, s32 *, 0x284);
block_7:
    M2C_FIELD(arg0, s32 *, 0x288) = var_r0;
    goto loop_1;
block_8:
    temp_r30 = M2C_FIELD(temp_r31, u8 *, 0);
    temp_r0 = temp_r30 & 0x7F;
    if (temp_r0 > 0x10U) {
        goto block_74;
    }
    switch (temp_r0);                               /* jump table: jumptable_8029850C */
case 1:
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, u16 **, 0) + M2C_FIELD(temp_r31, u16 *, 2));
    goto block_75;
case 2:
    M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4)(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2), -1);
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 8);
    goto block_75;
case 3:
    if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) == 0) {
        goto block_14;
    }
    var_r0_2 = (s8) *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
    goto block_15;
block_14:
    var_r0_2 = (s8) *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
block_15:
    if (var_r0_2 == 0) {
        goto block_17;
    }
    M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4), -1);
block_17:
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
    goto block_75;
case 4:
    if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) == 0) {
        goto block_20;
    }
    var_r3 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
    goto block_21;
block_20:
    var_r3 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
block_21:
    M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4)(var_r3, -1);
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 8);
    goto block_75;
case 5:
    var_r25 = (u16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4);
    temp_r26 = M2C_FIELD(temp_r31, u16 *, 6);
    var_r24 = M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2) + (temp_r26 * var_r25);
    goto loop_24;
block_23:
    var_r24 -= temp_r26;
    M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(var_r24, -1);
    var_r25 -= 1;
loop_24:
    if ((s32) var_r25 > 0) {
        goto block_23;
    }
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
    goto block_75;
case 6:
    if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) == 0) {
        goto block_28;
    }
    var_r3_2 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
    goto block_29;
block_28:
    var_r3_2 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
block_29:
    M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(var_r3_2 + M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4), 0);
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
    goto block_75;
case 7:
    if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) == 0) {
        goto block_32;
    }
    var_r3_3 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
    goto block_33;
block_32:
    var_r3_3 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
block_33:
    M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(var_r3_3 + M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4), -1);
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
    goto block_75;
case 8:
    temp_r4 = M2C_FIELD(temp_r31, u8 *, 1);
    if (!((temp_r4 >> 6U) & 1)) {
        goto block_36;
    }
    var_r5 = *(arg0 + (((s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4) * 4) + 0x200));
    goto block_37;
block_36:
    var_r5 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4));
block_37:
    if (((s32) temp_r4 >> 7) == 0) {
        goto block_39;
    }
    var_r0_3 = (s16) *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
    goto block_40;
block_39:
    var_r0_3 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
block_40:
    if (var_r0_3 == 0) {
        goto block_42;
    }
    M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 0xC)(var_r5 + M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8), 0);
block_42:
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0x10);
    goto block_75;
case 9:
    if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) == 0) {
        goto block_45;
    }
    var_r26 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
    goto block_46;
block_45:
    var_r26 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
block_46:
    var_r25_2 = M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8);
    temp_r24 = M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 0xC);
    var_r26_2 = var_r26 + M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4) + ((s32) temp_r24 * (s32) var_r25_2);
    goto loop_48;
block_47:
    var_r26_2 -= temp_r24;
    M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 0x10)(var_r26_2, -1);
    var_r25_2 -= 1;
loop_48:
    if (var_r25_2 > 0) {
        goto block_47;
    }
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0x14);
    goto block_75;
case 10:
    if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) == 0) {
        goto block_52;
    }
    var_r3_4 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
    goto block_53;
block_52:
    var_r3_4 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
block_53:
    M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4)(var_r3_4);
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 8);
    goto block_75;
case 11:
    temp_r4_2 = M2C_FIELD(temp_r31, u8 *, 1);
    if (!((temp_r4_2 >> 6U) & 1)) {
        goto block_56;
    }
    var_r3_5 = *(arg0 + (((s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4) * 4) + 0x200));
    goto block_57;
block_56:
    var_r3_5 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4));
block_57:
    if (((s32) temp_r4_2 >> 7) == 0) {
        goto block_59;
    }
    var_r0_4 = (s8) *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
    goto block_60;
block_59:
    var_r0_4 = (s8) *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
block_60:
    if (var_r0_4 == 0) {
        goto block_62;
    }
    M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(var_r3_5);
block_62:
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
    goto block_75;
case 12:
    if (arg2 == temp_r31) {
        goto block_77;
    }
    M2C_FIELD(arg1, void **, 8) = (void *) (temp_r31 + 0xC);
    goto block_75;
case 16:
    if (arg2 == temp_r31) {
        goto block_77;
    }
    M2C_FIELD(arg1, void **, 8) = (void *) (temp_r31 + 0x10);
    goto block_75;
case 13:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2);
    temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(M2C_UNK), 8);
    if (temp_r12 == NULL) {
        goto block_71;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x298) != (u32) M2C_FIELD(temp_r3, u32 *, 0)) {
        goto block_70;
    }
    M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK), 0x29C) = temp_r12;
    goto block_71;
block_70:
    temp_r12(-1);
block_71:
    M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 4);
    goto block_75;
case 15:
    if (arg2 == temp_r31) {
        goto block_77;
    }
    M2C_FIELD(arg1, void **, 8) = (void *) ((M2C_FIELD(temp_r31, u16 *, 2) * 4) + temp_r31 + 0xC);
    goto block_75;
case 0:
case 14:
block_74:
    fn_801EF760();
block_75:
    if (!(temp_r30 & 0x80)) {
        goto loop_1;
    }
    M2C_FIELD(arg1, void **, 8) = NULL;
    goto loop_1;
block_77:
    return (u32) &jumptable_8029850C;
}