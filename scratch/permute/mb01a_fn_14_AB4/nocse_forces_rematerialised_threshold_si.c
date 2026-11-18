#include "types.h"

__declspec(section ".data") extern f32 lbl_14_rodata_100;
__declspec(section ".data") extern M2C_UNK lbl_14_rodata_94;
__declspec(section ".data") extern M2C_UNK lbl_14_rodata_A0;
__declspec(section ".data") extern f32 lbl_14_rodata_A8;
__declspec(section ".data") extern f32 lbl_14_rodata_B4;
__declspec(section ".data") extern const f32 lbl_14_rodata_C8;
__declspec(section ".data") extern f32 lbl_14_rodata_CC;
__declspec(section ".data") extern f32 lbl_14_rodata_D4;
__declspec(section ".data") extern f32 lbl_14_rodata_D8;
__declspec(section ".data") extern f32 lbl_14_rodata_DC;
__declspec(section ".data") extern f32 lbl_14_rodata_E0;
__declspec(section ".data") extern f32 lbl_14_rodata_E4;
__declspec(section ".data") extern f32 lbl_14_rodata_E8;
__declspec(section ".data") extern f64 lbl_14_rodata_F0;
__declspec(section ".data") extern f64 lbl_14_rodata_F8;
extern volatile f32 lbl_80385AA8;
extern volatile s32 lbl_80385AF4;
extern M2C_UNK lbl_80386170;

s32 fn_14_AB4(u8 * __restrict arg0) {
    u8 *self = arg0;
    f32 sp48;
    f32 __attribute__((aligned(16))) sp44;
    f32 __attribute__((aligned(16))) sp40;
    f32 sp3C;
    f32 sp38;
    f32 __attribute__((aligned(16))) sp34;
    u16 sp30;
    u8 *unksp2E;
    s32 sp2C;                                       /* compiler-managed */
    M2C_UNK sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;
    f32 var_f3;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_r3;
    s32 var_r0;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    void *temp_r4;

    temp_r0 = M2C_FIELD(self, u8 *, 0x10E);
    if (temp_r0 != 0) {
        goto block_61;
    }
    if ((u8) M2C_FIELD(self, u8 *, 0xE5) != 0) {
        goto block_49;
    }
    temp_r4 = M2C_FIELD(self, void **, 0xC4);
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0) != (u32) M2C_FIELD(self, u32 *, 0xC8)) {
        goto block_49;
    }
    if (!(((u8) M2C_FIELD(temp_r4, u8 *, 0x10D) >> 6U) & 1)) {
        goto block_49;
    }
    M2C_FIELD(self, u8 *, 0xE5) = 1U;
    temp_r0_2 = M2C_FIELD(self, u8 *, 0xF8);
    if ((s32) temp_r0_2 == 8) {
        goto block_14;
    }
    if ((s32) temp_r0_2 >= 8) {
        goto block_9;
    }
    if ((s32) temp_r0_2 == 6) {
        goto block_12;
    }
    if ((s32) temp_r0_2 >= 6) {
        goto block_13;
    }
    goto block_31;
block_9:
    if ((s32) temp_r0_2 >= 0xD) {
        goto block_31;
    }
    if ((s32) temp_r0_2 >= 0xB) {
        goto block_16;
    }
    goto block_15;
block_12:
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(self, f32 *, 0xEC) = (f32) lbl_14_rodata_D4;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_D8;
    goto block_31;
block_13:
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_14_rodata_DC;
    M2C_FIELD(self, f32 *, 0xEC) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_C8;
    goto block_31;
block_14:
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_14_rodata_C8;
    M2C_FIELD(self, f32 *, 0xEC) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_C8;
    goto block_31;
block_15:
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(self, f32 *, 0xEC) = (f32) lbl_14_rodata_E0;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_C8;
    goto block_31;
