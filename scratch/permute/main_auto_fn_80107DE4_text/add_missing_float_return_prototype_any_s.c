#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern const f32 lbl_80389F90;
extern const f32 lbl_80389FB4;
extern const f32 lbl_80389FC0;
extern const f32 lbl_80389FC4;
extern const f32 lbl_80389FC8;
extern const f32 lbl_80389FCC;
extern const f32 lbl_80389FD0;
extern const f32 lbl_80389FD4;
extern const f32 lbl_80389FD8;
extern const f32 lbl_80389FDC;
extern const f32 lbl_80389FE0;

extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
u32 fn_80107DE4(u32 arg0) {
    M2C_UNK *var_r3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 temp_ret;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f4;
    s32 temp_r0;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u32 temp_r3;

    var_r3 = &lbl_802A2B60;
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_35;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x168) == 0) {
        goto block_6;
    }
    if ((u8) M2C_FIELD(((u8 *)&lbl_802A2E54 + M2C_FIELD(arg0, u32 *, 0x14C)), u8 *, 0x10) != 0) {
        goto block_5;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 0) {
        goto block_6;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_80389FC0;
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) lbl_80389FC4;
    goto block_6;
block_5:
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_6:
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(arg0, f32 *, 0x90);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x94);
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x98);
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg0, f32 *, 0x9C);
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(arg0, f32 *, 0xA0);
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) M2C_FIELD(arg0, f32 *, 0xA4);
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) M2C_FIELD(arg0, f32 *, 0xA8);
    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) M2C_FIELD(arg0, f32 *, 0xAC);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(arg0, f32 *, 0xB0);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(arg0, f32 *, 0xB4);
    M2C_FIELD(arg0, s32 *, 0x108) = (s32) M2C_FIELD(arg0, s32 *, 0xB8);
    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) M2C_FIELD(arg0, s32 *, 0xBC);
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) M2C_FIELD(arg0, s32 *, 0xC0);
    M2C_FIELD(arg0, s32 *, 0x114) = (s32) M2C_FIELD(arg0, s32 *, 0xC4);
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) M2C_FIELD(arg0, s32 *, 0xC8);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(arg0, f32 *, 0xCC);
    M2C_FIELD(arg0, s32 *, 0x120) = (s32) M2C_FIELD(arg0, s32 *, 0xD0);
    M2C_FIELD(arg0, s32 *, 0x124) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
    M2C_FIELD(arg0, M2C_UNK **, 0x128) = (M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 0xD8);
    M2C_FIELD(arg0, s32 *, 0x12C) = (s32) M2C_FIELD(arg0, s32 *, 0xDC);
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(arg0, f32 *, 0x140);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x144);
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x148);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x90);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x94);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x98);
    M2C_FIELD(arg0, f32 *, 0x90) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) M2C_FIELD(arg0, f32 *, 0x48);
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) M2C_FIELD(arg0, f32 *, 0x4C);
    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) M2C_FIELD(arg0, f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) M2C_FIELD(arg0, f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0xA8) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
    M2C_FIELD(arg0, f32 *, 0xAC) = (f32) M2C_FIELD(arg0, f32 *, 0x5C);
    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) M2C_FIELD(arg0, f32 *, 0x60);
    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) M2C_FIELD(arg0, f32 *, 0x64);
    M2C_FIELD(arg0, s32 *, 0xB8) = (s32) M2C_FIELD(arg0, s32 *, 0x68);
    M2C_FIELD(arg0, s32 *, 0xBC) = (s32) M2C_FIELD(arg0, s32 *, 0x6C);
    M2C_FIELD(arg0, s32 *, 0xC0) = (s32) M2C_FIELD(arg0, s32 *, 0x70);
    M2C_FIELD(arg0, s32 *, 0xC4) = (s32) M2C_FIELD(arg0, s32 *, 0x74);
    M2C_FIELD(arg0, s32 *, 0xC8) = (s32) M2C_FIELD(arg0, s32 *, 0x78);
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) M2C_FIELD(arg0, f32 *, 0x7C);
    M2C_FIELD(arg0, s32 *, 0xD0) = (s32) M2C_FIELD(arg0, s32 *, 0x80);
    M2C_FIELD(arg0, s32 *, 0xD4) = (s32) M2C_FIELD(arg0, s32 *, 0x84);
    var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x88);
    M2C_FIELD(arg0, M2C_UNK **, 0xD8) = var_r3;
    M2C_FIELD(arg0, s32 *, 0xDC) = (s32) M2C_FIELD(arg0, s32 *, 0x8C);
    M2C_FIELD(arg0, f32 *, 0x90) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) M2C_FIELD(arg0, f32 *, 0x134);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) M2C_FIELD(arg0, f32 *, 0x138);
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg0, f32 *, 0x48);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) * lbl_80389FC8);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) * lbl_80389FC8);
    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) (M2C_FIELD(arg0, f32 *, 0xB0) * lbl_80389FC8);
    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) (M2C_FIELD(arg0, f32 *, 0xB4) * lbl_80389FC8);
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) lbl_80389FCC;
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_80389FD0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_28;
    }
    if (2 <= temp_r0) {
        goto block_11;
    }
    if (temp_r0 == 0) {
        goto block_13;
    }
    if (temp_r0 >= 0) {
        goto block_19;
    }
    return (u32) var_r3;
