#include "types.h"

__declspec(section ".data") extern f64 lbl_80219F60;

u32 fn_801AFEB0(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK __attribute__((aligned(16))) sp8;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f10;
    f64 temp_f10_2;
    f64 temp_f12;
    f64 temp_f12_2;
    f64 temp_f13;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f29;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f30;
    f64 temp_f31;
    f64 temp_f3;
    f64 temp_f3_2;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f5;
    f64 temp_f5_2;
    f64 temp_f6;
    f64 temp_f6_2;
    f64 temp_f7;
    f64 temp_f7_2;
    f64 temp_f8;
    f64 temp_f8_2;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r23;
u32 var_r25;
    s32 var_r26;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    u32 var_r3;
    void *temp_r24;
    void *temp_r24_2;
    void *temp_r24_3;
    u32 temp_r24_4;

    var_r23 = 0;
    var_r25 = 0;
    var_r6 = 0;
    do {
        var_r7 = var_r25 * 8;
        var_r27 = 0;
        var_ctr = 4;
loop_2:
        temp_r24 = (void *)(arg2 + var_r27);
        temp_r27 = var_r27 + 8;
        temp_f31 = *((u8 *) (arg0) + var_r6);
        temp_f12 = *((u8 *) arg0+ ((var_r25 + 1) * 8));
        temp_f10 = *((u8 *) (arg0) + ((var_r25 + 2) * 8));
        temp_f8 = *((u8 *) (arg0) + ((var_r25 + 3) * 8));
        temp_f7 = M2C_FIELD(temp_r24, f64 *, 0x100);
        temp_f6 = *((u8 *) (arg0) + ((var_r25 + 4) * 8));
        temp_f5 = M2C_FIELD(temp_r24, f64 *, 0x140);
        temp_f4 = *((u8 *) (arg0) + ((var_r25 + 5) * 8));
        temp_f3 = M2C_FIELD(temp_r24, f64 *, 0x180);
        temp_f1 = M2C_FIELD(temp_r24, f64 *, 0x1C0);
        temp_r24_2 = (void *) (arg2 + temp_r27);
        temp_f29 = (M2C_FIELD(temp_r24, f64 *, 0xC0) * temp_f8) + ((M2C_FIELD(temp_r24, f64 *, 0x80) * temp_f10) + ((M2C_FIELD(temp_r24, f64 *, 0x40) * temp_f12) + ((M2C_FIELD(temp_r24, f64 *, 0) * temp_f31) + lbl_80219F60)));
        temp_f2 = *((u8 *) (arg0) + ((var_r25 + 6) * 8));
        temp_f0 = *((u8 *) (arg0) + ((var_r25 + 7) * 8));
        var_r27 = temp_r27 + 8;
        *(&sp8 + var_r7) = (temp_f1 * temp_f0) + ((temp_f3 * temp_f2) + ((temp_f5 * temp_f4) + ((temp_f7 * temp_f6) + temp_f29)));
        temp_r7 = var_r7 + 8;
        *(&sp8 + temp_r7) = (M2C_FIELD(temp_r24_2, f64 *, 0x1C0) * temp_f0) + ((M2C_FIELD(temp_r24_2, f64 *, 0x180) * temp_f2) + ((M2C_FIELD(temp_r24_2, f64 *, 0x140) * temp_f4) + ((M2C_FIELD(temp_r24_2, f64 *, 0x100) * temp_f6) + ((M2C_FIELD(temp_r24_2, f64 *, 0xC0) * temp_f8) + ((M2C_FIELD(temp_r24_2, f64 *, 0x80) * temp_f10) + ((M2C_FIELD(temp_r24_2, f64 *, 0x40) * temp_f12) + ((M2C_FIELD(temp_r24_2, f64 *, 0) * temp_f31) + lbl_80219F60)))))));
        var_r7 = temp_r7 + 8;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_2;
        }
        var_r23 += 1;
        var_r6 += 0x40;
        var_r25 += 8;
    } while (var_r23 < 8);
    var_r27_2 = 0;
    var_r3 = 0;
    do {
        var_r26 = 0;
        var_r6_2 = var_r27_2 * 8;
        var_ctr_2 = 4;
loop_6:
        temp_r24_3 = (void *) (arg2 + var_r26);
        temp_r26 = var_r26 + 8;
        temp_f13 = *(&sp8 + var_r3);
        temp_f12_2 = *(&sp8 + ((var_r27_2 + 8) * 8));
        temp_f10_2 = *(&sp8 + ((var_r27_2 + 0x10) * 8));
        temp_f8_2 = *(&sp8 + ((var_r27_2 + 0x18) * 8));
        temp_f7_2 = M2C_FIELD(temp_r24_3, f64 *, 0x100);
        temp_f6_2 = *(&sp8 + ((var_r27_2 + 0x20) * 8));
        temp_f5_2 = M2C_FIELD(temp_r24_3, f64 *, 0x140);
        temp_f4_2 = *(&sp8 + ((var_r27_2 + 0x28) * 8));
        temp_f3_2 = M2C_FIELD(temp_r24_3, f64 *, 0x180);
        temp_f1_2 = M2C_FIELD(temp_r24_3, f64 *, 0x1C0);
        temp_r24_4 = arg2 + temp_r26;
        temp_f30 = (M2C_FIELD(temp_r24_3, f64 *, 0xC0) * temp_f8_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0x80) * temp_f10_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0x40) * temp_f12_2) + ((M2C_FIELD(temp_r24_3, f64 *, 0) * temp_f13) + lbl_80219F60)));
        temp_f2_2 = *(&sp8 + ((var_r27_2 + 0x30) * 8));
        temp_f0_2 = *(&sp8 + ((var_r27_2 + 0x38) * 8));
        var_r26 = temp_r26 + 8;
        *((u8 *) arg1+ var_r6_2) = (temp_f1_2 * temp_f0_2) + ((temp_f3_2 * temp_f2_2) + ((temp_f5_2 * temp_f4_2) + ((temp_f7_2 * temp_f6_2) + temp_f30)));
        temp_r6 = var_r6_2 + 0x40;
        *((u8 *) arg1+ temp_r6) = (M2C_FIELD(temp_r24_4, f64 *, 0x1C0) * temp_f0_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x180) * temp_f2_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x140) * temp_f4_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x100) * temp_f6_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0xC0) * temp_f8_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x80) * temp_f10_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0x40) * temp_f12_2) + ((M2C_FIELD(temp_r24_4, f64 *, 0) * temp_f13) + lbl_80219F60)))))));
        var_r6_2 = temp_r6 + 0x40;
        var_ctr_2 -= 1;
        if (var_ctr_2) {
            goto loop_6;
        }
        var_r27_2 += 1;
        var_r3 += 8;
    } while (var_r27_2 < 8);
    return var_r3;
}
