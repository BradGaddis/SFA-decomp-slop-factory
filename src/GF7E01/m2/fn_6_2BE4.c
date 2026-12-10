#include "types.h"

extern void fn_6_190(void *, void *, int, f32, f32, f32, f32);
extern void fn_801775E4(void);
extern void fn_80177604(void);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_80180218(int, f32, f32, f32);
extern void fn_800A8E04(f32, f32, f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A70F4(f32, f32);
extern void fn_800A70E4(int);
extern void fn_800A719C(int, int);
extern void fn_800A6CF4(int, ...);
extern void fn_800A8E6C(int, int);
extern int  fn_800A8E98(int, u32, u32);
extern void fn_800A8278(int, int, int);
extern void fn_800A8D94(int, int);
extern void fn_800A8DA8(int);
extern int  fn_8001C924(int);
extern void fn_800A1160(int, int, int, f32);
extern void fn_800A0FF0(int, int, int, f32, f32, f32);
extern int  fn_801F7320(void *, const char *, ...);
extern void *lbl_6_bss_260;
extern M2C_UNK lbl_6_data_8;
extern f32 lbl_6_rodata_510;
extern f32 lbl_6_rodata_514;
extern M2C_UNK lbl_6_rodata_570;
extern f32 lbl_6_rodata_57C;
extern f32 lbl_6_rodata_588;
extern f32 lbl_6_rodata_58C;
extern f32 lbl_6_rodata_590;
extern f32 lbl_6_rodata_5AC;
extern f32 lbl_6_rodata_5B0;
extern f32 lbl_6_rodata_5C4;
extern u8 lbl_6_rodata_5C8[];
extern f32 lbl_6_rodata_650;
extern f32 lbl_6_rodata_654;
extern f32 lbl_6_rodata_658;
extern f32 lbl_6_rodata_65C;
extern f32 lbl_6_rodata_660;
extern f32 lbl_6_rodata_664;
extern f32 lbl_6_rodata_668;
extern f32 lbl_6_rodata_66C;
extern f32 lbl_6_rodata_670;
extern M2C_UNK lbl_6_rodata_674;
extern f32 lbl_6_rodata_67C;
extern f32 lbl_6_rodata_680;
extern f32 lbl_6_rodata_684;
extern M2C_UNK lbl_6_rodata_688;
extern M2C_UNK lbl_6_rodata_690;
extern M2C_UNK lbl_6_rodata_698;
extern f32 lbl_6_rodata_6A0;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2D0C;

void fn_6_2BE4(u8 * __restrict arg0) {
    u8 *self = arg0;
    s8 *var_r21;
    M2C_UNK *var_r22;
    f32 var_f0;
    f32 var_f0_2;
    s32 *var_r15;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r18;
    s32 temp_r27;
    s32 temp_r30;
    s32 var_r14;
    s32 var_r14_2;
    s32 var_r16;
    s32 var_r17_2;
    s32 var_r18;
    s32 var_r19;
    s32 var_r19_2;
    s32 var_r23;
    s32 var_r25;
    s32 var_r26;
    u32 temp_r14;
    u32 temp_r20;
    u32 temp_r4;
    s32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_x;
    u32 var_r14_3;
    u32 var_r15_3;
    u32 var_r4;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 *var_r15_2;
    u8 *var_r17;
    u8 *var_r24;
    u8 mode;
    u8 *pl;

    {
        u8 *rec0 = (u8 *) M2C_FIELD(M2C_FIELD(self, void **, 0x1D4), s32 *, 0x10);
        s32 ofs0 = M2C_FIELD(self, s32 *, 0x98);
        rec0 += ofs0 * 0x10;
        rec0[8] = 1;
    }
    if ((s32) M2C_FIELD(self, s32 *, 0x88) != 1) {
        goto block_124;
    }
    mode = M2C_FIELD(&lbl_802995E0, u8 *, 0x1A);
    if ((s8) mode != 2) {
        goto block_3;
    }
    var_f0 = lbl_6_rodata_650;
    goto block_6;
block_3:
    if ((s8) mode != 3) {
        goto block_5;
    }
    var_f0 = lbl_6_rodata_654;
    goto block_6;
block_5:
    var_f0 = lbl_6_rodata_658;
block_6:
    temp_r30 = (s32) var_f0;
    if ((s8) mode != 2) {
        goto block_8;
    }
    var_f0_2 = lbl_6_rodata_65C;
    goto block_11;
block_8:
    if ((s8) mode != 3) {
        goto block_10;
    }
    var_f0_2 = lbl_6_rodata_660;
    goto block_11;
block_10:
    var_f0_2 = lbl_6_rodata_664;
block_11:
  var_r15 = (int *) (self + 0x2DC);
   var_r17 = self;
    var_r14 = 0;
    var_r16 = 0;
    temp_r27 = (s32) var_f0_2;
    goto loop_17;
block_12:
    temp_r0 = *var_r15;
    switch (temp_r0) {
    case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12:
        M2C_FIELD(self, f32 *, 0x74) = (f32) lbl_6_rodata_510;
        fn_6_190(self, var_r17 + 0x2DC, 6, (f32) (temp_r30 + var_r16), lbl_6_rodata_668, lbl_6_rodata_66C, lbl_6_rodata_670);
    }
block_16:
    var_r16 += temp_r27;
    var_r17 += 0x3C;
    var_r14 += 1;
    var_r15 += 0x3C;
loop_17:
    if (var_r14 < (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) {
        goto block_12;
    }
    fn_801775E4();
    fn_8017703C(lbl_6_rodata_514, lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0, lbl_6_rodata_514, lbl_6_rodata_510);
    fn_80180218(0x2000, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510, M2C_FIELD(self, f32 *, 0xB8));
    fn_800A8E6C(0, 9);
    switch ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) {
    case 1:
        fn_800A8D94(0, 0);
        fn_800A8DA8(0x27);
        break;
    default:
        fn_800A8D94(-2, 0);
        fn_800A8DA8(0x18);
        break;
    }
block_22:
    temp_ret = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_674, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x280, temp_ret, 3);
    fn_800A8DA8(0);
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510);
    var_r26 = 0;
    if ((u8) M2C_FIELD(self, u8 *, 0x50) != 7) {
        goto block_120;
    }
    var_r14_2 = 0;
    var_r17_2 = var_r14_2;
    var_r15_2 = self + 0x2DC;
    pl = (u8 *) &lbl_802995E0;
    goto loop_68;
