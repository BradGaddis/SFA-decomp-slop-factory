#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80299748;
extern u32 lbl_80385B34;
extern s32 lbl_80385BA8;
extern s16 lbl_80385BB4;
extern s16 lbl_80385BBC;
extern s16 lbl_80385BC2;
extern s16 lbl_80385BC4;
extern f32 lbl_80385BC8;
extern const f32 lbl_80386CE8;
extern const f32 lbl_80386CEC;
extern f32 lbl_80386CF4;
extern f32 lbl_80386D10;
extern const f32 lbl_80386D14;
extern const f32 lbl_80386D24;

void fn_80015E8C(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 var_f28;
    s16 *var_r26;
    s16 *var_r27;
    s16 temp_r29;
    s16 temp_r3;
    s16 temp_r4_2;
    s32 var_r0;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r25_2;
    s32 var_r26_2;
    s32 var_r26_4;
    s32 var_r27_3;
    s32 var_r28_2;
    u32 temp_r4;
    u32 var_r26_3;
    u32 var_r27_2;
    void *temp_r30;
    u8 *var_r25;
    u8 *var_r28;

    if ((s16) lbl_80385BC2 == 0) {
        goto block_34;
    }
    var_r28 = (u8 *)&lbl_80299748 + 0x290;
    var_r25 = (u8 *)&lbl_80299748 + 0x2F0;
    var_r24 = 0;
    var_r27 = &lbl_80385BB4;
    var_r26 = &lbl_80385BBC;
loop_2:
    temp_r3 = *var_r26;
    temp_r29 = *(var_r28 + (*var_r27 * 2));
    if (temp_r3 >= 0x100) {
        goto block_5;
    }
    temp_r4 = temp_r3 * 4;
    temp_r30 = var_r25 + (temp_r4 - 4);
    var_r0 = (u32) (u64) fn_80135BAC((u32) ((u8 *)&lbl_80299748 + 0x260), temp_r4) - lbl_80385BA8;
    temp_r4_2 = (s16) ((f32) var_r0 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
    if (temp_r4_2 <= (s16) M2C_FIELD(temp_r30, s16 *, 0)) {
        goto block_6;
    }
    M2C_FIELD(temp_r30, s16 *, 4) = temp_r4_2;
    *var_r26 += 1;
    M2C_FIELD(temp_r30, s16 *, 6) = temp_r29;
    goto block_6;
block_5:
    var_r0 = (u32) (u64) fn_80135BAC((u32) ((u8 *)&lbl_80299748 + 0x260), ((s32)0)) - lbl_80385BA8;
    M2C_FIELD((u32) var_r25, s16 *, 0x3FC) = (s16) ((f32) var_r0 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
    M2C_FIELD((var_r25 + 0x3FC), s16 *, 2) = -0x1000;
block_6:
    var_r24 += 1;
    var_r27 += 2;
    var_r26 += 2;
    var_r25 += 0x400;
    var_r28 += 0x20;
    if (var_r24 < 3) {
        goto loop_2;
    }
    var_r25_2 = ((u32) var_r0 / (u32) (*(u32 *)0x800000F8 / 240)) + 1;
    if (var_r25_2 <= 4) {
        goto block_9;
    }
    var_r25_2 = 4;
block_9:
    if ((s16) lbl_80385BC4 != 0) {
        goto block_19;
    }
    var_r28_2 = 0;
    temp_f29 = lbl_80386CF4;
    goto loop_14;
block_11:
    var_r27_2 = 0;
loop_12:
    fn_80015B38(var_r27_2, (u32) var_r28_2, ((s32)0), ((s32)0), ((s32)0), lbl_80386CE8, (lbl_80385BC8 * (f32) var_r28_2) + temp_f29);
    var_r27_2 += 1;
    if ((s32) var_r27_2 < 3) {
        goto loop_12;
    }
    var_r28_2 += 1;
loop_14:
    if (var_r28_2 <= var_r25_2) {
        goto block_11;
    }
    var_r26_2 = 0;
    temp_f30 = lbl_80386CF4;
    temp_f29_2 = lbl_80386CEC;
    goto loop_17;
block_16:
    fn_80017F98(-0x10000, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r26_2 += 1;
loop_17:
    if (var_r26_2 <= var_r25_2) {
        goto block_16;
    }
    fn_80017F98(-0xFF0100, 0x88888889, 0x43300000, (s32) lbl_80385B34, ((s32)0));
    return;
block_19:
    temp_f31 = lbl_80386D24;
    var_r27_3 = 0;
    temp_f29_3 = lbl_80386CE8;
    goto loop_23;
block_20:
    var_r26_3 = 0;
loop_21:
    fn_80015B38(var_r26_3, (u32) var_r27_3, ((s32)0), ((s32)0), ((s32)0), -((temp_f31 * (f32) var_r27_3) - temp_f29_3), lbl_80386CF4);
    var_r26_3 += 1;
    if ((s32) var_r26_3 < 3) {
        goto loop_21;
    }
    var_r27_3 += 1;
loop_23:
    if (var_r27_3 <= var_r25_2) {
        goto block_20;
    }
    var_r26_4 = 0;
    temp_f30_2 = lbl_80386CF4;
    temp_f31_2 = lbl_80386CEC;
    temp_f28 = -((lbl_80386D24 * (f32) var_r25_2) - lbl_80386D14);
loop_25:
    fn_80017F98(-0x10000, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r26_4 += 1;
    if (var_r26_4 < 2) {
        goto loop_25;
    }
    var_r24_2 = 0;
    temp_f31_3 = lbl_80386D10;
    var_f28 = (f32) lbl_80385B34 / (f32) (*(u32 *)0x800000F8 / 240);
    goto loop_33;
block_27:
    if (!(var_f28 > temp_f31_3)) {
        goto block_32;
    }
    ((s32)0);
    if (var_f28 != lbl_80386CEC) {
        goto block_30;
    }
    goto block_31;
block_30:
block_31:
    var_f28 -= lbl_80386CEC;
    fn_80017F98(-0xFF0100, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_32:
    var_r24_2 += 1;
loop_33:
    if (var_r24_2 <= var_r25_2) {
        goto block_27;
    }
block_34:
    return;
}
