#include "types.h"

__declspec(section ".data") extern f64 lbl_80219F60;

u32 fn_801AFEB0(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK sp8;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f10;
    f64 temp_f10_2;
    f64 temp_f12;
    f64 temp_f12_2;
    f64 temp_f13;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f31;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f6;
    f64 temp_f6_2;
    f64 temp_f8;
    f64 temp_f8_2;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r23;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r6;
    s32 temp_r7;
    u32 temp_r3;
    void *temp_r24;
    void *temp_r24_2;
    void *temp_r24_3;
    void *temp_r24_4;
    s32 phi_r27;
    s32 phi_r25;
    s32 phi_r6;
    s32 phi_r7;
    s32 phi_ctr;
    s32 phi_r23;
    s32 phi_r26;
    s32 phi_r27_2;
    u32 phi_r3;
    s32 phi_r6_2;
    s32 phi_ctr_2;

    phi_r25 = 0;
    phi_r6 = 0;
    phi_r23 = 0;
    do {
        phi_r27 = 0;
        phi_r7 = phi_r25 * 8;
        phi_ctr = 4;
loop_2:
        temp_r24 = arg2 + phi_r27;
        temp_r27 = phi_r27 + 8;
        temp_f31 = *(arg0 + phi_r6);
        temp_f12 = *(arg0 + ((phi_r25 + 1) * 8));
        temp_f10 = *(arg0 + ((phi_r25 + 2) * 8));
        temp_f8 = *(arg0 + ((phi_r25 + 3) * 8));
        temp_f6 = *(arg0 + ((phi_r25 + 4) * 8));
        temp_f4 = *(arg0 + ((phi_r25 + 5) * 8));
        temp_r24_2 = arg2 + temp_r27;
        temp_f2 = *(arg0 + ((phi_r25 + 6) * 8));
        temp_f0 = *(arg0 + ((phi_r25 + 7) * 8));
        *(&sp8 + phi_r7) = (M2C_FIELD(temp_r24, f64 *, 0x1C0) * temp_f0) + ((M2C_FIELD(temp_r24, f64 *, 0x180) * temp_f2) + ((M2C_FIELD(temp_r24, f64 *, 0x140) * temp_f4) + ((M2C_FIELD(temp_r24, f64 *, 0x100) * temp_f6) + ((M2C_FIELD(temp_r24, f64 *, 0xC0) * temp_f8) + ((M2C_FIELD(temp_r24, f64 *, 0x80) * temp_f10) + ((M2C_FIELD(temp_r24, f64 *, 0x40) * temp_f12) + ((M2C_FIELD(temp_r24, f64 *, 0) * temp_f31) + lbl_80219F60)))))));
        temp_r7 = phi_r7 + 8;
        *(&sp8 + temp_r7) = (M2C_FIELD(temp_r24_2, f64 *, 0x1C0) * temp_f0) + ((M2C_FIELD(temp_r24_2, f64 *, 0x180) * temp_f2) + ((M2C_FIELD(temp_r24_2, f64 *, 0x140) * temp_f4) + ((M2C_FIELD(temp_r24_2, f64 *, 0x100) * temp_f6) + ((M2C_FIELD(temp_r24_2, f64 *, 0xC0) * temp_f8) + ((M2C_FIELD(temp_r24_2, f64 *, 0x80) * temp_f10) + ((M2C_FIELD(temp_r24_2, f64 *, 0x40) * temp_f12) + ((M2C_FIELD(temp_r24_2, f64 *, 0) * temp_f31) + lbl_80219F60)))))));
        temp_ctr = phi_ctr - 1;
        phi_r27 = temp_r27 + 8;
        phi_r7 = temp_r7 + 8;
        phi_ctr = temp_ctr;
        if (temp_ctr != 0) {
            goto loop_2;
        }
        temp_r23 = phi_r23 + 1;
        phi_r25 += 8;
        phi_r6 += 0x40;
        phi_r23 = temp_r23;
    } while (temp_r23 < 8);
    phi_r27_2 = 0;
    phi_r3 = 0U;
    do {
        phi_r26 = 0;
        phi_r6_2 = phi_r27_2 * 8;
        phi_ctr_2 = 4;
loop_6:
        temp_r24_3 = arg2 + phi_r26;
        temp_r26 = phi_r26 + 8;
        temp_f13 = *(&sp8 + phi_r3);
        temp_f12_2 = *(&sp8 + ((phi_r27_2 + 8) * 8));
        temp_f10_2 = *(&sp8 + ((phi_r27_2 + 0x10) * 8));
        temp_f8_2 = *(&sp8 + ((phi_r27_2 + 0x18) * 8));
        temp_f6_2 = *(&sp8 + ((phi_r27_2 + 0x20) * 8));
        temp_f4_2 = *(&sp8 + ((phi_r27_2 + 0x28) * 8));
        temp_r24_4 = arg2 + temp_r26;
        temp_f2_2 = *(&sp8 + ((phi_r27_2 + 0x30) * 8));
        temp_f0_2 = *(&sp8 + ((phi_r27_2 + 0x38) * 8));
        *(arg1 + phi_r6_2) = (M2C_FIELD(temp_r24_3, f64 *, 0x1C0) * temp_f0_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0x180) * temp_f2_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0x140) * temp_f4_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0x100) * temp_f6_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0xC0) * temp_f8_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0x80) * temp_f10_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0x40) * temp_f12_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0) * temp_f13) + lbl_80219F60)))))));
        temp_r6 = phi_r6_2 + 0x40;
        *(arg1 + temp_r6) = (M2C_FIELD(temp_r24_4, f64 *, 0x1C0) * temp_f0_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x180) * temp_f2_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x140) * temp_f4_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x100) * temp_f6_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0xC0) * temp_f8_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x80) * temp_f10_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x40) * temp_f12_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0) * temp_f13) + lbl_80219F60)))))));
        temp_ctr_2 = phi_ctr_2 - 1;
        phi_r26 = temp_r26 + 8;
        phi_r6_2 = temp_r6 + 0x40;
        phi_ctr_2 = temp_ctr_2;
        if (temp_ctr_2 != 0) {
            goto loop_6;
        }
        temp_r27_2 = phi_r27_2 + 1;
        temp_r3 = phi_r3 + 8;
        phi_r27_2 = temp_r27_2;
        phi_r3 = temp_r3;
    } while (temp_r27_2 < 8);
    return temp_r3;
}