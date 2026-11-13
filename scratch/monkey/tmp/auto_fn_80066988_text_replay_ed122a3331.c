#include "types.h"

extern f32 fn_80011C68();                       /* extern */
extern f32 fn_8001475C();                       /* extern */
extern M2C_UNK fn_80014854();                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;
extern s16 lbl_80385D98;
extern s16 lbl_80385DA4;
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;
extern f64 lbl_80387DC8;
extern f32 lbl_80387DDC;
extern const f32 lbl_80387DE0;

u32 fn_80066988(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp18;
    f32 sp14;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f31;
    s16 var_r0;
    u8 *temp_r29;
    void *temp_r30;
    void *temp_r4;
    void *temp_r5;

    var_f31 = farg0;
    sp8 = -1;
    lbl_80385D84 = -1;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1;
    __typeof__(fn_80060578((u32) temp_r29, (u32) &sp24, (u32) &sp8, var_f31, M2C_ERROR(/* Read from unset register $f2 */))) __m2c_bw1;
    __typeof__(fn_8005FE44((u32) temp_r29, (u32) &sp24, (u32) &sp8, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))) __m2c_bw2;
    __typeof__(fn_80060578((u32) temp_r29, (u32) &sp24, (u32) &sp8, var_f31, M2C_ERROR(/* Read from unset register $f2 */))) __m2c_bw3;
    __typeof__(fn_8005FE44((u32) temp_r29, (u32) &sp24, (u32) &sp8, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))) __m2c_bw4;
    __typeof__(fn_80060578((u32) temp_r29, (u32) &sp24, (u32) &sp8, var_f31, M2C_ERROR(/* Read from unset register $f2 */))) __m2c_bw5;
    if (arg0 < 0) {
        goto block_2;
    }
    if ((s32) arg0 < 0x2D0) {
        goto block_3;
    }
block_2:
    return (*( u32 *)(void *)&(lbl_80387DDC));
block_3:
    temp_r29 = *((u8 *)&lbl_802B2CD0 + 0x260 + (arg0 * 4));
    if (temp_r29 != NULL) {
        goto block_5;
    }
    return (*( u32 *)(void *)&(lbl_80387DDC));
block_5:
    temp_f4 = M2C_FIELD(arg3, f32 *, 0);
    temp_f3 = lbl_80387DE0 + M2C_FIELD(arg3, f32 *, 4);
    temp_f1 = M2C_FIELD(arg3, f32 *, 8);
    sp24 = temp_f4;
    sp28 = temp_f3;
    sp2C = temp_f1;
    temp_r30 = (u8 *)&lbl_802B2CD0 + 0x59A0;
    M2C_FIELD(temp_r30, s32 *, 0x14) = (s32) M2C_ERROR(/* unknown instruction: mfspr $r0, GQR5 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r3 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR6, $r0 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR7, $r0 */);
    if (arg1 == 0) {
        goto block_10;
    }
    fn_80013454(temp_f1, farg1, temp_f3, temp_f4, farg4, farg5);
    if (!(fabs(lbl_80387DA0 - M2C_FIELD(arg1, f32 *, 0x10)) < (f32) lbl_80387DC8)) {
        goto block_9;
    }
    temp_f5 = M2C_FIELD(temp_r29, f32 *, 0x48);
    temp_f6 = M2C_FIELD(arg3, f32 *, 8) - sp20;
    temp_f4_2 = M2C_FIELD(arg3, f32 *, 0) - sp18;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (((temp_f4_2 * temp_f4_2) + (temp_f6 * temp_f6)) != (temp_f5 * temp_f5)) {
        goto block_17;
    }
    fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, arg1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    lbl_80385DA4 = 1;
    __m2c_bw1 = (fn_80060578((u32) temp_r29, (u32) &sp24, (u32) &sp8, var_f31, M2C_ERROR(/* Read from unset register $f2 */)));
    var_f31 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_17;
