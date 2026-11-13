#include "types.h"

M2C_UNK fn_80011CCC(void *, void *);                /* extern */
M2C_UNK fn_8001475C(s32, void *, M2C_UNK, void *, void *);
M2C_UNK fn_800C25B8(M2C_UNK);                       /* extern */
extern void fn_8008A6F4(void *, f32);
extern void fn_800D32DC(void *, s32, f32, f32);
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern s16 fn_8015F1BC(f32, f32, s32);
extern s32 fn_80015AFC(s32);
extern void fn_800D18C8(void *, s32, s32, f32);
extern void fn_800D245C(void *, f32);
extern void fn_8009145C(s32, void *, s32, s32, f32, f32);
extern void fn_800D255C(void *, f32, f32, f32);
extern void fn_80013454(void *, void *, void *);
extern void fn_800FCC9C(f32);
extern void fn_12_20BCC();
extern void fn_12_20BD0();
extern void fn_12_20C00();
extern void fn_12_23218();
extern void fn_12_2321C();
extern void fn_12_23220();
__declspec(section ".data") extern M2C_UNK lbl_12_bss_2D4;
__declspec(section ".data") extern s16 lbl_12_bss_2E0;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_D10;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_D1C;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_D28;
__declspec(section ".data") extern f32 lbl_12_rodata_D4C;
__declspec(section ".data") extern f32 lbl_12_rodata_D54;
__declspec(section ".data") extern f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f32 lbl_12_rodata_D70;
__declspec(section ".data") extern f32 lbl_12_rodata_D74;
__declspec(section ".data") extern f32 lbl_12_rodata_D7C;
__declspec(section ".data") extern f32 lbl_12_rodata_D80;
__declspec(section ".data") extern f32 lbl_12_rodata_D88;
__declspec(section ".data") extern f32 lbl_12_rodata_D98;
__declspec(section ".data") extern f32 lbl_12_rodata_DA4;
__declspec(section ".data") extern f32 lbl_12_rodata_DA8;
__declspec(section ".data") extern f32 lbl_12_rodata_DB0;
__declspec(section ".data") extern f32 lbl_12_rodata_DBC;
__declspec(section ".data") extern f32 lbl_12_rodata_DC0;
__declspec(section ".data") extern f32 lbl_12_rodata_DD8;
__declspec(section ".data") extern f32 lbl_12_rodata_DE0;
__declspec(section ".data") extern f32 lbl_12_rodata_DEC;
__declspec(section ".data") extern f32 lbl_12_rodata_DF4;
__declspec(section ".data") extern f32 lbl_12_rodata_DFC;
__declspec(section ".data") extern f32 lbl_12_rodata_E10;
__declspec(section ".data") extern f32 lbl_12_rodata_E24;
__declspec(section ".data") extern f32 lbl_12_rodata_E28;
__declspec(section ".data") extern f32 lbl_12_rodata_E2C;
__declspec(section ".data") extern f32 lbl_12_rodata_E30;
__declspec(section ".data") extern f32 lbl_12_rodata_E34;
__declspec(section ".data") extern f32 lbl_12_rodata_E38;
__declspec(section ".data") extern f32 lbl_12_rodata_E3C;
__declspec(section ".data") extern f32 lbl_12_rodata_E40;
__declspec(section ".data") extern f32 lbl_12_rodata_E44;
__declspec(section ".data") extern f32 lbl_12_rodata_E48;
__declspec(section ".data") extern f32 lbl_12_rodata_E4C;
__declspec(section ".data") extern f32 lbl_12_rodata_E50;
__declspec(section ".data") extern f32 lbl_12_rodata_E54;
__declspec(section ".data") extern f32 lbl_12_rodata_E58;
__declspec(section ".data") extern f32 lbl_12_rodata_E5C;
__declspec(section ".data") extern f32 lbl_12_rodata_E60;
__declspec(section ".data") extern f32 lbl_12_rodata_E64;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_E68;
__declspec(section ".data") extern f32 lbl_12_rodata_E6C;
__declspec(section ".data") extern f32 lbl_12_rodata_E70;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_E74;
__declspec(section ".data") extern f32 lbl_12_rodata_E7C;
__declspec(section ".data") extern f32 lbl_12_rodata_E80;
__declspec(section ".data") extern f32 lbl_12_rodata_E84;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern M2C_UNK lbl_80386170;

