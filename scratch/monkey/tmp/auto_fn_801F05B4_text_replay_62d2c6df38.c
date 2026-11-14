#include "types.h"


u32 fn_801F05B4(u32 arg0) {
    s32 sp48;
    s32 sp44;
    s32 sp40;
    u32 sp3C;
    s32 sp38;
    s32 sp34;
    u8 *sp30;
    s32 sp2C;
    u16 *sp28;
    u16 *sp10;
    s32 spC;
    M2C_UNK sp8;
    s32 var_r0;
    s32 var_r0_3;
    s32 var_r29;
    u32 temp_r28;
    u8 *var_r26_2;
    u8 var_r0_2;
    u8 var_r26;
    u8 var_r3;
    void *temp_r4;
    void *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;

    u8 *sp24;
    u8 *sp20;
    u8 *sp1C;
    u8 *sp18;
    u8 *sp14;
    fn_801F14E8(M2C_FIELD(arg0, u32 *, 0x290));
    if (sp10 != NULL) {
        goto block_2;
    }
    fn_801EF760();
block_2:
    if (!(((u16) *sp10 >> 4U) & 1)) {
        goto block_4;
    }
    var_r0 = M2C_FIELD(arg0, s32 *, 0x27C);
    goto block_5;
block_4:
    var_r0 = M2C_FIELD(arg0, s32 *, 0x284);
block_5:
    M2C_FIELD(arg0, s32 *, 0x288) = var_r0;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x294) != 0) {
        goto block_21;
    }
    sp28 = sp10;
    sp2C = (int) (sp14);
    sp30 = sp18;
    sp34 = (int) (sp1C);
    sp38 = (int) (sp20);
    sp3C = (unsigned int) (sp24);
    sp40 = M2C_FIELD(arg0, s32 *, 0x284);
    sp44 = M2C_FIELD(arg0, s32 *, 0x288);
    sp48 = M2C_FIELD(arg0, s32 *, 0x27C);
    if (sp18 != NULL) {
        goto block_8;
    }
    var_r0_2 = 0;
    goto block_9;
block_8:
    var_r0_2 = *sp18 & 0x7F;
block_9:
    var_r3 = var_r0_2;
loop_10:
    if ((s32) var_r3 == 0xD) {
        goto block_20;
    }
    if ((s32) var_r3 >= 0xD) {
        goto block_16;
    }
    if ((s32) var_r3 == 1) {
        goto block_18;
    }
    if ((s32) var_r3 >= 1) {
        goto block_19;
    }
    if ((s32) var_r3 >= 0) {
        goto block_19;
    }
    goto block_18;
block_16:
    if ((s32) var_r3 >= 0x11) {
        goto block_18;
    }
    if ((s32) var_r3 >= 0xF) {
        goto block_19;
    }
block_18:
    fn_801EF760();
    goto block_20;
block_19:
    var_r3 = fn_801F1328((u32) &sp28);
    goto loop_10;
block_20:
    temp_r4 = (void *) (sp44 + M2C_FIELD(sp30, s16 *, 2));
    M2C_FIELD(arg0, u32 *, 0x294) = (u32) M2C_FIELD(temp_r4, u32 *, 4);
    M2C_FIELD(arg0, s32 **, 0x298) = (s32 *) M2C_FIELD(temp_r4, s32 **, 0);
    M2C_FIELD(arg0, s32 *, 0x29C) = 0;
    M2C_FIELD(arg0, void **, 0x2A0) = temp_r4;
    goto block_22;
block_21:
    M2C_FIELD(arg0, void **, 0x2A0) = NULL;
block_22:
    sp28 = sp10;
    sp2C = (int) (sp14);
    sp30 = sp18;
    sp34 = (int) (sp1C);
    sp38 = (int) (sp20);
    sp3C = (unsigned int) (sp24);
    sp40 = M2C_FIELD(arg0, s32 *, 0x284);
    sp44 = M2C_FIELD(arg0, s32 *, 0x288);
    sp48 = M2C_FIELD(arg0, s32 *, 0x27C);
    if (sp18 != NULL) {
        goto block_24;
    }
    var_r26 = 0;
    goto block_25;
block_24:
    var_r26 = *sp18 & 0x7F;
