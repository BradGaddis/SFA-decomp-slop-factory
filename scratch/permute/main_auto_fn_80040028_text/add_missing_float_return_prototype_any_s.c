#include "types.h"

extern f32 lbl_80385B08;
extern f32 lbl_80387540;
extern const f32 lbl_80387544;
extern const f32 lbl_803875A8;

u32 fn_80040028(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp1C;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    M2C_UNK sp64;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f1;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    f32 var_f3;
    s32 temp_r0;
    u32 temp_r29;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r30;
    u32 var_r3;
    void *__restrict temp_r4;
    void *__restrict temp_r4_2;
    void *__restrict temp_r4_3;
    void *__restrict temp_r4_4;

    var_r3 = arg0;
    temp_r29 = var_r3;
    if ((s32) M2C_FIELD(var_r3, s32 *, 0x90) == 0) {
        goto block_38;
    }
    temp_r0 = M2C_FIELD(temp_r29, s32 *, 0x94);
    if (temp_r0 == 3) {
        goto block_12;
    }
    if (temp_r0 >= 3) {
        goto block_6;
    }
    if (temp_r0 == 1) {
        goto block_9;
    }
    if (temp_r0 >= 1) {
        goto block_11;
    }
    return var_r3;
block_6:
    if ((temp_r0 >= 5) != 0) {
        goto block_38;
    }
    goto block_10;
block_9:
    sp8 = M2C_FIELD(arg1, s16 *, 0);
    spA = M2C_FIELD(arg1, s16 *, 2);
    spC = 0;
    fn_8001295C((u32) &sp64, (u32) &sp8, 4U);
    temp_f1 = lbl_80387544;
    sp58 = temp_f1;
    temp_f1_2 = M2C_FIELD(arg1, f32 *, 4);
    sp5C = temp_f1_2;
    sp60 = lbl_803875A8;
    fn_800131C4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */));
    temp_r4 = M2C_FIELD(temp_r29, void **, 0x84);
    var_f31 = M2C_FIELD(temp_r4, f32 *, 0) + temp_f1;
    temp_f4 = M2C_FIELD(temp_r29, f32 *, 0x98);
    temp_f2 = M2C_FIELD(temp_r4, f32 *, 8);
    temp_f3 = M2C_FIELD(temp_r4, f32 *, 4) + temp_f1_2;
    temp_f1_3 = sp60;
    sp58 = M2C_FIELD(temp_r29, f32 *, 0x40) - var_f31;
    var_f29 = temp_f2 + temp_f1_3;
    var_f30 = temp_f4 + temp_f3;
    sp5C = M2C_FIELD(temp_r29, f32 *, 0x44) - var_f30;
    sp60 = M2C_FIELD(temp_r29, f32 *, 0x48) - var_f29;
    temp_ret = fn_8015ECE4(temp_f1_3, temp_f2, temp_f3, temp_f4);
    var_r3 = temp_ret;
    var_f28 = M2C_BITWISE(f32, temp_ret);
    var_r30 = 0;
    goto block_13;
