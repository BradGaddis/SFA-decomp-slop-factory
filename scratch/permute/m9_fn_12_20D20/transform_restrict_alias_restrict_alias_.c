#include "types.h"

extern M2C_UNK fn_80011CCC();                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_bss_2D4;
__declspec(section ".data") extern M2C_UNK lbl_12_data_109C;
__declspec(section ".data") extern const f32 lbl_12_rodata_D54;
__declspec(section ".data") extern const f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f32 lbl_12_rodata_DA0;
__declspec(section ".data") extern f32 lbl_12_rodata_DA8;
__declspec(section ".data") extern f32 lbl_12_rodata_DB8;
__declspec(section ".data") extern f32 lbl_12_rodata_DDC;
__declspec(section ".data") extern f32 lbl_12_rodata_DE0;
__declspec(section ".data") extern f32 lbl_12_rodata_DE4;
__declspec(section ".data") extern f32 lbl_12_rodata_DE8;
__declspec(section ".data") extern f32 lbl_12_rodata_DEC;
__declspec(section ".data") extern f32 lbl_12_rodata_DF0;
__declspec(section ".data") extern f32 lbl_12_rodata_DF4;
__declspec(section ".data") extern f32 lbl_12_rodata_DF8;
__declspec(section ".data") extern f32 lbl_12_rodata_DFC;
__declspec(section ".data") extern f32 lbl_12_rodata_E00;
__declspec(section ".data") extern f32 lbl_12_rodata_E04;
__declspec(section ".data") extern f32 lbl_12_rodata_E10;
__declspec(section ".data") extern f32 lbl_12_rodata_E14;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