block_24:
    temp_r0_2 = M2C_FIELD(var_r15_2, s32 *, 0);
    switch (temp_r0_2) {
    case 1:
    case 3:
    case 8: case 9: case 10: case 11: case 12:
    temp_r18 = temp_r30 + var_r17_2;
    var_r19 = 0x5A;
    temp_r4 = (u32) (u64) fn_8001C924((u32) (s8) M2C_FIELD(var_r15_2, u8 *, 0x21));
    if ((u32) M2C_FIELD(var_r15_2, s32 *, 0) != 3U) {
        goto block_33;
    }
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                 (lbl_6_rodata_67C - M2C_FIELD(var_r15_2, f32 *, 0x1C)) / lbl_6_rodata_67C);
    goto block_35;
block_33:
    fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510);
    if ((u32) M2C_FIELD(var_r15_2, s32 *, 0) != 1U) {
        goto block_35;
    }
    var_r19 = 0xBE;
    fn_800A1160(0x1002002CU, temp_r18 + 0x3A, 0xA0U, M2C_FIELD(self, f32 *, 0xB4));
    fn_8001C924((u32) (s8) M2C_FIELD(var_r15_2, u8 *, 0x22));
block_35:
    fn_800A70F4(lbl_6_rodata_680, lbl_6_rodata_680);
    fn_800A70E4(-2);
    fn_800A719C(temp_r18, var_r19 - 2);
    fn_800A6CF4(0x8C, lbl_6_rodata_5C8, (s32) temp_r4);
    fn_800A70F4(lbl_6_rodata_510, lbl_6_rodata_510);
    fn_800A70E4(0);
    switch ((s8) M2C_FIELD(pl, u8 *, 0x1A)) {
    case 3:
        switch ((s32) M2C_FIELD(pl, u8 *, 0x11)) {
        case 1:
            switch (var_r14_2) {
            case 0:
                fn_800A1160(0x10020037, temp_r18 + 0x51, 0x79, lbl_6_rodata_510);
                break;
            default:
                fn_800A1160(0x10020038, temp_r18 + 0x51, 0x79, lbl_6_rodata_510);
                break;
            }
            break;
        }
        break;
    case 4:
        switch ((s8) M2C_FIELD(pl, u8 *, 0x11)) {
        case 1:
            switch (var_r14_2) {
            case 0:
                fn_800A1160(0x10020037, temp_r18 + 0x51, 0x79, lbl_6_rodata_510);
                break;
            default:
                fn_800A1160(0x10020038, temp_r18 + 0x51, 0x79, lbl_6_rodata_510);
                break;
            }
            break;
        case 2:
            switch (var_r14_2) {
            case 0: case 1:
                fn_800A1160(0x10020037, temp_r18 + 0x51, 0x79, lbl_6_rodata_510);
                break;
            default:
                fn_800A1160(0x10020038, temp_r18 + 0x51, 0x79, lbl_6_rodata_510);
                break;
            }
            break;
        case 3:
            switch (var_r14_2) {
            case 0:
                fn_800A1160(0x10020037, temp_r18 + 0x51, 0x79, lbl_6_rodata_510);
                break;
            case 1:
                fn_800A1160(0x10020038, temp_r18 + 0x51, 0x79, lbl_6_rodata_510);
                break;
            default:
                fn_800A1160(0x10020039, temp_r18 + 0x51, 0x79, lbl_6_rodata_510);
                break;
            }
            break;
        }
        break;
    }
    }