block_10:
    temp_r4_2 = M2C_FIELD(temp_r29, void **, 0x84);
    var_f31 = M2C_FIELD(temp_r4_2, f32 *, 0);
    temp_f2_2 = M2C_FIELD(temp_r4_2, f32 *, 4);
    temp_f1_4 = M2C_FIELD(temp_r29, f32 *, 0x98);
    var_f29 = M2C_FIELD(temp_r4_2, f32 *, 8);
    var_f30 = temp_f2_2 + temp_f1_4;
    sp4C = M2C_FIELD(temp_r29, f32 *, 0x40) - var_f31;
    sp50 = M2C_FIELD(temp_r29, f32 *, 0x44) - var_f30;
    sp54 = M2C_FIELD(temp_r29, f32 *, 0x48) - var_f29;
    /* add `extern f32 fn_8015ECE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8015ECE4(temp_f1_4, temp_f2_2, farg2, farg3);
    var_r3 = temp_ret_2;
    var_f28 = M2C_BITWISE(f32, temp_ret_2);
    var_r30 = 0;
    goto block_13;
block_11:
    temp_r4_3 = M2C_FIELD(temp_r29, void **, 0x84);
    var_f31 = M2C_FIELD(temp_r4_3, f32 *, 0);
    temp_f2_3 = M2C_FIELD(temp_r4_3, f32 *, 4);
    temp_f1_5 = M2C_FIELD(temp_r29, f32 *, 0x98);
    var_f29 = M2C_FIELD(temp_r4_3, f32 *, 8);
    var_f30 = temp_f2_3 + temp_f1_5;
    sp40 = M2C_FIELD(temp_r29, f32 *, 0x40) - var_f31;
    sp44 = M2C_FIELD(temp_r29, f32 *, 0x44) - var_f30;
    sp48 = M2C_FIELD(temp_r29, f32 *, 0x48) - var_f29;
    temp_ret_3 = fn_8015ECE4(temp_f1_5, temp_f2_3, farg2, farg3);
    var_r3 = temp_ret_3;
    var_f28 = M2C_BITWISE(f32, temp_ret_3);
    var_r30 = M2C_FIELD(temp_r29, u32 *, 0x80);
    goto block_13;
block_12:
    temp_r4_4 = M2C_FIELD(temp_r29, void **, 0x84);
    var_f31 = M2C_FIELD(temp_r4_4, f32 *, 0);
    temp_f2_4 = M2C_FIELD(temp_r4_4, f32 *, 4);
    temp_f1_6 = M2C_FIELD(temp_r29, f32 *, 0x98);
    var_f29 = M2C_FIELD(temp_r4_4, f32 *, 8);
    var_f30 = temp_f2_4 + temp_f1_6;
    sp34 = M2C_FIELD(temp_r29, f32 *, 0x40) - var_f31;
    sp38 = M2C_FIELD(temp_r29, f32 *, 0x44) - var_f30;
    sp3C = M2C_FIELD(temp_r29, f32 *, 0x48) - var_f29;
    temp_ret_4 = fn_8015ECE4(temp_f1_6, temp_f2_4, farg2, farg3);
    var_r3 = temp_ret_4;
    var_f28 = M2C_BITWISE(f32, temp_ret_4);
    var_r30 = M2C_FIELD(temp_r29, u32 *, 0x80);
block_13:
    temp_f28 = var_f28 - M2C_FIELD(temp_r29, f32 *, 0x9C);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f28 == lbl_80387544) {
        goto block_38;
    }
    if (!(M2C_FIELD(temp_r29, f32 *, 0xC8) < lbl_80387544)) {
        goto block_16;
    }
    M2C_FIELD(temp_r29, f32 *, 0xD0) = temp_f28;
    M2C_FIELD(temp_r29, f32 *, 0xC8) = temp_f28;
block_16:
    sp28 = M2C_FIELD(temp_r29, f32 *, 0x40) - var_f31;
    sp2C = M2C_FIELD(temp_r29, f32 *, 0x44) - var_f30;
    sp30 = M2C_FIELD(temp_r29, f32 *, 0x48) - var_f29;
    fn_8015E904(&sp1C, &sp28);
    fn_8015E8DC(temp_f28, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    sp10 = M2C_FIELD(temp_r29, f32 *, 0x40) - sp28;
    sp14 = M2C_FIELD(temp_r29, f32 *, 0x44) - sp2C;
    sp18 = M2C_FIELD(temp_r29, f32 *, 0x48) - sp30;
    temp_f1_7 = M2C_BITWISE(f32, fn_80061F84((u32) &sp10, (u32) &sp1C, temp_r29 + 0xD8, var_r30, 0x80U, M2C_FIELD(temp_r29, f32 *, 0xA4), temp_f28 + M2C_FIELD(temp_r29, f32 *, 0xA0), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
    var_f0 = lbl_80387544;
    if (!(temp_f1_7 > var_f0)) {
        goto block_21;
    }
    temp_f2_5 = temp_f28 - temp_f1_7;
    if (!(var_f0 > temp_f2_5)) {
        goto block_19;
    }
    goto block_20;
block_19:
    var_f0 = temp_f2_5;
block_20:
    M2C_FIELD(temp_r29, f32 *, 0xD0) = var_f0;
    M2C_FIELD(temp_r29, f32 *, 0xD4) = (f32) lbl_80387544;
    goto block_27;
block_21:
    M2C_FIELD(temp_r29, f32 *, 0xD0) = temp_f28;
    temp_f0 = M2C_FIELD(temp_r29, f32 *, 0xBC);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f0 != lbl_80385B08) {
        goto block_23;
    }
    M2C_FIELD(temp_r29, f32 *, 0xD4) = (f32) lbl_80387540;
    goto block_27;
block_23:
    var_f3 = lbl_80387540;
    M2C_FIELD(temp_r29, f32 *, 0xD4) = (f32) (M2C_FIELD(temp_r29, f32 *, 0xD4) + (lbl_80385B08 / temp_f0));
    temp_f0_2 = M2C_FIELD(temp_r29, f32 *, 0xD4);
    if (!(temp_f0_2 > var_f3)) {
        goto block_25;
    }
    goto block_26;
block_25:
    var_f3 = temp_f0_2;
block_26:
    M2C_FIELD(temp_r29, f32 *, 0xD4) = var_f3;
block_27:
    if (!(temp_f1_7 > lbl_80387544)) {
        goto block_36;
    }
    if (!(M2C_FIELD(temp_r29, f32 *, 0xC8) > M2C_FIELD(temp_r29, f32 *, 0xD0))) {
        goto block_32;
    }
    M2C_FIELD(temp_r29, f32 *, 0xC0) = (f32) (M2C_FIELD(temp_r29, f32 *, 0xC0) - lbl_80385B08);
    if (!(M2C_FIELD(temp_r29, f32 *, 0xC0) < lbl_80387544)) {
        goto block_31;
    }
    M2C_FIELD(temp_r29, f32 *, 0xC8) = (f32) (M2C_FIELD(temp_r29, f32 *, 0xC8) - M2C_BITWISE(f32, fn_8003C370(lbl_80387544, temp_f28, M2C_FIELD(temp_r29, f32 *, 0xA8), M2C_FIELD(temp_r29, f32 *, 0xAC), M2C_FIELD(temp_r29, f32 *, 0xC8) - M2C_FIELD(temp_r29, f32 *, 0xD0))));
block_31:
    M2C_FIELD(temp_r29, f32 *, 0xC4) = (f32) M2C_FIELD(temp_r29, f32 *, 0xB8);
    goto block_35;
block_32:
    M2C_FIELD(temp_r29, f32 *, 0xC4) = (f32) (M2C_FIELD(temp_r29, f32 *, 0xC4) - lbl_80385B08);
    if (!(M2C_FIELD(temp_r29, f32 *, 0xC4) < lbl_80387544)) {
        goto block_34;
    }
    temp_f3_2 = M2C_FIELD(temp_r29, f32 *, 0xB4);
    M2C_FIELD(temp_r29, f32 *, 0xC8) = (f32) (M2C_FIELD(temp_r29, f32 *, 0xC8) + M2C_BITWISE(f32, fn_8003C370(lbl_80387544, temp_f28, temp_f3_2, temp_f3_2, M2C_FIELD(temp_r29, f32 *, 0xD0) - M2C_FIELD(temp_r29, f32 *, 0xC8))));
block_34:
    M2C_FIELD(temp_r29, f32 *, 0xC0) = (f32) M2C_FIELD(temp_r29, f32 *, 0xB0);
block_35:
    temp_f0_3 = M2C_FIELD(temp_r29, f32 *, 0xC8);
    var_f1 = temp_f0_3;
    M2C_FIELD(temp_r29, f32 *, 0xCC) = temp_f0_3;
    goto block_37;
block_36:
    var_f1 = M2C_BITWISE(f32, fn_8003C180(2U, M2C_FIELD(temp_r29, f32 *, 0xCC), M2C_FIELD(temp_r29, f32 *, 0xD0), M2C_FIELD(temp_r29, f32 *, 0xD4)));
    M2C_FIELD(temp_r29, f32 *, 0xC8) = var_f1;
block_37:
    var_r3 = fn_8015E8DC(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(temp_r29, f32 *, 0x40) = (f32) (sp10 + sp28);
    M2C_FIELD(temp_r29, f32 *, 0x44) = (f32) (sp14 + sp2C);
    M2C_FIELD(temp_r29, f32 *, 0x48) = (f32) (sp18 + sp30);
block_38:
    return var_r3;
}