void fn_12_2153C(u8 *arg0) {
    u8 frame[0xF8] __attribute__((aligned(8)));
    u32 *sp68;
    u32 *sp60;
    u32 *sp58;
    u32 *sp48;
    u32 *sp40;
    u32 *sp38;
    u32 *sp30;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f27_3;
    f32 temp_f27_4;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_sq0;
    f32 temp_sq1;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f4;
    f32 temp_f7;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f3;
    f32 var_f4;
    s16 temp_r0;
    s16 temp_r0_10;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r0_8;
    s16 temp_r0_9;
    s32 temp_r30;
    s32 temp_r31;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r4;
    s32 temp_r4_2;
    s16 temp_r4_3;
    s16 temp_r4_4;
    s32 temp_r4_5;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 var_r28;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 var_r26;
    u32 *temp_r3_10;
    u32 *temp_r3_11;
    u32 *temp_r3_8;
    u32 *temp_r3_9;
    u32 *temp_r6;
    u32 *temp_r6_2;
    u32 temp_r3;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 var_r0;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;

    temp_f30 = lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(frame, s32 *, 0xB0) = M2C_FIELD(&lbl_12_rodata_D10, s32 *, 0);
    M2C_FIELD(frame, s32 *, 0xB4) = M2C_FIELD(&lbl_12_rodata_D10, s32 *, 4);
    M2C_FIELD(frame, s32 *, 0xB8) = M2C_FIELD(&lbl_12_rodata_D10, s32 *, 8);
    temp_r3 = fn_8001DBB8(0U);
    if (temp_r3) {
        M2C_FIELD(&lbl_12_bss_2D4, f32 *, 0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x13C);
        M2C_FIELD(&lbl_12_bss_2D4, f32 *, 4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x140);
        M2C_FIELD(&lbl_12_bss_2D4, f32 *, 8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x144);
    }
    M2C_FIELD(frame, f32 *, 0xBC) = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(frame, f32 *, 0xC0) = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x104);
    temp_f1 = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x108);
    M2C_FIELD(frame, f32 *, 0xC4) = temp_f1;
    M2C_FIELD(frame, f32 *, 0xC4) = temp_f1 - lbl_12_rodata_D88;
    fn_80013160(&M2C_FIELD(frame, f32 *, 0xBC), &M2C_FIELD(frame, f32 *, 0xBC), arg0 + 0x144);
    temp_r30 = fn_8015F1BC(-M2C_FIELD(frame, f32 *, 0xC0), M2C_FIELD(frame, f32 *, 0xC4), M2C_ERROR(/* Read from unset register $f3 */));
    temp_r31 = fn_8015F1BC(M2C_FIELD(frame, f32 *, 0xBC), M2C_FIELD(frame, f32 *, 0xC4), M2C_ERROR(/* Read from unset register $f3 */));
    temp_f1_2 = __fres((f32) M2C_FIELD(arg0, s16 *, 0x194));
    M2C_FIELD(frame, s16 *, 0x90) = 0;
    M2C_FIELD(frame, s16 *, 0x92) = 0;
    M2C_FIELD(frame, s16 *, 0x94) = 0;
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x192);
    temp_f31 = -(((f32) M2C_FIELD(arg0, s16 *, 0xDE) * temp_f1_2) - lbl_12_rodata_D54);
    if (temp_r0 < 4) {
        if (temp_r0 != 1) {
            if (temp_r0 < 1) {

            } else {
                var_f29 = lbl_12_rodata_E44;
                var_f27 = lbl_12_rodata_DA8;
                var_f28 = var_f29;
                M2C_FIELD(frame, s16 *, 0x90) = (s16) ((M2C_FIELD(&lbl_12_rodata_E38, f32 *, 0) * temp_f31) + M2C_FIELD(&lbl_12_rodata_E34, f32 *, 0));
                M2C_FIELD(frame, s16 *, 0x92) = (s16) ((lbl_12_rodata_E3C * temp_f31) + lbl_12_rodata_DEC);
                M2C_FIELD(frame, s16 *, 0x94) = (s16) ((lbl_12_rodata_E40 * temp_f31) + lbl_12_rodata_DFC);
            }
        } else {
            temp_r4 = (s16) ((lbl_12_rodata_E24 * temp_f31) + lbl_12_rodata_E10);
            temp_r3_2 = (s16) ((lbl_12_rodata_E2C * temp_f31) + lbl_12_rodata_E28);
            temp_r0_2 = (s16) ((lbl_12_rodata_E30 * temp_f31) + lbl_12_rodata_DE0);
            M2C_FIELD(frame, s16 *, 0x90) = temp_r4;
            M2C_FIELD(frame, s16 *, 0x92) = temp_r3_2;
            M2C_FIELD(frame, s16 *, 0x94) = temp_r0_2;
            temp_f4 = -((lbl_12_rodata_D74 * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x1A4) >> 1)) - lbl_12_rodata_D70);
            var_f28 = lbl_12_rodata_DA4;
            var_f27 = lbl_12_rodata_D58;
            var_f29 = lbl_12_rodata_DA8;
            M2C_FIELD(frame, s16 *, 0x90) = (s16) ((f32) temp_r4 * temp_f4);
            M2C_FIELD(frame, s16 *, 0x92) = (s16) ((f32) temp_r3_2 * temp_f4);
            M2C_FIELD(frame, s16 *, 0x94) = (s16) ((f32) temp_r0_2 * temp_f4);
        }
    } else if (temp_r0 < 6) {
        var_f29 = lbl_12_rodata_E48;
        var_f27 = lbl_12_rodata_DA8;
        var_f28 = var_f29;
        M2C_FIELD(frame, s16 *, 0x90) = (s16) ((M2C_FIELD(&lbl_12_rodata_E38, f32 *, 0) * temp_f31) + M2C_FIELD(&lbl_12_rodata_E34, f32 *, 0));
        M2C_FIELD(frame, s16 *, 0x92) = (s16) ((lbl_12_rodata_E3C * temp_f31) + lbl_12_rodata_DEC);
        M2C_FIELD(frame, s16 *, 0x94) = (s16) ((lbl_12_rodata_E40 * temp_f31) + lbl_12_rodata_DFC);
    }
    if (M2C_FIELD(arg0, s16 *, 0x192) != 6) {
        M2C_FIELD(arg0, s16 *, 0x18C) = (s16) (((f32) M2C_FIELD(frame, s16 *, 0x90) * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x18C));
        M2C_FIELD(arg0, s16 *, 0x18E) = (s16) (((f32) M2C_FIELD(frame, s16 *, 0x92) * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x18E));
        M2C_FIELD(arg0, s16 *, 0x190) = (s16) (((f32) M2C_FIELD(frame, s16 *, 0x94) * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x190));
        temp_f29 = var_f29 * ((f32) (lbl_12_bss_2E0 + 2) / lbl_12_rodata_E4C);
        M2C_FIELD(arg0, f32 *, 0x124) = (f32) ((temp_f29 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x18C))) + M2C_FIELD(arg0, f32 *, 0x118));
        M2C_FIELD(arg0, f32 *, 0x128) = (f32) ((temp_f29 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x18E))) + M2C_FIELD(arg0, f32 *, 0x11C));
        M2C_FIELD(arg0, f32 *, 0x12C) = (f32) (var_f27 + ((var_f28 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x190))) + M2C_FIELD(arg0, f32 *, 0x120)));
    }
    M2C_FIELD(arg0, s16 *, 0x13C) = 0;
    M2C_FIELD(arg0, s16 *, 0x13E) = -0x8000;
    temp_f2 = lbl_12_rodata_D54 + temp_f31;
    M2C_FIELD(arg0, s16 *, 0x140) = (s16) ((lbl_80385B00 * (lbl_12_rodata_E50 * temp_f2 * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x1A4) >> 4))) + (f32) M2C_FIELD(arg0, s16 *, 0x140));
    temp_f4 = lbl_12_rodata_E54;
    M2C_FIELD(arg0, s16 *, 0x1B4) = (s16) ((temp_f4 * lbl_80385B00 * temp_f2) + (f32) M2C_FIELD(arg0, s16 *, 0x1B4));
    M2C_FIELD(arg0, s16 *, 0x1B6) = (s16) ((temp_f4 * lbl_80385B00 * temp_f2) + (f32) M2C_FIELD(arg0, s16 *, 0x1B6));
    M2C_FIELD(arg0, s16 *, 0x1B8) = (s16) ((temp_f4 * lbl_80385B00 * temp_f2) + (f32) M2C_FIELD(arg0, s16 *, 0x1B8));
    M2C_FIELD(arg0, s16 *, 0x1BA) = (s16) ((temp_f4 * lbl_80385B00 * temp_f2) + (f32) M2C_FIELD(arg0, s16 *, 0x1BA));
    temp_r4_2 = M2C_FIELD(arg0, s16 *, 0x192);
    if (temp_r4_2 != 7) {
        var_f3 = lbl_12_rodata_D7C * temp_f30;
        M2C_FIELD(frame, f32 *, 0xBC) = M2C_FIELD(arg0, f32 *, 0x124) - M2C_FIELD(arg0, f32 *, 0x100);
        M2C_FIELD(frame, f32 *, 0xC0) = M2C_FIELD(arg0, f32 *, 0x128) - M2C_FIELD(arg0, f32 *, 0x104);
        M2C_FIELD(frame, f32 *, 0xC4) = M2C_FIELD(arg0, f32 *, 0x12C) - M2C_FIELD(arg0, f32 *, 0x108);
        if (temp_r4_2 == 0) {
            var_f3 *= lbl_12_rodata_DF4;
        }
        temp_f1_3 = lbl_12_rodata_DBC * temp_f30;
        M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((M2C_FIELD(frame, f32 *, 0xBC) * var_f3) + M2C_FIELD(arg0, f32 *, 0x10C));
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((M2C_FIELD(frame, f32 *, 0xC0) * var_f3) + M2C_FIELD(arg0, f32 *, 0x110));
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((M2C_FIELD(frame, f32 *, 0xC4) * var_f3) + M2C_FIELD(arg0, f32 *, 0x114));
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x10C);
        M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f0 * temp_f1_3) + temp_f0);
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x110);
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f0_2 * temp_f1_3) + temp_f0_2);
        temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x114);
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((temp_f0_3 * temp_f1_3) + temp_f0_3);
        if (M2C_FIELD(arg0, s16 *, 0x192) == 3) {
            M2C_FIELD(frame, s16 *, 0x90) = temp_r30;
            M2C_FIELD(frame, s16 *, 0x92) = temp_r31;
            M2C_FIELD(frame, s16 *, 0x94) = 0;
        } else {
            temp_r5 = M2C_FIELD(arg0, s16 *, 0x13C);
            M2C_FIELD(frame, s16 *, 0x90) = temp_r5;
            temp_r4_3 = M2C_FIELD(arg0, s16 *, 0x13E);
            M2C_FIELD(frame, s16 *, 0x92) = temp_r4_3;
            temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x140);
            M2C_FIELD(frame, s16 *, 0x94) = temp_r3_3;
            M2C_FIELD(frame, s16 *, 0x90) = temp_r5 - M2C_FIELD(arg0, s16 *, 0x130);
            M2C_FIELD(frame, s16 *, 0x92) = temp_r4_3 - M2C_FIELD(arg0, s16 *, 0x132);
            M2C_FIELD(frame, s16 *, 0x94) = temp_r3_3 - M2C_FIELD(arg0, s16 *, 0x134);
        }
        var_f4 = (lbl_12_rodata_E58 * temp_f30 * (f32) (lbl_12_bss_2E0 + 2)) / lbl_12_rodata_E4C;
        if (M2C_FIELD(arg0, s16 *, 0x192) == 0) {
            var_f4 *= lbl_12_rodata_DF4;
        }
        M2C_FIELD(arg0, s16 *, 0x136) = (s16) (((f32) M2C_FIELD(frame, s16 *, 0x90) * var_f4) + (f32) M2C_FIELD(arg0, s16 *, 0x136));
        M2C_FIELD(arg0, s16 *, 0x138) = (s16) (((f32) M2C_FIELD(frame, s16 *, 0x92) * var_f4) + (f32) M2C_FIELD(arg0, s16 *, 0x138));
        M2C_FIELD(arg0, s16 *, 0x13A) = (s16) (((f32) M2C_FIELD(frame, s16 *, 0x94) * var_f4) + (f32) M2C_FIELD(arg0, s16 *, 0x13A));
        temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x136);
        M2C_FIELD(arg0, s16 *, 0x136) = (s16) (((f32) temp_r0_3 * temp_f1_3) + (f32) temp_r0_3);
        temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x138);
        M2C_FIELD(arg0, s16 *, 0x138) = (s16) (((f32) temp_r0_4 * temp_f1_3) + (f32) temp_r0_4);
        temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x13A);
        M2C_FIELD(frame, s32 *, 0x1A4) = temp_r0_5 ^ 0x80000000;
        M2C_FIELD(arg0, s16 *, 0x13A) = (s16) (((f32) temp_r0_5 * temp_f1_3) + (f32) temp_r0_5);
    } else {
        temp_f7 = lbl_12_rodata_DBC * temp_f30;
        temp_f4 = lbl_12_rodata_DB0;
        M2C_FIELD(arg0, f32 *, 0x10C) = (f32) -((temp_f4 * M2C_FIELD(arg0, f32 *, 0x100) * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x10C));
        temp_f1_4 = lbl_12_rodata_E60 * temp_f30;
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((temp_f4 * M2C_FIELD(arg0, f32 *, 0x104) * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x110));
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_12_rodata_DC0 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x114));
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x10C);
        M2C_FIELD(frame, s32 *, 0x1A0) = 0x43300000;
        M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f2_2 * temp_f7) + temp_f2_2);
        temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x110);
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f2_3 * temp_f7) + temp_f2_3);
        temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x114);
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((temp_f2_4 * temp_f7) + temp_f2_4);
        M2C_FIELD(arg0, s16 *, 0x136) = (s16) ((lbl_12_rodata_E5C * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x136));
        temp_r0_6 = M2C_FIELD(arg0, s16 *, 0x136);
        M2C_FIELD(arg0, s16 *, 0x136) = (s16) (((f32) temp_r0_6 * temp_f1_4) + (f32) temp_r0_6);
        temp_r0_7 = M2C_FIELD(arg0, s16 *, 0x138);
        M2C_FIELD(arg0, s16 *, 0x138) = (s16) (((f32) temp_r0_7 * temp_f1_4) + (f32) temp_r0_7);
        temp_r0_8 = M2C_FIELD(arg0, s16 *, 0x13A);
        M2C_FIELD(arg0, s16 *, 0x13A) = (s16) (((f32) temp_r0_8 * temp_f1_4) + (f32) temp_r0_8);
    }
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + M2C_FIELD(arg0, f32 *, 0x10C));
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + M2C_FIELD(arg0, f32 *, 0x110));
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) (M2C_FIELD(arg0, f32 *, 0x108) + M2C_FIELD(arg0, f32 *, 0x114));
    M2C_FIELD(arg0, s16 *, 0x130) = (s16) (M2C_FIELD(arg0, s16 *, 0x130) + M2C_FIELD(arg0, s16 *, 0x136));
    M2C_FIELD(arg0, s16 *, 0x132) = (s16) (M2C_FIELD(arg0, s16 *, 0x132) + M2C_FIELD(arg0, s16 *, 0x138));
    M2C_FIELD(arg0, s16 *, 0x134) = (s16) (M2C_FIELD(arg0, s16 *, 0x134) + M2C_FIELD(arg0, s16 *, 0x13A));
    fn_800139B8((s32) (arg0 + 0x144), (s32) (arg0 + 0x130), 0, (s32) (arg0 + 0x100));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x108);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s16 *, 0x130);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s16 *, 0x132);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s16 *, 0x134);
    fn_80011CCC(arg0 + 0x40, arg0 + 0x144);
    temp_r0_9 = M2C_FIELD(arg0, s16 *, 0x192);
    if ((u32) temp_r0_9 <= 7U) {
        switch (temp_r0_9) {
        case 0:
            M2C_FIELD(arg0, s16 *, 0x1AE) = 1;
            M2C_FIELD(arg0, s16 *, 0x18A) = 0;
            M2C_FIELD(arg0, u8 *, 0x188) = 0U;
            M2C_FIELD(arg0, u8 *, 0x189) = 0U;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x19C) <= 0) {
                fn_800C25B8(0x5F4);
                M2C_FIELD(arg0, s16 *, 0x192) = 1;
                M2C_FIELD(arg0, s32 *, 0x19C) = 0x3C00;
            }
            goto block_65;
        case 1:
            M2C_FIELD(arg0, s16 *, 0x1AE) = 0;
            M2C_FIELD(arg0, s16 *, 0x18A) = (s16) ((((lbl_12_rodata_E50 * temp_f31) + lbl_12_rodata_E50) * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x18A));
            if (fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x18A)) > lbl_12_rodata_E64) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            M2C_FIELD(arg0, u8 *, 0x188) = var_r0;
            M2C_FIELD(arg0, u8 *, 0x189) = 0U;
            M2C_FIELD(arg0, s32 *, 0x1B0) = 0;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x19C) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x192) = 2;
                M2C_FIELD(arg0, s32 *, 0x19C) = 0x7800;
            }
            goto block_65;
        case 2:
            M2C_FIELD(arg0, s16 *, 0x1AE) = 0;
            M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            M2C_FIELD(arg0, u8 *, 0x189) = 1U;
            M2C_FIELD(arg0, s32 *, 0x1B0) = (s32) (M2C_FIELD(arg0, s32 *, 0x1B0) + lbl_80385AFC);
            temp_r3_4 = M2C_FIELD(arg0, s32 *, 0x1B0);
            if (temp_r3_4 >= 0x600) {
                M2C_FIELD(arg0, s32 *, 0x1B0) = (s32) (temp_r3_4 - 0x600);
            }
            if ((s32) M2C_FIELD(arg0, s32 *, 0x19C) <= 0) {
                if (fn_80015AFC(4) < 0x80) {
                    M2C_FIELD(arg0, s16 *, 0x192) = 3;
                    M2C_FIELD(arg0, s32 *, 0x19C) = 0xB400;
                } else {
                    M2C_FIELD(arg0, s16 *, 0x192) = 4;
                    M2C_FIELD(arg0, s32 *, 0x1A0) = 0x2D00;
                    M2C_FIELD(frame, s32 *, 0xC4) = M2C_FIELD(&lbl_12_rodata_D1C, s32 *, 0);
                    temp_f27 = (f32) M2C_FIELD(arg0, s32 *, 0x1A0) / lbl_12_rodata_DD8;
                    M2C_FIELD(frame, s32 *, 0xC8) = M2C_FIELD(&lbl_12_rodata_D1C, s32 *, 4);
                    M2C_FIELD(frame, s32 *, 0xCC) = M2C_FIELD(&lbl_12_rodata_D1C, s32 *, 8);
                    fn_800D335C((u32) &M2C_FIELD(frame, u8 *, 0xA8), (u32) &lbl_80386170, (u32) arg0, 0x276U, (u32) &M2C_FIELD(frame, s32 *, 0xC4), 0U, 0U, 1U, lbl_12_rodata_D80);
                    M2C_FIELD(frame, s32 *, 0xA0) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 0xA4) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D2EF8(&M2C_FIELD(frame, s32 *, 0xA0), (s32) (arg0 + 0x40));
                    M2C_FIELD(frame, s32 *, 0x98) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 0x9C) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D32DC(&M2C_FIELD(frame, s32 *, 0x98), 0, temp_f27, lbl_12_rodata_D74 + temp_f27);
                    M2C_FIELD(arg0, s32 *, 0x19C) = 0x12C00;
                }
                M2C_FIELD(arg0, s32 *, 0x1B0) = 0;
            }
            goto block_65;
        case 3:
            M2C_FIELD(arg0, s16 *, 0x1AE) = 1;
            M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            M2C_FIELD(arg0, u8 *, 0x189) = 1U;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x19C) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x192) = 1;
                M2C_FIELD(arg0, s32 *, 0x19C) = 0x3C00;
            }
            goto block_65;
        case 4:
            M2C_FIELD(arg0, s16 *, 0x1AE) = 0;
            M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            M2C_FIELD(arg0, u8 *, 0x189) = 1U;
            M2C_FIELD(arg0, s32 *, 0x1B0) = (s32) (M2C_FIELD(arg0, s32 *, 0x1B0) + lbl_80385AFC);
            temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x1B0);
            if (temp_r3_5 >= 0x600) {
                M2C_FIELD(arg0, s32 *, 0x1B0) = (s32) (temp_r3_5 - 0x600);
                temp_r3_6 = (u8 *)fn_8003D1D4((u32) &lbl_802B2900, (u32) arg0, -1U, 0x400U);
                if (temp_r3_6 != 0) {
                    M2C_FIELD(temp_r3_6, s16 *, 0xE) = 0x110;
                    M2C_FIELD(temp_r3_6, M2C_UNK **, 0x1C) = (M2C_UNK *)(void *)&lbl_12_rodata_E68;
                    M2C_FIELD(temp_r3_6, M2C_UNK **, 0x20) = (M2C_UNK *)(void *)&fn_12_23220;
                    M2C_FIELD(temp_r3_6, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_6, u16 *, 6) | 1);
                    M2C_FIELD(temp_r3_6, M2C_UNK **, 0x2C) = (M2C_UNK *)(void *)&fn_12_2321C;
                    M2C_FIELD(temp_r3_6, M2C_UNK **, 0x28) = (M2C_UNK *)(void *)&fn_12_23218;
                    M2C_FIELD(temp_r3_6, s32 *, 0x108) = 0xB400;
                    M2C_FIELD(temp_r3_6, f32 *, 0x10C) = (f32) lbl_12_rodata_E6C;
                    M2C_FIELD(temp_r3_6, f32 *, 0xC0) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
                    M2C_FIELD(temp_r3_6, f32 *, 0xC4) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
                    M2C_FIELD(temp_r3_6, f32 *, 0xC8) = (f32) M2C_FIELD(arg0, f32 *, 0x108);
                    temp_f1_5 = lbl_12_rodata_D80 * lbl_80385B00;
                    M2C_FIELD(temp_r3_6, f32 *, 0xCC) = (f32) (M2C_FIELD(arg0, f32 *, 0x15C) * temp_f1_5);
                    M2C_FIELD(temp_r3_6, f32 *, 0xD0) = (f32) (M2C_FIELD(arg0, f32 *, 0x160) * temp_f1_5);
                    M2C_FIELD(temp_r3_6, f32 *, 0xD4) = (f32) (M2C_FIELD(arg0, f32 *, 0x164) * temp_f1_5);
                    M2C_FIELD(frame, s16 *, 0x0) = 0;
                    M2C_FIELD(frame, s16 *, 0x2) = 0;
                    M2C_FIELD(frame, s16 *, 0x4) = 0;
                    fn_800139B8(temp_r3_6 + 0xD8, (s32) &M2C_FIELD(frame, s16 *, 0x0), 0, temp_r3_6 + 0xC0);
                    M2C_FIELD(temp_r3_6, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3_6, f32 *, 0xC0);
                    M2C_FIELD(temp_r3_6, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3_6, f32 *, 0xC4);
                    M2C_FIELD(temp_r3_6, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3_6, f32 *, 0xC8);
                    M2C_FIELD(temp_r3_6, s32 *, 0x90) = (s32) M2C_FIELD(frame, s16 *, 0x0);
                    M2C_FIELD(temp_r3_6, s32 *, 0x94) = (s32) M2C_FIELD(frame, s16 *, 0x2);
                    M2C_FIELD(temp_r3_6, s32 *, 0x98) = (s32) M2C_FIELD(frame, s16 *, 0x4);
                    fn_80011CCC(temp_r3_6 + 0x40, temp_r3_6 + 0xD8);
                    fn_800D335C((u32) &M2C_FIELD(frame, u8 *, 0x8), (u32) &lbl_80386170, temp_r3_6, 0x275U, 0U, 0U, 0U, 1U, lbl_12_rodata_DA4);
                    M2C_FIELD(frame, s32 *, 0x10) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 0x14) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D2EF8(&M2C_FIELD(frame, s32 *, 0x10), temp_r3_6 + 0x40);
                    M2C_FIELD(frame, s32 *, 0x18) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 0x1C) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D18C8(&M2C_FIELD(frame, s32 *, 0x18), 0x676U, 0U, lbl_12_rodata_E70);
                    M2C_FIELD(frame, s32 *, 0x20) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    M2C_FIELD(frame, s32 *, 0x24) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800E8808(&M2C_FIELD(frame, s32 *, 0x20));
                }
            }
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1A0) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x1A0) = 0x3C00;
                M2C_FIELD(arg0, s16 *, 0x192) = 5;
            }
            goto block_65;
        case 5:
            M2C_FIELD(arg0, s16 *, 0x1AE) = 0;
            M2C_FIELD(arg0, u8 *, 0x188) = 0U;
            M2C_FIELD(arg0, u8 *, 0x189) = 0U;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x19C) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x192) = 1;
                M2C_FIELD(arg0, s32 *, 0x19C) = 0x3C00;
            } else if ((s32) M2C_FIELD(arg0, s32 *, 0x1A0) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x192) = 4;
                M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) ((fn_80015AFC(4) * 0x1E) + 0x2D00);
                M2C_FIELD(frame, s32 *, 0xB8) = M2C_FIELD(&lbl_12_rodata_D28, s32 *, 0);
                M2C_FIELD(frame, s32 *, 0xBC) = M2C_FIELD(&lbl_12_rodata_D28, s32 *, 4);
                temp_f27_2 = (f32) M2C_FIELD(arg0, s32 *, 0x1A0) / lbl_12_rodata_DD8;
                M2C_FIELD(frame, s32 *, 0xC0) = M2C_FIELD(&lbl_12_rodata_D28, s32 *, 8);
                fn_800D335C((u32) &M2C_FIELD(frame, u8 *, 0x90), (u32) &lbl_80386170, (u32) arg0, 0x276U, (u32) &M2C_FIELD(frame, s32 *, 0xB8), 0U, 0U, 1U, lbl_12_rodata_D80);
                M2C_FIELD(frame, s32 *, 0x88) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                M2C_FIELD(frame, s32 *, 0x8C) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                fn_800D2EF8(&M2C_FIELD(frame, s32 *, 0x88), (s32) (arg0 + 0x40));
                M2C_FIELD(frame, s32 *, 0x80) = M2C_FIELD(&lbl_80386170, s32 *, 0);
                M2C_FIELD(frame, s32 *, 0x84) = M2C_FIELD(&lbl_80386170, s32 *, 4);
                fn_800D32DC(&M2C_FIELD(frame, s32 *, 0x80), 0, temp_f27_2, lbl_12_rodata_D74 + temp_f27_2);
            }
            goto block_65;
        case 6:
            M2C_FIELD(arg0, s16 *, 0x1AE) = 1;
            M2C_FIELD(arg0, u8 *, 0x188) = 0U;
            M2C_FIELD(arg0, u8 *, 0x189) = 0U;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x19C) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x192) = 2;
                M2C_FIELD(arg0, s32 *, 0x19C) = 0x7800;
                temp_r5_2 = M2C_FIELD(arg0, s16 *, 0x194);
                temp_r4_4 = (s16) ((f32) ((temp_r5_2 - M2C_FIELD(arg0, s16 *, 0xDE)) * 3) * __fres((f32) temp_r5_2));
                lbl_12_bss_2E0 = temp_r4_4;
                if (temp_r4_4 >= 3) {
                    lbl_12_bss_2E0 = 3;
                }
            }
            goto block_65;
        case 7:
            M2C_FIELD(arg0, s16 *, 0x1AE) = 1;
            if ((u32) (M2C_FIELD(arg0, s32 *, 0x19C) + 0xFFFE0000) == 0x5800U) {
                M2C_FIELD(arg0, s16 *, 0x192) = 7;
                var_r26 = 0;
                var_r28 = 0x2000;
                do {
                    M2C_FIELD(frame, s16 *, 0x94) = var_r28;
                    M2C_FIELD(frame, s16 *, 0x90) = 0;
                    M2C_FIELD(frame, s16 *, 0x92) = 0;
                    fn_800139B8((s32) &M2C_FIELD(frame, u8 *, 0xE8), (s32) &M2C_FIELD(frame, s16 *, 0x90), 4, 0);
                    fn_80013454(&M2C_FIELD(frame, s16 *, 0xCC), &M2C_FIELD(frame, s16 *, 0xC0), &M2C_FIELD(frame, s16 *, 0xD8));
                    fn_80013454(&M2C_FIELD(frame, s16 *, 0xCC), &M2C_FIELD(frame, s16 *, 0xCC), arg0 + 0x144);
                    temp_r3_7 = (u8 *)fn_8003D1D4((u32) &lbl_802B2900, (u32) arg0, -1U, 0x400U);
                    if (temp_r3_7 != 0) {
                        M2C_FIELD(temp_r3_7, s16 *, 0xE) = 0x110;
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0x1C) = (M2C_UNK *)(void *)&lbl_12_rodata_E74;
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0x20) = (M2C_UNK *)(void *)&fn_12_20C00;
                        M2C_FIELD(temp_r3_7, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_7, u16 *, 6) | 1);
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0x2C) = (M2C_UNK *)(void *)&fn_12_20BD0;
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0x28) = (M2C_UNK *)(void *)&fn_12_20BCC;
                        temp_r3_4 = 0x7800;
                        M2C_FIELD(temp_r3_7, s32 *, 0x104) = temp_r3_4;
                        M2C_FIELD(temp_r3_7, f32 *, 0x108) = (f32) lbl_12_rodata_D54;
                        M2C_FIELD(temp_r3_7, s16 *, 0x102) = 0x1666;
                        fn_8001475C((M2C_UNK)(temp_r3_7 + 0xCC), (void *)(arg0 + 0x144), temp_r3_4, (void *)&fn_12_20BCC, (void *)&fn_12_20BD0);
                        temp_f31_2 = M2C_FIELD(arg0, f32 *, 0x16C) - M2C_FIELD(frame, f32 *, 0xC0);
                        temp_f27_3 = M2C_FIELD(arg0, f32 *, 0x168) - M2C_FIELD(frame, f32 *, 0xBC);
                        temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x170) - M2C_FIELD(frame, f32 *, 0xC4);
                        temp_f1_6 = (temp_f30_2 * temp_f30_2) + ((temp_f27_3 * temp_f27_3) + (temp_f31_2 * temp_f31_2));
                        if (temp_f1_6 > lbl_12_rodata_D58) {
                            temp_f1_7 = (f32) __frsqrte(temp_f1_6) * lbl_12_rodata_D4C;
                            temp_f27_4 = temp_f27_3 * temp_f1_7;
                            temp_f31_3 = temp_f31_2 * temp_f1_7;
                            temp_f30_3 = temp_f30_2 * temp_f1_7;
                            M2C_FIELD(temp_r3_7, f32 *, 0xC0) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f27_4);
                            M2C_FIELD(temp_r3_7, f32 *, 0xC4) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f31_3);
                            M2C_FIELD(temp_r3_7, f32 *, 0xC8) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f30_3);
                        } else {
                            temp_f0 = lbl_12_rodata_D58;
                            M2C_FIELD(temp_r3_7, f32 *, 0xC0) = temp_f0;
                            M2C_FIELD(temp_r3_7, f32 *, 0xC4) = temp_f0;
                            M2C_FIELD(temp_r3_7, f32 *, 0xC8) = temp_f0;
                        }
                        M2C_FIELD(temp_r3_7, s16 *, 0xFC) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                        M2C_FIELD(temp_r3_7, s16 *, 0xFE) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                        M2C_FIELD(temp_r3_7, s16 *, 0x100) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                    }
                    var_r26 += 1;
                    var_r28 += 0x4000;
                } while (var_r26 < 4);
            }
            if (fn_80015AFC(0) < 0x1E) {
                fn_800D335C((u32) &M2C_FIELD(frame, u8 *, 0x78), 0U, 0U, 0x235U, (u32) (arg0 + 0x100), 0U, 0U, 1U, (lbl_12_rodata_E7C * (f32) fn_80015AFC(0)) + lbl_12_rodata_D80);
                fn_8009145C(0x82, arg0 + 0x100, 0, 0, lbl_12_rodata_D54, lbl_12_rodata_D58);
            }
            if ((s32) M2C_FIELD(arg0, s32 *, 0x19C) <= 0) {
                fn_800D335C((u32) &M2C_FIELD(frame, u8 *, 0x70), 0U, 0U, 0x233U, (u32) (arg0 + 0x100), 0U, 0U, 1U, lbl_12_rodata_E80);
                fn_8009145C(0x85, arg0 + 0x100, 0, 0, lbl_12_rodata_D54, lbl_12_rodata_D58);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            goto block_65;
        }
    } else {
block_65:
        if (M2C_FIELD(arg0, s16 *, 0x1AE) != 0) {
            M2C_FIELD(arg0, s16 *, 0xC8) = 0;
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
        } else {
            M2C_FIELD(arg0, s16 *, 0xC8) = 0xC820;
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
        }
        if (M2C_FIELD(arg0, s16 *, 0x192) == 2) {
            temp_r3_8 = M2C_FIELD(arg0, u32 **, 0x1C4);
            var_r4 = 0;
            if ((temp_r3_8 != NULL) && ((u32) *temp_r3_8 == (u32) M2C_FIELD(arg0, u32 *, 0x1C8))) {
                var_r4 = 1;
            }
            if (var_r4 == 0) {
                temp_f0 = lbl_12_rodata_D58;
                M2C_FIELD(frame, f32 *, 0xBC) = temp_f0;
                M2C_FIELD(frame, f32 *, 0xC0) = temp_f0;
                M2C_FIELD(frame, f32 *, 0xC4) = temp_f0;
                fn_800D335C((u32) &M2C_FIELD(frame, u8 *, 0x68), (u32) (arg0 + 0x1C4), (u32) arg0, 0x279U, (u32) &M2C_FIELD(frame, f32 *, 0xBC), 0U, 0U, 1U, lbl_12_rodata_D80);
                sp68 = M2C_FIELD(arg0, u32 **, 0x1C4);
                M2C_FIELD(frame, u32 *, 0x64) = M2C_FIELD(arg0, u32 *, 0x1C8);
                fn_800D2D78(&sp68, (s32) (arg0 + 0x70));
                sp60 = M2C_FIELD(arg0, u32 **, 0x1C4);
                M2C_FIELD(frame, u32 *, 0x5C) = M2C_FIELD(arg0, u32 *, 0x1C8);
                fn_800D245C(&sp60, lbl_12_rodata_E6C);
            }
        } else {
            temp_r3_9 = M2C_FIELD(arg0, u32 **, 0x1C4);
            var_r4_2 = 0;
            if ((temp_r3_9 != NULL) && ((u32) *temp_r3_9 == (u32) M2C_FIELD(arg0, u32 *, 0x1C8))) {
                var_r4_2 = 1;
            }
            if (var_r4_2 != 0) {
                temp_r6 = M2C_FIELD(arg0, u32 **, 0x1C4);
                sp58 = temp_r6;
                M2C_FIELD(frame, u32 *, 0x54) = M2C_FIELD(arg0, u32 *, 0x1C8);
                fn_800D32DC(&sp58, 0, lbl_12_rodata_D58, lbl_12_rodata_D74);
            }
        }
        temp_r0_10 = M2C_FIELD(arg0, s16 *, 0x192);
        if (temp_r0_10 == 3) {
            if (M2C_FIELD(arg0, s16 *, 0x1CC) < 0) {
                M2C_FIELD(arg0, s16 *, 0x1CC) = fn_80091E9C(0x19U, 0U, 0U, 0U, lbl_12_rodata_D54, lbl_12_rodata_D58);
            }
            if (M2C_FIELD(arg0, s16 *, 0x1CE) < 0) {
                M2C_FIELD(arg0, s16 *, 0x1CE) = fn_80091E9C(0x1EU, 0U, 0U, 0U, lbl_12_rodata_D54, lbl_12_rodata_D58);
            }
        } else if (temp_r0_10 == 4) {
            if (M2C_FIELD(arg0, s16 *, 0x1CC) < 0) {
                M2C_FIELD(arg0, s16 *, 0x1CC) = fn_80091E9C(0x28U, 0U, 0U, 0U, lbl_12_rodata_D54, lbl_12_rodata_D58);
            }
            if (M2C_FIELD(arg0, s16 *, 0x1CE) < 0) {
                M2C_FIELD(arg0, s16 *, 0x1CE) = fn_80091E9C(0x1AU, 0U, 0U, 0U, lbl_12_rodata_D54, lbl_12_rodata_D58);
            }
        } else {
            M2C_FIELD(arg0, s16 *, 0x1CC) = fn_80091020((u32) M2C_FIELD(arg0, s16 *, 0x1CC), lbl_12_rodata_DA4);
            M2C_FIELD(arg0, s16 *, 0x1CE) = fn_80091020((u32) M2C_FIELD(arg0, s16 *, 0x1CE), lbl_12_rodata_DA4);
        }
        if (M2C_FIELD(arg0, s16 *, 0x192) == 3) {
            temp_r3_10 = M2C_FIELD(arg0, u32 **, 0x1BC);
            var_r4_3 = 0;
            if ((temp_r3_10 != NULL) && ((u32) *temp_r3_10 == (u32) M2C_FIELD(arg0, u32 *, 0x1C0))) {
                var_r4_3 = 1;
            }
            if (!var_r4_3) {
                temp_f0 = lbl_12_rodata_D58;
                M2C_FIELD(frame, f32 *, 0xBC) = temp_f0;
                M2C_FIELD(frame, f32 *, 0xC0) = temp_f0;
                M2C_FIELD(frame, f32 *, 0xC4) = temp_f0;
                fn_800D335C((u32) &M2C_FIELD(frame, u8 *, 0x48), (u32) (arg0 + 0x1BC), (u32) arg0, 0x278U, (u32) &M2C_FIELD(frame, f32 *, 0xBC), 0U, 0U, 1U, lbl_12_rodata_E80);
                sp48 = M2C_FIELD(arg0, u32 **, 0x1BC);
                M2C_FIELD(frame, u32 *, 0x44) = M2C_FIELD(arg0, u32 *, 0x1C0);
                fn_800D2EF8(&sp48, (s32) (arg0 + 0x40));
                sp40 = M2C_FIELD(arg0, u32 **, 0x1BC);
                M2C_FIELD(frame, u32 *, 0x3C) = M2C_FIELD(arg0, u32 *, 0x1C0);
                fn_800D255C(&sp40, lbl_12_rodata_D58, lbl_12_rodata_D58, lbl_12_rodata_E10);
                sp38 = M2C_FIELD(arg0, u32 **, 0x1BC);
                M2C_FIELD(frame, u32 *, 0x34) = M2C_FIELD(arg0, u32 *, 0x1C0);
                fn_800D2044(&sp38, 1);
            }
            temp_r4_5 = M2C_FIELD(arg0, s16 *, 0x1AC);
            if (temp_r4_5 <= 0) {
                M2C_FIELD(frame, f32 *, 0xBC) = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x100);
                M2C_FIELD(frame, f32 *, 0xC0) = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x104);
                M2C_FIELD(frame, f32 *, 0xC4) = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x108);
                fn_80013160(&M2C_FIELD(frame, f32 *, 0xBC), &M2C_FIELD(frame, f32 *, 0xBC), arg0 + 0x144);
                temp_sq0 = M2C_FIELD(frame, f32 *, 0xBC) * M2C_FIELD(frame, f32 *, 0xBC);
                temp_sq1 = M2C_FIELD(frame, f32 *, 0xC0) * M2C_FIELD(frame, f32 *, 0xC0);
                if ((temp_sq1 + temp_sq0) < lbl_12_rodata_E84) {
                    fn_8001F670(M2C_FIELD(arg0, u32 *, 0x10), 0xA3U);
                    M2C_FIELD(arg0, s16 *, 0x1AC) = 0x1400;
                }
            } else {
                M2C_FIELD(arg0, s16 *, 0x1AC) = (s16) (temp_r4_5 - lbl_80385AFC);
            }
        } else {
            temp_r3_11 = M2C_FIELD(arg0, u32 **, 0x1BC);
            var_r4_4 = 0;
            if ((temp_r3_11 != NULL) && ((u32) *temp_r3_11 == (u32) M2C_FIELD(arg0, u32 *, 0x1C0))) {
                var_r4_4 = 1;
            }
            if (var_r4_4 != 0) {
                temp_r6_2 = M2C_FIELD(arg0, u32 **, 0x1BC);
                sp30 = temp_r6_2;
                M2C_FIELD(frame, u32 *, 0x2C) = M2C_FIELD(arg0, u32 *, 0x1C0);
                fn_800D32DC(&sp30, 0, lbl_12_rodata_D58, lbl_12_rodata_D54);
            }
        }
        temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x180);
        M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_80385B00 * (lbl_12_rodata_DC0 * ((f32) (s8) M2C_FIELD(arg0, u8 *, 0x188) - temp_f1_8))) + temp_f1_8);
        temp_f1_9 = M2C_FIELD(arg0, f32 *, 0x184);
        M2C_FIELD(arg0, f32 *, 0x184) = (f32) ((lbl_80385B00 * (lbl_12_rodata_DC0 * ((f32) (s8) M2C_FIELD(arg0, u8 *, 0x189) - temp_f1_9))) + temp_f1_9);
        fn_8015F068(M2C_FIELD(arg0, s32 *, 0x1A4) * 8);
        M2C_FIELD(arg0, s16 *, 0x174) = (s16) lbl_12_rodata_D58;
        fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x1A4) * 4);
        M2C_FIELD(arg0, s16 *, 0x176) = (s16) lbl_12_rodata_D58;
        if (M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
            fn_8008A6F4(arg0 + 0x100, lbl_12_rodata_E44);
        }
        temp_r4_6 = M2C_FIELD(arg0, s32 *, 0x19C);
        if (temp_r4_6 > 0) {
            M2C_FIELD(arg0, s32 *, 0x19C) = (s32) (temp_r4_6 - lbl_80385AFC);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x19C) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x19C) = 0;
            }
        }
        temp_r4_7 = M2C_FIELD(arg0, s32 *, 0x1A0);
        if (temp_r4_7 > 0) {
            M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) (temp_r4_7 - lbl_80385AFC);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1A0) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x1A0) = 0;
            }
        }
        M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1A4) + lbl_80385AFC);
        fn_8001FDE0(arg0);
        if (M2C_FIELD(arg0, s16 *, 0x192) > 0) {
            fn_800FCC9C((f32) M2C_FIELD(arg0, s16 *, 0xDE) * __fres((f32) M2C_FIELD(arg0, s16 *, 0x194)));
        }
    }
}
