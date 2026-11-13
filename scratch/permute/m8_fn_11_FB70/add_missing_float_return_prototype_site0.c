#include "types.h"

__declspec(section ".data") extern const f32 lbl_11_rodata_AD8;
__declspec(section ".data") extern const f32 lbl_11_rodata_ADC;
__declspec(section ".data") extern const f32 lbl_11_rodata_AE0;
__declspec(section ".data") extern const f32 lbl_11_rodata_AE4;
__declspec(section ".data") extern const f32 lbl_11_rodata_AE8;
__declspec(section ".data") extern f32 lbl_11_rodata_AEC;
__declspec(section ".data") extern f32 lbl_11_rodata_AF0;
__declspec(section ".data") extern const f32 lbl_11_rodata_AF4;
__declspec(section ".data") extern const f32 lbl_11_rodata_AF8;
__declspec(section ".data") extern f32 lbl_11_rodata_AFC;
__declspec(section ".data") extern f32 lbl_11_rodata_B00;
__declspec(section ".data") extern f32 lbl_11_rodata_B04;
__declspec(section ".data") extern f32 lbl_11_rodata_B08;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B00;
extern void *lbl_80386450;

void fn_11_FB70(u8 *arg0) {
    u16 s0;
    M2C_UNK sp10C;
    M2C_UNK spD8;
    M2C_UNK spA4;
    M2C_UNK sp98;
    f32 sp8C;
    M2C_UNK sp80;
    M2C_UNK sp74;
    M2C_UNK sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    M2C_UNK sp50;
    M2C_UNK sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    M2C_UNK sp2C;
    M2C_UNK sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 var_f30;
    s32 temp_r28_2;
    s32 temp_r29_3;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r4;
    u16 temp_r0_2;
    u32 temp_r0;
    u32 temp_r29_2;
    u32 temp_r30;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u8 var_r0;
    void *temp_r28;
    void *temp_r29;

    u8 *sp94;
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    switch (temp_r0) {
    case 0:
        fn_801269FC(NULL, &sp98);
        fn_8015E8A8(&sp8C, &sp98, arg0 + 0x80);
        temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        if (temp_f1 > lbl_11_rodata_AE4) {
            var_r0 = 0;
        } else {
            fn_8015F1BC(sp8C, sp94, ((s32)0));
            var_f30 = lbl_11_rodata_AE4;
            if (temp_f1 > var_f30) {

            } else {
                var_f30 = temp_f1;
            }
            fn_801269FC(NULL, &sp68);
            fn_8015E8A8(&sp50, &sp68, arg0 + 0x80);
            ((s32)0);
            if (var_f30 == lbl_11_rodata_ADC) {
                var_f30 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            }
            fn_8015E904(&sp50, &sp50);
            sp5C = M2C_FIELD(arg0, f32 *, 0x80);
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x84);
            sp60 = temp_f0;
            temp_f3 = M2C_FIELD(arg0, f32 *, 0x88);
            sp64 = temp_f3;
            sp60 = lbl_11_rodata_AE0 + temp_f0;
            if (M2C_BITWISE(f32, fn_80061F84((u32) &sp5C, (u32) &sp50, (u32) &sp10C, 0U, 0x20U, lbl_11_rodata_AE0, var_f30, temp_f3, ((s32)0), ((s32)0))) > lbl_11_rodata_ADC) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
        }
        M2C_FIELD(arg0, u32 *, 0x14C) = (u32) var_r0;
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_11_rodata_AE8;
        if ((s32) M2C_FIELD(arg0, s32 *, 0x17C) > (s32) M2C_FIELD(arg0, s32 *, 0x158)) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
            M2C_FIELD(arg0, u32 *, 0x154) = 1U;
        } else {
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x128) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x128) = temp_f1_2;
            ((s32)0);
            if (temp_f1_2 == lbl_11_rodata_ADC) {
                M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_ADC;
                if ((u32) M2C_FIELD(arg0, u32 *, 0x14C) != 0U) {
                    M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
                    M2C_FIELD(arg0, u32 *, 0x154) = 0U;
                } else if ((u32) M2C_FIELD(arg0, u32 *, 0x150) != 0U) {
                    M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
                    M2C_FIELD(arg0, u32 *, 0x154) = 1U;
                } else {
                    M2C_FIELD(arg0, s32 *, 0x15C) = (s32) (u16) M2C_FIELD(arg0, s32 *, 0x94);
                    M2C_FIELD(arg0, s32 *, 0x160) = fn_8015F430();
                    M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_ADC;
                    M2C_FIELD(arg0, f32 *, 0x130) = (f32) ((lbl_11_rodata_AEC * (f32) fn_801F6038(M2C_FIELD(arg0, s32 *, 0x160), (s32) &lbl_11_rodata_ADC)) / lbl_11_rodata_AF0);
                    M2C_FIELD(arg0, u32 *, 0x34) = 0x14U;
                    M2C_FIELD(arg0, u32 *, 0x154) = 0U;
                }
            }
        }
        break;
    case 1:
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x128) + lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x128) = temp_f0_2;
        ((s32)0);
        if (temp_f0_2 == lbl_11_rodata_AF4) {
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_ADC;
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
        } else {
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x128) / lbl_11_rodata_AF4) * M2C_FIELD(arg0, f32 *, 0x120));
        }
        break;
    case 2:
        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x128) + lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x128) = temp_f1_3;
        ((s32)0);
        if (temp_f1_3 == lbl_11_rodata_AEC) {
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_ADC;
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x120) == lbl_11_rodata_AE0) {

            }
            temp_r29 = arg0 + 0x80;
            fn_801269FC(NULL, &sp44);
            fn_8015E8A8(&sp2C, &sp44, temp_r29);
            temp_f30 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            fn_8015E904(&sp2C, &sp2C);
            sp38 = M2C_FIELD(arg0, f32 *, 0x80);
            temp_f0_3 = M2C_FIELD(temp_r29, f32 *, 4);
            sp3C = temp_f0_3;
            temp_f3_2 = M2C_FIELD(temp_r29, f32 *, 8);
            sp40 = temp_f3_2;
            sp3C = temp_f0_3 + lbl_11_rodata_AE0;
            if (!(M2C_BITWISE(f32, fn_80061F84((u32) &sp38, (u32) &sp2C, (u32) &spD8, 0U, 0x20U, lbl_11_rodata_AE0, temp_f30, temp_f3_2, ((s32)0), ((s32)0))) > lbl_11_rodata_ADC)) {
                fn_801269FC(NULL, arg0 + 0x170);
                fn_8015E8A8(&sp80, arg0 + 0x170, temp_r29);
                fn_8015CD34();
                fn_8015D1C4();
                temp_ret = fn_8015D484(0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D2A4(0U, (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015EAE8(&sp80, &sp80);
                fn_8015CD98();
                fn_800284DC((u32) arg0, (u32) temp_r29, (u32) &sp80, 0x5AU);
                fn_800CF3D0((u32) arg0, 0x5AU, (u32) (arg0 + 0x40), 0U, 1U, lbl_11_rodata_AE0);
                if ((void *) lbl_80386450 != NULL) {
                    M2C_FIELD(lbl_80386450, s8 *, 0x710) = 1;
                }
            }
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
        }
        break;
    case 3:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x17C) != 0) {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x12C) + lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x12C) = temp_f2;
            ((s32)0);
            if (temp_f2 == (f32) (lbl_80385AF4 / 5)) {
                temp_r29_2 = fn_8015F430() % 500;
                temp_r28 = arg0 + 0x80;
                temp_r30 = fn_8015F430() % 500;
                fn_801269FC(NULL, &sp20);
                fn_8015E8A8(&sp8, &sp20, temp_r28);
                temp_f30_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                fn_8015E904(&sp8, &sp8);
                sp14 = M2C_FIELD(arg0, f32 *, 0x80);
                temp_f0_4 = M2C_FIELD(temp_r28, f32 *, 4);
                sp18 = temp_f0_4;
                temp_f3_3 = M2C_FIELD(temp_r28, f32 *, 8);
                sp1C = temp_f3_3;
                sp18 = temp_f0_4 + lbl_11_rodata_AE0;
                if (!(M2C_BITWISE(f32, fn_80061F84((u32) &sp14, (u32) &sp8, (u32) &spA4, 0U, 0x20U, lbl_11_rodata_AE0, temp_f30_2, temp_f3_3, ((s32)0), ((s32)0))) > lbl_11_rodata_ADC)) {
                    fn_801269FC(NULL, arg0 + 0x170);
                    fn_8015E8A8(&sp74, arg0 + 0x170, temp_r28);
                    fn_8015CD34();
                    fn_8015D1C4();
                    temp_ret_2 = fn_8015D484(temp_r29_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D2A4(temp_r30, (u32) (u64) temp_ret_2, ((s32)0), M2C_BITWISE(f32, temp_ret_2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015EAE8(&sp74, &sp74);
                    fn_8015CD98();
                    fn_800284DC((u32) arg0, (u32) temp_r28, (u32) &sp74, 0x27U);
                    fn_800CF3D0((u32) arg0, 0x27U, (u32) (arg0 + 0x40), 0U, 1U, lbl_11_rodata_AE0);
                    if ((void *) lbl_80386450 != NULL) {
                        M2C_FIELD(lbl_80386450, s8 *, 0x710) = 1;
                    }
                }
                M2C_FIELD(arg0, s32 *, 0x17C) = (s32) (M2C_FIELD(arg0, s32 *, 0x17C) - 1);
                M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_ADC;
            }
        } else {
            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x128) + lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x128) = temp_f1_4;
            ((s32)0);
            if (temp_f1_4 == lbl_11_rodata_AF8) {
                M2C_FIELD(arg0, s32 *, 0x158) = (s32) ((fn_8015F430() % 10) + 3);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_ADC;
            }
        }
        break;
    case 4:
        temp_f0_5 = M2C_FIELD(arg0, f32 *, 0x128) + lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x128) = temp_f0_5;
        ((s32)0);
        if (temp_f0_5 == lbl_11_rodata_AF4) {
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_11_rodata_ADC;
            M2C_FIELD(arg0, f32 *, 0x12C) = (f32) ((fn_8015F430() % 180) + 0x3C);
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
        } else {
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) ((lbl_11_rodata_AE0 - (M2C_FIELD(arg0, f32 *, 0x128) / lbl_11_rodata_AF4)) * M2C_FIELD(arg0, f32 *, 0x120));
        }
        break;
    case 5:
        temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x128) + lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x128) = temp_f1_5;
        if (temp_f1_5 > M2C_FIELD(arg0, f32 *, 0x12C)) {
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_ADC;
            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
        }
        break;
    case 10:
        fn_801269FC(NULL, arg0 + 0x170);
        M2C_FIELD(arg0, s32 *, 0x15C) = (s32) (u16) M2C_FIELD(arg0, s32 *, 0x94);
        temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x80);
        var_r4 = M2C_FIELD(arg0, s32 *, 0x15C);
        temp_r0_2 = fn_8015F1BC(temp_f3_4 - M2C_FIELD(arg0, f32 *, 0x170), M2C_FIELD(arg0, f32 *, 0x88) - M2C_FIELD(arg0, f32 *, 0x178), temp_f3_4) + 0x8000;
        var_r0_2 = var_r4;
        if (var_r4 < (s32) temp_r0_2) {
            var_r0_2 = var_r4 + 0x10000;
        }
        temp_r28_2 = temp_r0_2 - var_r0_2;
        if (var_r4 > (s32) temp_r0_2) {
            var_r4 += 0xFFFF0000;
        }
        temp_r29_3 = temp_r0_2 - var_r4;
        temp_ret_3 = fn_801F6038(temp_r29_3, var_r4);
        temp_ret_4 = fn_801F6038(temp_r28_2, (s32) (u32) (u64) temp_ret_3);
        var_r0_3 = temp_r29_3;
        if (temp_ret_4 < temp_ret_3) {
            var_r0_3 = temp_r28_2;
        }
        M2C_FIELD(arg0, s32 *, 0x160) = var_r0_3;
        M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_ADC;
        M2C_FIELD(arg0, f32 *, 0x130) = (f32) ((lbl_11_rodata_AEC * (f32) fn_801F6038(M2C_FIELD(arg0, s32 *, 0x160), (s32) (u32) (u64) temp_ret_4)) / lbl_11_rodata_AF0);
        M2C_FIELD(arg0, u32 *, 0x34) = 0x14U;
        break;
    case 20:
        if (((u32) M2C_FIELD(arg0, u32 *, 0x154) == 0U) && (((u32) M2C_FIELD(arg0, u32 *, 0x150) != 0U) || ((s32) M2C_FIELD(arg0, s32 *, 0x17C) > (s32) M2C_FIELD(arg0, s32 *, 0x158)))) {
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_ADC;
            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
        } else {
            temp_f0_6 = M2C_FIELD(arg0, f32 *, 0x134) + lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x134) = temp_f0_6;
            temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x130);
            ((s32)0);
            if (temp_f0_6 == temp_f1_6) {
                M2C_FIELD(arg0, f32 *, 0x134) = temp_f1_6;
                if ((u32) M2C_FIELD(arg0, u32 *, 0x154) != 0U) {
                    if ((u32) M2C_FIELD(arg0, u32 *, 0x150) != 0U) {
                        M2C_FIELD(arg0, f32 *, 0x120) = (f32) lbl_11_rodata_AE0;
                    } else {
                        M2C_FIELD(arg0, f32 *, 0x120) = (f32) lbl_11_rodata_AFC;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 1U;
                } else {
                    M2C_FIELD(arg0, f32 *, 0x128) = (f32) ((fn_8015F430() % 180) + 0x3C);
                    M2C_FIELD(arg0, u32 *, 0x34) = 0U;
                }
            }
            temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x130);
            if (temp_f1_7 != lbl_11_rodata_ADC) {
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x160) * ((lbl_11_rodata_AD8 * -fn_8015F068((s32) ((lbl_11_rodata_B04 * (M2C_FIELD(arg0, f32 *, 0x134) / temp_f1_7)) + lbl_11_rodata_B00))) + lbl_11_rodata_AD8)) + (f32) M2C_FIELD(arg0, s32 *, 0x15C));
            }
        }
        break;
    }
    M2C_FIELD(arg0, s32 *, 0x124) = (s32) (M2C_FIELD(arg0, s32 *, 0x124) + ((s32) (0x10000 / (s32) lbl_80385AF4) / 4));
    extern f32 fn_8015F068(s32);  /* declare once at file scope; the implicit int return forces an int->float conversion */

    M2C_FIELD(...) = (f32) ((lbl_11_rodata_B08 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x124))) + M2C_FIELD(arg0, f32 *, 0x144));
}
