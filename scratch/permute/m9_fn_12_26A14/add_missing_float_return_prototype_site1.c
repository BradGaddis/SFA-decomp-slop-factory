#include "types.h"

extern M2C_UNK fn_12_1F604();                   /* extern */
extern M2C_UNK fn_12_29474();      /* extern */
extern M2C_UNK fn_12_29758(); /* extern */
extern M2C_UNK fn_12_2A6B0();     /* extern */
extern M2C_UNK fn_80011CCC();                /* extern */
extern M2C_UNK fn_8001475C(); /* extern */
extern M2C_UNK fn_800C25B8();                           /* extern */
extern void fn_12_20BCC();
extern void fn_12_20BD0();
extern void fn_12_20C00();
__declspec(section ".data") extern M2C_UNK lbl_12_bss_70;
__declspec(section ".data") extern M2C_UNK lbl_12_data_D68;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_D34;
__declspec(section ".data") extern f32 lbl_12_rodata_D4C;
__declspec(section ".data") extern f32 lbl_12_rodata_D50;
__declspec(section ".data") extern f32 lbl_12_rodata_D54;
__declspec(section ".data") extern f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f32 lbl_12_rodata_D7C;
__declspec(section ".data") extern f32 lbl_12_rodata_D80;
__declspec(section ".data") extern f32 lbl_12_rodata_D98;
__declspec(section ".data") extern f32 lbl_12_rodata_D9C;
__declspec(section ".data") extern f32 lbl_12_rodata_DA0;
__declspec(section ".data") extern f32 lbl_12_rodata_DA8;
__declspec(section ".data") extern f32 lbl_12_rodata_DB0;
__declspec(section ".data") extern f32 lbl_12_rodata_DBC;
__declspec(section ".data") extern f32 lbl_12_rodata_DC0;
__declspec(section ".data") extern f32 lbl_12_rodata_DDC;
__declspec(section ".data") extern f32 lbl_12_rodata_DE0;
__declspec(section ".data") extern f32 lbl_12_rodata_DF0;
__declspec(section ".data") extern f32 lbl_12_rodata_DFC;
__declspec(section ".data") extern f32 lbl_12_rodata_E20;
__declspec(section ".data") extern f32 lbl_12_rodata_E44;
__declspec(section ".data") extern f32 lbl_12_rodata_E48;
__declspec(section ".data") extern f32 lbl_12_rodata_E64;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_E74;
__declspec(section ".data") extern f32 lbl_12_rodata_EB0;
__declspec(section ".data") extern f32 lbl_12_rodata_ED0;
__declspec(section ".data") extern f32 lbl_12_rodata_ED4;
__declspec(section ".data") extern f32 lbl_12_rodata_ED8;
__declspec(section ".data") extern f32 lbl_12_rodata_EDC;
__declspec(section ".data") extern f32 lbl_12_rodata_EE0;
__declspec(section ".data") extern f32 lbl_12_rodata_EE4;
__declspec(section ".data") extern f32 lbl_12_rodata_EE8;
__declspec(section ".data") extern f32 lbl_12_rodata_EEC;
__declspec(section ".data") extern f32 lbl_12_rodata_EF0;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern u8 lbl_80385C90;