block_9:
    fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, arg1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    lbl_80385DA4 = 1;
    __m2c_bw2 = (fn_8005FE44((u32) temp_r29, (u32) &sp24, (u32) &sp8, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
    var_f31 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_17;
block_10:
    if (arg2 == 0) {
        goto block_15;
    }
    fn_80015884(&sp18, temp_r29 + 0x3C, (void *) arg2);
    if (!(fabs(lbl_80387DA0 - M2C_FIELD(arg2, f32 *, 0x14)) < (f32) lbl_80387DC8)) {
        goto block_14;
    }
    temp_f5_2 = M2C_FIELD(temp_r29, f32 *, 0x48);
    temp_f6_2 = M2C_FIELD(arg3, f32 *, 8) - sp20;
    temp_f4_3 = M2C_FIELD(arg3, f32 *, 0) - sp18;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (((temp_f4_3 * temp_f4_3) + (temp_f6_2 * temp_f6_2)) != (temp_f5_2 * temp_f5_2)) {
        goto block_17;
    }
    fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8, arg2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    lbl_80385DA4 = 1;
    __m2c_bw3 = (fn_80060578((u32) temp_r29, (u32) &sp24, (u32) &sp8, var_f31, M2C_ERROR(/* Read from unset register $f2 */)));
    var_f31 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_17;
block_14:
    fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8, arg2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    lbl_80385DA4 = 1;
    __m2c_bw4 = (fn_8005FE44((u32) temp_r29, (u32) &sp24, (u32) &sp8, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
    var_f31 = (*( f32 *)(void *)&__m2c_bw4);
    goto block_17;
block_15:
    fn_80014854((u8 *)&lbl_802B2CD0 + 0x59D8);
    fn_80014854((u8 *)&lbl_802B2CD0 + 0x5A08);
    lbl_80385DA4 = 0;
    temp_f3_2 = M2C_FIELD(arg3, f32 *, 8) - M2C_FIELD(temp_r29, f32 *, 0x44);
    temp_f1_2 = M2C_FIELD(temp_r29, f32 *, 0x48);
    temp_f4_4 = M2C_FIELD(arg3, f32 *, 0) - M2C_FIELD(temp_r29, f32 *, 0x3C);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (((temp_f4_4 * temp_f4_4) + (temp_f3_2 * temp_f3_2)) != (temp_f1_2 * temp_f1_2)) {
        goto block_17;
    }
    __m2c_bw5 = (fn_80060578((u32) temp_r29, (u32) &sp24, (u32) &sp8, var_f31, M2C_ERROR(/* Read from unset register $f2 */)));
    var_f31 = (*( f32 *)(void *)&__m2c_bw5);
block_17:
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r0 */);
    if (arg4 == 0) {
        goto block_42;
    }
    M2C_FIELD(arg4, s16 *, 0) = -1;
    M2C_FIELD(arg4, s16 *, 2) = -1;
    M2C_FIELD(arg4, s16 *, 4) = (s16) sp8;
    if ((s32) arg0 < 0) {
        goto block_20;
    }
    if ((s32) arg0 < 0x2D0) {
        goto block_21;
    }
block_20:
    var_r0 = lbl_80385D98;
    goto block_27;
block_21:
    temp_r4 = *((u8 *)&lbl_802B2CD0 + 0x260 + (arg0 * 4));
    if (temp_r4 != NULL) {
        goto block_23;
    }
    var_r0 = lbl_80385D98;
    goto block_27;
block_23:
    if (sp8 < 0) {
        goto block_25;
    }
    if (sp8 < (s16) M2C_FIELD(temp_r4, s16 *, 0x20)) {
        goto block_26;
    }
block_25:
    var_r0 = lbl_80385D98;
    goto block_27;
block_26:
    var_r0 = (s16) (s8) *(M2C_FIELD(temp_r4, s32 *, 0x50) + ((sp8 * 0x10) + 8));
block_27:
    M2C_FIELD(arg4, s16 *, 6) = var_r0;
    if ((s32) arg0 < 0) {
        goto block_40;
    }
    if ((s32) arg0 >= 0x2D0) {
        goto block_40;
    }
    temp_r5 = *((u8 *)&lbl_802B2CD0 + 0x260 + (arg0 * 4));
    if (temp_r5 == NULL) {
        goto block_40;
    }
    if (sp8 < 0) {
        goto block_40;
    }
    if (sp8 >= (s16) M2C_FIELD(temp_r5, s16 *, 0x20)) {
        goto block_40;
    }
    M2C_FIELD(temp_r30, s32 *, 0x14) = (s32) M2C_ERROR(/* unknown instruction: mfspr $r6, GQR5 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r3 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR6, $r3 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR7, $r3 */);
    if ((s16) *(M2C_FIELD(temp_r5, s32 *, 0x50) + (sp8 * 0x10)) <= 0) {
        goto block_34;
    }
    sp14 = M2C_ERROR(/* psq_l unimplemented */);
    goto block_35;
block_34:
    M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
    sp14 = -M2C_ERROR(/* psq_l unimplemented */);
block_35:
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r0 */);
    if (arg1 == 0) {
        goto block_37;
    }
    M2C_FIELD(arg4, f32 *, 8) = (f32) ((sp14 * M2C_FIELD(arg1, f32 *, 0x18)) + ((spC * M2C_FIELD(arg1, f32 *, 0)) + (sp10 * M2C_FIELD(arg1, f32 *, 0xC))));
    M2C_FIELD(arg4, f32 *, 0xC) = (f32) ((sp14 * M2C_FIELD(arg1, f32 *, 0x1C)) + ((spC * M2C_FIELD(arg1, f32 *, 4)) + (sp10 * M2C_FIELD(arg1, f32 *, 0x10))));
    M2C_FIELD(arg4, f32 *, 0x10) = (f32) ((sp14 * M2C_FIELD(arg1, f32 *, 0x20)) + ((spC * M2C_FIELD(arg1, f32 *, 8)) + (sp10 * M2C_FIELD(arg1, f32 *, 0x14))));
    goto block_41;
block_37:
    if (arg2 == 0) {
        goto block_39;
    }
    M2C_FIELD(arg4, f32 *, 8) = (f32) ((sp14 * M2C_FIELD(arg2, f32 *, 0x20)) + ((spC * M2C_FIELD(arg2, f32 *, 0)) + (sp10 * M2C_FIELD(arg2, f32 *, 0x10))));
    M2C_FIELD(arg4, f32 *, 0xC) = (f32) ((sp14 * M2C_FIELD(arg2, f32 *, 0x24)) + ((spC * M2C_FIELD(arg2, f32 *, 4)) + (sp10 * M2C_FIELD(arg2, f32 *, 0x14))));
    M2C_FIELD(arg4, f32 *, 0x10) = (f32) ((sp14 * M2C_FIELD(arg2, f32 *, 0x28)) + ((spC * M2C_FIELD(arg2, f32 *, 8)) + (sp10 * M2C_FIELD(arg2, f32 *, 0x18))));
    goto block_41;
block_39:
    M2C_FIELD(arg4, f32 *, 8) = spC;
    M2C_FIELD(arg4, f32 *, 0xC) = sp10;
    M2C_FIELD(arg4, f32 *, 0x10) = sp14;
    goto block_41;
block_40:
    M2C_FIELD(arg4, f32 *, 8) = (f32) lbl_80387DA4;
    M2C_FIELD(arg4, f32 *, 0xC) = (f32) lbl_80387DA0;
    M2C_FIELD(arg4, f32 *, 0x10) = (f32) lbl_80387DA4;
block_41:
    M2C_FIELD(arg4, f32 *, 0x14) = (f32) M2C_FIELD(arg3, f32 *, 0);
    M2C_FIELD(arg4, f32 *, 0x18) = var_f31;
    M2C_FIELD(arg4, f32 *, 0x1C) = (f32) M2C_FIELD(arg3, f32 *, 8);
    M2C_FIELD(arg4, f32 *, 0x2C) = (f32) lbl_80387DA4;
    M2C_FIELD(arg4, f32 *, 0x20) = (f32) lbl_80387DA4;
    M2C_FIELD(arg4, f32 *, 0x24) = (f32) lbl_80387DA4;
    M2C_FIELD(arg4, f32 *, 0x28) = (f32) lbl_80387DA4;
    M2C_FIELD(arg4, s32 *, 0x30) = 0;
block_42:
    lbl_80385D84 = -1;
    lbl_80385D88 = sp8;
    return (*( u32 *)(void *)&(var_f31));
}