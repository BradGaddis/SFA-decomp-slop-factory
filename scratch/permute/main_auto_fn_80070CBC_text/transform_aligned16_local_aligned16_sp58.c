#include "types.h"
extern u32 sp20;
extern u32 sp2C;
extern u32 sp28;

extern M2C_UNK fn_80014854();                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022A3D0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u8 *lbl_80385190;
extern u32 lbl_80385DCC;
extern void *lbl_80385DD0;
extern s16 lbl_80385E2C;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;

void fn_80070CBC(u32 arg0, u32 arg1) {
    f32 sp5C;
    f32 __attribute__((aligned(16))) sp58;
    f32 sp54;
    M2C_UNK sp30;
    f32 sp24;
    M2C_UNK sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK (*temp_r12)(M2C_UNK, u32);
    M2C_UNK (*temp_r12_2)(M2C_UNK, u32);
    M2C_UNK (*temp_r12_3)(M2C_UNK, u32);
    f32 temp_f3;
    f32 temp_f4;
    f64 temp_f1;
    s16 var_r30;
    s32 temp_r30;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    void *temp_r31;
    void *temp_r5;

    if ((void *) lbl_80385DD0 == NULL) {
        goto block_46;
    }
    lbl_80385E2C &= ~0x340;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 8) {
        goto block_3;
    }
    var_r6 = 2;
    var_r5 = 4;
    goto block_4;
block_3:
    var_r6 = 1;
    var_r5 = 3;
block_4:
    var_r0 = 0x200;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) > var_r6) {
        goto block_6;
    }
    var_r0 = 0x100;
block_6:
    *((s32 *) &var_r7) = var_r0;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) < var_r5) {
        goto block_8;
    }
    var_r7 = var_r0 | 0x40;
block_8:
    lbl_80385E2C |= var_r7;
    if ((s32) arg0 == 2) {
        goto block_38;
    }
    if ((s32) arg0 >= 2) {
        goto block_12;
    }
    if ((s32) arg0 >= 1) {
        goto block_14;
    }
    return;
block_12:
    if ((s32) arg0 >= 4) {
        goto block_46;
    }
    goto block_42;
block_14:
    temp_r30 = M2C_FIELD(lbl_80385DD0, s32 *, 0);
    fn_8008AD70((s32) M2C_FIELD(lbl_80385DD0, void **, 0x1C));
    temp_r4 = arg1 * 8;
    if (M2C_FIELD((temp_r30 + temp_r4), s16 *, 6) & 0x80) {
        goto block_35;
    }
    if ((void *) lbl_80385DD0 == NULL) {
        goto block_37;
    }
    temp_r31 = (void *)(M2C_FIELD(lbl_80385DD0, s32 *, 0) + temp_r4);
    fn_80014854(&sp30);
    if (M2C_FIELD(temp_r31, s16 *, 6) & lbl_80385E2C) {
        goto block_37;
    }
    if ((s16) M2C_FIELD(temp_r31, s16 *, 4) == 1) {
        goto block_19;
    }
    sp54 = M2C_FIELD(lbl_80385190, f32 *, 0);
    sp58 = lbl_80387DEC;
    sp5C = M2C_FIELD(lbl_80385190, f32 *, 8);
    goto block_20;
block_19:
    sp54 = M2C_FIELD(lbl_80385190, f32 *, 0);
    sp58 = M2C_FIELD(lbl_80385190, f32 *, 4);
    sp5C = M2C_FIELD(lbl_80385190, f32 *, 8);
block_20:
    var_r30 = M2C_FIELD(temp_r31, s16 *, 0);
    goto loop_33;
block_21:
    if (fn_80160E14((u32) var_r30, -1U, (u32) &sp14) == 0) {
        goto block_30;
    }
    fn_80013454();
    temp_r5 = lbl_80385190 + 0x2C;
    sp8 = sp24 - M2C_FIELD(temp_r5, f32 *, 0x24);
    spC = sp28 - M2C_FIELD(temp_r5, f32 *, 0x28);
    sp10 = sp2C - M2C_FIELD(temp_r5, f32 *, 0x2C);
    fn_80013160(&sp8, &sp8, temp_r5);
    if (!(sp10 > sp20)) {
        goto block_24;
    }
    var_r0_2 = 0;
    goto block_28;
block_24:
    temp_f1 = fabs(sp10);
    temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
    temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
    if ((f32) ((f64) temp_f3 * fabs(sp8)) > (f32) (((f64) temp_f4 * temp_f1) + (f64) sp20)) {
        goto block_26;
    }
    if (!((f32) ((f64) temp_f3 * fabs(spC)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1)) + (f64) sp20))) {
        goto block_27;
    }
block_26:
    var_r0_2 = 0;
    goto block_28;
block_27:
    var_r0_2 = 1;
block_28:
    if (var_r0_2 == 0) {
        goto block_30;
    }
    fn_8016106C((s32) var_r30, 3);
    fn_80016D70((s32) var_r30, (s32) &sp30);
block_30:
    if (M2C_FIELD(temp_r31, s16 *, 6) & 0x10) {
        goto block_32;
    }
    fn_80177604();
    fn_801775E4();
block_32:
    var_r30 += 1;
loop_33:
    if (var_r30 <= (s16) M2C_FIELD(temp_r31, s16 *, 2)) {
        goto block_21;
    }
    goto block_37;
block_35:
    temp_r12 = (int (*)(int, unsigned int))(*((u8 *)&lbl_8022A3D0 + (lbl_80385DCC * 4)));
    if (temp_r12 == NULL) {
        goto block_37;
    }
    temp_r12(1, arg1);
block_37:
    fn_8008ABB4();
    return;
block_38:
    if (M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 4) + (arg1 * 0x18)), s16 *, 6) & 0x80) {
        goto block_40;
    }
    fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
    return;
block_40:
    temp_r12_2 = (int (*)(int, unsigned int))(*((u8 *)&lbl_8022A3D0 + (lbl_80385DCC * 4)));
    if (temp_r12_2 == NULL) {
        goto block_46;
    }
    temp_r12_2(2, arg1);
    return;
block_42:
    if (M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 8) + (arg1 * 0x30)), s16 *, 8) & 0x80) {
        goto block_44;
    }
    fn_8006F414(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
    return;
block_44:
    temp_r12_3 = (int (*)(int, unsigned int))(*((u8 *)&lbl_8022A3D0 + (lbl_80385DCC * 4)));
    if (temp_r12_3 == NULL) {
        goto block_46;
    }
    temp_r12_3(3, arg1);
block_46:
    return;
}