block_16:
    temp_f1 = -M2C_FIELD(self, f32 *, 0xCC);
    sp40 = temp_f1;
    temp_f2 = (f32) temp_f1;
    sp48 = lbl_14_rodata_A8;
    sp44 = -M2C_FIELD(self, f32 *, 0xD0);
    if (!(temp_f2 < lbl_14_rodata_A8)) {
        goto block_18;
    }
    var_f0 = -temp_f2;
    goto block_19;
block_18:
    var_f0 = temp_f2;
block_19:
    if (!(var_f0 < lbl_14_rodata_B4)) {
        goto block_23;
    }
    if (!(temp_f2 < lbl_14_rodata_A8)) {
        goto block_22;
    }
    sp40 = lbl_14_rodata_E4;
    goto block_23;
block_22:
    sp40 = lbl_14_rodata_B4;
block_23:
    if (!(sp44 < lbl_14_rodata_A8)) {
        goto block_25;
    }
    var_f0_2 = -sp44;
    goto block_26;
block_25:
    var_f0_2 = sp44;
block_26:
    if (!(var_f0_2 < lbl_14_rodata_B4)) {
        goto block_30;
    }
    if (!(sp44 < lbl_14_rodata_A8)) {
        goto block_29;
    }
    *((s32 *) &sp44) = lbl_14_rodata_E4;
    goto block_30;
block_29:
    sp44 = lbl_14_rodata_B4;
block_30:
    fn_8015E904(&sp40, &sp40);
    M2C_FIELD(self, f32 *, 0xE8) = sp40;
    M2C_FIELD(self, f32 *, 0xEC) = sp44;
    M2C_FIELD(self, f32 *, 0xF0) = (f32) lbl_14_rodata_C8;
block_31:
    sp3C = M2C_FIELD(&lbl_14_rodata_94, f32 *, 8);
    sp34 = M2C_FIELD(&lbl_14_rodata_94, f32 *, 0);
    sp38 = M2C_FIELD(&lbl_14_rodata_94, f32 *, 4);
    temp_f5 = M2C_FIELD(self, f32 *, 0xF0);
    temp_f2_2 = lbl_14_rodata_E8 * ((f32) lbl_80385AF4 * (-M2C_FIELD(self, f32 *, 0xE8) * temp_f5));
    sp34 = temp_f2_2;
    var_f3 = M2C_FIELD(self, f32 *, 0xEC);
    var_f2 = (temp_f2_2 * temp_f2_2) + (sp3C * sp3C);
    sp2C = M2C_FIELD(&lbl_14_rodata_A0, s32 *, 0);
    sp30 = M2C_FIELD(&lbl_14_rodata_A0, u16 *, 4);
    sp38 = lbl_14_rodata_E8 * ((f32) lbl_80385AF4 * (var_f3 * temp_f5));
    if (!(var_f2 > lbl_14_rodata_A8)) {
        goto block_33;
    }
    temp_f1_2 = __frsqrte(var_f2);
    var_f3 = (f32) lbl_14_rodata_F8;
    temp_f1_3 = lbl_14_rodata_F0 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - (f64) var_f3);
    temp_f1_4 = lbl_14_rodata_F0 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - (f64) var_f3);
    var_f2 = (f32) ((f64) var_f2 * (lbl_14_rodata_F0 * temp_f1_4 * -(((f64) var_f2 * (temp_f1_4 * temp_f1_4)) - (f64) var_f3)));
    goto block_48;
block_33:
    if (!(var_f2 < lbl_14_rodata_A8)) {
        goto block_35;
    }
    var_f2 = lbl_80385AA8;
    goto block_48;
block_35:
    sp8 = var_f2;
    temp_r3 = (*( s32 *)(void *)&(sp8)) & 0x7F800000;
    if (temp_r3 == 0x7F800000) {
        goto block_39;
    }
    keep the source, add -opt nocse so 0x7F800000 is reloaded per chain {
        goto block_45;
    }
    if (temp_r3 == 0) {
        goto block_42;
    }
    goto block_45;
block_39:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_41;
    }
    var_r0 = 1;
    goto block_46;
block_41:
    var_r0 = 2;
    goto block_46;
block_42:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_44;
    }
    var_r0 = 5;
    goto block_46;