block_67:
    var_r17_2 += temp_r27;
    var_r14_2 += 1;
    var_r15_2 += 0x3C;
loop_68:
    if (var_r14_2 < (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) {
        goto block_24;
    }
    var_r25 = 0;
    var_r22 = &lbl_802995E0;
    var_r24 = self + 0x2DC;
    var_r23 = var_r25;
    goto loop_119;
block_70:
    temp_r0_3 = M2C_FIELD(var_r24, s32 *, 0);
    if (temp_r0_3 == 8) {
        goto block_76;
    }
    if (temp_r0_3 >= 8) {
        goto block_74;
    }
    if (temp_r0_3 == 3) {
        goto block_100;
    }
    goto block_118;
block_74:
    if (temp_r0_3 == 0xB) {
        goto block_117;
    }
    goto block_118;
block_76:
    temp_r14 = temp_r30 + var_r23 + 1;
    fn_800A1160(0x10020029, temp_r14, 0x10E, lbl_6_rodata_510);
    switch ((s32) M2C_FIELD(var_r24, s32 *, 0)) {
    case 8:
        fn_800A1160(0x10020027, temp_r14, 0x126, M2C_FIELD(self, f32 *, 0xB4));
        break;
    }
block_79:
    fn_800A70F4(lbl_6_rodata_684, lbl_6_rodata_684);
    temp_r0_4 = M2C_FIELD(var_r22, u8 *, 0x13);
    switch ((s8) temp_r0_4) {
    case 0:
            fn_800A8E6C((s32) temp_r14, 0x121);
            switch ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) {
            case 1:
                fn_800A8D94(0, 0);
                fn_800A8DA8(0x27);
                break;
            default:
                fn_800A8D94(-2, 0);
                fn_800A8DA8(0x18);
                break;
            }
            temp_ret_x = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_688, (u32) ((M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1) | (1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6))) >> 0x1FU);
            fn_800A8278(0x88, (s32) temp_ret_x, 3);
            fn_800A8DA8(0);
        break;
    case 1:
            fn_800A8E6C((s32) temp_r14, 0x121);
            switch ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) {
            case 1:
                fn_800A8D94(0, 0);
                fn_800A8DA8(0x27);
                break;
            default:
                fn_800A8D94(-2, 0);
                fn_800A8DA8(0x18);
                break;
            }
            temp_ret_x = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_690, (u32) ((M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1) | (1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6))) >> 0x1FU);
            fn_800A8278(0x88, (s32) temp_ret_x, 3);
            fn_800A8DA8(0);
        break;
    case 2:
            fn_800A8E6C((s32) temp_r14, 0x121);
            switch ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) {
            case 1:
                fn_800A8D94(0, 0);
                fn_800A8DA8(0x27);
                break;
            default:
                fn_800A8D94(-2, 0);
                fn_800A8DA8(0x18);
                break;
            }
            temp_ret_x = fn_800A8E98(M2C_FIELD(lbl_6_bss_260, u32 *, 0x4C), (u32) &lbl_6_rodata_698, (u32) ((M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1) | (1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6))) >> 0x1FU);
            fn_800A8278(0x88, (s32) temp_ret_x, 3);
            fn_800A8DA8(0);
        break;
    }
