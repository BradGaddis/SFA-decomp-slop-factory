#include "types.h"
extern u32 fn_17_5364();
extern u32 fn_17_535C();
extern u32 fn_17_5528();
extern u32 fn_17_5570();

typedef struct S_fn_17_4BB8_0 {
    s32 f_000;
    u8 pad_004[0x30];
    s32 f_034;
    u8 pad_038[0x38];
    f32 f_070;
    f32 f_074;
    f32 f_078;
    u8 pad_07C[0x4C];
    s32 f_0C8;
    u8 pad_0CC[0x34];
    u8 * f_100;
    u8 pad_104[0xC];
    f32 f_110;
    s32 f_114;
    s32 f_118;
    s32 f_11C;
    u8 pad_120[0x58];
    s32 f_178;
    f32 f_17C;
    s32 f_180;
    u8 pad_184[0x88];
    u8 f_20C;
    u8 pad_20D[0x22];
    u8 f_22F;
} S_fn_17_4BB8_0;
extern f32 fn_8003C92C();
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern s32 fn_8003D1D4();
extern void fn_8001FDE0();
extern void fn_800D20C8();
extern void fn_800D2EF8();
extern void fn_800D31D8();
extern const f32 lbl_17_rodata_10C;
extern const f32 lbl_17_rodata_150;
extern const f32 lbl_17_rodata_154;
extern const f32 lbl_17_rodata_19C;
extern const f32 lbl_17_rodata_1A0;
extern const f32 lbl_17_rodata_1A4;
extern const f32 lbl_17_rodata_1A8;
extern const f32 lbl_17_rodata_1AC;
extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_C8;
extern const f32 lbl_17_rodata_D8;
extern const f32 lbl_17_rodata_E4;
extern u8 lbl_17_rodata_120[];
extern u8 lbl_17_rodata_134[];
extern u8 lbl_17_rodata_13C[];
extern u8 lbl_17_rodata_144[];
extern u8 lbl_17_rodata_AC[];
extern u8 lbl_17_rodata_B8[];
extern u8 lbl_17_rodata_E0[];
extern u8 lbl_17_rodata_E8[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern void fn_17_53A4();

s32 fn_17_4BB8(S_fn_17_4BB8_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    u16 sp4C;
    s32 sp48;
    s16 sp44;
    s16 sp42;
    s16 sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp30;
    M2C_UNK sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    S_fn_17_4BB8_0 *var_r5;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 var_f3;
    f32 var_f3_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r27;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_ret;
    s32 var_ctr;
    s32 var_r30;
    s32 var_r30_2;
    u32 *temp_r3;
    u8 *temp_r3_4;
    u8 *temp_r4;
    u8 var_r4;

    sp68 = M2C_FIELD(lbl_17_rodata_AC, s32 *, 0);
    sp6C = M2C_FIELD(lbl_17_rodata_AC, s32 *, 4);
    sp70 = M2C_FIELD(lbl_17_rodata_AC, s32 *, 8);
    sp48 = M2C_FIELD(lbl_17_rodata_B8, s32 *, 0);
    sp4C = M2C_FIELD(lbl_17_rodata_B8, u16 *, 4);
    fn_8001FDE0((s32) arg0, M2C_FIELD(lbl_17_rodata_B8, s32 *, 0), (s32) lbl_17_rodata_B8, M2C_FIELD(lbl_17_rodata_AC, s32 *, 8), M2C_FIELD(lbl_17_rodata_AC, s32 *, 4), M2C_FIELD(lbl_17_rodata_AC, s32 *, 0));
    temp_r4 = arg0->f_100;
    if ((u8) M2C_FIELD(temp_r4, u8 *, 0x20C) != 0) {
        temp_r0 = arg0->f_034;
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            if ((u32) arg0->f_180 != 0U) {
                fn_8003CFD0((u32) lbl_802B2900);
                arg0->f_180 = 0;
            }
            fn_800D31D8(&arg0->f_118, 1U, lbl_17_rodata_19C);
            fn_800D31D8(arg0->pad_120, 1U, lbl_17_rodata_19C);
            arg0->f_178 = 0;
            arg0->f_17C = lbl_17_rodata_C0;
            arg0->f_034 += 1;
            break;
        case 1:                                     /* switch 1 */
            arg0->f_17C -= *lbl_80385B08;
            if (arg0->f_17C <= lbl_17_rodata_C0) {
                var_r5 = arg0;
                var_r30 = 0;
                var_ctr = 0xA;
loop_10:
                temp_r3 = M2C_FIELD(var_r5, u32 **, 0x128);
                var_r4 = 0;
                if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(var_r5, u32 *, 0x12C))) {
                    var_r4 = 1;
                }
                if (var_r4 == 0) {
                    sp5C = M2C_FIELD(arg0->f_100, f32 *, 0x80) + fn_8003C92C(lbl_17_rodata_1A0, lbl_17_rodata_E4);
                    sp60 = M2C_FIELD(arg0->f_100, f32 *, 0x84) + fn_8003C92C(lbl_17_rodata_1A0, lbl_17_rodata_E4);
                    sp64 = M2C_FIELD(arg0->f_100, f32 *, 0x88) + fn_8003C92C(lbl_17_rodata_1A4, lbl_17_rodata_10C);
                    fn_800D335C((u32) &sp30, (u32) (arg0 + ((var_r30 * 8) + 0x128)), (u32) arg0, 0x18U, (u32) &sp5C, 0U, 0U, 1U, fn_8003C92C(lbl_17_rodata_1A8, lbl_17_rodata_1AC));
                    arg0->f_17C = fn_8003C92C(lbl_17_rodata_150, lbl_17_rodata_154);
                } else {
                    var_r5 += 8;
                    var_r30 += 1;
                    var_ctr -= 1;
                    if (var_ctr != 0) {
                        goto loop_10;
                    }
                }
            }
            break;
        }
        arg0->f_178 += (s32) (*lbl_80385AFC << 0xD) >> 8;
        arg0->f_110 = (lbl_17_rodata_154 * fn_8015F068((u32) arg0->f_178)) + lbl_17_rodata_D8;
        return (s32) &lbl_17_rodata_D8;
    }
    temp_r0_2 = arg0->f_034;
    switch (temp_r0_2) {                            /* switch 2; irregular */
    case 0:                                         /* switch 2 */
        if ((u8) M2C_FIELD(temp_r4, u8 *, 0x22C) == 2) {
            M2C_FIELD(temp_r4, s8 *, 0x22E) = 2;
            arg0->f_034 += 1;
        }
        break;
    case 1:                                         /* switch 2 */
        fn_800D335C((u32) &sp28, (u32) &arg0->f_118, (u32) arg0, 0xE1U, (u32) &sp68, (u32) &sp48, 0U, 1U, *lbl_17_rodata_134);
        temp_r5 = arg0->f_118;
        sp20 = temp_r5;
        sp24 = arg0->f_11C;
        fn_800D2EF8((s32) &sp20, (s32) &arg0->pad_038[8], temp_r5);
        temp_r5_2 = arg0->f_118;
        sp18 = temp_r5_2;
        sp1C = arg0->f_11C;
        fn_800D20C8((s32) &sp18, 1, temp_r5_2);
        temp_r3_2 = fn_8003D1D4((u32) lbl_802B2900, (u32) arg0, -1, 0x50);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3_2, f32 **, 0x38) = &arg0->f_070;
            M2C_FIELD(temp_r3_2, f32 *, 0x3C) = (f32) arg0->f_070;
            M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) arg0->f_074;
            M2C_FIELD(temp_r3_2, f32 *, 0x44) = (f32) arg0->f_078;
            M2C_FIELD(temp_r3_2, u32 *, 0x48) = fn_800911D4(0x19U, temp_r3_2 + 0x3C, 0U, 0U, lbl_17_rodata_C8, lbl_17_rodata_C0);
            M2C_FIELD(temp_r3_2, u32 *, 0x4C) = fn_800911D4(0x1EU, temp_r3_2 + 0x3C, 0U, 0U, lbl_17_rodata_C8, lbl_17_rodata_C0);
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *)(&fn_17_5570);
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *)(&fn_17_5528);
        }
        arg0->f_180 = temp_r3_2;
        arg0->f_034 += 1;
        break;
    case 2:                                         /* switch 2 */
        if ((u8) M2C_FIELD(temp_r4, u8 *, 0x22C) == 3) {
            M2C_FIELD(temp_r4, s8 *, 0x22E) = 3;
            fn_800D31D8(&arg0->f_118, 1U, lbl_17_rodata_19C);
            if ((u32) arg0->f_180 != 0U) {
                fn_8003CFD0((u32) lbl_802B2900);
                arg0->f_180 = 0;
            }
            arg0->f_114 = 0;
            arg0->f_034 = 0;
        } else {
            temp_f25 = arg0->f_070 + (*( f32 *)(void *)&(sp68));
            temp_f26 = arg0->f_074 + (*( f32 *)(void *)&(sp6C));
            temp_f27 = arg0->f_078 + (*( f32 *)(void *)&(sp70));
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_8003D1D4((u32) lbl_802B2900, (u32) arg0, -1, 0x110);
            temp_r3_3 = temp_ret;
            if (temp_r3_3 != 0) {
                fn_8002010C((u32) temp_r3_3, 4U, (*( f32 *)(void *)&(temp_ret)));
                M2C_FIELD(temp_r3_3, s16 *, 0xE4) = 0;
                M2C_FIELD(temp_r3_3, void **, 0x100) = (void *) M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x10), void **, 0x10);
                M2C_FIELD(temp_r3_3, s32 *, 0x104) = (s32) M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 0x100), s32 *, 0xC8);
                M2C_FIELD(temp_r3_3, s32 *, 0x108) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0x10C) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *)(&fn_17_535C);
                M2C_FIELD(temp_r3_3, s8 *, 0xCC) = 0xD;
                M2C_FIELD(temp_r3_3, f32 *, 0x80) = temp_f25;
                M2C_FIELD(temp_r3_3, f32 *, 0x84) = temp_f26;
                M2C_FIELD(temp_r3_3, f32 *, 0x88) = temp_f27;
                M2C_FIELD(temp_r3_3, void (**)(s32, f32, f32), 0x20) = (void (*)(int, float, float))(fn_17_53A4);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x24) = (int *)(&fn_17_5364);
                M2C_FIELD(temp_r3_3, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0x28) = 0;
                M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
            }
        }
        break;
    }
    temp_r3_4 = arg0->f_100;
    if (((u8) M2C_FIELD(temp_r3_4, u8 *, 0x22F) != 0) && ((u8) M2C_FIELD(temp_r3_4, u8 *, 0x20C) == 0)) {
        sp38 = 0;
        sp3C = -1;
        temp_f29 = *lbl_17_rodata_E0;
        temp_f30 = lbl_17_rodata_E4;
        var_r30_2 = 0;
        temp_f25_2 = *lbl_17_rodata_E8;
        temp_f26_2 = *lbl_17_rodata_144;
        temp_f27_2 = lbl_17_rodata_C0;
        temp_f28 = lbl_17_rodata_1A0;
        do {
            temp_r27 = (s32) ((temp_f29 * (temp_f30 * (f32) var_r30_2)) / temp_f25_2);
            sp50 = temp_f26_2 * fn_8015F068((u32) temp_r27);
            temp_f2 = temp_f26_2 * fn_8015EFD0(temp_r27);
            sp42 = 0;
            sp54 = temp_f2;
            sp58 = temp_f27_2;
            sp40 = -0x2AAA;
            sp44 = (s16) ((temp_f29 * (temp_f28 * (f32) var_r30_2)) / temp_f25_2);
            fn_800D335C((u32) &sp10, (u32) &sp38, (u32) arg0, 0xE0U, (u32) &sp50, (u32) &sp40, 0U, 1U, *lbl_17_rodata_13C);
            sp8 = sp38;
            spC = sp3C;
            fn_800D2EF8((s32) &sp8, (s32) &arg0->pad_038[8], sp38);
            var_r30_2 += 1;
        } while (var_r30_2 < 6);
        M2C_FIELD(arg0->f_100, u8 *, 0x22F) = 0U;
        arg0->f_114 = 1;
    }
    if ((u32) arg0->f_114 != 0U) {
        var_f3 = lbl_17_rodata_C8;
        arg0->f_110 += lbl_17_rodata_150 * *lbl_80385B00;
        temp_f0 = arg0->f_110;
        if (temp_f0 > var_f3) {

        } else {
            var_f3 = temp_f0;
        }
        arg0->f_110 = var_f3;
        return (s32) &lbl_17_rodata_C8;
    }
    var_f3_2 = lbl_17_rodata_C0;
    arg0->f_110 = -((lbl_17_rodata_150 * *lbl_80385B00) - arg0->f_110);
    temp_f0_2 = arg0->f_110;
    if (var_f3_2 > temp_f0_2) {

    } else {
        var_f3_2 = temp_f0_2;
    }
    arg0->f_110 = var_f3_2;
    return (s32) &lbl_17_rodata_C0;
}
