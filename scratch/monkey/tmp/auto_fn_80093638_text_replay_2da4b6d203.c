#include "types.h"

extern u32 fn_8001475C();                          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802C9640;
__declspec(section ".data") extern M2C_UNK lbl_802CBFF0;
__declspec(section ".data") extern M2C_UNK lbl_802CC4F0;
extern const f32 lbl_8038864C;
extern const f32 lbl_80388658;

u32 fn_80093638(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    M2C_UNK *var_r10;
    M2C_UNK *var_r11;
    M2C_UNK *var_r21;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r21;
    s16 temp_r25;
    s16 temp_r26;
    s16 temp_r27;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r4_3;
    s16 temp_r4_4;
    s16 temp_r4_5;
    s16 temp_r4_6;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 temp_r5_3;
    s16 temp_r6;
    s16 temp_r7;
    s16 temp_r8;
    s16 temp_r8_2;
    s16 var_ctr;
    s32 var_r23;
    u32 var_r22;
    u32 var_r3;
    u8 *var_r28;

    if (arg0 != 0) {
        goto block_2;
    }
    return -1U;
block_2:
    temp_r4 = M2C_FIELD(arg0, s16 *, 0xA);
    if ((u32) *((u8 *)&lbl_802C9640 + (temp_r4 * 4)) != 0U) {
        goto block_4;
    }
    return -1U;
block_4:
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x10);
    if (temp_f1 < lbl_80388658) {
        goto block_6;
    }
    ((s32)0);
    if (temp_f1 != lbl_8038864C) {
        goto block_11;
    }
block_6:
    var_r3 = fn_80092630((u32) &lbl_802CBFF0, (u32) temp_r4, (u32) M2C_FIELD(arg0, s16 *, 4), M2C_FIELD(arg0, f32 *, 0x18), farg1, farg2, farg3, farg4, farg5, ((s32)0), ((s32)0));
    temp_r4_2 = M2C_FIELD(arg0, s16 *, 6);
    if (temp_r4_2 < 0) {
        goto block_26;
    }
    if (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (temp_r4_2 * 0xC)), s16 *, 0xA) & 1) {
        goto block_9;
    }
    M2C_FIELD(&lbl_802CBFF0, f32 *, 0) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CBFF0, f32 *, 4) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CBFF0, f32 *, 8) = (f32) lbl_80388658;
block_9:
    if (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (M2C_FIELD(arg0, s16 *, 6) * 0xC)), s16 *, 0xA) & 2) {
        goto block_26;
    }
    M2C_FIELD(&lbl_802CBFF0, s16 *, 0xC) = 0;
    M2C_FIELD(&lbl_802CBFF0, s16 *, 0xE) = 0;
    M2C_FIELD(&lbl_802CBFF0, s16 *, 0x10) = 0;
    goto block_26;
block_11:
    fn_80092630((u32) &lbl_802CC4F0, (u32) temp_r4, (u32) M2C_FIELD(arg0, s16 *, 4), M2C_FIELD(arg0, f32 *, 0x18), farg1, farg2, farg3, farg4, farg5, ((s32)0), ((s32)0));
    var_r28 = (u8 *)&lbl_802CC4F0 + 0x500;
    var_r3 = fn_80092630((u32) var_r28, (u32) M2C_FIELD(arg0, s16 *, 0xC), (u32) M2C_FIELD(arg0, s16 *, 4), M2C_FIELD(arg0, f32 *, 0x1C), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r4_3 = M2C_FIELD(arg0, s16 *, 6);
    if (temp_r4_3 < 0) {
        goto block_16;
    }
    if (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (temp_r4_3 * 0xC)), s16 *, 0xA) & 1) {
        goto block_14;
    }
    M2C_FIELD(&lbl_802CC4F0, f32 *, 0) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CC4F0, f32 *, 4) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CC4F0, f32 *, 8) = (f32) lbl_80388658;
block_14:
    if (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (M2C_FIELD(arg0, s16 *, 6) * 0xC)), s16 *, 0xA) & 2) {
        goto block_16;
    }
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0xC) = 0;
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0xE) = 0;
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0x10) = 0;
block_16:
    temp_r4_4 = M2C_FIELD(arg0, s16 *, 8);
    if (temp_r4_4 < 0) {
        goto block_21;
    }
    if (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (temp_r4_4 * 0xC)), s16 *, 0xA) & 1) {
        goto block_19;
    }
    M2C_FIELD(&lbl_802CC4F0, f32 *, 0x500) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CC4F0, f32 *, 0x504) = (f32) lbl_80388658;
    M2C_FIELD(&lbl_802CC4F0, f32 *, 0x508) = (f32) lbl_80388658;
block_19:
    if (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0) + (M2C_FIELD(arg0, s16 *, 8) * 0xC)), s16 *, 0xA) & 2) {
        goto block_21;
    }
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0x50C) = 0;
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0x50E) = 0;
    M2C_FIELD(&lbl_802CC4F0, s16 *, 0x510) = 0;
