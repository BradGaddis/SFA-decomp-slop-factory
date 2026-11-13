#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80299748;
extern u32 lbl_80385B34;
extern s32 lbl_80385BA8;
extern s16 lbl_80385BB4;
extern s16 lbl_80385BBC;
extern s16 lbl_80385BC2;
extern s16 lbl_80385BC4;
extern const f32 lbl_80385BC8;
extern const f32 lbl_80386CE8;
extern volatile f32 lbl_80386CEC;
extern f32 lbl_80386CF4;
extern f32 lbl_80386D10;
extern const f32 lbl_80386D14;
extern const f32 lbl_80386D24;

void fn_80015E8C(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 *phi_r28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    s16 *phi_r27;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    s16 temp_r29;
    s16 temp_r3;
    s16 temp_r4_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r26_2;
    s32 temp_r27;
    u32 temp_r4;
    void *temp_r30;
    s16 *phi_r26;
    u8 *phi_r25;
    f32 temp_f28;
    f32 temp_f30;
    s32 phi_r24;
    u32 phi_r0;
    s32 phi_r28_2;
    s32 phi_r25_2;
    u32 phi_r27_2;
    s32 phi_r26_2;
    s32 phi_r27_3;
    u32 phi_r26_3;
    s32 phi_r26_4;
    s32 phi_r24_2;
    f32 phi_f28;

    if ((s16) lbl_80385BC2 != 0) {
        phi_r26 = &lbl_80385BBC;
        phi_r25 = (u8 *)&lbl_80299748 + 0x2F0;
        phi_r28 = (u8 *)&lbl_80299748 + 0x290;
        phi_r27 = &lbl_80385BB4;
        phi_r24 = 0;
        do {
            temp_r3 = *phi_r26;
            temp_r29 = *(phi_r28 + (*phi_r27 * 2));
            if (temp_r3 < 0x100) {
                temp_r4 = 4 * temp_r3;
                temp_r30 = phi_r25 + (temp_r4 - 4);
                temp_r0 = (u32) (u64) fn_80135BAC((u32) ((u8 *)&lbl_80299748 + 0x260), temp_r4) - lbl_80385BA8;
                temp_r4_2 = (s16) ((f32) temp_r0 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
                phi_r0 = (u32) temp_r0;
                if (temp_r4_2 > (s16) M2C_FIELD(temp_r30, s16 *, 0)) {
                    M2C_FIELD(temp_r30, s16 *, 4) = temp_r4_2;
                    *phi_r26 += 1;
                    M2C_FIELD(temp_r30, s16 *, 6) = temp_r29;
                }
            } else {
                temp_r0_2 = (u32) (u64) fn_80135BAC((u32) ((u8 *)&lbl_80299748 + 0x260), ((s32)0)) - lbl_80385BA8;
                M2C_FIELD((u32) phi_r25, s16 *, 0x3FC) = (s16) ((f32) temp_r0_2 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
                M2C_FIELD((phi_r25 + 0x3FC), s16 *, 2) = -0x1000;
                phi_r0 = (u32) temp_r0_2;
            }
            temp_r24 = phi_r24 + 1;
            phi_r26 += 2;
            phi_r25 += 0x400;
            phi_r28 += 0x20;
            phi_r27 += 2;
            phi_r24 = temp_r24;
        } while (temp_r24 < 3);
        temp_r25 = (phi_r0 / (u32) (*(u32 *)0x800000F8 / 240)) + 1;
        phi_r25_2 = temp_r25;
        if (temp_r25 > 4) {
            phi_r25_2 = 4;
        }
        if ((s16) !lbl_80385BC4) {
            temp_f29 = lbl_80386CF4;
            phi_r28_2 = 0;
loop_14:
            if (phi_r28_2 <= phi_r25_2) {
                phi_r27_2 = 0U;
                do {
                    fn_80015B38(phi_r27_2, (u32) phi_r28_2, ((s32)0), ((s32)0), ((s32)0), lbl_80386CE8, (lbl_80385BC8 * (f32) phi_r28_2) + temp_f29);
                    temp_r27 = phi_r27_2 + 1;
                    phi_r27_2 = (u32) temp_r27;
                } while (temp_r27 < 3);
                phi_r28_2 += 1;
                goto loop_14;
            }
            temp_f30 = lbl_80386CF4;
            temp_f29_2 = lbl_80386CEC;
            phi_r26_2 = 0;
loop_17:
            if (phi_r26_2 <= phi_r25_2) {
                fn_80017F98(-0x10000, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                phi_r26_2 += 1;
                goto loop_17;
            }
            fn_80017F98(-0xFF0100, 0x88888889, 0x43300000, a = (s32) lbl_80385B34;   /* once, before the first call that uses it */, ((s32)0));
            return;
        }
        temp_f31 = lbl_80386D24;
        temp_f29_3 = lbl_80386CE8;
        phi_r27_3 = 0;
loop_23:
        if (phi_r27_3 <= phi_r25_2) {
            phi_r26_3 = 0U;
            do {
                fn_80015B38(phi_r26_3, (u32) phi_r27_3, ((s32)0), ((s32)0), ((s32)0), -((temp_f31 * (f32) phi_r27_3) - temp_f29_3), lbl_80386CF4);
                temp_r26 = phi_r26_3 + 1;
                phi_r26_3 = (u32) temp_r26;
            } while (temp_r26 < 3);
            phi_r27_3 += 1;
            goto loop_23;
        }
        temp_f30_2 = lbl_80386CF4;
        temp_f31_2 = lbl_80386CEC;
        temp_f28 = -((lbl_80386D24 * (f32) phi_r25_2) - lbl_80386D14);
        phi_r26_4 = 0;
        do {
            fn_80017F98(-0x10000, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_r26_2 = phi_r26_4 + 1;
            phi_r26_4 = temp_r26_2;
        } while (temp_r26_2 < 2);
        temp_f31_3 = lbl_80386D10;
        phi_r24_2 = 0;
        phi_f28 = (f32) lbl_80385B34 / (f32) (*(u32 *)0x800000F8 / 240);
loop_33:
        if (phi_r24_2 <= phi_r25_2) {
            if (phi_f28 > temp_f31_3) {
                ((s32)0);
                if (phi_f28 == lbl_80386CEC) {

                }
                temp_f28_2 = phi_f28 - lbl_80386CEC;
                fn_80017F98(-0xFF0100, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                phi_f28 = temp_f28_2;
            }
            phi_r24_2 += 1;
            goto loop_33;
        }
    }
}