void fn_12_20D20(u8 * __restrict arg0) {
    u8 *self = arg0;
    M2C_UNK sp64;
    M2C_UNK sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    s32 sp24;
    s32 sp20;
    M2C_UNK sp18;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    u32 *var_r6;
    u8 var_r5;
    u8 var_r5_2;
    void *temp_r30;

    M2C_FIELD(self, f32 *, 0xD8) = (f32) (M2C_FIELD(self, f32 *, 0xD8) + M2C_FIELD(self, f32 *, 0xCC));
    M2C_FIELD(self, f32 *, 0xDC) = (f32) (M2C_FIELD(self, f32 *, 0xDC) + M2C_FIELD(self, f32 *, 0xD0));
    M2C_FIELD(self, f32 *, 0xE0) = (f32) (M2C_FIELD(self, f32 *, 0xE0) + M2C_FIELD(self, f32 *, 0xD4));
    fn_80089FA4(&sp28);
    M2C_FIELD(self, f32 *, 0xD8) = (f32) (M2C_FIELD(self, f32 *, 0xD8) + sp28);
    M2C_FIELD(self, f32 *, 0xDC) = (f32) (M2C_FIELD(self, f32 *, 0xDC) + sp2C);
    M2C_FIELD(self, f32 *, 0xE0) = (f32) (M2C_FIELD(self, f32 *, 0xE0) + sp30);
    M2C_FIELD(self, s16 *, 0xF0) = (s16) (M2C_FIELD(self, s16 *, 0xF0) + M2C_FIELD(self, s16 *, 0xEA));
    M2C_FIELD(self, s16 *, 0xF2) = (s16) (M2C_FIELD(self, s16 *, 0xF2) + M2C_FIELD(self, s16 *, 0xEC));
    M2C_FIELD(self, s16 *, 0xF4) = (s16) (M2C_FIELD(self, s16 *, 0xF4) + M2C_FIELD(self, s16 *, 0xEE));
    temp_f2 = M2C_FIELD(self, f32 *, 0x12C);
    M2C_FIELD(self, f32 *, 0x12C) = (f32) ((lbl_12_rodata_DB8 * (lbl_12_rodata_D54 - temp_f2) * lbl_80385B00) + temp_f2);
    fn_800139B8((s32) &sp64, (s32) (self + 0xF0), 0, (s32) (self + 0xD8));
    fn_800139B8((s32) &sp34, (s32) (self + 0xE4), 0, (s32) (self + 0xC0));
    fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_80011CCC(self + 0x40, self + 0xF8);
    temp_f2_2 = M2C_FIELD(self, f32 *, 0x124);
    var_f0 = lbl_12_rodata_DA8;
    if (!(temp_f2_2 < var_f0)) {
        goto block_2;
    }
    goto block_5;
block_2:
    if (!(temp_f2_2 > lbl_12_rodata_DDC)) {
        goto block_4;
    }
    var_f0 = lbl_12_rodata_DDC;
    goto block_5;
block_4:
    var_f0 = temp_f2_2;
block_5:
    temp_f4 = (lbl_12_rodata_DDC - var_f0) / lbl_12_rodata_DA8;
    sp20 = M2C_FIELD(self, s32 *, 0x130);
    sp24 = M2C_FIELD(self, s32 *, 0x134);
    fn_800D1780((u32) &sp20, 0xFFU, (u32) (s32) ((lbl_12_rodata_DE4 * temp_f4) + lbl_12_rodata_DE0), 0x80U, (u32) (s32) ((lbl_12_rodata_DEC * temp_f4) + lbl_12_rodata_DE8), -1U);
    if (!(M2C_FIELD(self, f32 *, 0x124) < lbl_12_rodata_DF0)) {
        goto block_23;
    }
    M2C_FIELD(self, f32 *, 0x138) = (f32) (M2C_FIELD(self, f32 *, 0x138) - lbl_80385B08);
    if (!(M2C_FIELD(self, f32 *, 0x138) < lbl_12_rodata_D58)) {
        goto block_23;
    }
    M2C_FIELD(self, f32 *, 0x138) = (f32) (M2C_FIELD(self, f32 *, 0x138) + (lbl_12_rodata_DF4 + ((lbl_12_rodata_DF4 * (f32) fn_801F9500()) / lbl_12_rodata_DF8)));
    fn_800D335C((u32) &sp18, (u32) &lbl_80386170, (u32) self, 0x2A0U, 0U, 0U, 0U, 1U, lbl_12_rodata_D54);
    var_r5 = 0;
    if ((u32 *) M2C_FIELD(&lbl_80386170, u32 **, 0) == NULL) {
        goto block_10;
    }
    if ((u32) *M2C_FIELD(&lbl_80386170, u32 **, 0) != (u32) M2C_FIELD(&lbl_80386170, u32 *, 4)) {
        goto block_10;
    }
    var_r5 = 1;
block_10:
    if (var_r5 == 0) {
        goto block_23;
    }
    temp_f2_3 = M2C_FIELD(self, f32 *, 0x124);
    var_f0_2 = lbl_12_rodata_DA8;
    if (!(temp_f2_3 < var_f0_2)) {
        goto block_13;
    }
    goto block_16;
block_13:
    if (!(temp_f2_3 > lbl_12_rodata_DF0)) {
        goto block_15;
    }
    var_f0_2 = lbl_12_rodata_DF0;
    goto block_16;
block_15:
    var_f0_2 = temp_f2_3;
block_16:
    temp_f2_4 = (lbl_12_rodata_DF0 - var_f0_2) / lbl_12_rodata_DDC;
    sp10 = M2C_FIELD(&lbl_80386170, u32 **, 0);
    sp14 = M2C_FIELD(&lbl_80386170, u32 *, 4);
    fn_800D1780((u32) &sp10, 0xFFU, (u32) (s32) ((lbl_12_rodata_DFC * temp_f2_4) + lbl_12_rodata_DFC), 0xA0U, (u32) (s32) (lbl_12_rodata_E00 * temp_f2_4), -1U);
    sp8 = M2C_FIELD(&lbl_80386170, u32 **, 0);
    spC = M2C_FIELD(&lbl_80386170, u32 *, 4);
    fn_800D2EF8(&sp8, (s32) (self + 0x40));
    var_r5_2 = 0;
    var_r6 = M2C_FIELD(&lbl_80386170, u32 **, 0);
    if (var_r6 == NULL) {
        goto block_19;
    }
    if ((u32) *var_r6 != (u32) M2C_FIELD(&lbl_80386170, u32 *, 4)) {
        goto block_19;
    }
    var_r5_2 = 1;
block_19:
    if (var_r5_2 == 0) {
        goto block_21;
    }
    goto block_22;
block_21:
    var_r6 = NULL;
block_22:
    temp_r30 = M2C_FIELD(var_r6, void **, 0x1D8);
    fn_801F9500();
    fn_800EFBD0(temp_r30, 2, (s32) &lbl_12_rodata_DF8, M2C_ERROR(/* Read from unset register $r6 */));
    fn_800EF1A0((u32) temp_r30, 2U, (u32) &lbl_12_data_109C, 9U, 1U, lbl_12_rodata_DA0, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_800EF830((u32) temp_r30, lbl_12_rodata_E04, lbl_12_rodata_D54);
block_23:
    sp28 = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 0) - M2C_FIELD(self, f32 *, 0x11C);
    sp2C = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 4) - M2C_FIELD(self, f32 *, 0x120);
    sp30 = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 8) - M2C_FIELD(self, f32 *, 0x124);
    fn_80013160(&sp28, &sp28, self + 0xF8);
    if (!(((sp28 * sp28) + (sp30 * sp30)) < lbl_12_rodata_E10)) {
        goto block_25;
    }
    fn_8001F670(M2C_FIELD(self, u32 *, 0x10), 0xA2U);
block_25:
    if (!(M2C_FIELD(self, f32 *, 0x124) < lbl_12_rodata_E14)) {
        goto block_27;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    return;
block_27:
    M2C_FIELD(self, s32 *, 0x128) = (s32) (M2C_FIELD(self, s32 *, 0x128) - lbl_80385AFC);
    if ((s32) M2C_FIELD(self, s32 *, 0x128) > 0) {
        goto block_29;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
block_29:
    return;
}