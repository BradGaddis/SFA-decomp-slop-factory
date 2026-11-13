#include "types.h"

extern f32 lbl_80385690;
extern u32 lbl_80385698;
extern f32 lbl_803861BC;
extern const f32 lbl_80389A14;
extern f32 lbl_80389A24;
extern const f32 lbl_80389A38;
extern f32 lbl_80389A54;
extern const f32 lbl_80389A58;
extern f32 lbl_80389A68;
extern const f32 lbl_80389A90;
extern const f32 lbl_80389A94;
extern const f32 lbl_80389AA4;
extern f32 lbl_80389AA8;
extern f32 lbl_80389AAC;
extern const f32 lbl_80389AB0;
extern const f32 lbl_80389AB4;
extern f32 lbl_80389AB8;
extern const f32 lbl_80389ABC;
extern const f32 lbl_80389AC0;

u32 fn_800F3A9C(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f1;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 var_f1;
    u32 var_r3;

    temp_f31 = lbl_803861BC;
    if (fn_800D38E4(M2C_FIELD(arg0, void **, 4)) == 0U) {
        goto block_2;
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
block_2:
    var_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 (**)(u32), 0xC)(arg0);
    if (var_r3 == 0) {
        goto block_20;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0xB) != 0) {
        goto block_5;
    }
    return var_r3;
block_5:
    if ((u32) lbl_80385698 == 0U) {
        goto block_10;
    }
    temp_f30 = lbl_80389A14;
    temp_f29 = lbl_80389AA4;
    temp_f28 = lbl_80389A38;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) + temp_f31);
    temp_f27 = lbl_80389AA8;
    temp_f26 = lbl_80389A68;
    goto loop_8;
block_7:
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) - temp_f1);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (temp_f28 + ((temp_f30 * (f32) fn_801F9500()) / temp_f29));
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg0, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (temp_f26 + ((temp_f27 * (f32) fn_801F9500()) / temp_f29));
loop_8:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x28);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2C);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f2 == temp_f1) {
        goto block_7;
    }
    temp_f25 = M2C_FIELD(arg0, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (((M2C_FIELD(arg0, f32 *, 0x24) - temp_f25) * ((lbl_80389A38 - fn_8015EFD0((s32) ((lbl_80389A94 * temp_f2) / temp_f1))) * lbl_80389A24)) + temp_f25);
    goto block_15;
block_10:
    if (!(lbl_80385690 > lbl_80389A58)) {
        goto block_12;
    }
    lbl_80385690 = lbl_80389A68;
block_12:
    if (!(lbl_80385690 < lbl_80389A68)) {
        goto block_14;
    }
    lbl_80385690 = lbl_80389A58;
block_14:
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80385690;
block_15:
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) ((lbl_80389AB0 * (M2C_FIELD(arg0, f32 *, 0x1C) - lbl_80389A68) * lbl_80389AB4) + lbl_80389AAC);
    var_f1 = ((lbl_80389ABC * M2C_FIELD(arg0, f32 *, 0x1C) * lbl_80389AB4) + lbl_80389AB8) / lbl_80389A54;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) ((temp_f31 * var_f1) + M2C_FIELD(arg0, f32 *, 0x14));
    if ((u32) lbl_80385698 == 0U) {
        goto block_19;
    }
    temp_f27_2 = lbl_80389A90;
    temp_f28_2 = lbl_80389AA4;
    temp_f29_2 = lbl_80389A58;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) + temp_f31);
    temp_f30_2 = lbl_80389AC0;
    goto loop_18;
block_17:
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) - var_f1);
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (temp_f27_2 + ((temp_f27_2 * (f32) fn_801F9500()) / temp_f28_2));
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg0, f32 *, 0x34);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (temp_f30_2 + ((temp_f29_2 * (f32) fn_801F9500()) / temp_f28_2));
loop_18:
    var_f1 = M2C_FIELD(arg0, f32 *, 0x3C);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x38) == var_f1) {
        goto block_17;
    }
block_19:
    fn_800F29EC(arg0, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x44) * temp_f31) + (f32) M2C_FIELD(arg0, s32 *, 0x40));
    M2C_FIELD(arg0, s32 *, 0x54) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x58) * temp_f31) + (f32) M2C_FIELD(arg0, s32 *, 0x54));
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x50) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x54))) + (f32) M2C_FIELD(arg0, s32 *, 0x4C));
    M2C_FIELD(arg0, s32 *, 0x60) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x64) * temp_f31) + (f32) M2C_FIELD(arg0, s32 *, 0x60));
    M2C_FIELD(arg0, s32 *, 0x74) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x78) * temp_f31) + (f32) M2C_FIELD(arg0, s32 *, 0x74));
    M2C_FIELD(arg0, s32 *, 0x68) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x70) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x74))) + (f32) M2C_FIELD(arg0, s32 *, 0x6C));
    M2C_FIELD(arg0, s32 *, 0x80) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x84) * temp_f31) + (f32) M2C_FIELD(arg0, s32 *, 0x80));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x98) * temp_f31) + (f32) M2C_FIELD(arg0, s32 *, 0x94));
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0x90) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x94))) + (f32) M2C_FIELD(arg0, s32 *, 0x8C));
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0xA4) * temp_f31) + (f32) M2C_FIELD(arg0, s32 *, 0xA0));
    M2C_FIELD(arg0, s32 *, 0xB4) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0xB8) * temp_f31) + (f32) M2C_FIELD(arg0, s32 *, 0xB4));
    var_r3 = 0x43300000;
    M2C_FIELD(arg0, s32 *, 0xA8) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0xB0) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0xB4))) + (f32) M2C_FIELD(arg0, s32 *, 0xAC));
block_20:
    return var_r3;
}