block_25:
loop_26:
    if (var_r26 > 0x10U) {
        goto block_40;
    }
    switch (var_r26) {  /* jump table: jumptable_802984C8 */
case 16:
    if (fn_801EF50C(M2C_FIELD(arg0, u32 *, 0x294), M2C_FIELD(sp30, u32 *, 4), (u32) &spC, ((s32)0)) != 0) {
        goto block_42;
    }
    goto block_41;
case 12:
    if (fn_801EF50C(M2C_FIELD(arg0, u32 *, 0x294), M2C_FIELD(sp30, u32 *, 4), (u32) &spC, ((s32)0)) != 0) {
        goto block_42;
    }
    goto block_41;
case 15:
    var_r29 = 0;
    temp_r28 = M2C_FIELD(arg0, u32 *, 0x294);
    var_r26_2 = sp30;
    goto loop_36;
block_33:
    if (fn_801EF50C(temp_r28, M2C_FIELD(var_r26_2, u32 *, 0xC), (u32) &sp8, ((s32)0)) == 0) {
        goto block_35;
    }
    var_r0_3 = 1;
    goto block_38;
block_35:
    var_r26_2 += 4;
    var_r29 += 1;
loop_36:
    if (var_r29 < (s32) (u16) M2C_FIELD(sp30, s16 *, 2)) {
        goto block_33;
    }
    var_r0_3 = 0;
block_38:
    if (var_r0_3 != 0) {
        goto block_41;
    }
    fn_801F0BD4(arg0, (u32) &sp10, (u32) sp30);
    temp_r4_2 = (void *) (M2C_FIELD(arg0, s32 *, 0x288) + M2C_FIELD(sp30, s32 *, 8));
    M2C_FIELD(temp_r4_2, s32 **, 0) = (s32 *) M2C_FIELD(arg0, s32 **, 0x298);
    M2C_FIELD(temp_r4_2, u32 *, 4) = (u32) M2C_FIELD(arg0, u32 *, 0x294);
    M2C_FIELD(temp_r4_2, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x29C);
    M2C_FIELD(temp_r4_2, u8 **, 0x14) = sp30;
    fn_801F0328(arg0, sp24, sp14 + M2C_FIELD(sp30, u32 *, 4));
    goto block_41;
case 1:
case 14:
block_40:
    fn_801EF760();
    goto block_42;
case 0:
case 2:
case 3:
case 4:
case 5:
case 6:
case 7:
case 8:
case 9:
case 10:
case 11:
case 13:
block_41:
    var_r26 = fn_801F1328((u32) &sp28);
    goto loop_26;
block_42:
    if (var_r26 != 0x10) {
        goto block_47;
    }
    fn_801F0BD4(arg0, (u32) &sp10, (u32) sp30);
    temp_r4_3 = (unsigned char *) (M2C_FIELD(arg0, s32 *, 0x288) + M2C_FIELD(sp30, s32 *, 0xC));
    M2C_FIELD(temp_r4_3, s32 **, 0) = (s32 *) M2C_FIELD(arg0, s32 **, 0x298);
    M2C_FIELD(temp_r4_3, u32 *, 4) = (u32) M2C_FIELD(arg0, u32 *, 0x294);
    M2C_FIELD(temp_r4_3, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x29C);
    if ((s32) *M2C_FIELD(arg0, u8 ***, 0x294) != 0x2A) {
        goto block_45;
    }
    M2C_FIELD(temp_r4_3, void **, 0xC) = (void *) (temp_r4_3 + 0x10);
    M2C_FIELD(temp_r4_3, s32 *, 0x10) = (s32) (*M2C_FIELD(arg0, s32 **, 0x298) + spC);
    goto block_46;
block_45:
    M2C_FIELD(temp_r4_3, void **, 0xC) = (void *) (M2C_FIELD(arg0, s32 **, 0x298) + spC);
block_46:
    return fn_801F0328(arg0, sp24, sp14 + M2C_FIELD(sp30, s32 *, 8));
block_47:
    fn_801F0BD4(arg0, (u32) &sp10, (u32) sp30);
    temp_r4_4 = (unsigned char *) (M2C_FIELD(arg0, s32 *, 0x288) + M2C_FIELD(sp30, s16 *, 0xA));
    M2C_FIELD(temp_r4_4, s32 **, 0) = (s32 *) M2C_FIELD(arg0, s32 **, 0x298);
    M2C_FIELD(temp_r4_4, u32 *, 4) = (u32) M2C_FIELD(arg0, u32 *, 0x294);
    M2C_FIELD(temp_r4_4, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x29C);
    if ((s32) *M2C_FIELD(arg0, u8 ***, 0x294) != 0x2A) {
        goto block_49;
    }
    M2C_FIELD(temp_r4_4, void **, 0xC) = (void *) (temp_r4_4 + 0x10);
    M2C_FIELD(temp_r4_4, s32 *, 0x10) = (s32) (*M2C_FIELD(arg0, s32 **, 0x298) + spC);
    goto block_50;
block_49:
    M2C_FIELD(temp_r4_4, void **, 0xC) = (void *) (M2C_FIELD(arg0, s32 **, 0x298) + spC);
block_50:
    return fn_801F0328(arg0, sp24, sp14 + (u16) M2C_FIELD(sp30, s32 *, 8));
    }
}
