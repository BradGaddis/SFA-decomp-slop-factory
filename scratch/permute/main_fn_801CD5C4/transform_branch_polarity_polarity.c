#include "types.h"


u32 fn_801CD5C4(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    u32 sp64;
    u32 sp60;
    u32 sp5C;
    s32 sp58;
    u32 sp54;
    s32 sp50;
    u32 sp4C;
    u32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    u32 sp34;
    u32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    u32 sp1C;
    u32 sp18;
    s32 sp14;
    M2C_UNK sp10;
    M2C_UNK spC;
    M2C_UNK sp8;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r6;
    s32 temp_r7_4;
    s32 temp_r7_5;
    s32 temp_r7_6;
    s32 temp_r7_7;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r27_3;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r5;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r3_3;

    temp_r6 = M2C_FIELD(arg2, s32 *, 8);
    temp_r7 = M2C_FIELD(arg2, u32 *, 4);
    *((s32 *) &sp5C) = temp_r7;
    temp_r7_2 = temp_r7 + temp_r6;
    *((s32 *) &sp60) = temp_r7_2;
    temp_r7_3 = temp_r7_2 + M2C_FIELD(arg2, s32 *, 0xC);
    *((s32 *) &sp64) = temp_r7_3;
    temp_r7_4 = temp_r7_3 + M2C_FIELD(arg2, s32 *, 0x10);
    *((s32 *) &sp68) = temp_r7_4;
    temp_r7_5 = temp_r7_4 + M2C_FIELD(arg2, s32 *, 0x14);
    sp6C = temp_r7_5;
    temp_r7_6 = temp_r7_5 + M2C_FIELD(arg2, s32 *, 0x18);
    sp70 = temp_r7_6;
    temp_r7_7 = temp_r7_6 + M2C_FIELD(arg2, s32 *, 0x1C);
    temp_r5 = M2C_FIELD(arg2, s32 *, 8) % M2C_FIELD(arg2, s32 *, 0x28);
    sp74 = temp_r7_7;
    sp78 = temp_r7_7 + M2C_FIELD(arg2, s32 *, 0x20);
    if (!(temp_r6 != 0)) {
        return var_r3_3;
    }
        goto block_2;
        }
        var_r27 = 0;
        var_r28 = 4;
        goto block_10;
        block_2:
        temp_r4 = temp_r6 - temp_r5;
        var_r27 = 1;
        sp44 = 0;
        var_r28 = 5;
        sp50 = temp_r4;
        sp4C = sp5C;
        if (temp_r4 > 0) {
        goto block_4;
        }
        var_r3 = fn_801CEB3C(0, -0xFFFBF4);
        goto block_7;
        block_4:
        sp54 = temp_r5;
        sp58 = 0;
        temp_r3 = fn_801AA304(sp5C, (u32) temp_r4, temp_r5);
        sp48 = temp_r3;
        if (temp_r3 != 0) {
        goto block_6;
        }
        var_r3 = fn_801CEB3C(0, -0xFFFBF6);
        goto block_7;
        block_6:
        var_r3 = 0;
        block_7:
        if ((s32) var_r3 == 0) {
        goto block_9;
        }
        goto block_11;
        block_9:
        fn_801CEA24();
        M2C_FIELD(arg1, s32 *, 4) = 1;
        M2C_FIELD(arg1, s32 *, 0x10) = sp44;
        M2C_FIELD(arg1, u32 *, 0x14) = sp48;
        M2C_FIELD(arg1, u32 *, 0x18) = sp4C;
        M2C_FIELD(arg1, s32 *, 0x1C) = sp50;
        M2C_FIELD(arg1, u32 *, 0x20) = sp54;
        M2C_FIELD(arg1, s32 *, 0x24) = sp58;
        M2C_FIELD(arg1, s32 *, 0x28) = 0;
        M2C_FIELD(arg1, s32 *, 0x2C) = 0;
        M2C_FIELD(arg1, s32 *, 0x30) = 0;
        M2C_FIELD(arg1, s32 *, 0x34) = 0;
        fn_801D8B74(arg1 + 0x38);
        fn_801CEA04();
        block_10:
        M2C_FIELD(arg1, s32 *, 0) = var_r28;
        var_r3 = 0;
        M2C_FIELD(arg1, s32 *, 4) = var_r27;
        M2C_FIELD(arg1, s32 *, 8) = 0;
        M2C_FIELD(arg1, s32 *, 0xC) = 0;
        M2C_FIELD(arg1, s32 *, 0x4C) = 9;
        M2C_FIELD(arg1, s32 *, 0x50) = 9;
        block_11:
        if ((s32) var_r3 == 0) {
        goto block_13;
        }
        block_13:
        temp_r3_2 = M2C_FIELD(arg2, s32 *, 0xC);
        if (temp_r3_2 != 0) {
        goto block_15;
        }
        var_r28_2 = 0;
        var_r27_2 = 4;
        goto block_23;
        block_15:
        temp_r4_2 = temp_r3_2 - 0x800;
        var_r28_2 = 1;
        sp2C = 0;
        var_r27_2 = 5;
        sp38 = temp_r4_2;
        sp34 = sp60;
        if (temp_r4_2 > 0) {
        goto block_17;
        }
        var_r3_2 = fn_801CEB3C(0, -0xFFFBF4);
        goto block_20;
        block_17:
        sp40 = 0;
        sp3C = 0x800;
        temp_r3_3 = fn_801AA304(sp60, (u32) temp_r4_2, 0x800U);
        sp30 = temp_r3_3;
        if (temp_r3_3 != 0) {
        goto block_19;
        }
        var_r3_2 = fn_801CEB3C(0, -0xFFFBF6);
        goto block_20;
        block_19:
        var_r3_2 = 0;
        block_20:
        if ((s32) var_r3_2 == 0) {
        goto block_22;
        }
        goto block_24;
        block_22:
        fn_801CEA24();
        M2C_FIELD(arg1, s32 *, 0x78) = 1;
        M2C_FIELD(arg1, s32 *, 0x84) = sp2C;
        M2C_FIELD(arg1, u32 *, 0x88) = sp30;
        M2C_FIELD(arg1, u32 *, 0x8C) = sp34;
        M2C_FIELD(arg1, s32 *, 0x90) = sp38;
        M2C_FIELD(arg1, s32 *, 0x94) = sp3C;
        M2C_FIELD(arg1, s32 *, 0x98) = sp40;
        M2C_FIELD(arg1, s32 *, 0x9C) = 0;
        M2C_FIELD(arg1, s32 *, 0xA0) = 0;
        M2C_FIELD(arg1, s32 *, 0xA4) = 0;
        M2C_FIELD(arg1, s32 *, 0xA8) = 0;
        fn_801D8B74(arg1 + 0xAC);
        fn_801CEA04();
        block_23:
        M2C_FIELD(arg1, s32 *, 0x74) = var_r27_2;
        var_r3_2 = 0;
        M2C_FIELD(arg1, s32 *, 0x78) = var_r28_2;
        M2C_FIELD(arg1, s32 *, 0x7C) = 0;
        M2C_FIELD(arg1, s32 *, 0x80) = 0;
        M2C_FIELD(arg1, s32 *, 0xC0) = 9;
        M2C_FIELD(arg1, s32 *, 0xC4) = 9;
        block_24:
        if ((s32) var_r3_2 == 0) {
        goto block_26;
        }
        goto block_41;
        block_26:
        temp_r4_3 = M2C_FIELD(arg2, s32 *, 0x10);
        if (temp_r4_3 != 0) {
        goto block_28;
        }
        var_r28_3 = 0;
        var_r27_3 = 4;
        goto block_36;
        block_28:
        sp14 = 0;
        var_r28_3 = 1;
        var_r27_3 = 5;
        *((s32 *) &sp1C) = sp64;
        sp20 = temp_r4_3;
        if (temp_r4_3 > 0) {
        goto block_30;
        }
        var_r3_3 = fn_801CEB3C(0, -0xFFFBF4);
        goto block_33;
        block_30:
        sp24 = 0;
        sp28 = 0;
        temp_r3_4 = fn_801AA304(sp64, (u32) temp_r4_3, 0U);
        sp18 = temp_r3_4;
        if (temp_r3_4 != 0) {
        goto block_32;
        }
        var_r3_3 = fn_801CEB3C(0, -0xFFFBF6);
        goto block_33;
        block_32:
        var_r3_3 = 0;
        block_33:
        if ((s32) var_r3_3 == 0) {
        goto block_35;
        }
        goto block_37;
        block_35:
        fn_801CEA24();
        M2C_FIELD(arg1, s32 *, 0xEC) = 1;
        M2C_FIELD(arg1, s32 *, 0xF8) = sp14;
        M2C_FIELD(arg1, u32 *, 0xFC) = sp18;
        M2C_FIELD(arg1, u32 *, 0x100) = sp1C;
        M2C_FIELD(arg1, s32 *, 0x104) = sp20;
        M2C_FIELD(arg1, s32 *, 0x108) = sp24;
        M2C_FIELD(arg1, s32 *, 0x10C) = sp28;
        M2C_FIELD(arg1, s32 *, 0x110) = 0;
        M2C_FIELD(arg1, s32 *, 0x114) = 0;
        M2C_FIELD(arg1, s32 *, 0x118) = 0;
        M2C_FIELD(arg1, s32 *, 0x11C) = 0;
        fn_801D8B74(arg1 + 0x120);
        fn_801CEA04();
        block_36:
        M2C_FIELD(arg1, s32 *, 0xE8) = var_r27_3;
        var_r3_3 = 0;
        M2C_FIELD(arg1, s32 *, 0xEC) = var_r28_3;
        M2C_FIELD(arg1, s32 *, 0xF0) = 0;
        M2C_FIELD(arg1, s32 *, 0xF4) = 0;
        M2C_FIELD(arg1, s32 *, 0x134) = 9;
        M2C_FIELD(arg1, s32 *, 0x138) = 9;
        block_37:
        if ((s32) var_r3_3 == 0) {
        goto block_39;
block_39:
    M2C_FIELD(arg1, s32 *, 0x15C) = 1;
    M2C_FIELD(arg1, s32 *, 0x160) = (s32) (M2C_FIELD(arg2, s32 *, 0x14) != 0);
    M2C_FIELD(arg1, s32 *, 0x164) = 0;
    M2C_FIELD(arg1, s32 *, 0x168) = 0;
    M2C_FIELD(arg1, s32 *, 0x1A8) = 9;
    M2C_FIELD(arg1, s32 *, 0x1AC) = 9;
    M2C_FIELD(arg1, s32 *, 0x16C) = sp68;
    M2C_FIELD(arg1, s32 *, 0x170) = (s32) M2C_FIELD(arg2, s32 *, 0x14);
    M2C_FIELD(arg1, s32 *, 0x174) = 0;
    M2C_FIELD(arg1, s32 *, 0x178) = 0;
    M2C_FIELD(arg1, void **, 0x17C) = (void *) (arg0 + 0x16A8);
    if (0 >= 0x10) {
    return var_r3_2;
    }
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x88) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x110) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x198) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x220) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x2A8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x330) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x3B8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x440) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x4C8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x550) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x5D8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x660) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x6E8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x770) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x17C), s32 *, 0x7F8) = 0;
block_41:
    M2C_FIELD(arg1, s32 *, 0x1D0) = 2;
    M2C_FIELD(arg1, s32 *, 0x1D4) = (s32) (M2C_FIELD(arg2, s32 *, 0x18) != 0);
    M2C_FIELD(arg1, s32 *, 0x1D8) = 0;
    M2C_FIELD(arg1, s32 *, 0x1DC) = 0;
    M2C_FIELD(arg1, s32 *, 0x21C) = 9;
    M2C_FIELD(arg1, s32 *, 0x220) = 9;
    M2C_FIELD(arg1, s32 *, 0x1E0) = sp6C;
    M2C_FIELD(arg1, s32 *, 0x1E4) = (s32) M2C_FIELD(arg2, s32 *, 0x18);
    M2C_FIELD(arg1, s32 *, 0x1E8) = 0;
    M2C_FIELD(arg1, s32 *, 0x1EC) = 0;
    M2C_FIELD(arg1, s32 *, 0x1F0) = 0;
    M2C_FIELD(arg1, s32 *, 0x1F4) = 0;
    M2C_FIELD(arg1, s32 *, 0x1F8) = 0;
    M2C_FIELD(arg1, s32 *, 0x1FC) = 0;
    M2C_FIELD(arg1, s32 *, 0x200) = 0;
    M2C_FIELD(arg1, s32 *, 0x204) = 0;
    M2C_FIELD(arg1, s32 *, 0x208) = 0;
    M2C_FIELD(arg1, s32 *, 0x20C) = 0;
    M2C_FIELD(arg1, s32 *, 0x244) = 1;
    M2C_FIELD(arg1, s32 *, 0x248) = (s32) (M2C_FIELD(arg2, s32 *, 0x1C) != 0);
    M2C_FIELD(arg1, s32 *, 0x24C) = 0;
    M2C_FIELD(arg1, s32 *, 0x250) = 0;
    M2C_FIELD(arg1, s32 *, 0x290) = 9;
    M2C_FIELD(arg1, s32 *, 0x294) = 9;
    M2C_FIELD(arg1, s32 *, 0x254) = sp70;
    M2C_FIELD(arg1, s32 *, 0x258) = (s32) M2C_FIELD(arg2, s32 *, 0x1C);
    M2C_FIELD(arg1, s32 *, 0x25C) = 0;
    M2C_FIELD(arg1, s32 *, 0x260) = 0;
    M2C_FIELD(arg1, void **, 0x264) = (void *) (arg0 + 0x16A8);
    if (0 >= 0x10) {
        goto block_43;
    }
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x88) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x110) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x198) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x220) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x2A8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x330) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x3B8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x440) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x4C8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x550) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x5D8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x660) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x6E8) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x770) = 0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0x264), s32 *, 0x7F8) = 0;
block_43:
    M2C_FIELD(arg1, s32 *, 0x2B8) = 2;
    M2C_FIELD(arg1, s32 *, 0x2BC) = (s32) (M2C_FIELD(arg2, s32 *, 0x20) != 0);
    M2C_FIELD(arg1, s32 *, 0x2C0) = 0;
    M2C_FIELD(arg1, s32 *, 0x2C4) = 0;
    M2C_FIELD(arg1, s32 *, 0x304) = 9;
    M2C_FIELD(arg1, s32 *, 0x308) = 9;
    M2C_FIELD(arg1, s32 *, 0x2C8) = sp74;
    M2C_FIELD(arg1, s32 *, 0x2CC) = (s32) M2C_FIELD(arg2, s32 *, 0x20);
    M2C_FIELD(arg1, s32 *, 0x2D0) = 0;
    M2C_FIELD(arg1, s32 *, 0x2D4) = 0;
    M2C_FIELD(arg1, s32 *, 0x2D8) = 0;
    M2C_FIELD(arg1, s32 *, 0x2DC) = 0;
    M2C_FIELD(arg1, s32 *, 0x2E0) = 0;
    M2C_FIELD(arg1, s32 *, 0x2E4) = 0;
    M2C_FIELD(arg1, s32 *, 0x2E8) = 0;
    M2C_FIELD(arg1, s32 *, 0x2EC) = 0;
    M2C_FIELD(arg1, s32 *, 0x2F0) = 0;
    M2C_FIELD(arg1, s32 *, 0x2F4) = 0;
    M2C_FIELD(arg1, s32 *, 0x32C) = 3;
    M2C_FIELD(arg1, s32 *, 0x330) = 1;
    M2C_FIELD(arg1, s32 *, 0x334) = 0;
    M2C_FIELD(arg1, s32 *, 0x338) = 0;
    M2C_FIELD(arg1, s32 *, 0x378) = 9;
    M2C_FIELD(arg1, s32 *, 0x37C) = 9;
    M2C_FIELD(arg1, s32 *, 0x33C) = 0;
    M2C_FIELD(arg1, s32 *, 0x340) = 0;
    M2C_FIELD(arg1, s32 *, 0x344) = 0;
    M2C_FIELD(arg1, s32 *, 0x348) = 0;
    M2C_FIELD(arg1, s32 *, 0x34C) = 0;
    M2C_FIELD(arg1, s32 *, 0x350) = 0;
    M2C_FIELD(arg1, s32 *, 0x354) = 0;
    M2C_FIELD(arg1, s32 *, 0x358) = 0;
    M2C_FIELD(arg1, s32 *, 0x35C) = 0;
    M2C_FIELD(arg1, s32 *, 0x360) = 0;
    M2C_FIELD(arg1, s32 *, 0x364) = 0;
    M2C_FIELD(arg1, s32 *, 0x368) = 0;
    return 0U;
}
