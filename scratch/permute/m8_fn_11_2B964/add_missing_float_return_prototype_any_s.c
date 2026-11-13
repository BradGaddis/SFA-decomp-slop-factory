#include "types.h"

__declspec(section ".data") extern const f32 lbl_11_rodata_135C;
__declspec(section ".data") extern f64 lbl_11_rodata_1360;
__declspec(section ".data") extern const f32 lbl_11_rodata_1368;
__declspec(section ".data") extern const f32 lbl_11_rodata_136C;
__declspec(section ".data") extern f32 lbl_11_rodata_1370;
__declspec(section ".data") extern f32 lbl_11_rodata_1374;
__declspec(section ".data") extern f32 lbl_11_rodata_1378;
__declspec(section ".data") extern f32 lbl_11_rodata_137C;
__declspec(section ".data") extern f32 lbl_11_rodata_1380;
__declspec(section ".data") extern f32 lbl_11_rodata_1384;
__declspec(section ".data") extern const f32 lbl_11_rodata_1388;
__declspec(section ".data") extern f32 lbl_11_rodata_138C;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern u8 lbl_80385C90;

void fn_11_2B964(u8 *arg0) {
    s32 sp9C;
    s32 sp98;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r22;
    s16 temp_r23;
    s16 temp_r3;
    s16 temp_r4;
    s16 temp_r5;
    s32 temp_r24;
    s32 temp_r26;
    u8 *phi_r29;
    f32 phi_f22;
    f64 phi_f0;
    f64 phi_f0_2;
    s16 phi_r0;
    s32 phi_r28;
    f64 phi_f1;
    s32 phi_r24;
    s32 phi_r5;
    s16 phi_r27;
    s32 phi_r26;

    temp_f20 = lbl_80385B00 * lbl_80385B00;
    temp_f24 = lbl_11_rodata_1368;
    temp_f25 = lbl_11_rodata_136C;
    temp_f26 = lbl_11_rodata_1370;
    temp_f27 = lbl_11_rodata_1374;
    temp_f28 = lbl_11_rodata_137C;
    temp_f29 = lbl_11_rodata_1380;
    temp_f30 = lbl_11_rodata_1384;
    phi_r29 = arg0;
    phi_r28 = -1;
    phi_r26 = 0;
    do {
        temp_f23 = M2C_FIELD(phi_r29, f32 *, 0x240);
        temp_f22 = M2C_FIELD(phi_r29, f32 *, 0x244);
        temp_f21 = M2C_FIELD(phi_r29, f32 *, 0x248);
        phi_f22 = temp_f22;
        if (M2C_FIELD(phi_r29, s16 *, 0x258) == 0) {
            temp_r5 = M2C_FIELD(phi_r29, s16 *, 0x25E);
            if (temp_r5 > 0) {
                M2C_FIELD(phi_r29, s16 *, 0x25E) = (s16) (temp_r5 - lbl_80385AFC);
                phi_f22 = temp_f22 + lbl_11_rodata_135C;
                if (M2C_FIELD(phi_r29, s16 *, 0x25E) < 0) {
                    M2C_FIELD(phi_r29, s16 *, 0x25E) = 0;
                }
            }
        }
        temp_f0 = temp_f23 - M2C_FIELD(phi_r29, f32 *, 0x284);
        sp8 = temp_f0;
        temp_f0_2 = phi_f22 - M2C_FIELD(phi_r29, f32 *, 0x288);
        spC = temp_f0_2;
        temp_f2 = temp_f21 - M2C_FIELD(phi_r29, f32 *, 0x28C);
        sp10 = temp_f2;
        temp_f1 = (temp_f2 * temp_f2) + ((temp_f0 * temp_f0) + (temp_f0_2 * temp_f0_2));
        if (temp_f24 == temp_f1) {
            phi_f0 = lbl_11_rodata_1360;
        } else {
            phi_f0 = (f64) temp_f1 * __frsqrte(temp_f1);
        }
        temp_f19 = (f32) phi_f0;
        temp_f2_2 = -((temp_f19 * temp_f19) - temp_f25) / temp_f26;
        if (temp_f2_2 < temp_f27) {
            phi_r0 = -0x8000;
        } else if (temp_f2_2 > lbl_11_rodata_1378) {
            phi_r0 = 0;
        } else {
            temp_f1_2 = -((temp_f2_2 * temp_f2_2) - lbl_11_rodata_1378);
            if (lbl_11_rodata_1368 == temp_f1_2) {
                phi_f0_2 = lbl_11_rodata_1360;
            } else {
                phi_f0_2 = (f64) temp_f1_2 * __frsqrte(temp_f1_2);
            }
            phi_r0 = fn_8015F1BC((f32) phi_f0_2, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */));
        }
        temp_r0 = 0x8000 - phi_r0;
        temp_f18 = temp_f28 * fn_8015F068((s32) temp_r0);
        /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r23 = fn_8015F1BC(-temp_f18, (temp_f28 * fn_8015EFD0((s32) temp_r0)) + temp_f29, M2C_ERROR(/* Read from unset register $f3 */));
        temp_r22 = fn_8015F1BC(temp_f30 * (f32) phi_r28, temp_f19, M2C_ERROR(/* Read from unset register $f3 */));
        sp8 = temp_f23 - M2C_FIELD(phi_r29, f32 *, 0x284);
        spC = phi_f22 - M2C_FIELD(phi_r29, f32 *, 0x288);
        sp10 = temp_f21 - M2C_FIELD(phi_r29, f32 *, 0x28C);
        fn_80013160(&sp8, &sp8, arg0 + 0x130);
        temp_f1_3 = (sp8 * sp8) + (sp10 * sp10);
        phi_r27 = temp_r0;
        if (temp_f24 == temp_f1_3) {
            *((s32 *) &phi_f1) = lbl_11_rodata_1360;
        } else {
            phi_f1 = (f64) temp_f1_3 * __frsqrte(temp_f1_3);
        }
        temp_r24 = fn_8015F1BC(-spC, (f32) phi_f1, M2C_ERROR(/* Read from unset register $f3 */)) + temp_r23;
        phi_r24 = temp_r24;
        phi_r5 = fn_8015F1BC(sp8, sp10, M2C_ERROR(/* Read from unset register $f3 */)) + temp_r22;
        if ((M2C_FIELD(arg0, s16 *, 0x232) <= 0) && ((u8) lbl_80385C90 != 0)) {
            phi_r24 = 0x400;
            phi_r5 = 0;
            phi_r27 = 0x7C00;
        }
        temp_r4 = phi_r24 - M2C_FIELD(phi_r29, s16 *, 0x24C);
        temp_r3 = phi_r5 - M2C_FIELD(phi_r29, s16 *, 0x24E);
        temp_r0_2 = phi_r27 - M2C_FIELD(phi_r29, s16 *, 0x250);
        if (M2C_FIELD(phi_r29, s16 *, 0x258) != 0) {
            M2C_FIELD(phi_r29, s16 *, 0x252) = temp_r4;
            M2C_FIELD(phi_r29, s16 *, 0x254) = temp_r3;
            M2C_FIELD(phi_r29, s16 *, 0x256) = temp_r0_2;
        } else {
            M2C_FIELD(phi_r29, s16 *, 0x252) = (s16) ((lbl_11_rodata_1388 * (f32) temp_r4 * temp_f20) + (f32) M2C_FIELD(phi_r29, s16 *, 0x252));
            M2C_FIELD(phi_r29, s16 *, 0x254) = (s16) ((lbl_11_rodata_1388 * (f32) temp_r3 * temp_f20) + (f32) M2C_FIELD(phi_r29, s16 *, 0x254));
            M2C_FIELD(phi_r29, s16 *, 0x256) = (s16) ((lbl_11_rodata_1388 * (f32) temp_r0_2 * temp_f20) + (f32) M2C_FIELD(phi_r29, s16 *, 0x256));
            temp_r0_3 = M2C_FIELD(phi_r29, s16 *, 0x252);
            M2C_FIELD(phi_r29, s16 *, 0x252) = (s16) -((lbl_11_rodata_138C * (f32) temp_r0_3 * temp_f20) - (f32) temp_r0_3);
            temp_r0_4 = M2C_FIELD(phi_r29, s16 *, 0x254);
            sp98 = 0x43300000;
            M2C_FIELD(phi_r29, s16 *, 0x254) = (s16) -((lbl_11_rodata_138C * (f32) temp_r0_4 * temp_f20) - (f32) temp_r0_4);
            temp_r0_5 = M2C_FIELD(phi_r29, s16 *, 0x256);
            sp9C = temp_r0_5 ^ 0x80000000;
            M2C_FIELD(phi_r29, s16 *, 0x256) = (s16) -((lbl_11_rodata_138C * (f32) temp_r0_5 * temp_f20) - (f32) temp_r0_5);
        }
        temp_r26 = phi_r26 + 1;
        M2C_FIELD(phi_r29, s16 *, 0x24C) = (s16) (M2C_FIELD(phi_r29, s16 *, 0x24C) + M2C_FIELD(phi_r29, s16 *, 0x252));
        M2C_FIELD(phi_r29, s16 *, 0x24E) = (s16) (M2C_FIELD(phi_r29, s16 *, 0x24E) + M2C_FIELD(phi_r29, s16 *, 0x254));
        M2C_FIELD(phi_r29, s16 *, 0x250) = (s16) (M2C_FIELD(phi_r29, s16 *, 0x250) + M2C_FIELD(phi_r29, s16 *, 0x256));
        phi_r29 += 0x84;
        phi_r28 += 2;
        phi_r26 = temp_r26;
    } while (temp_r26 < 2);
}