block_100:
    temp_r20 = temp_r30 + (var_r23 + 2);
    fn_800A0FF0(0x10020010, temp_r20, 0xF0, lbl_6_rodata_6A0 * M2C_FIELD(self, f32 *, 0xB4), lbl_6_rodata_5C4, lbl_6_rodata_5C4);
    fn_800A0FF0(0x10020011, temp_r20 + 0x7A, 0xF0, lbl_6_rodata_6A0 * M2C_FIELD(self, f32 *, 0xB4), lbl_6_rodata_5C4, lbl_6_rodata_5C4);
    if ((s8) M2C_FIELD(var_r24, u8 *, 0x20) == 0) {
        goto block_118;
    }
    fn_800A1160(0x1002002FU, temp_r20, 0x77U, lbl_6_rodata_510);
    var_r21 = (s8 *) &lbl_6_data_8;
    var_r19_2 = 0;
    var_r14_3 = 0x8D;
loop_102:
    var_r15_3 = temp_r20 + 0x30;
    var_r18 = 0;
    goto loop_104;
block_103:
    fn_800A1160(0x1002002EU, var_r15_3, var_r14_3, lbl_6_rodata_510);
    var_r15_3 += 0x11;
    var_r18 += 1;
loop_104:
    temp_r0_5 = M2C_FIELD(var_r24, u8 *, 0x11);
    if (var_r18 < var_r21[(s8) temp_r0_5 * 6]) {
        goto block_103;
    }
    var_r19_2 += 1;
    var_r21 += 1;
    var_r14_3 += 0x29;
    if (var_r19_2 < 6) {
        goto loop_102;
    }
    if ((s8) temp_r0_5 == 4) {
        goto block_115;
    }
    if ((s8) temp_r0_5 >= 4) {
        goto block_111;
    }
    if ((s8) temp_r0_5 == 2) {
        goto block_113;
    }
    if ((s8) temp_r0_5 >= 2) {
        goto block_114;
    }
    goto block_118;
block_111:
    if ((s8) temp_r0_5 >= 6) {
        goto block_118;
    }
    goto block_116;
block_113:
    fn_800A1160(0x10020034U, temp_r20 + 8, 0x174U, lbl_6_rodata_510);
    goto block_118;
block_114:
    fn_800A1160(0x10020033U, temp_r20 + 8, 0x174U, lbl_6_rodata_510);
    goto block_118;
block_115:
    fn_800A1160(0x10020035U, temp_r20 + 8, 0x174U, lbl_6_rodata_510);
    goto block_118;
block_116:
    fn_800A1160(0x10020036U, temp_r20 + 3, 0xF5U, lbl_6_rodata_510);
    goto block_118;
block_117:
    var_r26 += 1;
block_118:
    var_r23 += temp_r27;
    var_r22 += 1;
    var_r25 += 1;
    var_r24 += 0x3C;
loop_119:
    if (var_r25 < (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) {
        goto block_70;
    }
block_120:
    if (var_r26 < (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1A)) {
        goto block_122;
    }
    M2C_FIELD(self, s32 *, 0x80) = 1;
    fn_800A1160(0x1002002DU, 0x90U, 0x108U, (lbl_6_rodata_57C * M2C_FIELD(self, f32 *, 0xB4)) + lbl_6_rodata_57C);
    goto block_123;
block_122:
    M2C_FIELD(self, s32 *, 0x80) = 0;
block_123:
    fn_80177604();
block_124:
    return;
}
