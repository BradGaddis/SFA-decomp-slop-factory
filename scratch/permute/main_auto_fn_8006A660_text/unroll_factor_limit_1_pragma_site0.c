#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 sp28;
extern u32 sp34;
extern u32 sp30;

extern M2C_UNK fn_8001475C();     /* extern */
__declspec(section ".data") extern s16 lbl_802BD0D8;
extern u8 *lbl_80385190;
extern s32 *lbl_80385DD0;
extern s16 lbl_80385E2C;
extern const f32 lbl_80387DEC;

void fn_8006A660(u32 arg0, u32 arg1) {
    M2C_UNK sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    M2C_UNK sp38;
    f32 sp2C;
    M2C_UNK sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f3;
    f32 temp_f4;
    f64 temp_f1;
    s16 var_r30;
    s32 temp_r5;
    s32 var_r0;
    void *temp_r31;
    void *temp_r5_2;

    if ((s32) arg0 == 1) {
        goto block_3;
    }
    if ((s32) arg0 < 1) {
        goto block_22;
    }
    return;
block_3:
    sp8 = -0x4000;
    spA = 0;
    spC = lbl_802BD0D8;
    fn_800139B8((s32) &sp68, (s32) &sp8, 0, 0);
    if ((s32 *) lbl_80385DD0 == NULL) {
        goto block_22;
    }
    temp_r5 = *lbl_80385DD0;
    temp_r31 = (void *)(temp_r5 + (arg1 * 8));
    fn_8001475C(&sp38, &sp68, temp_r5);
    if (M2C_FIELD(temp_r31, s16 *, 6) & lbl_80385E2C) {
        goto block_22;
    }
    if ((s16) M2C_FIELD(temp_r31, s16 *, 4) == 1) {
        goto block_7;
    }
    sp5C = M2C_FIELD(lbl_80385190, f32 *, 0);
    sp60 = lbl_80387DEC;
    sp64 = M2C_FIELD(lbl_80385190, f32 *, 8);
    goto block_8;
block_7:
    sp5C = M2C_FIELD(lbl_80385190, f32 *, 0);
    sp60 = M2C_FIELD(lbl_80385190, f32 *, 4);
    sp64 = M2C_FIELD(lbl_80385190, f32 *, 8);
block_8:
    var_r30 = M2C_FIELD(temp_r31, s16 *, 0);
    goto loop_21;
block_9:
    if (fn_80160E14((u32) var_r30, -1U, (u32) &sp1C) == 0) {
        goto block_18;
    }
    fn_80013454();
    temp_r5_2 = lbl_80385190 + 0x2C;
    sp10 = sp2C - M2C_FIELD(temp_r5_2, f32 *, 0x24);
    sp14 = sp30 - M2C_FIELD(temp_r5_2, f32 *, 0x28);
    sp18 = sp34 - M2C_FIELD(temp_r5_2, f32 *, 0x2C);
    fn_80013160(&sp10, &sp10, temp_r5_2);
    if (!(sp18 > sp28)) {
        goto block_12;
    }
    var_r0 = 0;
    goto block_16;
block_12:
    temp_f1 = fabs(sp18);
    temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
    temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
    if ((f32) ((f64) temp_f3 * fabs(sp10)) > (f32) (((f64) temp_f4 * temp_f1) + (f64) sp28)) {
        goto block_14;
    }
    if (!((f32) ((f64) temp_f3 * fabs(sp14)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1)) + (f64) sp28))) {
        goto block_15;
    }
block_14:
    var_r0 = 0;
    goto block_16;
block_15:
    var_r0 = 1;
block_16:
    if (var_r0 == 0) {
        goto block_18;
    }
    fn_8016106C((s32) var_r30, 3);
    fn_80016D70((s32) var_r30, (s32) &sp38);
block_18:
    if (M2C_FIELD(temp_r31, s16 *, 6) & 0x10) {
        goto block_20;
    }
    fn_80177604();
    fn_801775E4();
block_20:
    var_r30 += 1;
loop_21:
    if (var_r30 <= (s16) M2C_FIELD(temp_r31, s16 *, 2)) {
        goto block_9;
    }
block_22:
    return;
}
