#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D9AA4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32, f32);

extern "C" void *lbl_803861DC;
extern "C" void *lbl_803861E0;
extern "C" const f32 lbl_803894F0;
extern "C" f32 lbl_803894F4;

extern "C" u32 fn_800DF928(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp58;
    u32 sp54;
    u32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    u32 sp20;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_r3;

    u32 sp24;
    u32 sp28;
    u32 sp18;
    u32 sp1C;
    if (arg2 == 0) {
        temp_f3 = M2C_FIELD(lbl_803861E0, f32 *, 0x80);
        if (lbl_803894F0 == temp_f3) {
            temp_r3 = M2C_FIELD(lbl_803861E0, f32 *, 0x88);
            M2C_FIELD(arg0, f32 *, 0) = temp_r3;
            M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0x8C);
            M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0x90);
            return M2C_BITWISE(u32, temp_r3);
        }
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (farg0 == temp_f3) {
            temp_f8 = farg0 / temp_f3;
            temp_f3_2 = M2C_FIELD(lbl_803861E0, f32 *, 0x88);
            temp_f4 = M2C_FIELD(lbl_803861E0, f32 *, 0x8C);
            temp_f1 = M2C_FIELD(lbl_803861E0, f32 *, 0x94) - temp_f3_2;
            temp_f5 = M2C_FIELD(lbl_803861E0, f32 *, 0x90);
            temp_f7 = M2C_FIELD(lbl_803861E0, f32 *, 0x98) - temp_f4;
            temp_f6 = M2C_FIELD(lbl_803861E0, f32 *, 0x9C) - temp_f5;
            sp38 = temp_f1;
            sp3C = temp_f7;
            sp40 = temp_f6;
            M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f3_2 + ((f32) temp_f1 * temp_f8));
            M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f4 + ((f32) temp_f7 * temp_f8));
            M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f5 + ((f32) temp_f6 * temp_f8));
            return arg0;
        }
  temp_f0 = M2C_FIELD(lbl_803861E0, f32 *, 0xA0) - temp_f3_3;
         temp_f3_3 = M2C_FIELD(lbl_803861E0, f32 *, 0x94);
        temp_f4_2 = M2C_FIELD(lbl_803861E0, f32 *, 0x98);
        temp_f8_2 = (farg0 - temp_f3) / (lbl_803894F4 - temp_f3);
        temp_f5_2 = M2C_FIELD(lbl_803861E0, f32 *, 0x9C);
        sp2C = temp_f0;
        temp_f6_2 = M2C_FIELD(lbl_803861E0, f32 *, 0xA4) - temp_f4_2;
        temp_f7_2 = M2C_FIELD(lbl_803861E0, f32 *, 0xA8) - temp_f5_2;
        sp30 = temp_f6_2;
        sp34 = temp_f7_2;
        M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f3_3 + ((f32) temp_f0 * temp_f8_2));
        M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f4_2 + ((f32) temp_f6_2 * temp_f8_2));
        M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f5_2 + ((f32) temp_f7_2 * temp_f8_2));
        return arg0;
    }
    temp_f1_2 = M2C_BITWISE(f32, fn_800D9AA4((u32) &sp20, arg1, arg2 - 1, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), farg0, farg1, farg2, farg3));
    sp50 = sp20;
    sp54 = sp24;
    sp58 = sp28;
    fn_800D9AA4((u32) &sp14, arg1, arg2, sp24, sp20, (f32)(temp_f1_2) , (f32)(M2C_ERROR(/* Read from unset register $f2 */)) , (f32)(M2C_ERROR(/* Read from unset register $f3 */)) , (f32)(M2C_ERROR(/* Read from unset register $f4 */)) );
    sp44 = sp14;
    sp48 = sp18;
    sp4C = sp1C;
    temp_f4_3 = M2C_BITWISE(f32, sp50) - sp44;
    temp_f2 = M2C_BITWISE(f32, sp54) - sp48;
    temp_f6_3 = *((u8 *) (arg1) + M2C_FIELD(lbl_803861DC, u8 *, 0x55));
    temp_f3_4 = sp58 - sp4C;
    spC = temp_f2;
    sp8 = temp_f4_3;
    sp10 = temp_f3_4;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (sp44 + ((f32) temp_f4_3 * temp_f6_3));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (sp48 + ((f32) temp_f2 * temp_f6_3));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (sp4C + ((f32) temp_f3_4 * temp_f6_3));
    return (u32) lbl_803861DC;
}
