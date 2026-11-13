#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct S_fn_7_1AE4_0 {
    u8 * f_000;
    u8 f_004;
    u8 pad_005[0x3];
    s32 f_008;
    u8 pad_00C[0x4];
    s32 f_010;
    u8 pad_014[0x20];
    u8 * f_034;
    u8 pad_038[0x4];
    s32 f_03C;
    u8 pad_040[0x8];
    s32 f_048;
    u8 pad_04C[0x8];
    s32 f_054;
    u8 pad_058[0x4];
    u8 * f_05C;
    s32 f_060;
    u8 * f_064;
    u8 pad_068[0x8];
    f32 f_070;
    f32 f_074;
    f32 f_078;
    f32 f_07C;
    s32 f_080;
    f32 f_084;
    u8 pad_088[0x1C];
    u8 f_0A4;
    u8 pad_0A5[0x2];
    u8 f_0A7;
    u8 pad_0A8[0x1];
    u8 f_0A9;
    u8 pad_0AA[0x2];
    u8 * f_0AC;
    s32 f_0B0;
    u8 pad_0B4[0x8];
    u8 * f_0BC;
    s32 f_0C0;
    s32 f_0C4;
    s32 f_0C8;
    u8 pad_0CC[0x24];
    s32 f_0F0;
    u8 pad_0F4[0x1C];
    s32 f_110;
    u8 pad_114[0x4];
    s32 f_118;
    u8 pad_11C[0x5];
    u8 f_121;
    u8 f_122;
    u8 pad_123[0x20];
    u8 f_143;
    u8 pad_144[0xF];
    u8 f_153;
    u8 pad_154[0xBC];
    s32 f_210;
    u8 pad_214[0x60];
    u8 f_274;
    u8 pad_275[0x87];
    s32 f_2FC;
    u8 pad_300[0x18];
    s32 f_318;
} S_fn_7_1AE4_0;
typedef struct S_fn_7_1AE4_1 {
    u8 * f_000;
    u8 pad_004[0xC];
    u8 f_010;
    u8 pad_011[0x73];
    f32 f_084;
    u8 pad_088[0x24];
    s32 f_0AC;
} S_fn_7_1AE4_1;
typedef struct S_fn_7_1AE4_2 {
    f32 f_000;
    u8 pad_004[0xD];
    u8 f_011;
    u8 pad_012[0x72];
    f32 f_084;
    u8 pad_088[0x24];
    s32 f_0AC;
    u8 pad_0B0[0x71];
    u8 f_121;
} S_fn_7_1AE4_2;
typedef struct S_fn_7_1AE4_3 {
    s32 f_000;
    s32 f_004;
} S_fn_7_1AE4_3;
typedef struct S_fn_7_1AE4_4 {
    u8 * f_000;
    u8 pad_004[0xD];
    u8 f_011;
    u8 f_012;
    u8 pad_013[0x99];
    s32 f_0AC;
} S_fn_7_1AE4_4;
extern "C" f32 fn_8015EFD0(s32);
extern "C" s32 fn_7_3CF8(s32);
extern "C" s32 fn_7_81F8(u8 *);
extern "C" s32 fn_80017B64(void);
extern "C" s32 fn_8001AF34(s32);
extern "C" s32 fn_8001C7CC(u32);
extern "C" s32 fn_8003D1D4(s32, s32, s32, s32);
extern "C" s32 fn_8009F818(s32, s32);
extern "C" s32 fn_800A0DEC(s32);
extern "C" s32 fn_800C5564(void);
extern "C" u8 * fn_800C5590(s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_8_40D0(s32, s32);
extern "C" s32 fn_8_7CC0(void);
extern "C" void * fn_8001B4EC(void);
extern "C" void * fn_800A0984(void);
extern "C" void fn_7_82C4(u8 *, u32, u32);
extern "C" void fn_80017064(void);
extern "C" void fn_8003CE84(s32, s32);
extern "C" void fn_8003CFD0(s32, s32);
extern "C" void fn_80044770(void);
extern "C" void fn_8005760C(void);
extern "C" void fn_80067F84(void);
extern "C" void fn_800714F8(void);
extern "C" void fn_800A0D70(s8, s8);
extern "C" void fn_800A0E08(u32);
extern "C" void fn_800A0E4C(s32, s32, f32);
extern "C" void fn_800C4AF0(s32, s32);
extern "C" void fn_800C53EC(s32, s32);
extern "C" void fn_800D2EF8(s32, s32, s32, s32);
extern "C" void fn_800D335C(s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern "C" void fn_800D35D0(u32, u32, u32);
extern "C" void fn_800F4F34(s32);
extern "C" void fn_801050A4(void);
extern "C" void fn_8017B684(s32, s32, s32, s32, f32, f32);
extern "C" void fn_8018A7C0(s32, s32, s32, s32, s32, f32);
extern "C" void fn_8_4144(s32, s32);
extern "C" void fn_8_4174(s32, s32, s32);
extern "C" void fn_8_4DDC(u8*);
extern "C" void fn_8_4E04(void);
extern "C" const f32 lbl_7_rodata_13C;
extern "C" const f32 lbl_7_rodata_158;
extern "C" const f32 lbl_7_rodata_15C;
extern "C" const f32 lbl_7_rodata_160;
extern "C" const f32 lbl_7_rodata_164;
extern "C" const f32 lbl_7_rodata_178;
extern "C" const f32 lbl_7_rodata_17C;
extern "C" const f32 lbl_7_rodata_7C;
extern "C" const f32 lbl_7_rodata_84;
extern "C" const f32 lbl_7_rodata_F0;
extern "C" u8 jumptable_7_data_354[];
extern "C" u8 lbl_7_bss_0[];
extern "C" u8 lbl_7_bss_8[];
extern "C" u8 lbl_7_data_0[];
extern "C" u8 lbl_7_rodata_168[];
extern "C" u8 lbl_802995E0[];
extern "C" u8 lbl_8029A8B0[];
extern "C" u8 lbl_802A2B60[];
extern "C" u8 lbl_802A2D0C[];
extern "C" u8 lbl_802A2E54[];
extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_80385AF8[];
extern "C" u8 lbl_80385B00[];
extern "C" u8 lbl_80386148[];
extern "C" u8 lbl_80386170[];
extern "C" void fn_7_30EC(s32);

extern "C" void fn_7_1AE4(S_fn_7_1AE4_0 *arg0, S_fn_7_1AE4_1 *arg1, S_fn_7_1AE4_2 *arg2, S_fn_7_1AE4_3 *arg3, S_fn_7_1AE4_4 *arg4, f32 farg0, f32 farg1) {
    M2C_UNK sp22C;
    M2C_UNK sp208;
    M2C_UNK sp1E4;
    M2C_UNK sp1C0;
    M2C_UNK sp19C;
    M2C_UNK sp178;
    M2C_UNK sp154;
    M2C_UNK sp130;
    M2C_UNK sp10C;
    M2C_UNK spE8;
    M2C_UNK spC4;
    M2C_UNK spA0;
    M2C_UNK sp7C;
    M2C_UNK sp58;
    M2C_UNK sp34;
    M2C_UNK sp2C;
    s8 var_r3;
    s32 sp24;
    M2C_UNK sp1C;
    s32 sp18;
    s32 sp14;
    M2C_UNK sp10;
    M2C_UNK spC;
    M2C_UNK sp8;
    S_fn_7_1AE4_0 *var_r23;
    S_fn_7_1AE4_0 *var_r25_2;
    S_fn_7_1AE4_0 *var_r26;
    S_fn_7_1AE4_0 *var_r28;
    S_fn_7_1AE4_0 *var_r3_9;
    S_fn_7_1AE4_0 *var_r4_3;
    S_fn_7_1AE4_0 *var_r5;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r21;
    s16 var_r22;
    s16 var_r25_3;
    s16 var_r4_13;
    s16 var_r4_14;
    s16 var_r4_4;
    s16 var_r4_5;
    s16 var_r4_7;
    s16 var_r4_9;
    s16 var_r6_4;
    s32 *var_r19_2;
    s32 *var_r5_2;
    s32 *var_r7;
    s32 *var_r7_2;
    s32 temp_cr0_lt;
    s32 temp_cr0_lt_2;
    s32 temp_cr0_lt_3;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 temp_r19;
    s32 temp_r3;
    s32 temp_r3_12;
    s32 temp_r3_4;
    s32 temp_r6;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_r19;
    s32 var_r20;
    s32 var_r23_2;
    s32 var_r25;
    s32 var_r26_3;
    s32 var_r28_2;
    s32 var_r29_2;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_6;
    s32 var_r3_7;
    s32 var_r3_8;
    s32 var_r4_2;
    s32 var_r4_8;
    s32 var_r5_7;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s8 temp_r0_11;
    s32 sp28;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_9;
    u32 var_ctr;
    u32 var_r5_4;
    u32 var_r5_6;
    u8 *temp_r0;
    u8 *temp_r0_2;
    u8 *temp_r19_3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u8 *temp_r3_8;
    s32 temp_r4;
    u8 *temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r5;
    s32 var_ctr_7;
    u8 *var_r0_3;
    u8 *var_r24;
    u8 *var_r24_2;
    u8 *var_r26_2;
    u8 *var_r27;
    u8 *var_r29;
    u8 *var_r3_5;
    u8 *var_r4;
    u8 temp_r0_10;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r3_5;
    u8 temp_r5_2;
    u8 var_r4_10;
    u8 var_r4_16;
    u8 var_r5_5;
    void *temp_r19_2;
    void *temp_r19_4;
    void *temp_r26;
    void *temp_r3_6;
    void *temp_r3_7;
    u8 *var_r4_11;
    u8 *var_r4_12;
    u8 *var_r4_15;
    u8 *var_r4_17;
    u8 *var_r4_18;
    u8 *var_r4_6;
    u8 *var_r5_3;
    u8 *var_r6_5;

    if ((u32) arg0->f_03C != 0U) {
        temp_r3 = fn_8_7CC0();
        if (temp_r3 > (s32) *lbl_7_bss_8) {
            *lbl_7_bss_8 = temp_r3;
        }
        arg0->f_0B0 = fn_8_40D0(arg0->f_03C, 0);
        if ((s32) arg0->f_0B0 >= (s32) (M2C_FIELD((lbl_7_data_0 + 0x6C + (M2C_FIELD(*lbl_7_bss_0, s32 *, 0xAC) * 0x10)), s16 *, 2) - 1)) {
            fn_8_4144(arg0->f_03C, 0);
            fn_8_4174(arg0->f_03C, 0, 0);
            arg0->f_0C8 = 1;
        }
    }
    arg0->f_070 += *lbl_80385B00;
    temp_f2 = arg0->f_07C;
    if (temp_f2 != lbl_7_rodata_84) {
        temp_f0 = temp_f2 - *lbl_80385B00;
        arg0->f_07C = temp_f0;
        if (temp_f0 < lbl_7_rodata_84) {
            arg0->f_07C = lbl_7_rodata_84;
        }
    }
    if ((s32) arg0->f_0C8 == 1) {
        temp_f1 = arg0->f_074 + (*lbl_80385B00 / lbl_7_rodata_158);
        arg0->f_074 = temp_f1;
        if (temp_f1 > lbl_7_rodata_7C) {
            arg0->f_074 = lbl_7_rodata_7C;
        }
    }
    temp_r3_2 = arg0->f_080 + (s32) (lbl_7_rodata_15C * (lbl_7_rodata_160 / *lbl_80385AF8));
    arg0->f_080 = temp_r3_2;
    arg0->f_078 = (lbl_7_rodata_F0 * fn_8015EFD0((s32) temp_r3_2)) + lbl_7_rodata_F0;
    temp_r4 = arg0->f_0C4;
    if (temp_r4 <= 0) {
        arg0->f_0C4 = 0xA;
    } else {
        arg0->f_0C4 = temp_r4 - (s32) *lbl_80385B00;
    }
    var_r26 = arg0;
    var_r29 = lbl_802A2E54;
    var_r28 = arg0;
    var_r19 = 0;
    var_r25 = 0;
    var_r27 = lbl_802A2E54;
loop_24:
    if (var_r19 < arg0->f_0C0) {
        if (((s32) var_r26->f_121 == 5) && ((u8) M2C_FIELD(var_r27, u8 *, 0x10) == 0)) {
            temp_f2_2 = var_r28->f_084;
            if (temp_f2_2 != lbl_7_rodata_84) {
                temp_f0_2 = temp_f2_2 - *lbl_80385B00;
                var_r28->f_084 = temp_f0_2;
                if (temp_f0_2 < lbl_7_rodata_84) {
                    var_r28->f_084 = lbl_7_rodata_84;
                }
            }
            temp_f1_2 = var_r28->f_084;
            if ((temp_f1_2 == lbl_7_rodata_84) && (arg0->f_0C4 <= 0)) {
                fn_8017B684(0x100001AA, (s32) &sp10, (s32) &spC, (s32) &sp8, temp_f1_2, temp_f2_2);
                fn_800D335C((s32) &sp2C, (s32) lbl_80386170, (s32) arg0, 0x23, 0, 0, 0, 1, lbl_7_rodata_13C);
                sp24 = M2C_FIELD(lbl_80386170, s32 *, 0);
                sp28 = M2C_FIELD(lbl_80386170, s32 *, 4);
                fn_800D2EF8((s32) &sp24, (s32) &M2C_FIELD(&arg0->f_064[var_r25], M2C_UNK *, 0x40), M2C_FIELD(lbl_80386170, s32 *, 0), (s32) lbl_80386170);
                fn_800D335C((s32) &sp1C, (s32) lbl_80386170, (s32) arg0, 0x23, 0, 0, 0, 1, lbl_7_rodata_13C);
                sp14 = M2C_FIELD(lbl_80386170, s32 *, 0);
                sp18 = M2C_FIELD(lbl_80386170, s32 *, 4);
                fn_800D2EF8((s32) &sp14, (s32) &M2C_FIELD(&arg0->f_064[var_r25], M2C_UNK *, 0x140), M2C_FIELD(lbl_80386170, s32 *, 0), (s32) lbl_80386170);
            }
        }
        var_r26 += 0x3C;
        var_r27 += 1;
        var_r28 += 4;
        var_r25 += 0x40;
        var_r19 += 1;
        goto loop_24;
    }
    if ((u8) M2C_FIELD(lbl_802A2D0C, u8 *, 4) != 0) {
        temp_r0 = arg0->f_034;
        if ((temp_r0 != (u8 *)0x15) && (temp_r0 != (u8 *)0x21) && (fn_800A0DEC((s32) lbl_802A2D0C) != 5)) {
            temp_f1_3 = arg0->f_07C;
            if (temp_f1_3 == lbl_7_rodata_84) {
                fn_800A0E4C(0x42, 0, temp_f1_3);
                arg0->f_07C = lbl_7_rodata_164;
            }
        }
    }
    temp_r0_2 = arg0->f_034 - 0x15;
    if ((u32) temp_r0_2 <= 0xCU) {
        switch ((s32) temp_r0_2) {                  /* switch 1 */
        case 0:                                     /* switch 1 */
            if (fn_8001AF34((s32) jumptable_7_data_354) == 0) {
                fn_80067F84();
                fn_80017064();
                fn_80067F84();
                fn_801050A4();
                fn_80044770();
                fn_8005760C();
                fn_800714F8();
                *lbl_80386148 = 1;
                fn_800C4AF0((s32) lbl_7_rodata_168, (s32) lbl_80386148);
                arg0->f_0A9 = 0;
                arg0->f_034 = (u8 *)0x16;
            case 1:                                 /* switch 1 */
                if (fn_800C5564() != 0) {
                    arg0->f_048 = fn_80017B64();
                    fn_800C53EC(arg0->f_048, (s32) fn_7_30EC);
                    fn_800C53EC(arg0->f_048, (s32) fn_7_30EC);
                    arg0->f_034 = (u8 *)0x17;
                case 2:                             /* switch 1 */
                    if ((s8) arg0->f_0A9 != 0) {
                        arg0->f_034 = (u8 *)0x18;
                    case 3:                         /* switch 1 */
                        fn_8_4E04();
                        var_r28_2 = 0;
                        M2C_FIELD(*lbl_7_bss_0, s32 *, 0xAC) = 0;
                        var_r24 = lbl_802995E0;
                        var_r25_2 = arg0;
                        var_r26_2 = lbl_802A2B60;
                        arg0->f_0C8 = 0;
                        var_r23 = arg0;
                        do {
                            if (M2C_FIELD(lbl_802A2B60, u8 *, 0x152) & (1 << var_r28_2)) {
                                var_r25_2->f_110 = 0xB;
                                var_r25_2->f_121 = M2C_FIELD(var_r26_2, u8 *, 0x143);
                                var_r23->f_0F0 = fn_8001C7CC((u32) (var_r24 + 0x6E));
                                arg0->f_0C0 += 1;
                            } else {
                                var_r25_2->f_110 = 0;
                                var_r25_2->f_121 = -1U;
                            }
                            var_r28_2 += 1;
                            var_r26_2 += 1;
                            var_r24 += 0x3C;
                            var_r23 += 4;
                            var_r25_2 += 0x3C;
                        } while (var_r28_2 < 4);
                        fn_7_3CF8((s32) arg0);
                        fn_800A0D70(0xF, 3);
                        var_r4 = lbl_802A2E54;
                        var_r5 = arg0;
                        var_r7 = &arg0->f_110;
                        var_r6 = 0;
loop_50:
                        if (var_r6 < arg0->f_0C0) {
                            temp_r0_3 = M2C_FIELD(var_r7, u8 *, 0x11);
                            if (((s8) temp_r0_3 != -1) && ((u8) M2C_FIELD(var_r4, u8 *, 0x10) == 0) && ((s8) temp_r0_3 == 5)) {
                                var_r5->f_084 = lbl_7_rodata_178;
                            }
                            var_r4 += 1;
                            var_r5 += 4;
                            var_r6 += 1;
                            var_r7 += 0x3C;
                            goto loop_50;
                        }
                        if ((u8) M2C_FIELD(lbl_802A2E54, u8 *, 0xA) < 4U) {
                            arg0->f_0BC = (u8 *) M2C_FIELD(lbl_802A2E54, u8 *, 0xA);
                        } else {
                            arg0->f_0BC = (u8 *) 0;
                        }
                        var_r7_2 = &arg0->f_110;
                        var_r6_2 = 0;
loop_62:
                        temp_r5 = arg0->f_0C0;
                        if (var_r6_2 < temp_r5) {
                            if ((u32) M2C_FIELD(var_r7_2, s32 *, 0) == 0xBU) {
                                M2C_FIELD(var_r7_2, s32 *, 0) = 0xD;
                            }
                            if ((s8) M2C_FIELD(var_r7_2, u8 *, 0x11) != -1) {
                                var_r3 = 3;
                                if ((u8) M2C_FIELD(var_r29, u8 *, 0x10) == 0) {
                                    var_r3 = 1;
                                }
                                M2C_FIELD(var_r7_2, s8 *, 0x12) = var_r3;
                            }
                            var_r29 += 1;
                            var_r6_2 += 1;
                            var_r7_2 += 0x3C;
                            goto loop_62;
                        }
                        var_r4_2 = 2;
                        var_r6_3 = 0;
                        if (temp_r5 > 2) {
                            temp_r3_3 = temp_r5 - 8;
                            if ((s32) (temp_r5 - 2) > 8) {
                                var_ctr = (u32) (temp_r3_3 + 5) >> 3U;
                                if (temp_r3_3 > 2) {
                                    do {
                                        temp_r6 = var_r4_2 + (var_r4_2 + (var_r4_2 + (var_r4_2 + (var_r4_2 + (var_r4_2 + (var_r4_2 + (var_r6_3 + var_r4_2) + 1) + 2) + 3) + 4) + 5) + 6);
                                        var_r4_2 += 8;
                                        var_r6_3 = temp_r6 + 7;
                                        var_ctr -= 1;
                                    } while (var_ctr != 0);
                                }
                            }
                            var_ctr_2 = temp_r5 - var_r4_2;
                            if (var_r4_2 < temp_r5) {
                                do {
                                    var_r6_3 += var_r4_2;
                                    var_r4_2 += 1;
                                    var_ctr_2 -= 1;
                                } while (var_ctr_2 != 0);
                            }
                        }
                        temp_r19 = (s32) &arg0->f_0BC[var_r6_3] * 2;
                        M2C_FIELD(*lbl_7_bss_0, s32 *, 0xAC) = temp_r19;
                        fn_8_4144(arg0->f_03C, 0);
                        fn_8_4174(arg0->f_03C, 0, 0);
                        var_r3_2 = *(lbl_7_data_0 + 0x6C + (M2C_FIELD(*lbl_7_bss_0, s32 *, 0xAC) * 0x10)) - 1;
                        arg0->f_0B0 = var_r3_2;
                        arg0->f_0C8 = 0;
                        if (temp_r19 == 0) {
                            var_r3_2 = (s32) &lbl_7_rodata_84;
                            arg0->f_074 = lbl_7_rodata_84;
                        }
                        fn_800F4F34(var_r3_2);
                        arg0->f_054 = fn_8003D1D4((s32) lbl_802B2900, arg0->f_054, -1, 0x38);
                        fn_800D35D0((u32) arg0->f_054, 0x2EEU, 1U);
                        arg0->f_070 = lbl_7_rodata_84;
                        temp_r4_2 = arg0->f_0BC;
                        switch ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x153)) { /* switch 2; irregular */
                        default:                    /* switch 2 */
                            var_r6_4 = 0;
                            break;
                        case 2:                     /* switch 2 */
                            var_r6_4 = ((s32) temp_r4_2 * 0x7E) - 0x3F;
                            break;
                        case 3:                     /* switch 2 */
                            var_r6_4 = ((s32) temp_r4_2 * 0x3F) - 0x3F;
                            break;
                        case 4:                     /* switch 2 */
                            var_r6_4 = ((s32) temp_r4_2 * 0x2A) - 0x3F;
                            break;
                        }
                        fn_8018A7C0(0xD, (s32) (u16) (s8) (lbl_7_data_0 + 0x2A0)[(s8) M2C_FIELD((arg0 + ((s32) temp_r4_2 * 0x3C)), u8 *, 0x121)], (s32) var_r6_4, 0, (s32) (arg0 + 0x324), lbl_7_rodata_7C);
                        arg0->f_034 += 1;
                    }
                }
            }
            goto block_308;
        case 4:                                     /* switch 1 */
            temp_r19_2 = arg0 + (((s32) arg0->f_0BC * 0x3C) + 0x110);
            fn_7_82C4((u8 *)((u8 *) arg0),fn_8009F818(arg0->f_2FC, (s8) M2C_FIELD(temp_r19_2, u8 *, 0x12) + ((s8) M2C_FIELD(temp_r19_2, u8 *, 0x11) * 5)),M2C_FIELD(temp_r19_2, u32 *, 8));
            if (fn_7_81F8((u8 *)((u8 *) arg0)) != 0) {
                temp_r0_4 = M2C_FIELD(temp_r19_2, u8 *, 0x12);
                if (((s8) temp_r0_4 == 1) || ((s8) temp_r0_4 == 3)) {
                    M2C_FIELD(temp_r19_2, u8 *, 0x12) = (u8) (M2C_FIELD(temp_r19_2, u8 *, 0x12) + 1);
                }
                arg0->f_318 = 0;
            }
            M2C_FIELD(temp_r19_2, u32 *, 8) = (u32) arg0->f_318;
            if (arg0->f_070 == lbl_7_rodata_17C) {
                temp_r19_3 = arg0->f_0AC + 1;
                M2C_FIELD(*lbl_7_bss_0, s32 *, 0xAC) = (s32) temp_r19_3;
                fn_8_4144(arg0->f_03C, 0);
                fn_8_4174(arg0->f_03C, 0, 0);
                arg0->f_0B0 = *(lbl_7_data_0 + 0x6C + (M2C_FIELD(*lbl_7_bss_0, s32 *, 0xAC) * 0x10)) - 1;
                arg0->f_0C8 = 0;
                if (temp_r19_3 == NULL) {
                    arg0->f_074 = lbl_7_rodata_84;
                }
                arg0->f_034 += 1;
            }
            goto block_308;
        case 5:                                     /* switch 1 */
            temp_r19_4 = arg0 + (((s32) arg0->f_0BC * 0x3C) + 0x110);
            fn_7_82C4((u8 *)((u8 *) arg0),fn_8009F818(arg0->f_2FC, (s8) M2C_FIELD(temp_r19_4, u8 *, 0x12) + ((s8) M2C_FIELD(temp_r19_4, u8 *, 0x11) * 5)),M2C_FIELD(temp_r19_4, u32 *, 8));
            if (fn_7_81F8((u8 *)((u8 *) arg0)) != 0) {
                temp_r0_5 = M2C_FIELD(temp_r19_4, u8 *, 0x12);
                if (((s8) temp_r0_5 == 1) || ((s8) temp_r0_5 == 3)) {
                    M2C_FIELD(temp_r19_4, u8 *, 0x12) = (u8) (M2C_FIELD(temp_r19_4, u8 *, 0x12) + 1);
                }
                arg0->f_318 = 0;
            }
            M2C_FIELD(temp_r19_4, u32 *, 8) = (u32) arg0->f_318;
            if ((s32) arg0->f_0C8 == 1) {
                var_r4_3 = arg0;
                var_r5_2 = &arg0->f_110;
                var_r3_3 = 0;
loop_102:
                if (var_r3_3 < arg0->f_0C0) {
                    if (((s32) M2C_FIELD(var_r5_2, u8 *, 0x11) == 5) && ((u8) M2C_FIELD(var_r29, u8 *, 0x10) == 0)) {
                        var_r4_3->f_084 = lbl_7_rodata_178;
                    }
                    var_r29 += 1;
                    var_r4_3 += 4;
                    var_r3_3 += 1;
                    var_r5_2 += 0x3C;
                    goto loop_102;
                }
                arg0->f_034 += 1;
            }
            goto block_308;
        case 6:                                     /* switch 1 */
            var_r25_3 = -0x3F;
            var_r24_2 = lbl_8029A8B0;
            var_r20 = 0;
            var_r22 = -0x3F;
            var_r23_2 = 0;
            var_r21 = -0x3F;
            var_r19_2 = &arg0->f_110;
            var_r29_2 = 0;
loop_270:
            if (var_r20 < arg0->f_0C0) {
  temp_r5_2 = 1 << var_r20;
                 temp_r26 = arg0 + (var_r23_2 + 0x110);
                fn_7_82C4((u8 *)((u8 *) arg0),fn_8009F818(arg0->f_2FC, (s8) M2C_FIELD(temp_r26, u8 *, 0x12) + ((s8) M2C_FIELD(temp_r26, u8 *, 0x11) * 5)),M2C_FIELD(temp_r26, u32 *, 8));
                if (fn_7_81F8((u8 *)((u8 *) arg0)) != 0) {
                    temp_r0_6 = M2C_FIELD(temp_r26, u8 *, 0x12);
                    if (((s8) temp_r0_6 == 1) || ((s8) temp_r0_6 == 3)) {
                        M2C_FIELD(temp_r26, u8 *, 0x12) = (u8) (M2C_FIELD(temp_r26, u8 *, 0x12) + 1);
                    }
                    arg0->f_318 = 0;
                }
                M2C_FIELD(temp_r26, u32 *, 8) = (u32) arg0->f_318;
                temp_r3_4 = M2C_FIELD(var_r24_2, s32 *, 0x10);
                if (temp_r3_4 & 0x1000) {
                    switch ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x153)) { /* switch 3; irregular */
                    default:                        /* switch 3 */
                        var_r4_4 = 0;
                        break;
                    case 2:                         /* switch 3 */
                        var_r4_4 = var_r25_3;
                        break;
                    case 3:                         /* switch 3 */
                        var_r4_4 = var_r22;
                        break;
                    case 4:                         /* switch 3 */
                        var_r4_4 = var_r21;
                        break;
                    }
                    fn_8018A7C0(0xD, (s32) (u16) (var_r20 + 0xA), (s32) var_r4_4, 0, (s32) &sp22C, lbl_7_rodata_7C);
                    M2C_FIELD(var_r19_2, s32 *, 0) = 0x10;
                } else if (temp_r3_4 & 0x100) {
                    if ((s32) M2C_FIELD(var_r19_2, s32 *, 0) != 0xD) {

                    } else {
                        switch ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x153)) { /* switch 4; irregular */
                        default:                    /* switch 4 */
                            var_r4_5 = 0;
                            break;
                        case 2:                     /* switch 4 */
                            var_r4_5 = var_r25_3;
                            break;
                        case 3:                     /* switch 4 */
                            var_r4_5 = var_r22;
                            break;
                        case 4:                     /* switch 4 */
                            var_r4_5 = var_r21;
                            break;
                        }
                        fn_8018A7C0(0xD, (s32) (u16) (var_r20 + 0xA), (s32) var_r4_5, 0, (s32) &sp208, lbl_7_rodata_7C);
                        M2C_FIELD(var_r19_2, s32 *, 0) = 0xE;
                    }
                } else if (fn_800A0984() != NULL) {
                    if ((s32) M2C_FIELD(var_r19_2, s32 *, 0) != 0xF) {

                    } else {
                        temp_r3_5 = M2C_FIELD(var_r19_2, u8 *, 0x28);
                        if ((s8) temp_r3_5 != 0) {
                            var_r26_3 = (s8) temp_r3_5 - 1;
                            var_r4_6 = lbl_7_data_0 + 0x18C + (var_r26_3 * 3);
loop_142:
                            if ((var_r26_3 >= 0) && !(temp_r5_2 & M2C_FIELD(var_r4_6, u8 *, 2))) {
                                var_r4_6 -= 3;
                                var_r26_3 -= 1;
                                goto loop_142;
                            }
                            if (var_r26_3 < 0) {
                                M2C_FIELD(var_r19_2, s32 *, 0) = 0xE;
                            } else {
                                M2C_FIELD(var_r19_2, u8 *, 0x28) = (u8) var_r26_3;
                            }
                            switch ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x153)) { /* switch 5; irregular */
                            default:                /* switch 5 */
                                var_r4_7 = 0;
                                break;
                            case 2:                 /* switch 5 */
                                var_r4_7 = var_r25_3;
                                break;
                            case 3:                 /* switch 5 */
                                var_r4_7 = var_r22;
                                break;
                            case 4:                 /* switch 5 */
                                var_r4_7 = var_r21;
                                break;
                            }
                            fn_8018A7C0(0xD, (s32) (u16) (var_r20 + 0xA), (s32) var_r4_7, 0, (s32) &sp1E4, lbl_7_rodata_7C);
                            var_r4_8 = var_r26_3;
                            var_r5_3 = lbl_7_data_0 + 0x18C + (var_r26_3 * 3);
                            var_r3_4 = 0;
                            var_ctr_3 = 0x4C - var_r26_3;
                            if ((u32) var_r26_3 < 0x4CU) {
loop_158:
                                if (!(M2C_FIELD(var_r5_3, u8 *, 2) & temp_r5_2) || (var_r3_4 += 1, ((var_r3_4 < 0xA) != 0))) {
                                    var_r5_3 += 3;
                                    var_r4_8 += 1;
                                    var_ctr_3 -= 1;
                                    if (var_ctr_3 != 0) {
                                        goto loop_158;
                                    }
                                }
                            }
                            M2C_FIELD(var_r19_2, u8 *, 0x29) = (u8) ((u32) ((var_r4_8 | ~0x4C) - ((u32) (var_r4_8 - 0x4C) >> 1U)) >> 0x1FU);
                        } else {
                            switch ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x153)) { /* switch 6; irregular */
                            default:                /* switch 6 */
                                var_r4_9 = 0;
                                break;
                            case 2:                 /* switch 6 */
                                var_r4_9 = var_r25_3;
                                break;
                            case 3:                 /* switch 6 */
                                var_r4_9 = var_r22;
                                break;
                            case 4:                 /* switch 6 */
                                var_r4_9 = var_r21;
                                break;
                            }
                            fn_8018A7C0(0xD, (s32) (u16) (var_r20 + 0xA), (s32) var_r4_9, 0, (s32) &sp1C0, lbl_7_rodata_7C);
                            M2C_FIELD(var_r19_2, s32 *, 0) = 0xE;
                        }
                    }
                } else if (fn_800A0984() != NULL) {
                    temp_r0_7 = M2C_FIELD(var_r19_2, s32 *, 0);
                    switch (temp_r0_7) {            /* switch 7; irregular */
                    case 14:                        /* switch 7 */
                        var_r3_5 = lbl_7_data_0 + 0x18C;
                        var_r4_10 = 0;
loop_180:
                        if ((var_r4_10 < 0x4CU) && !(temp_r5_2 & M2C_FIELD(var_r3_5, u8 *, 2))) {
                            var_r3_5 += 3;
                            var_r4_10 += 1;
                            goto loop_180;
                        }
                        if (var_r4_10 < 0x4CU) {
                            M2C_FIELD(var_r19_2, u8 *, 0x28) = var_r4_10;
                            var_r5_4 = (s8) M2C_FIELD(var_r19_2, u8 *, 0x28) + 1;
                            var_r4_11 = lbl_7_data_0 + 0x18C + (var_r5_4 * 3);
loop_185:
                            if ((var_r5_4 < 0x4CU) && !(temp_r5_2 & M2C_FIELD(var_r4_11, u8 *, 2))) {
                                var_r4_11 += 3;
                                var_r5_4 += 1;
                                goto loop_185;
                            }
                            temp_cr0_lt = var_r5_4 < 0x4CU;
                            if (temp_cr0_lt != 0) {
                                var_r4_12 = lbl_7_data_0 + 0x18C + (var_r5_4 * 3);
                                var_r3_6 = 0;
                                var_ctr_4 = 0x4C - var_r5_4;
                                if (temp_cr0_lt != 0) {
loop_189:
                                    if (!(M2C_FIELD(var_r4_12, u8 *, 2) & temp_r5_2) || (var_r3_6 += 1, ((var_r3_6 < 0xA) != 0))) {
                                        var_r4_12 += 3;
                                        var_r5_4 += 1;
                                        var_ctr_4 -= 1;
                                        if (var_ctr_4 != 0) {
                                            goto loop_189;
                                        }
                                    }
                                }
                                M2C_FIELD(var_r19_2, u8 *, 0x29) = (u8) ((u32) ((var_r5_4 | ~0x4C) - ((u32) (var_r5_4 - 0x4C) >> 1U)) >> 0x1FU);
                                M2C_FIELD(var_r19_2, s32 *, 0) = 0xF;
                                switch ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x153)) { /* switch 8; irregular */
                                default:            /* switch 8 */
                                    var_r4_13 = 0;
                                    break;
                                case 2:             /* switch 8 */
                                    var_r4_13 = var_r25_3;
                                    break;
                                case 3:             /* switch 8 */
                                    var_r4_13 = var_r22;
                                    break;
                                case 4:             /* switch 8 */
                                    var_r4_13 = var_r21;
                                    break;
                                }
                                fn_8018A7C0(0xD, (s32) (u16) (var_r20 + 0xA), (s32) var_r4_13, 0, (s32) &sp19C, lbl_7_rodata_7C);
                            }
                        } else {
                            M2C_FIELD(var_r19_2, u8 *, 0x29) = 1U;
                        }
                        break;
                    case 15:                        /* switch 7 */
                        if ((s8) M2C_FIELD(var_r19_2, u8 *, 0x29) == 0) {
                            switch ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x153)) { /* switch 9; irregular */
                            default:                /* switch 9 */
                                var_r4_14 = 0;
                                break;
                            case 2:                 /* switch 9 */
                                var_r4_14 = var_r25_3;
                                break;
                            case 3:                 /* switch 9 */
                                var_r4_14 = var_r22;
                                break;
                            case 4:                 /* switch 9 */
                                var_r4_14 = var_r21;
                                break;
                            }
                            fn_8018A7C0(0xD, (s32) (u16) (var_r20 + 0xA), (s32) var_r4_14, 0, (s32) &sp178, lbl_7_rodata_7C);
                        }
                        var_r5_5 = (s8) M2C_FIELD(var_r19_2, u8 *, 0x28) + 1;
                        var_r4_15 = lbl_7_data_0 + 0x18C + (var_r5_5 * 3);