block_11:
    if (temp_r0 >= 4) {
        goto block_35;
    }
    goto block_29;
block_13:
    M2C_FIELD(arg0, s32 *, 0x194) = (s32) (M2C_FIELD(arg0, s32 *, 0x194) + (lbl_80385AFC * 0xA));
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) (M2C_FIELD(arg0, f32 *, 0x18C) - lbl_80385B08);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x190) != 0U) {
        goto block_16;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x18C) != lbl_80389FB4) {
        goto block_16;
    }
    fn_80091A44(M2C_FIELD(arg0, u32 *, 0x14C), 0x9EU, 0U, 0U, 0U, lbl_80389FB4, lbl_80389F90, lbl_80389FC8, M2C_ERROR(/* Read from unset register $f4 */));
    M2C_FIELD(arg0, u32 *, 0x190) = 1U;
block_16:
    if (!(M2C_FIELD(arg0, f32 *, 0x18C) < lbl_80389F90)) {
        goto block_18;
    }
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) lbl_80389F90;
    M2C_FIELD(arg0, s32 *, 0x194) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_18:
  temp_f31 = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x194));
   /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
   temp_ret = fn_8015F068(M2C_FIELD(arg0, s32 *, 0x194));
    temp_f1 = temp_ret;
    temp_r3 = (*( u32 *)(void *)&(temp_ret));
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80389FD4;
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80389FD4;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) ((lbl_80389FD8 * (temp_f31 * M2C_FIELD(arg0, f32 *, 0x18C))) + M2C_FIELD(arg0, f32 *, 0x160));
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) ((lbl_80389FD8 * (temp_f1 * M2C_FIELD(arg0, f32 *, 0x18C))) + M2C_FIELD(arg0, f32 *, 0x164));
    return temp_r3;
block_19:
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) (M2C_FIELD(arg0, f32 *, 0x18C) + lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x18C) > lbl_80389FB4)) {
        goto block_21;
    }
    M2C_FIELD(arg0, s32 *, 0x194) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_21:
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(arg0, f32 *, 0x18C);
    fn_800FAC34(arg0 + 0x40, arg0 + 0x160, arg0 + 0x170, arg0 + 0x180, M2C_ERROR(/* Read from unset register $r7 */));
    temp_f1_2 = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x194));
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x194);
    var_f4 = lbl_80389FD4;
    M2C_FIELD(arg0, s32 *, 0x194) = (s32) (temp_r3_2 + (lbl_80385AFC * 0xA));
    temp_f0 = (lbl_80389FB4 / M2C_FIELD(arg0, f32 *, 0x150)) * lbl_80389FDC;
    if (!(temp_f0 > var_f4)) {
        goto block_23;
    }
    goto block_24;
block_23:
    var_f4 = temp_f0;
block_24:
    var_f2 = lbl_80389FD0;
    if (!(var_f4 < var_f2)) {
    goto block_27;
    }
        goto block_26;
block_26:
    var_f2 = var_f4;
block_27:
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) (var_f2 * temp_f1_2);
    M2C_FIELD(arg0, f32 *, 0x64) = var_f2;
    return (u32) temp_r3_2;
