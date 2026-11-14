#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 sp6C;
extern u32 sp68;
extern u32 sp64;
extern u32 sp62;
extern u32 sp34;
extern u32 sp30;

__declspec(section ".data") extern M2C_UNK lbl_8022C4B8;
extern const f32 lbl_8038839C;
extern volatile f32 lbl_803883A0;
extern f32 lbl_803883A4;
extern const f32 lbl_803883A8;

u32 fn_80086B24(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 sp20;
    M2C_UNK sp38;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    M2C_UNK sp5C;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f7;
    s32 temp_r28;
    s32 temp_r28_2;
    s8 var_r4;
    u32 temp_ret;
    void *temp_r27;
    u8 *var_r3;
    u8 *temp_r29;

    var_r4 = 0;
    temp_r28 = M2C_FIELD(arg0, s32 *, 0x68) & 3;
    temp_r27 = (void *)(arg0 + (temp_r28 * 0x18));
    M2C_FIELD(temp_r27, f32 *, 0xA8) = (f32) lbl_8038839C;
    M2C_FIELD(temp_r27, f32 *, 0xAC) = (f32) lbl_8038839C;
    M2C_FIELD(temp_r27, f32 *, 0xB0) = (f32) lbl_8038839C;
    M2C_FIELD(temp_r27, f32 *, 0xB4) = (f32) lbl_8038839C;
    if (M2C_FIELD(temp_r27, f32 *, 0xB4)) M2C_FIELD(temp_r27, f32 *, 0xB8) = (f32) lbl_8038839C;
    M2C_FIELD(temp_r27, s16 *, 0xBC) = 0;
    M2C_FIELD(temp_r27, s8 *, 0xBE) = 0;
    M2C_FIELD(temp_r27, s8 *, 0xBF) = 0;
    if (temp_r28 == 3) {
        var_r3 = M2C_FIELD(arg0, void **, 0x88);
        temp_f4 = M2C_FIELD(var_r3, f32 *, 0) + M2C_FIELD(arg0, f32 *, 0x8C);
        temp_f2 = M2C_FIELD(var_r3, f32 *, 4) + M2C_FIELD(arg0, f32 *, 0x90);
        sp14 = temp_f4;
        temp_f3 = M2C_FIELD(var_r3, f32 *, 8) + M2C_FIELD(arg0, f32 *, 0x94);
        sp18 = temp_f2;
        sp1C = temp_f3;
        if (&sp14 == NULL) {

        } else {
            temp_f5 = temp_f4 - M2C_FIELD(arg0, f32 *, 0x3C);
            sp8 = temp_f5;
            temp_f4_2 = temp_f2 - M2C_FIELD(arg0, f32 *, 0x40);
            spC = temp_f4_2;
            temp_f3_2 = temp_f3 - M2C_FIELD(arg0, f32 *, 0x44);
            sp10 = temp_f3_2;
            temp_f7 = (temp_f3_2 * temp_f3_2) + ((temp_f5 * temp_f5) + (temp_f4_2 * temp_f4_2));
            if (lbl_8038839C < temp_f7) {
  var_f7 = temp_f7 * temp_f6;
                 temp_f6 = (f32) __frsqrte(temp_f7);
                sp8 = temp_f5 * temp_f6;
                spC = temp_f4_2 * temp_f6;
                sp10 = temp_f6 * temp_f3_2;
            } else {
                var_f7 = lbl_8038839C;
                sp8 = lbl_8038839C;
                spC = lbl_8038839C;
                sp10 = lbl_803883A0;
            }
            var_r3 = (unsigned char *)(fn_800612E4(arg0 + 0x3C, (u32) &sp8, 0U, 0U, 1U, lbl_803883A4, var_f7 - lbl_803883A0));
            if (var_r3 != NULL) {
                var_r4 = 1;
            } else {
                var_r4 = 0;
            }
        }
        M2C_FIELD(temp_r27, s8 *, 0xBE) = var_r4;
    } else {
        fn_8001295C((s32) &sp38, arg0 + 0x48, 4);
        fn_800131C4(&sp2C, (u8 *)&lbl_8022C4B8 + 0x230 + (temp_r28 * 0xC), &sp38);
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x3C);
        temp_r28_2 = temp_r28 * 4;
        temp_r29 = (u8 *)&lbl_8022C4B8 + 0x254;
        sp20 = temp_f2_2;
        temp_f4_3 = *(temp_r28_2 + temp_r29);
        temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x40);
        sp24 = temp_f3_3;
        temp_f1 = (sp30 * temp_f4_3) + temp_f3_3;
        temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x44);
        sp28 = temp_f3_4;
        sp20 = (sp2C * temp_f4_3) + temp_f2_2;
        sp24 = temp_f1;
        sp28 = (sp34 * temp_f4_3) + temp_f3_4;
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x40) - M2C_BITWISE(f32, fn_80066520((u32) &sp20, (u32) &sp5C, 0U, 1U, temp_f1));
        M2C_FIELD(temp_r27, f32 *, 0xB8) = temp_f1_2;
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if ((temp_f1_2 == lbl_803883A8) || (sp62 == 0x1F)) {
            M2C_FIELD(temp_r27, s8 *, 0xBF) = 1;
            M2C_FIELD(temp_r27, s16 *, 0xBC) = sp62;
        }
        sp20 = M2C_FIELD(arg0, f32 *, 0x3C);
        sp24 = M2C_FIELD(arg0, f32 *, 0x40);
        sp28 = M2C_FIELD(arg0, f32 *, 0x44);
        temp_ret = fn_80061F84((u32) &sp20, (u32) &sp2C, (u32) &sp5C, 0U, 1U, *((u8 *)&lbl_8022C4B8 + 0x260 + temp_r28_2), *(temp_r29 + temp_r28_2), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        temp_f1_3 = M2C_BITWISE(f32, temp_ret);
        var_r3 = (unsigned char *)(temp_ret);
        if (temp_f1_3 > lbl_8038839C) {
            var_r3 = (u8 *)&lbl_8022C4B8 + 0x26C;
            temp_f1_4 = *(temp_r29 + temp_r28_2) - temp_f1_3;
            M2C_FIELD(temp_r27, f32 *, 0xB4) = temp_f1_4;
            M2C_FIELD(temp_r27, f32 *, 0xA8) = sp64;
            M2C_FIELD(temp_r27, f32 *, 0xAC) = sp68;
            M2C_FIELD(temp_r27, f32 *, 0xB0) = sp6C;
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (temp_f1_4 == *(var_r3 + temp_r28_2)) {
                M2C_FIELD(temp_r27, s8 *, 0xBE) = 1;
            }
        }
    }
    M2C_FIELD(arg0, s8 *, 0x10B) = 0;
    temp_f3_5 = M2C_FIELD(arg0, f32 *, 0x3C) - M2C_FIELD(arg0, f32 *, 0x70);
    temp_f5_2 = M2C_FIELD(arg0, f32 *, 0x40) - M2C_FIELD(arg0, f32 *, 0x74);
    temp_f4_4 = M2C_FIELD(arg0, f32 *, 0x44) - M2C_FIELD(arg0, f32 *, 0x78);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x7C);
    sp14 = temp_f3_5;
    sp18 = temp_f5_2;
    sp1C = temp_f4_4;
    if (((temp_f4_4 * temp_f4_4) + ((temp_f3_5 * temp_f3_5) + (temp_f5_2 * temp_f5_2))) > (temp_f0 * temp_f0)) {
        M2C_FIELD(arg0, s8 *, 0x10B) = 1;
    }
    return (u32) var_r3;
}