block_44:
    var_r0 = 3;
    goto block_46;
block_45:
    var_r0 = 4;
block_46:
    if (var_r0 != 1) {
        goto block_48;
    }
    var_f2 = lbl_80385AA8;
block_48:
    sp2C = -fn_8015F1BC(sp38, var_f2, var_f3);
    unksp2E = (unsigned char *) (fn_8015F1BC(sp34, sp3C, ((s32)0)));
    fn_800D335C((u32) &sp24, (u32) &lbl_80386170, 0U, 0x140U, (u32) (self + 0xD8), (u32) &sp2C, 4U, 1U, lbl_14_rodata_100);
    sp1C = M2C_FIELD(&lbl_80386170, s32 *, 0);
    sp20 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D2698(&sp1C, (s32) &sp34, 1, 0, M2C_FIELD(&lbl_80386170, s32 *, 0), ((s32)0), ((s32)0), ((s32)0));
    sp14 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    sp18 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D21CC(&sp14, 0);
    spC = M2C_FIELD(&lbl_80386170, s32 *, 0);
    sp10 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D1680(&spC, -1, (s32) &lbl_14_rodata_CC);
block_49:
    if ((u8) M2C_FIELD(self, u8 *, 0xFA) != 0) {
        goto block_65;
    }
    if ((u8) M2C_FIELD(self, u8 *, 0xE5) == 0) {
        goto block_57;
    }
    M2C_FIELD(self, u8 *, 0xE5) = 0U;
    temp_r0_3 = M2C_FIELD(self, u8 *, 0x10F);
    if (temp_r0_3 != 0) {
        goto block_53;
    }
    M2C_FIELD(self, u8 *, 0xF8) = 2U;
    goto block_56;
block_53:
    if (temp_r0_3 & 1) {
        goto block_55;
    }
    M2C_FIELD(self, u8 *, 0xF8) = 0xDU;
    goto block_56;
block_55:
    M2C_FIELD(self, u8 *, 0xF8) = 0xEU;
block_56:
    M2C_FIELD(self, u8 *, 0xFA) = 1U;
    M2C_FIELD(self, s8 *, 0xF9) = 1;
    goto block_65;
block_57:
    if ((s32) M2C_FIELD(self, s32 *, 0x114) < 0xF) {
        goto block_59;
    }
    if ((u8) M2C_FIELD(self, u8 *, 0x10F) == 0) {
        goto block_60;
    }
block_59:
    M2C_FIELD(self, s8 *, 0x111) = 1;
    return 1;
block_60:
    M2C_FIELD(self, s8 *, 0x111) = 0;
    M2C_FIELD(self, s8 *, 0x112) = 0;
    M2C_FIELD(self, s32 *, 0x114) = 0;
    M2C_FIELD(self, u8 *, 0xF8) = 3U;
    M2C_FIELD(self, u8 *, 0xFA) = 1U;
    M2C_FIELD(self, s8 *, 0xF9) = 1;
    goto block_65;
block_61:
    if (!(temp_r0 & 1)) {
        goto block_63;
    }
    M2C_FIELD(self, u8 *, 0x10F) = 1U;
    M2C_FIELD(self, u8 *, 0xF8) = 4U;
    goto block_64;
block_63:
    M2C_FIELD(self, u8 *, 0x10F) = 2U;
    M2C_FIELD(self, u8 *, 0xF8) = 5U;
block_64:
    M2C_FIELD(self, u8 *, 0xFA) = 1U;
    M2C_FIELD(self, s8 *, 0xF9) = 1;
    M2C_FIELD(self, u8 *, 0x10E) = 0U;
    M2C_FIELD(self, s8 *, 0x111) = 0;
    M2C_FIELD(self, s8 *, 0x112) = 0;
    M2C_FIELD(self, s32 *, 0x114) = 0;
    M2C_FIELD(self, u8 *, 0xE5) = 0U;
    M2C_FIELD(self, s32 *, 0xF4) = 8;
block_65:
    return 0;
}