block_21:
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x10);
    var_r11 = &lbl_802CC4F0;
    temp_r0 = M2C_FIELD(arg0, s16 *, 4);
    var_r10 = &lbl_802CBFF0;
    temp_f0 = lbl_8038864C - temp_f1_2;
    var_ctr = temp_r0;
    if (temp_r0 <= 0) {
        goto block_26;
    }
loop_22:
    temp_r26 = M2C_FIELD(var_r28, s16 *, 0x10);
    temp_r25 = M2C_FIELD(var_r28, s16 *, 0xC);
    temp_r27 = M2C_FIELD(var_r28, s16 *, 0xE);
    temp_r0_2 = temp_r26 + 0x8000;
    temp_r5 = 0x8000 - temp_r27;
    temp_r7 = M2C_FIELD(var_r11, s16 *, 0xE);
    temp_r4_5 = temp_r25 + 0x8000;
    temp_r8 = M2C_FIELD(var_r11, s16 *, 0x10);
    temp_r4_6 = temp_r7 - temp_r5;
    temp_r6 = temp_r7 - temp_r27;
    temp_r0_3 = temp_r8 - temp_r0_2;
    temp_r21 = M2C_FIELD(var_r11, s16 *, 0xC);
    temp_r5_2 = temp_r8 - temp_r26;
    temp_r8_2 = temp_r21 - temp_r25;
    temp_r5_3 = temp_r21 - temp_r4_5;
    M2C_FIELD(var_r10, f32 *, 0) = (f32) ((M2C_FIELD(var_r28, f32 *, 0) * temp_f0) + (M2C_FIELD(var_r11, f32 *, 0) * temp_f1_2));
    M2C_FIELD(var_r10, f32 *, 4) = (f32) ((M2C_FIELD(var_r28, f32 *, 4) * temp_f0) + (M2C_FIELD(var_r11, f32 *, 4) * temp_f1_2));
    M2C_FIELD(var_r10, f32 *, 8) = (f32) ((M2C_FIELD(var_r28, f32 *, 8) * temp_f0) + (M2C_FIELD(var_r11, f32 *, 8) * temp_f1_2));
    if ((u32) ((temp_r8_2 * temp_r8_2) + ((temp_r6 * temp_r6) + (temp_r5_2 * temp_r5_2))) >= (u32) ((temp_r5_3 * temp_r5_3) + ((temp_r4_6 * temp_r4_6) + (temp_r0_3 * temp_r0_3)))) {
        goto block_24;
    }
    M2C_FIELD(var_r10, s16 *, 0xC) = (s16) (((f32) temp_r8_2 * temp_f1_2) + (f32) temp_r25);
    M2C_FIELD(var_r10, s16 *, 0xE) = (s16) (((f32) temp_r6 * temp_f1_2) + (f32) temp_r27);
    M2C_FIELD(var_r10, s16 *, 0x10) = (s16) (((f32) temp_r5_2 * temp_f1_2) + (f32) temp_r26);
    goto block_25;
block_24:
    M2C_FIELD(var_r10, s16 *, 0xC) = (s16) (((f32) temp_r5_3 * temp_f1_2) + (f32) temp_r4_5);
    M2C_FIELD(var_r10, s16 *, 0xE) = (s16) (((f32) temp_r4_6 * temp_f1_2) + (f32) temp_r5);
    M2C_FIELD(var_r10, s16 *, 0x10) = (s16) (((f32) temp_r0_3 * temp_f1_2) + (f32) temp_r0_2);
block_25:
    var_r28 += 0x14;
    var_r11 += 0x14;
    var_r10 += 0x14;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_22;
    }
block_26:
    var_r22 = arg0;
    var_r21 = &lbl_802CBFF0;
    var_r23 = 0;
    goto loop_31;
block_27:
    sp10 = M2C_FIELD(var_r21, f32 *, 0);
    sp14 = M2C_FIELD(var_r21, f32 *, 4);
    sp18 = M2C_FIELD(var_r21, f32 *, 8);
    sp8 = M2C_FIELD(var_r21, s16 *, 0xC);
    spA = M2C_FIELD(var_r21, s16 *, 0xE);
    spC = M2C_FIELD(var_r21, s16 *, 0x10);
    fn_800139B8(var_r22 + 0xDC8, (s32) &sp8, 0, (s32) &sp10);
    if ((s8) M2C_FIELD(arg0 + (var_r23 + 0x24), M2C_UNK *, 0) < 0) {
        goto block_29;
    }
    var_r3 = fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_30;
block_29:
    var_r3 = fn_8001475C(var_r22 + 0x708, var_r22 + 0xDC8);
block_30:
    var_r21 += 0x14;
    var_r22 += 0x30;
    var_r23 += 1;
loop_31:
    if (var_r23 < (s16) M2C_FIELD(arg0, s16 *, 4)) {
        goto block_27;
    }
    return var_r3;
}