block_28:
    fn_801047D4((s32) M2C_FIELD(arg0, u32 *, 0x14C));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_29:
    M2C_FIELD(arg0, s32 *, 0x194) = (s32) (M2C_FIELD(arg0, s32 *, 0x194) + (lbl_80385AFC * 5));
    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x194);
    if (temp_r3_3 <= 0x8000) {
        goto block_31;
    }
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_31:
  temp_f0_2 = lbl_80389FE0 * fn_8015F068(temp_r3_3);
     var_f2_2 = lbl_80389FDC;
    if (!(temp_f0_2 < var_f2_2)) {
        goto block_33;
    }
    goto block_34;
block_33:
    var_f2_2 = temp_f0_2;
block_34:
    M2C_FIELD(arg0, f32 *, 0x60) = var_f2_2;
    M2C_FIELD(arg0, f32 *, 0x64) = var_f2_2;
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(arg0, f32 *, 0x90);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x94);
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x98);
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg0, f32 *, 0x9C);
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(arg0, f32 *, 0xA0);
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) M2C_FIELD(arg0, f32 *, 0xA4);
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) M2C_FIELD(arg0, f32 *, 0xA8);
    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) M2C_FIELD(arg0, f32 *, 0xAC);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(arg0, f32 *, 0xB0);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(arg0, f32 *, 0xB4);
    M2C_FIELD(arg0, s32 *, 0x108) = (s32) M2C_FIELD(arg0, s32 *, 0xB8);
    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) M2C_FIELD(arg0, s32 *, 0xBC);
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) M2C_FIELD(arg0, s32 *, 0xC0);
    M2C_FIELD(arg0, s32 *, 0x114) = (s32) M2C_FIELD(arg0, s32 *, 0xC4);
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) M2C_FIELD(arg0, s32 *, 0xC8);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(arg0, f32 *, 0xCC);
    M2C_FIELD(arg0, s32 *, 0x120) = (s32) M2C_FIELD(arg0, s32 *, 0xD0);
    M2C_FIELD(arg0, s32 *, 0x124) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
    M2C_FIELD(arg0, M2C_UNK **, 0x128) = (M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 0xD8);
    M2C_FIELD(arg0, s32 *, 0x12C) = (s32) M2C_FIELD(arg0, s32 *, 0xDC);
    M2C_FIELD(arg0, f32 *, 0x90) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) M2C_FIELD(arg0, f32 *, 0x48);
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) M2C_FIELD(arg0, f32 *, 0x4C);
    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) M2C_FIELD(arg0, f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) M2C_FIELD(arg0, f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0xA8) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
    M2C_FIELD(arg0, f32 *, 0xAC) = (f32) M2C_FIELD(arg0, f32 *, 0x5C);
    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) M2C_FIELD(arg0, f32 *, 0x60);
    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) M2C_FIELD(arg0, f32 *, 0x64);
    M2C_FIELD(arg0, s32 *, 0xB8) = (s32) M2C_FIELD(arg0, s32 *, 0x68);
    M2C_FIELD(arg0, s32 *, 0xBC) = (s32) M2C_FIELD(arg0, s32 *, 0x6C);
    M2C_FIELD(arg0, s32 *, 0xC0) = (s32) M2C_FIELD(arg0, s32 *, 0x70);
    M2C_FIELD(arg0, s32 *, 0xC4) = (s32) M2C_FIELD(arg0, s32 *, 0x74);
    M2C_FIELD(arg0, s32 *, 0xC8) = (s32) M2C_FIELD(arg0, s32 *, 0x78);
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) M2C_FIELD(arg0, f32 *, 0x7C);
    M2C_FIELD(arg0, s32 *, 0xD0) = (s32) M2C_FIELD(arg0, s32 *, 0x80);
    M2C_FIELD(arg0, s32 *, 0xD4) = (s32) M2C_FIELD(arg0, s32 *, 0x84);
    var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x88);
    M2C_FIELD(arg0, M2C_UNK **, 0xD8) = var_r3;
    M2C_FIELD(arg0, s32 *, 0xDC) = (s32) M2C_FIELD(arg0, s32 *, 0x8C);
block_35:
    return (u32) var_r3;
}