loop_218:
                        if ((var_r5_5 < 0x4CU) && !(temp_r5_2 & M2C_FIELD(var_r4_15, u8 *, 2))) {
                            var_r4_15 += 3;
                            var_r5_5 += 1;
                            goto loop_218;
                        }
                        temp_cr0_lt_2 = var_r5_5 < 0x4CU;
                        if (temp_cr0_lt_2 != 0) {
                            var_r4_16 = var_r5_5;
                            var_r6_5 = lbl_7_data_0 + 0x18C + (var_r5_5 * 3);
                            var_r3_7 = 0;
                            var_ctr_5 = 0x4C - var_r5_5;
                            if (temp_cr0_lt_2 != 0) {
loop_222:
                                if (!(M2C_FIELD(var_r6_5, u8 *, 2) & temp_r5_2) || (var_r3_7 += 1, ((var_r3_7 < 0xA) != 0))) {
                                    var_r6_5 += 3;
                                    var_r4_16 += 1;
                                    var_ctr_5 -= 1;
                                    if (var_ctr_5 != 0) {
                                        goto loop_222;
                                    }
                                }
                            }
                            if (var_r4_16 < 0x4CU) {
                                M2C_FIELD(var_r19_2, u8 *, 0x28) = var_r5_5;
                                var_r5_6 = (s8) M2C_FIELD(var_r19_2, u8 *, 0x28) + 1;
                                var_r4_17 = lbl_7_data_0 + 0x18C + (var_r5_6 * 3);
loop_228:
                                if ((var_r5_6 < 0x4CU) && !(temp_r5_2 & M2C_FIELD(var_r4_17, u8 *, 2))) {
                                    var_r4_17 += 3;
                                    var_r5_6 += 1;
                                    goto loop_228;
                                }
                                temp_cr0_lt_3 = var_r5_6 < 0x4CU;
                                if (temp_cr0_lt_3 == 0) {
                                    M2C_FIELD(var_r19_2, u8 *, 0x29) = 1U;
                                } else {
                                    var_r4_18 = lbl_7_data_0 + 0x18C + (var_r5_6 * 3);
                                    var_r3_8 = 0;
                                    var_ctr_6 = 0x4C - var_r5_6;
                                    if (temp_cr0_lt_3 != 0) {
loop_233:
                                        if (!(M2C_FIELD(var_r4_18, u8 *, 2) & temp_r5_2) || (var_r3_8 += 1, ((var_r3_8 < 0xA) != 0))) {
                                            var_r4_18 += 3;
                                            var_r5_6 += 1;
                                            var_ctr_6 -= 1;
                                            if (var_ctr_6 != 0) {
                                                goto loop_233;
                                            }
                                        }
                                    }
                                    M2C_FIELD(var_r19_2, u8 *, 0x29) = (u8) ((u32) ((var_r5_6 | ~0x4C) - ((u32) (var_r5_6 - 0x4C) >> 1U)) >> 0x1FU);
                                }
                            } else {
                                M2C_FIELD(var_r19_2, u8 *, 0x29) = 1U;
                            }
                        }
                        break;
                    }
                } else if (M2C_FIELD(var_r24_2, s32 *, 0x10) & 0x200) {
                    temp_r0_8 = M2C_FIELD(var_r19_2, s32 *, 0);
                    if (temp_r0_8 != 0x10) {
                        if (temp_r0_8 < 0x10) {
                            if (temp_r0_8 < 0xE) {

                            } else {
                                switch ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x153)) { /* switch 10; irregular */
                                default:            /* switch 10 */
                                    var_r0 = 0;
                                    break;
                                case 2:             /* switch 10 */
                                    var_r0 = var_r25_3;
                                    break;
                                case 3:             /* switch 10 */
                                    var_r0 = var_r22;
                                    break;
                                case 4:             /* switch 10 */
                                    var_r0 = var_r21;
                                    break;
                                }
                                fn_8018A7C0(0xD, 0xE, (s32) var_r0, 0, (s32) &sp154, lbl_7_rodata_7C);
                                M2C_FIELD(var_r19_2, s32 *, 0) = 0xD;
                            }
                        }
                    } else {
                        switch ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x153)) { /* switch 11; irregular */
                        default:                    /* switch 11 */
                            var_r0_2 = 0;
                            break;
                        case 2:                     /* switch 11 */
                            var_r0_2 = var_r25_3;
                            break;
                        case 3:                     /* switch 11 */
                            var_r0_2 = var_r22;
                            break;
                        case 4:                     /* switch 11 */
                            var_r0_2 = var_r21;
                            break;
                        }
                        fn_8018A7C0(0xD, 0xE, (s32) var_r0_2, 0, (s32) &sp130, lbl_7_rodata_7C);
                        M2C_FIELD(var_r19_2, s32 *, 0) = 0xE;
                    }
                }
                temp_r0_9 = M2C_FIELD(var_r19_2, s32 *, 0);
                if (((u32) temp_r0_9 == 0xDU) || ((u32) temp_r0_9 == 0xEU) || ((u32) temp_r0_9 == 0xFU)) {
                    var_r29_2 += 1;
                }
                var_r23_2 += 0x3C;
                var_r24_2 += 0x98;
                var_r25_3 += 0x7E;
                var_r22 += 0x3F;
                var_r21 += 0x2A;
                var_r20 += 1;
                var_r19_2 += 0x3C;
                goto loop_270;
            }
            if (var_r29_2 == 0) {
                arg0->f_034 = (u8 *)0x1C;
            case 7:                                 /* switch 1 */
                temp_r3_6 = fn_8001B4EC();
                arg0->f_060 = (s32) temp_r3_6;
                if (temp_r3_6 != NULL) {
                    if ((s8) arg0->f_274 == 0) {
                        fn_8018A7C0(0xD, 8, 0, 0, (s32) &sp10C, lbl_7_rodata_7C);
                        arg0->f_274 = 1;
                    }
                    arg0->f_070 = lbl_7_rodata_84;
                    arg0->f_034 = (u8 *)0x1D;
                case 8:                             /* switch 1 */
                    if ((arg0->f_070 == lbl_7_rodata_178) && (M2C_FIELD(lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
                        fn_8018A7C0(0xD, 9, 0, 0, (s32) &spE8, lbl_7_rodata_7C);
                        /* add `extern f32 fn_8001B4EC(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_r3_7 = fn_8001B4EC();
                        arg0->f_060 = (s32) temp_r3_7;
                        if (temp_r3_7 != NULL) {
                            arg0->f_070 = lbl_7_rodata_84;
                        } else {
                            arg0->f_034 = (u8 *)0x1C;
                        }
                    }
                } else if ((s8) arg0->f_0A7 != 0) {
                    arg0->f_034 = (u8 *)0x20;
                } else {
                    temp_r4_3 = arg0->f_0C0;
                    var_r3_9 = arg0;
                    var_r5_7 = 0;
                    var_ctr_7 = temp_r4_3;
                    if (temp_r4_3 > 0) {
loop_280:
                        if ((s32) var_r3_9->f_0F0 == -2) {
                            var_r3_9 += 4;
                            var_r5_7 += 1;
                            var_ctr_7 -= 1;
                            if (var_ctr_7 != 0) {
                                goto loop_280;
                            }
                        }
                    }
                    var_r0_3 = (u8 *)0x1E;
                    if (var_r5_7 >= temp_r4_3) {
                        var_r0_3 = (u8 *)0x20;
                    }
                    arg0->f_034 = var_r0_3;
                }
            }
            goto block_308;
        case 9:                                     /* switch 1 */
            fn_8018A7C0(0xD, 7, 0, 0, (s32) &spC4, lbl_7_rodata_7C);
            arg0->f_05C = fn_800C5590((s32) arg0, arg0->f_210, 1, 0xD, 9, 0xA);
            arg0->f_034 = (u8 *)0x1F;
            goto block_308;
        case 10:                                    /* switch 1 */
            temp_r3_8 = arg0->f_05C;
            if ((temp_r3_8 == NULL) || ((u32) (*temp_r3_8 + 0x10000) == -1U)) {
                arg0->f_0A7 = 1;
                arg0->f_034 = (u8 *)0x20;
            case 11:                                /* switch 1 */
                fn_7_82C4((u8 *)((u8 *) arg0),fn_8009F818(arg0->f_2FC, (s8) arg0->f_122 + ((s8) arg0->f_121 * 5)),(u32) arg0->f_118);
                if (fn_7_81F8((u8 *)((u8 *) arg0)) != 0) {
                    temp_r0_10 = arg0->f_122;
                    if (((s8) temp_r0_10 == 1) || ((s8) temp_r0_10 == 3)) {
                        arg0->f_122 += 1;
                    }
                    arg0->f_318 = 0;
                }
                arg0->f_118 = arg0->f_318;
                if (M2C_FIELD(lbl_8029A8B0, s32 *, 0x10) & 0x100) {
                    fn_8018A7C0(0xD, 9, 0, 0, (s32) &spA0, lbl_7_rodata_7C);
                    arg0->f_034 = (u8 *)0x21;
                } else if (M2C_FIELD(lbl_8029A8B0, s32 *, 0x10) & 0x200) {
                    fn_8018A7C0(0xD, 0xE, 0, 0, (s32) &sp7C, lbl_7_rodata_7C);
                    arg0->f_110 = 0xE;
                    arg0->f_034 = (u8 *)0x1B;
                } else if (fn_800A0984() != NULL) {
                    fn_8018A7C0(0xD, 0xA, 0, 0, (s32) &sp58, lbl_7_rodata_7C);
                    temp_r0_11 = arg0->f_0A4 + 1;
                    arg0->f_0A4 = (u8) temp_r0_11;
                    temp_r3_9 = (u32) temp_r0_11 >> 0x1FU;
                    temp_r0_12 = (temp_r0_11 << 0x1E) - temp_r3_9;
                    arg0->f_0A4 = ((temp_r0_12 << 2) | (temp_r0_12 >> 0x1EU)) + temp_r3_9;
                } else if (fn_800A0984() != NULL) {
                    fn_8018A7C0(0xD, 0xA, 0, 0, (s32) &sp34, lbl_7_rodata_7C);
                    temp_r3_10 = (s8) arg0->f_0A4 + 3;
                    temp_r3_11 = temp_r3_10 >> 0x1FU;
                    temp_r0_13 = (temp_r3_10 << 0x1E) - temp_r3_11;
                    arg0->f_0A4 = ((temp_r0_13 << 2) | (temp_r0_13 >> 0x1EU)) + temp_r3_11;
                }
            }
            goto block_308;
        case 12:                                    /* switch 1 */
            fn_800A0E08(0x5AU);
            fn_8003CE84((s32) lbl_802B2900, (s32) arg0);
            fn_8003CFD0((s32) lbl_802B2900, (s32) arg0);
            return;
        }
    } else {
block_308:
        temp_r3_12 = arg0->f_03C;
        if ((u32) temp_r3_12 != 0U) {
            fn_8_4DDC((u8*)((u8 *) temp_r3_12));
            fn_8_4DDC((u8*)((u8 *) arg0->f_03C));
        }
    }
}