void fn_12_26A14(u8 *arg0) {
    s32 sp304;
    s32 sp300;
    M2C_UNK sp258;
    f32 sp228;
    M2C_UNK sp204;
    M2C_UNK sp1E0;
    M2C_UNK sp1BC;
    M2C_UNK sp198;
    M2C_UNK sp174;
    M2C_UNK sp150;
    M2C_UNK sp12C;
    M2C_UNK sp108;
    s32 sp104;
    s32 sp100;
    s32 spFC;
    s32 spF8;
    s32 spF4;
    s32 spF0;
    f32 spEC;
    f32 spE8;
    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    f32 spCC;
    f32 spC0;
    f32 spB4;
    f32 spA8;
    f32 sp9C;
    f32 sp90;
    f32 sp84;
    f32 sp78;
    s16 sp74;
    s16 sp72;
    s16 sp70;
    s16 sp6C;
    s16 sp6A;
    s16 sp68;
    M2C_UNK sp60;
    M2C_UNK sp58;
    u32 sp54;
    u32 *sp50;
    M2C_UNK sp48;
    s16 sp44;
    s16 sp42;
    s16 sp40;
    s16 sp3C;
    s16 sp3A;
    s16 sp38;
    s16 sp34;
    s16 sp32;
    s16 sp30;
    s16 sp2C;
    s16 sp2A;
    s16 sp28;
    s16 sp24;
    s16 sp22;
    s16 sp20;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f29;
    f32 temp_f29_10;
    f32 temp_f29_11;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f29_5;
    f32 temp_f29_6;
    f32 temp_f29_7;
    f32 temp_f29_8;
    f32 temp_f29_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f30_10;
    f32 temp_f30_11;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f30_5;
    f32 temp_f30_6;
    f32 temp_f30_7;
    f32 temp_f30_8;
    f32 temp_f30_9;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 var_f5;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r0_8;
    s16 temp_r3_2;
    s16 temp_r3_5;
    s16 temp_r3_8;
    s16 temp_r4_14;
    s16 temp_r9;
    s32 temp_r26;
    s32 temp_r26_2;
    s32 temp_r4_11;
    s32 temp_r4_12;
    s32 temp_r4_13;
    s32 temp_r4_15;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r26;
    s32 var_r26_2;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    s32 var_r30_4;
    s32 var_r4;
    u32 *temp_r3_3;
    u32 temp_r3;
    u32 temp_r3_7;
    u8 var_r4_2;
    u8 *temp_r28;
    u8 *temp_r28_2;
    u8 *temp_r28_3;
    u8 *temp_r28_4;
    u8 *temp_r28_5;
    u8 *temp_r28_6;
    u8 *temp_r28_7;
    u8 *temp_r28_8;
    u8 *temp_r28_9;
    void *temp_r3_4;
    void *temp_r3_6;
    void *temp_r4;
    void *temp_r4_10;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r4_7;
    void *temp_r4_8;
    void *temp_r4_9;
    u8 *temp_r5;
    void *temp_r5_2;
    u8 *temp_r5_3;
    u8 *var_r29;
    u8 *var_r30;
    u8 *var_r30_2;
    u8 *var_r30_3;
    u32 __m2c_bw1;
    f32 spD0;
    f32 spC4;
    f32 spB8;
    f32 spAC;
    f32 spA0;
    f32 sp94;
    f32 sp88;
    f32 sp7C;
    f32 sp254;
    f32 sp250;
    f32 sp24C;
    f32 sp23C;
    f32 sp238;
    f32 sp234;
    f32 sp230;
    f32 sp22C;

    M2C_FIELD(arg0, s16 *, 0x176) = (s16) M2C_FIELD(arg0, s16 *, 0x174);
    temp_f31 = lbl_80385B00 * lbl_80385B00;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100)) {
        temp_r3 = fn_8001DBB8(0U);
        if (temp_r3 != 0) {
            temp_r4 = (u8 *)&lbl_12_bss_70 + 0x264;
            M2C_FIELD(&lbl_12_bss_70, f32 *, 0x264) = (f32) M2C_FIELD(temp_r3, f32 *, 0x13C);
            M2C_FIELD(temp_r4, f32 *, 4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x140);
            M2C_FIELD(temp_r4, f32 *, 8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x144);
        }
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x174);
        if ((u32) temp_r0 <= 0xCU) {
            switch (temp_r0) {                      /* switch 1 */
            case 0:                                 /* switch 1 */
                temp_f29 = lbl_12_rodata_DA0 * ((f32) (M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + 1) * lbl_12_rodata_EB0);
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f29 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1)) + M2C_FIELD(arg0, f32 *, 0x100));
                temp_f30 = fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f29 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 2) * temp_f30) + M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_D80 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3)) + (M2C_FIELD(arg0, f32 *, 0x108) + lbl_12_rodata_D58));
                sp40 = 0;
                sp42 = -0x8000;
                sp44 = M2C_FIELD(arg0, s16 *, 0x134);
                fn_8001295C((s32) &sp204, (s32) &sp40, 0);
                fn_80013160(&spCC, arg0 + 0x124, &sp204);
                M2C_FIELD(arg0, s16 *, 0x13C) = (s16) (lbl_12_rodata_ED0 * lbl_80385AF8 * spD0);
                M2C_FIELD(arg0, s16 *, 0x13E) = (s16) -((lbl_12_rodata_ED0 * lbl_80385AF8 * spCC) - lbl_12_rodata_ED4);
                M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_12_rodata_DE0 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
                M2C_FIELD(arg0, s16 *, 0x13C) = 0;
                M2C_FIELD(arg0, s16 *, 0x13E) = 0;
                break;
            case 1:                                 /* switch 1 */
                temp_f29_2 = lbl_12_rodata_DA0 * ((f32) (M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + 1) * lbl_12_rodata_EB0);
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f29_2 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1)) + M2C_FIELD(arg0, f32 *, 0x100));
                temp_f30_2 = fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f29_2 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 2) * temp_f30_2) + M2C_FIELD(arg0, f32 *, 0x104));
                extern f32 fn_8015F068(s32);  /* declare once at file scope; the implicit int return forces an int->float conversion */

                M2C_FIELD(...) = (f32) ((lbl_12_rodata_D80 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3)) + (M2C_FIELD(arg0, f32 *, 0x108) + lbl_12_rodata_D58));
                sp38 = 0;
                sp3A = -0x8000;
                sp3C = M2C_FIELD(arg0, s16 *, 0x134);
                fn_8001295C((s32) &sp1E0, (s32) &sp38, 0);
                fn_80013160(&spC0, arg0 + 0x124, &sp1E0);
                temp_f0 = __fres(lbl_12_rodata_ED8);
                M2C_FIELD(arg0, s16 *, 0x13C) = (s16) (lbl_12_rodata_ED0 * lbl_80385AF8 * spC4);
                M2C_FIELD(arg0, s16 *, 0x13E) = (s16) -((lbl_12_rodata_ED0 * lbl_80385AF8 * spC0) - lbl_12_rodata_ED4);
                M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_12_rodata_DE0 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
                M2C_FIELD(arg0, s16 *, 0x13C) = 0;
                M2C_FIELD(arg0, s16 *, 0x13E) = (s16) (lbl_12_rodata_ED4 * ((f32) (0x1A400 - M2C_FIELD(arg0, s32 *, 0x180)) * temp_f0));
                break;
            case 2:                                 /* switch 1 */
                temp_f29_3 = lbl_12_rodata_DA8 * ((f32) (M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + 1) * lbl_12_rodata_EB0);
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f29_3 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1)) + M2C_FIELD(arg0, f32 *, 0x100));
                temp_f30_3 = fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f29_3 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 2) * temp_f30_3) + M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_D9C * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3)) + (M2C_FIELD(arg0, f32 *, 0x108) + lbl_12_rodata_D58));
                sp30 = 0;
                sp32 = -0x8000;
                sp34 = M2C_FIELD(arg0, s16 *, 0x134);
                fn_8001295C((s32) &sp1BC, (s32) &sp30, 0);
                fn_80013160(&spB4, arg0 + 0x124, &sp1BC);
                M2C_FIELD(arg0, s16 *, 0x13C) = (s16) (lbl_12_rodata_ED0 * lbl_80385AF8 * spB8);
                M2C_FIELD(arg0, s16 *, 0x13E) = (s16) -((lbl_12_rodata_ED0 * lbl_80385AF8 * spB4) - lbl_12_rodata_ED4);
                M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_12_rodata_DE0 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
                break;
            case 3:                                 /* switch 1 */
            case 4:                                 /* switch 1 */
                temp_f29_4 = lbl_12_rodata_DA8 * ((f32) (M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + 1) * lbl_12_rodata_EB0);
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f29_4 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1)) + M2C_FIELD(arg0, f32 *, 0x100));
                temp_f30_4 = fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f29_4 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 2) * temp_f30_4) + M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_D9C * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3)) + (M2C_FIELD(arg0, f32 *, 0x108) + lbl_12_rodata_DA8));
                sp28 = 0;
                sp2A = -0x8000;
                sp2C = M2C_FIELD(arg0, s16 *, 0x134);
                fn_8001295C((s32) &sp198, (s32) &sp28, 0);
                fn_80013160(&spA8, arg0 + 0x124, &sp198);
                M2C_FIELD(arg0, s16 *, 0x13C) = (s16) (lbl_12_rodata_ED0 * lbl_80385AF8 * spAC);
                M2C_FIELD(arg0, s16 *, 0x13E) = (s16) -((lbl_12_rodata_ED0 * lbl_80385AF8 * spA8) - lbl_12_rodata_ED4);
                M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_12_rodata_DE0 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
                break;
            case 5:                                 /* switch 1 */
                temp_f29_5 = lbl_12_rodata_DA8 * ((f32) (M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + 1) * lbl_12_rodata_EB0);
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f29_5 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1)) + M2C_FIELD(arg0, f32 *, 0x100));
                temp_f30_5 = fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f29_5 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 2) * temp_f30_5) + M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_D9C * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3)) + (M2C_FIELD(arg0, f32 *, 0x108) + lbl_12_rodata_DF0));
                sp20 = 0;
                sp22 = -0x8000;
                sp24 = M2C_FIELD(arg0, s16 *, 0x134);
                fn_8001295C((s32) &sp174, (s32) &sp20, 0);
                fn_80013160(&sp9C, arg0 + 0x124, &sp174);
                M2C_FIELD(arg0, s16 *, 0x13C) = (s16) (lbl_12_rodata_ED0 * lbl_80385AF8 * spA0);
                M2C_FIELD(arg0, s16 *, 0x13E) = (s16) -((lbl_12_rodata_ED0 * lbl_80385AF8 * sp9C) - lbl_12_rodata_ED4);
                M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_12_rodata_DE0 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
                break;
            case 6:                                 /* switch 1 */
                temp_f29_6 = lbl_12_rodata_DA8 * ((f32) (M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + 1) * lbl_12_rodata_EB0);
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f29_6 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1)) + M2C_FIELD(arg0, f32 *, 0x100));
                temp_f30_6 = fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f29_6 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 2) * temp_f30_6) + M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_D80 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3)) + (M2C_FIELD(arg0, f32 *, 0x108) + lbl_12_rodata_E44));
                sp18 = 0;
                sp1A = -0x8000;
                sp1C = M2C_FIELD(arg0, s16 *, 0x134);
                fn_8001295C((s32) &sp150, (s32) &sp18, 0);
                fn_80013160(&sp90, arg0 + 0x124, &sp150);
                M2C_FIELD(arg0, s16 *, 0x13C) = (s16) (lbl_12_rodata_ED0 * lbl_80385AF8 * sp94);
                M2C_FIELD(arg0, s16 *, 0x13E) = (s16) -((lbl_12_rodata_ED0 * lbl_80385AF8 * sp90) - lbl_12_rodata_ED4);
                M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_12_rodata_DE0 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
                break;
            case 7:                                 /* switch 1 */
            case 8:                                 /* switch 1 */
                temp_f29_7 = lbl_12_rodata_DA8 * ((f32) (M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + 1) * lbl_12_rodata_EB0);
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f29_7 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1)) + M2C_FIELD(arg0, f32 *, 0x100));
                temp_f30_7 = fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f29_7 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 2) * temp_f30_7) + M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_D80 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3)) + (M2C_FIELD(arg0, f32 *, 0x108) + lbl_12_rodata_DA8));
                sp10 = 0;
                sp12 = -0x8000;
                sp14 = M2C_FIELD(arg0, s16 *, 0x134);
                fn_8001295C((s32) &sp12C, (s32) &sp10, 0);
                fn_80013160(&sp84, arg0 + 0x124, &sp12C);
                M2C_FIELD(arg0, s16 *, 0x13C) = (s16) (lbl_12_rodata_ED0 * lbl_80385AF8 * sp88);
                M2C_FIELD(arg0, s16 *, 0x13E) = (s16) -((lbl_12_rodata_ED0 * lbl_80385AF8 * sp84) - lbl_12_rodata_ED4);
                M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_12_rodata_DE0 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
                break;
            case 9:                                 /* switch 1 */
                sp70 = 0;
                sp72 = -0x8000;
                sp74 = M2C_FIELD(arg0, s16 *, 0x134);
                fn_8001295C((s32) &sp258, (s32) &sp70, 0);
                fn_800131C4(&spE4, (u8 *)&lbl_12_data_D68 + 0x1D4 + (M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x1C4), s16 *, 0x19E) * 0xC), &sp258);
                temp_r4_2 = (u8 *)&lbl_12_bss_70 + 0x264;
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) (M2C_FIELD(&lbl_12_bss_70, f32 *, 0x264) - spE4);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(temp_r4_2, f32 *, 4) - spE8);
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(temp_r4_2, f32 *, 8) - spEC);
                M2C_FIELD(arg0, s16 *, 0x13C) = 0;
                M2C_FIELD(arg0, s16 *, 0x13E) = -0x8000;
                break;
            case 10:                                /* switch 1 */
                temp_f29_8 = lbl_12_rodata_E44 * ((f32) (M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + 1) * lbl_12_rodata_EB0);
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f29_8 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1)) + M2C_FIELD(arg0, f32 *, 0x100));
                temp_f30_8 = fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 1);
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f29_8 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 2) * temp_f30_8) + M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_D80 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3)) + (M2C_FIELD(arg0, f32 *, 0x108) + lbl_12_rodata_DA8));
                sp8 = 0;
                spA = -0x8000;
                spC = M2C_FIELD(arg0, s16 *, 0x134);
                fn_8001295C((s32) &sp108, (s32) &sp8, 0);
                fn_80013160(&sp78, arg0 + 0x124, &sp108);
                M2C_FIELD(arg0, s16 *, 0x13C) = (s16) (lbl_12_rodata_ED0 * lbl_80385AF8 * sp7C);
                M2C_FIELD(arg0, s16 *, 0x13E) = (s16) -((lbl_12_rodata_ED0 * lbl_80385AF8 * sp78) - lbl_12_rodata_ED4);
                M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_12_rodata_DE0 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
                break;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) (lbl_12_rodata_DDC + M2C_FIELD(arg0, f32 *, 0x108));
            M2C_FIELD(arg0, s16 *, 0x13C) = 0;
            M2C_FIELD(arg0, s16 *, 0x13E) = -0x8000;
            M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_12_rodata_DFC * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
        }
        temp_f1 = lbl_12_rodata_DB0 * temp_f31;
        spE4 = M2C_FIELD(arg0, f32 *, 0x10C) - M2C_FIELD(arg0, f32 *, 0x118);
        *((s32 *) &var_f5) = temp_f1;
        spE8 = M2C_FIELD(arg0, f32 *, 0x110) - M2C_FIELD(arg0, f32 *, 0x11C);
        spEC = M2C_FIELD(arg0, f32 *, 0x114) - M2C_FIELD(arg0, f32 *, 0x120);
        temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x174);
        if (((temp_r3_2 == 0)) || (temp_r3_2 == 1)) {
            var_f5 *= lbl_12_rodata_E64;
        }
        temp_f2 = lbl_12_rodata_DBC * temp_f31;
        M2C_FIELD(arg0, f32 *, 0x124) = (f32) ((spE4 * var_f5) + M2C_FIELD(arg0, f32 *, 0x124));
        M2C_FIELD(arg0, f32 *, 0x128) = (f32) ((spE8 * var_f5) + M2C_FIELD(arg0, f32 *, 0x128));
        M2C_FIELD(arg0, f32 *, 0x12C) = (f32) ((spEC * var_f5) + M2C_FIELD(arg0, f32 *, 0x12C));
        temp_f3 = M2C_FIELD(arg0, f32 *, 0x124);
        M2C_FIELD(arg0, f32 *, 0x124) = (f32) ((temp_f3 * temp_f2) + temp_f3);
        temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x128) = (f32) ((temp_f3_2 * temp_f2) + temp_f3_2);
        temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x12C);
        M2C_FIELD(arg0, f32 *, 0x12C) = (f32) ((temp_f3_3 * temp_f2) + temp_f3_3);
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) + M2C_FIELD(arg0, f32 *, 0x124));
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + M2C_FIELD(arg0, f32 *, 0x128));
        M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x120) + M2C_FIELD(arg0, f32 *, 0x12C));
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x13C) - M2C_FIELD(arg0, s16 *, 0x130);
        sp70 = temp_r0_2;
        sp72 = M2C_FIELD(arg0, s16 *, 0x13E) - M2C_FIELD(arg0, s16 *, 0x132);
        sp74 = M2C_FIELD(arg0, s16 *, 0x140) - M2C_FIELD(arg0, s16 *, 0x134);
        M2C_FIELD(arg0, s16 *, 0x136) = (s16) (((f32) temp_r0_2 * temp_f1) + (f32) M2C_FIELD(arg0, s16 *, 0x136));
        M2C_FIELD(arg0, s16 *, 0x138) = (s16) (((f32) sp72 * temp_f1) + (f32) M2C_FIELD(arg0, s16 *, 0x138));
        sp300 = 0x43300000;
        M2C_FIELD(arg0, s16 *, 0x13A) = (s16) (((f32) sp74 * temp_f1) + (f32) M2C_FIELD(arg0, s16 *, 0x13A));
        temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x136);
        M2C_FIELD(arg0, s16 *, 0x136) = (s16) (((f32) temp_r0_3 * temp_f2) + (f32) temp_r0_3);
        temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x138);
        M2C_FIELD(arg0, s16 *, 0x138) = (s16) (((f32) temp_r0_4 * temp_f2) + (f32) temp_r0_4);
        temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x13A);
        sp304 = temp_r0_5 ^ 0x80000000;
        M2C_FIELD(arg0, s16 *, 0x13A) = (s16) (((f32) temp_r0_5 * temp_f2) + (f32) temp_r0_5);
        M2C_FIELD(arg0, s16 *, 0x130) = (s16) (M2C_FIELD(arg0, s16 *, 0x130) + M2C_FIELD(arg0, s16 *, 0x136));
        M2C_FIELD(arg0, s16 *, 0x132) = (s16) (M2C_FIELD(arg0, s16 *, 0x132) + M2C_FIELD(arg0, s16 *, 0x138));
        M2C_FIELD(arg0, s16 *, 0x134) = (s16) (M2C_FIELD(arg0, s16 *, 0x134) + M2C_FIELD(arg0, s16 *, 0x13A));
        fn_800139B8((s32) (arg0 + 0x144), (s32) (arg0 + 0x130), 0, (s32) (arg0 + 0x118));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x118);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x11C);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s16 *, 0x130);
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s16 *, 0x132);
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s16 *, 0x134);
        fn_80011CCC(arg0 + 0x40, arg0 + 0x144);
        temp_r0_6 = M2C_FIELD(arg0, s16 *, 0x174);
        if ((u32) temp_r0_6 <= 0xDU) {
            switch (temp_r0_6) {                    /* switch 2 */
            case 0:                                 /* switch 2 */
                M2C_FIELD(arg0, s32 *, 0x194) = 0;
                fn_800FCD0C(1);
                if (M2C_FIELD(arg0, f32 *, 0x120) < (lbl_12_rodata_DF0 + M2C_FIELD(arg0, f32 *, 0x108))) {
                    M2C_FIELD(arg0, s16 *, 0x174) = 1;
                    M2C_FIELD(arg0, s32 *, 0x180) = 0x1A400;
                }
                goto block_143;
            case 1:                                 /* switch 2 */
                M2C_FIELD(arg0, s32 *, 0x194) = 0;
                if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A4), s16 *, 0x322) = 1;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A8), s16 *, 0x322) = 1;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), s16 *, 0x322) = 1;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B0), s16 *, 0x322) = 1;
                    M2C_FIELD(arg0, s32 *, 0x180) = 0x12C00;
                    M2C_FIELD(arg0, s16 *, 0x174) = 2;
                    fn_800FCD0C(1);
                }
                goto block_143;
            case 2:                                 /* switch 2 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                    M2C_FIELD(arg0, s32 *, 0x180) = 0x4B000;
                    M2C_FIELD(arg0, s16 *, 0x174) = 3;
                    temp_r26 = fn_80015AFC(4) << 8;
                    spE4 = lbl_12_rodata_E44 * fn_8015EFD0(temp_r26);
                    temp_f1_2 = fn_8015F068(temp_r26);
                    sp70 = 0;
                    sp72 = 0;
                    spEC = lbl_12_rodata_EDC;
                    spE8 = lbl_12_rodata_E44 * temp_f1_2;
                    sp74 = 0;
                }
                goto block_143;
            case 3:                                 /* switch 2 */
                temp_r5 = (u8 *)&lbl_12_data_D68 + 0xBC;
                if ((1 << 0) & (s8) *(temp_r5 + ((lbl_80385C90 * 8) + M2C_FIELD(arg0, s16 *, 0x1A2)))) {
                    temp_r4_3 = M2C_FIELD(arg0, void **, 0x1A4);
                    M2C_FIELD(temp_r4_3, s16 *, 0x324) = (s16) (M2C_FIELD(temp_r4_3, s16 *, 0x324) + 1);
                }
                if ((1 * 2) & (s8) *(temp_r5 + ((lbl_80385C90 * 8) + M2C_FIELD(arg0, s16 *, 0x1A2)))) {
                    temp_r4_4 = M2C_FIELD(arg0, void **, 0x1A8);
                    M2C_FIELD(temp_r4_4, s16 *, 0x324) = (s16) (M2C_FIELD(temp_r4_4, s16 *, 0x324) + 1);
                }
                if ((1 * 4) & (s8) *(temp_r5 + ((lbl_80385C90 * 8) + M2C_FIELD(arg0, s16 *, 0x1A2)))) {
                    temp_r4_5 = M2C_FIELD(arg0, void **, 0x1AC);
                    M2C_FIELD(temp_r4_5, s16 *, 0x324) = (s16) (M2C_FIELD(temp_r4_5, s16 *, 0x324) + 1);
                }
                if ((1 * 8) & (s8) *(temp_r5 + ((lbl_80385C90 * 8) + M2C_FIELD(arg0, s16 *, 0x1A2)))) {
                    temp_r4_6 = M2C_FIELD(arg0, void **, 0x1B0);
                    M2C_FIELD(temp_r4_6, s16 *, 0x324) = (s16) (M2C_FIELD(temp_r4_6, s16 *, 0x324) + 1);
                }
                M2C_FIELD(arg0, s16 *, 0x1A2) = (s16) (M2C_FIELD(arg0, s16 *, 0x1A2) + 1);
                M2C_FIELD(arg0, s16 *, 0x1A2) = (s16) (M2C_FIELD(arg0, s16 *, 0x1A2) & 7);
                M2C_FIELD(arg0, s32 *, 0x184) = 0xB400;
                M2C_FIELD(arg0, s16 *, 0x174) = 4;
                goto block_143;
            case 4:                                 /* switch 2 */
                var_r4 = 0;
                if ((s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B4), s16 *, 0x1C0) != 1) {
                    var_r4 = 1;
                }
                if ((s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B8), s16 *, 0x1C0) != 1) {
                    var_r4 = 1;
                }
                if ((s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1BC), s16 *, 0x1C0) != 1) {
                    var_r4 = 1;
                }
                if ((s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C0), s16 *, 0x1C0) != 1) {
                    var_r4 = 1;
                }
                if (var_r4 == 0) {
                    if ((void *) M2C_FIELD(&lbl_12_bss_70, void **, 0x260) != NULL) {
                        if ((s16) M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) == 1) {
                            var_r0 = M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB4) - 1;
                            if (var_r0 < 0) {
                                var_r0 = 0;
                            }
                            if (var_r0 > 2) {
                                var_r0 = 2;
                            }
                            fn_800C25B8(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0xDC + (var_r0 * 2)), s16 *, 0x18));
                            M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 2;
                            M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s32 *, 0xA4) = 0x7800;
                            M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s8 *, 0xB9) = 1;
                        } else {
                            M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 3;
                        }
                    }
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B4), s16 *, 0x1C0) = 2;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B8), s16 *, 0x1C0) = 2;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1BC), s16 *, 0x1C0) = 2;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C0), s16 *, 0x1C0) = 2;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A4), s16 *, 0x322) = 4;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A8), s16 *, 0x322) = 4;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), s16 *, 0x322) = 4;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B0), s16 *, 0x322) = 4;
                    temp_r28 = M2C_FIELD(arg0, u8 **, 0x1C4);
                    M2C_FIELD(temp_r28, s16 *, 0x19A) = 1;
                    fn_80094D18((s32) (temp_r28 + 0x144), 2, 4, 2, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    M2C_FIELD(temp_r28, s16 *, 0x19C) = 1;
                    M2C_FIELD(arg0, s32 *, 0x180) = 0x7800;
                    M2C_FIELD(arg0, s16 *, 0x174) = 6;
                    M2C_FIELD(arg0, s16 *, 0x178) = 0;
                    M2C_FIELD(arg0, s32 *, 0x194) = 0;
                } else if ((s32) M2C_FIELD(arg0, s32 *, 0x184) <= 0) {
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                        if ((void *) M2C_FIELD(&lbl_12_bss_70, void **, 0x260) != NULL) {
                            if ((s16) M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) == 1) {
                                var_r0_2 = M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB4) - 1;
                                if (var_r0_2 < 0) {
                                    var_r0_2 = 0;
                                }
                                if (var_r0_2 > 2) {
                                    var_r0_2 = 2;
                                }
                                fn_800C25B8(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0xDC + (var_r0_2 * 2)), s16 *, 0x18));
                                M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 2;
                                M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s32 *, 0xA4) = 0x7800;
                                M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s8 *, 0xB9) = 1;
                            } else {
                                M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 3;
                            }
                        }
                        M2C_FIELD(arg0, s32 *, 0x180) = 0x25800;
                        M2C_FIELD(arg0, s32 *, 0x184) = 0;
                        M2C_FIELD(arg0, s16 *, 0x174) = 5;
                    } else {
                        M2C_FIELD(arg0, s16 *, 0x174) = 3;
                    }
                }
                goto block_143;
            case 5:                                 /* switch 2 */
                M2C_FIELD(arg0, s32 *, 0x194) = 0;
                if ((s32) M2C_FIELD(arg0, s32 *, 0x184) <= 0) {
                    spE4 = lbl_12_rodata_D58;
                    spE8 = lbl_12_rodata_D58;
                    sp70 = 0;
                    sp72 = 0;
                    spEC = M2C_FIELD(arg0, f32 *, 0x120) - lbl_12_rodata_D9C;
                    sp74 = (fn_80015AFC(4) - 0x80) << 8;
                    temp_f29_9 = lbl_12_rodata_EE0 * (f32) fn_80015AFC(4) * lbl_12_rodata_EE4;
                    spE4 += temp_f29_9 * fn_8015EFD0((s32) sp74);
                    temp_f1_3 = fn_8015F068((s32) sp74);
                    sp68 = 0;
                    sp6A = 0;
                    spE8 += temp_f29_9 * temp_f1_3;
                    spD8 = lbl_12_rodata_D58;
                    spDC = lbl_12_rodata_D58;
                    spE0 = lbl_12_rodata_D58;
                    sp6C = 0;
                    spD8 = lbl_12_rodata_D58 * fn_8015EFD0((s32) sp74);
                    temp_f1_4 = fn_8015F068((s32) sp74);
                    sp68 = 0;
                    sp6A = 0;
                    spE0 = lbl_12_rodata_D58;
                    spDC = lbl_12_rodata_D58 * temp_f1_4;
                    sp6C = 0;
                    fn_12_29758(arg0, &spE4, &sp70, &spD8, &sp68, lbl_12_rodata_D58);
                    M2C_FIELD(arg0, s32 *, 0x184) = (s32) ((0x1E - ((M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + lbl_80385C90) * 2)) << 8);
                }
                if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                    M2C_FIELD(arg0, s32 *, 0x180) = 0x7800;
                    M2C_FIELD(arg0, s16 *, 0x174) = 2;
                }
                goto block_143;
            case 6:                                 /* switch 2 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                    temp_r0_7 = M2C_FIELD(arg0, s16 *, 0x178);
                    if (temp_r0_7 != 2) {
                        if (temp_r0_7 < 2) {
                            if (temp_r0_7 < 0) {
                                goto block_81;
                            }
                            goto block_76;
                        }
                        if (temp_r0_7 != 5) {
                            if (temp_r0_7 < 5) {
block_76:
                                if (fn_80015AFC(4) < 0xC0) {
                                    M2C_FIELD(arg0, s16 *, 0x174) = 9;
                                    temp_r5_2 = M2C_FIELD(arg0, u8 **, 0x1C4);
                                    M2C_FIELD(temp_r5_2, s16 *, 0x19E) = (s16) ((s32) (fn_80015AFC(4) * 3) >> 8);
                                    temp_r28_2 = M2C_FIELD(arg0, u8 **, 0x1C4);
                                    M2C_FIELD(temp_r28_2, s16 *, 0x19A) = 3;
                                    fn_80094B80((s32) (temp_r28_2 + 0x144), 5, (s32) temp_r5_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                                    M2C_FIELD(temp_r28_2, s16 *, 0x19C) = 1;
                                    fn_8009145C(0x56U, (u32) (M2C_FIELD(arg0, u8 **, 0x1C4) + 0x70), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_D54, lbl_12_rodata_D58);
                                } else {
                                    M2C_FIELD(arg0, s16 *, 0x174) = 0xA;
                                    temp_r28_3 = M2C_FIELD(arg0, u8 **, 0x1C4);
                                    M2C_FIELD(temp_r28_3, s16 *, 0x19A) = 4;
                                    fn_80094B80((s32) (temp_r28_3 + 0x144), 7, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                                    M2C_FIELD(temp_r28_3, s16 *, 0x19C) = 1;
                                }
                            } else {
block_81:
                                M2C_FIELD(arg0, s32 *, 0x180) = 0x7800;
                                M2C_FIELD(arg0, s16 *, 0x174) = 2;
                                temp_r28_4 = M2C_FIELD(arg0, u8 **, 0x1C4);
                                M2C_FIELD(temp_r28_4, s16 *, 0x19A) = 7;
                                fn_80094B80((s32) (temp_r28_4 + 0x144), 3, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                                M2C_FIELD(temp_r28_4, s16 *, 0x19C) = 1;
                                M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B4), s16 *, 0x1C0) = 5;
                                M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B8), s16 *, 0x1C0) = 5;
                                M2C_FIELD(M2C_FIELD(arg0, void **, 0x1BC), s16 *, 0x1C0) = 5;
                                M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C0), s16 *, 0x1C0) = 5;
                                M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A4), s16 *, 0x322) = 1;
                                M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A8), s16 *, 0x322) = 1;
                                M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), s16 *, 0x322) = 1;
                                M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B0), s16 *, 0x322) = 1;
                            }
                        } else {
                            goto block_79;
                        }
                    } else {
block_79:
                        M2C_FIELD(arg0, s32 *, 0x180) = 0x70800;
                        M2C_FIELD(arg0, s32 *, 0x184) = 0x2D00;
                        M2C_FIELD(arg0, s16 *, 0x174) = 7;
                        temp_r28_5 = M2C_FIELD(arg0, u8 **, 0x1C4);
                        M2C_FIELD(temp_r28_5, s16 *, 0x19A) = 5;
                        fn_80094B80((s32) (temp_r28_5 + 0x144), 8, 0x70000, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                        M2C_FIELD(temp_r28_5, s16 *, 0x19C) = 1;
                        temp_r26_2 = fn_80015AFC(4) << 8;
                        spE4 = lbl_12_rodata_E44 * fn_8015EFD0(temp_r26_2);
                        temp_f1_5 = fn_8015F068(temp_r26_2);
                        sp70 = 0;
                        sp72 = 0;
                        spEC = lbl_12_rodata_EDC;
                        spE8 = lbl_12_rodata_E44 * temp_f1_5;
                        sp74 = 0;
                        temp_r0_8 = M2C_FIELD(arg0, s16 *, 0x1A0);
                        if (temp_r0_8 < 3) {
                            fn_12_29474(arg0, &spE4, &sp70, (s8) *((u8 *)&lbl_12_data_D68 + 0xFC + temp_r0_8));
                            M2C_FIELD(arg0, s16 *, 0x1A0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1A0) + 1);
                        }
                    }
                    M2C_FIELD(arg0, s16 *, 0x178) = (s16) (M2C_FIELD(arg0, s16 *, 0x178) + 1);
                }
                goto block_143;
            case 9:                                 /* switch 2 */
                if ((s16) M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x1C4), s16 *, 0x19A) == 2) {
                    M2C_FIELD(arg0, s32 *, 0x180) = 0x7800;
                    M2C_FIELD(arg0, s16 *, 0x174) = 6;
                }
                goto block_143;
            case 10:                                /* switch 2 */
                if ((s16) M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x1C4), s16 *, 0x19A) == 2) {
                    M2C_FIELD(arg0, s32 *, 0x180) = 0x7800;
                    M2C_FIELD(arg0, s16 *, 0x174) = 6;
                }
                goto block_143;
            case 7:                                 /* switch 2 */
                temp_r5_3 = (u8 *)&lbl_12_data_D68 + 0xBC;
                if ((1 << 0) & (s8) *(temp_r5_3 + ((lbl_80385C90 * 8) + M2C_FIELD(arg0, s16 *, 0x1A2)))) {
                    temp_r4_7 = M2C_FIELD(arg0, void **, 0x1B4);
                    M2C_FIELD(temp_r4_7, s16 *, 0x1C4) = (s16) (M2C_FIELD(temp_r4_7, s16 *, 0x1C4) + 1);
                }
                if ((1 * 2) & (s8) *(temp_r5_3 + ((lbl_80385C90 * 8) + M2C_FIELD(arg0, s16 *, 0x1A2)))) {
                    temp_r4_8 = M2C_FIELD(arg0, void **, 0x1B8);
                    M2C_FIELD(temp_r4_8, s16 *, 0x1C4) = (s16) (M2C_FIELD(temp_r4_8, s16 *, 0x1C4) + 1);
                }
                if ((1 * 4) & (s8) *(temp_r5_3 + ((lbl_80385C90 * 8) + M2C_FIELD(arg0, s16 *, 0x1A2)))) {
                    temp_r4_9 = M2C_FIELD(arg0, void **, 0x1BC);
                    M2C_FIELD(temp_r4_9, s16 *, 0x1C4) = (s16) (M2C_FIELD(temp_r4_9, s16 *, 0x1C4) + 1);
                }
                if ((1 * 8) & (s8) *(temp_r5_3 + ((lbl_80385C90 * 8) + M2C_FIELD(arg0, s16 *, 0x1A2)))) {
                    temp_r4_10 = M2C_FIELD(arg0, void **, 0x1C0);
                    M2C_FIELD(temp_r4_10, s16 *, 0x1C4) = (s16) (M2C_FIELD(temp_r4_10, s16 *, 0x1C4) + 1);
                }
                M2C_FIELD(arg0, s16 *, 0x1A2) = (s16) (M2C_FIELD(arg0, s16 *, 0x1A2) + 1);
                M2C_FIELD(arg0, s16 *, 0x1A2) = (s16) (M2C_FIELD(arg0, s16 *, 0x1A2) & 7);
                M2C_FIELD(arg0, s32 *, 0x184) = 0x2D00;
                M2C_FIELD(arg0, s16 *, 0x174) = 8;
                goto block_143;
            case 8:                                 /* switch 2 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x184) <= 0) {
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                        M2C_FIELD(arg0, s32 *, 0x180) = 0x7800;
                        M2C_FIELD(arg0, s16 *, 0x174) = 6;
                        if ((void *) M2C_FIELD(&lbl_12_bss_70, void **, 0x260) != NULL) {
                            if ((s16) M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) == 1) {
                                var_r0_3 = M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB4) - 1;
                                if (var_r0_3 < 0) {
                                    var_r0_3 = 0;
                                }
                                if (var_r0_3 > 2) {
                                    var_r0_3 = 2;
                                }
                                fn_800C25B8(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0xDC + (var_r0_3 * 2)), s16 *, 0x18));
                                M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 2;
                                M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s32 *, 0xA4) = 0x7800;
                                M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s8 *, 0xB9) = 1;
                            } else {
                                M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 3;
                            }
                        }
                        temp_r28_6 = M2C_FIELD(arg0, u8 **, 0x1C4);
                        M2C_FIELD(temp_r28_6, s16 *, 0x19A) = 6;
                        fn_80094B80((s32) (temp_r28_6 + 0x144), 0xA, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                        M2C_FIELD(temp_r28_6, s16 *, 0x19C) = 1;
                    } else {
                        M2C_FIELD(arg0, s16 *, 0x174) = 7;
                    }
                }
                goto block_143;
            case 11:                                /* switch 2 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                    M2C_FIELD(arg0, s16 *, 0x17C) = (s16) (M2C_FIELD(arg0, s16 *, 0x17C) - 0x2328);
                    if ((s16) M2C_FIELD(arg0, s16 *, 0x17C) < 0) {
                        M2C_FIELD(arg0, s16 *, 0x17C) = 0;
                    }
                    M2C_FIELD(arg0, s32 *, 0x180) = 0x7800;
                    M2C_FIELD(arg0, s16 *, 0x174) = 2;
                    if ((void *) M2C_FIELD(&lbl_12_bss_70, void **, 0x260) != NULL) {
                        if ((s16) M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) == 1) {
                            var_r0_4 = M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB4) - 1;
                            if (var_r0_4 < 0) {
                                var_r0_4 = 0;
                            }
                            if (var_r0_4 > 2) {
                                var_r0_4 = 2;
                            }
                            fn_800C25B8(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0xDC + (var_r0_4 * 2)), s16 *, 0x18));
                            M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 2;
                            M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s32 *, 0xA4) = 0x7800;
                            M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s8 *, 0xB9) = 1;
                        } else {
                            M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 3;
                        }
                    }
                    temp_r28_7 = M2C_FIELD(arg0, u8 **, 0x1C4);
                    M2C_FIELD(temp_r28_7, s16 *, 0x19A) = 7;
                    fn_80094B80((s32) (temp_r28_7 + 0x144), 3, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    M2C_FIELD(temp_r28_7, s16 *, 0x19C) = 1;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B4), s16 *, 0x1C0) = 5;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B8), s16 *, 0x1C0) = 5;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1BC), s16 *, 0x1C0) = 5;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C0), s16 *, 0x1C0) = 5;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A4), s16 *, 0x322) = 1;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A8), s16 *, 0x322) = 1;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), s16 *, 0x322) = 1;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1B0), s16 *, 0x322) = 1;
                    M2C_FIELD(arg0, s16 *, 0x17E) = 0;
                    if ((s16) M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) < 3) {
                        M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) = (s16) (M2C_FIELD(&lbl_12_bss_70, s16 *, 0x270) + 1);
                    }
                }
                goto block_143;
            case 12:                                /* switch 2 */
                if ((void *) M2C_FIELD(&lbl_12_bss_70, void **, 0x260) != NULL) {
                    if ((s16) M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) == 1) {
                        var_r0_5 = M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB4) - 1;
                        if (var_r0_5 < 0) {
                            var_r0_5 = 0;
                        }
                        if (var_r0_5 > 2) {
                            var_r0_5 = 2;
                        }
                        fn_800C25B8(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0xDC + (var_r0_5 * 2)), s16 *, 0x18));
                        M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 2;
                        M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s32 *, 0xA4) = 0x7800;
                        M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s8 *, 0xB9) = 1;
                    } else {
                        M2C_FIELD(M2C_FIELD(&lbl_12_bss_70, void **, 0x260), s16 *, 0xB2) = 3;
                    }
                }
                if ((s16) M2C_FIELD(arg0, s16 *, 0x19E) == 0) {
                    if (fn_80015AFC(0) < 0x10) {
                        spE4 = lbl_12_rodata_E48 * (f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98;
                        spE8 = lbl_12_rodata_E48 * (f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98;
                        temp_f3_4 = (f32) (fn_80015AFC(0) - 0x80);
                        temp_f2_2 = lbl_12_rodata_E48 * temp_f3_4;
                        spEC = (temp_f2_2 * lbl_12_rodata_D98) + lbl_12_rodata_EDC;
                        fn_80013454(lbl_12_rodata_D98, temp_f2_2, temp_f3_4, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                        fn_800D335C((u32) &sp60, 0U, 0U, 0x235U, (u32) &spE4, 0U, 0U, 1U, (lbl_12_rodata_DC0 * (f32) fn_80015AFC(0)) + lbl_12_rodata_D80);
                        __m2c_bw1 = (fn_8009145C(0x81U, (u32) &spE4, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_D54, lbl_12_rodata_D58));
                        fn_800969D0(0x18U, (u32) &spE4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), (*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    }
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if ((f32) M2C_FIELD(arg0, s32 *, 0x180) == lbl_12_rodata_EE8) {
                        spE4 = lbl_12_rodata_D58;
                        spE8 = lbl_12_rodata_D58;
                        spEC = lbl_12_rodata_D58;
                        fn_800D335C((u32) &sp58, (u32) (arg0 + 0x1C8), (u32) arg0, 0x232U, (u32) &spE4, 0U, 0U, 1U, lbl_12_rodata_E44);
                        M2C_FIELD(arg0, s16 *, 0x19E) = 1;
                    }
                }
                temp_r3_3 = M2C_FIELD(arg0, u32 **, 0x1C8);
                var_r4_2 = 0;
                if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(arg0, u32 *, 0x1CC))) {
                    var_r4_2 = 1;
                }
                if (var_r4_2 != 0) {
                    sp50 = M2C_FIELD(arg0, u32 **, 0x1C8);
                    sp54 = M2C_FIELD(arg0, u32 *, 0x1CC);
                    fn_800D2EF8(&sp50, (s32) (arg0 + 0x40));
                }
                if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                    temp_r3_4 = M2C_FIELD(arg0, u8 **, 0x1C4);
                    spE4 = M2C_FIELD(temp_r3_4, f32 *, 0x80);
                    spE8 = M2C_FIELD(temp_r3_4, f32 *, 0x84);
                    spEC = M2C_FIELD(temp_r3_4, f32 *, 0x88);
                    sp70 = (s16) M2C_FIELD(temp_r3_4, s32 *, 0x90);
                    sp72 = (s16) M2C_FIELD(temp_r3_4, s32 *, 0x94);
                    sp74 = (s16) M2C_FIELD(temp_r3_4, s32 *, 0x98);
                    fn_12_2A6B0(M2C_FIELD(arg0, s32 *, 0x10), &spE4, arg0 + 0x100, &sp70);
                    fn_8009145C(0x85U, (u32) (arg0 + 0x118), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_D54, lbl_12_rodata_D58);
                    fn_800D335C((u32) &sp48, 0U, 0U, 0x233U, (u32) (arg0 + 0x118), 0U, 0U, 1U, lbl_12_rodata_E44);
                    M2C_FIELD(arg0, s32 *, 0x180) = 0xB400;
                    M2C_FIELD(arg0, s16 *, 0x174) = 0xD;
                }
                goto block_143;
            case 13:                                /* switch 2 */
                if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                    return;
                }
                goto block_143;
            }
        } else {
block_143:
            temp_r3_5 = M2C_FIELD(arg0, s16 *, 0xDE);
            if (temp_r3_5 <= 0) {
                if ((s16) M2C_FIELD(arg0, s16 *, 0x174) < 0xC) {
                    M2C_FIELD(arg0, s16 *, 0x17E) = 1;
                    M2C_FIELD(arg0, s16 *, 0x174) = 0xC;
                    fn_80091E9C(0x7CU, 0x80U, 0U, 0U, lbl_12_rodata_D54, lbl_12_rodata_D58);
                    temp_r28_8 = M2C_FIELD(arg0, u8 **, 0x1C4);
                    M2C_FIELD(temp_r28_8, s16 *, 0x19A) = 9;
                    fn_80094B80((s32) (temp_r28_8 + 0x144), 0xC, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                    M2C_FIELD(temp_r28_8, s16 *, 0x19C) = 1;
                    var_r30 = arg0;
                    var_r26 = 0;
                    M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x1C4), s16 *, 0x1D0) = 1;
                    M2C_FIELD(arg0, s32 *, 0x180) = 0x12C00;
                    do {
                        if (fn_80015AFC(4) < 0x80) {
                            temp_r3_6 = M2C_FIELD(var_r30, void **, 0x1A4);
                            if ((s16) M2C_FIELD(temp_r3_6, s16 *, 0x326) == 0) {
                                M2C_FIELD(temp_r3_6, s16 *, 0x326) = 1;
                            }
                            M2C_FIELD(M2C_FIELD(var_r30, void **, 0x1A4), s16 *, 0x322) = 6;
                            M2C_FIELD(M2C_FIELD(var_r30, void **, 0x1A4), s16 *, 0x328) = 1;
                        }
                        var_r26 += 1;
                        var_r30 += 4;
                    } while (var_r26 < 4);
                    var_r30_2 = arg0;
                    var_r26_2 = 0;
                    do {
                        if (fn_80015AFC(4) < 0x80) {
                            M2C_FIELD(M2C_FIELD(var_r30_2, void **, 0x1B4), s16 *, 0x1C0) = 7;
                            M2C_FIELD(M2C_FIELD(var_r30_2, void **, 0x1B4), s16 *, 0x1C8) = 1;
                        }
                        var_r26_2 += 1;
                        var_r30_2 += 4;
                    } while (var_r26_2 < 4);
                    var_r30_3 = arg0;
                    var_r28 = 0;
                    do {
                        if (fn_80015AFC(4) < 0x80) {
                            *(arg0 + (var_r28 + 0x202)) = 0;
                            fn_800139B8((s32) &sp228, (s32) (var_r30_3 + 0x1D0), 0, (s32) ((u8 *)&lbl_12_data_D68 + 0x98 + 0xC));
                            fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                            temp_r3_7 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
                            if (temp_r3_7 != 0) {
                                M2C_FIELD(temp_r3_7, s16 *, 0xE) = 0x110;
                                M2C_FIELD(temp_r3_7, void **, 0x1C) = &lbl_12_rodata_E74;
                                M2C_FIELD(temp_r3_7, void **, 0x20) = &fn_12_20C00;
                                M2C_FIELD(temp_r3_7, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_7, u16 *, 6) | 1);
                                M2C_FIELD(temp_r3_7, void **, 0x2C) = &fn_12_20BD0;
                                M2C_FIELD(temp_r3_7, void **, 0x28) = &fn_12_20BCC;
                                M2C_FIELD(temp_r3_7, s32 *, 0x104) = 0x7800;
                                M2C_FIELD(temp_r3_7, f32 *, 0x108) = (f32) lbl_12_rodata_D54;
                                M2C_FIELD(temp_r3_7, s16 *, 0x102) = 0x165F;
                                fn_8001475C(temp_r3_7 + 0xCC, &sp228, 0x7800, &fn_12_20BCC, &fn_12_20BD0);
                                temp_f30_9 = sp250 - sp250;
                                temp_f29_10 = sp24C - sp24C;
                                temp_f31_2 = sp254 - sp254;
                                temp_f1_6 = (temp_f31_2 * temp_f31_2) + ((temp_f29_10 * temp_f29_10) + (temp_f30_9 * temp_f30_9));
                                if (temp_f1_6 > lbl_12_rodata_D58) {
                                    temp_f1_7 = (f32) __frsqrte(temp_f1_6) * lbl_12_rodata_D4C;
                                    temp_f29_11 = temp_f29_10 * temp_f1_7;
                                    temp_f30_10 = temp_f30_9 * temp_f1_7;
                                    temp_f31_3 = temp_f31_2 * temp_f1_7;
                                    M2C_FIELD(temp_r3_7, f32 *, 0xC0) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f29_11);
                                    M2C_FIELD(temp_r3_7, f32 *, 0xC4) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f30_10);
                                    M2C_FIELD(temp_r3_7, f32 *, 0xC8) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f31_3);
                                } else {
                                    M2C_FIELD(temp_r3_7, f32 *, 0xC0) = (f32) lbl_12_rodata_D58;
                                    M2C_FIELD(temp_r3_7, f32 *, 0xC4) = (f32) lbl_12_rodata_D58;
                                    M2C_FIELD(temp_r3_7, f32 *, 0xC8) = (f32) lbl_12_rodata_D58;
                                }
                                M2C_FIELD(temp_r3_7, s16 *, 0xFC) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                                M2C_FIELD(temp_r3_7, s16 *, 0xFE) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                                M2C_FIELD(temp_r3_7, s16 *, 0x100) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                            }
                            if (temp_r3_7 != 0) {
                                temp_f4 = lbl_12_rodata_EEC * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3);
                                M2C_FIELD(temp_r3_7, f32 *, 0xC0) = (f32) ((sp228 * temp_f4) + M2C_FIELD(temp_r3_7, f32 *, 0xC0));
                                M2C_FIELD(temp_r3_7, f32 *, 0xC4) = (f32) ((sp22C * temp_f4) + M2C_FIELD(temp_r3_7, f32 *, 0xC4));
                                M2C_FIELD(temp_r3_7, f32 *, 0xC8) = (f32) ((sp230 * temp_f4) + M2C_FIELD(temp_r3_7, f32 *, 0xC8));
                                M2C_FIELD(temp_r3_7, f32 *, 0xC0) = (f32) ((sp234 * lbl_12_rodata_D4C) + M2C_FIELD(temp_r3_7, f32 *, 0xC0));
                                M2C_FIELD(temp_r3_7, f32 *, 0xC4) = (f32) ((sp238 * lbl_12_rodata_D4C) + M2C_FIELD(temp_r3_7, f32 *, 0xC4));
                                M2C_FIELD(temp_r3_7, f32 *, 0xC8) = (f32) ((sp23C * lbl_12_rodata_D4C) + M2C_FIELD(temp_r3_7, f32 *, 0xC8));
                            }
                        }
                        var_r28 += 1;
                        var_r30_3 += 6;
                    } while (var_r28 < 8);
                }
            } else if ((temp_r3_5 <= (s16) M2C_FIELD(arg0, s16 *, 0x17C)) && ((s16) M2C_FIELD(arg0, s16 *, 0x174) != 0xB)) {
                M2C_FIELD(arg0, s16 *, 0x17E) = 1;
                M2C_FIELD(arg0, s16 *, 0x174) = 0xB;
                temp_r28_9 = M2C_FIELD(arg0, u8 **, 0x1C4);
                M2C_FIELD(temp_r28_9, s16 *, 0x19A) = 8;
                fn_80094B80((s32) (temp_r28_9 + 0x144), 0xB, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
                M2C_FIELD(temp_r28_9, s16 *, 0x19C) = 1;
                M2C_FIELD(arg0, s32 *, 0x180) = 0x7800;
            }
            if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
                fn_8008A6F4(arg0 + 0x118, (s32) &lbl_12_rodata_EE0);
            }
            temp_r4_11 = M2C_FIELD(arg0, s32 *, 0x180);
            if (temp_r4_11 > 0) {
                M2C_FIELD(arg0, s32 *, 0x180) = (s32) (temp_r4_11 - lbl_80385AFC);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x180) <= 0) {
                    M2C_FIELD(arg0, s32 *, 0x180) = 0;
                }
            }
            temp_r4_12 = M2C_FIELD(arg0, s32 *, 0x184);
            if (temp_r4_12 > 0) {
                M2C_FIELD(arg0, s32 *, 0x184) = (s32) (temp_r4_12 - lbl_80385AFC);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x184) <= 0) {
                    M2C_FIELD(arg0, s32 *, 0x184) = 0;
                }
            }
            M2C_FIELD(arg0, s32 *, 0x188) = (s32) (M2C_FIELD(arg0, s32 *, 0x188) + lbl_80385AFC);
            fn_8001FDE0(arg0);
            temp_r4_13 = M2C_FIELD(arg0, s32 *, 0x194);
            if (temp_r4_13 < 0xE1000) {
                M2C_FIELD(arg0, s32 *, 0x194) = (s32) (temp_r4_13 + lbl_80385AFC);
            }
            if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
                var_r30_4 = 0;
                temp_f30_11 = lbl_12_rodata_D54;
                var_r28_2 = 0;
                temp_f31_4 = lbl_12_rodata_EF0;
                var_r29 = arg0;
                M2C_FIELD(arg0, s16 *, 0x200) = (s16) (lbl_12_rodata_E20 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x188) >> 3));
                do {
                    var_r30_4 += 1;
                    temp_f0_2 = temp_f31_4 * (temp_f30_11 - fn_8015EFD0((M2C_FIELD(arg0, s32 *, 0x188) * 4) + var_r28_2));
                    var_r28_2 += 0x8000;
                    M2C_FIELD(var_r29, s16 *, 0x1D0) = (s16) temp_f0_2;
                    var_r29 += 6;
                } while (var_r30_4 < 8);
            } else {
                temp_r3_8 = M2C_FIELD(arg0, s16 *, 0x200);
                M2C_FIELD(arg0, s16 *, 0x200) = (s16) -((lbl_12_rodata_D7C * (f32) temp_r3_8 * lbl_80385B00) - (f32) temp_r3_8);
            }
            M2C_FIELD(arg0, s16 *, 0x1D4) = (s16) (M2C_FIELD(arg0, s16 *, 0x1D4) + M2C_FIELD(arg0, s16 *, 0x200));
            M2C_FIELD(arg0, s16 *, 0x1DA) = (s16) (M2C_FIELD(arg0, s16 *, 0x1DA) + M2C_FIELD(arg0, s16 *, 0x200));
            M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E0) + M2C_FIELD(arg0, s16 *, 0x200));
            M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E6) + M2C_FIELD(arg0, s16 *, 0x200));
            M2C_FIELD(arg0, s16 *, 0x1EC) = (s16) (M2C_FIELD(arg0, s16 *, 0x1EC) + M2C_FIELD(arg0, s16 *, 0x200));
            M2C_FIELD(arg0, s16 *, 0x1F2) = (s16) (M2C_FIELD(arg0, s16 *, 0x1F2) + M2C_FIELD(arg0, s16 *, 0x200));
            M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) (M2C_FIELD(arg0, s16 *, 0x1F8) + M2C_FIELD(arg0, s16 *, 0x200));
            temp_r4_14 = M2C_FIELD(arg0, s16 *, 0x1FE);
            M2C_FIELD(arg0, s16 *, 0x1FE) = (s16) (temp_r4_14 + M2C_FIELD(arg0, s16 *, 0x200));
            fn_12_1F604(arg0, temp_r4_14);
            temp_r9 = M2C_FIELD(arg0, s16 *, 0x174);
            spF0 = M2C_FIELD(&lbl_12_rodata_D34, s32 *, 0);
            spF4 = M2C_FIELD(&lbl_12_rodata_D34, s32 *, 4);
            spF8 = M2C_FIELD(&lbl_12_rodata_D34, s32 *, 8);
            spFC = M2C_FIELD(&lbl_12_rodata_D34, s32 *, 0xC);
            sp100 = M2C_FIELD(&lbl_12_rodata_D34, s32 *, 0x10);
            sp104 = M2C_FIELD(&lbl_12_rodata_D34, s32 *, 0x14);
            if ((temp_r9 >= 6) && (temp_r9 <= 0xA)) {
                temp_r4_15 = M2C_FIELD(arg0, s32 *, 0x190);
                if (temp_r4_15 <= 0) {
                    var_r28_3 = (s32) -((lbl_12_rodata_D50 * (f32) M2C_FIELD(arg0, s16 *, 0xDE) * __fres((f32) M2C_FIELD(arg0, s16 *, 0x17A))) - lbl_12_rodata_D4C);
                    if (var_r28_3 > 2) {
                        var_r28_3 = 2;
                    }
                    if (var_r28_3 < 0) {
                        var_r28_3 = 0;
                    }
                    fn_80091E9C((u32) *(&spF0 + ((var_r28_3 * 8) + ((fn_80015AFC(0) * 2) & 6))), 0x80U, 0U, 0U, lbl_12_rodata_D54, lbl_12_rodata_D58);
                    M2C_FIELD(arg0, s32 *, 0x190) = (s32) ((fn_80015AFC(4) + 0x384) << 8);
                } else {
                    M2C_FIELD(arg0, s32 *, 0x190) = (s32) (temp_r4_15 - lbl_80385AFC);
                }
            }
            fn_800FCC9C(0x43300000);
        }
    }
}
