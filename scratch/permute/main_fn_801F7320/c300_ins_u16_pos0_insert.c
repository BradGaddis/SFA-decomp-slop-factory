#include "types.h"
extern u32 fn_801F76D8();

u32 __pformatter_801F779C(u32 (*)(void *, void *, s32), u32 *, u32, s32 *); /* extern */

u32 fn_801F7320(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, M2C_UNK arg_sp8) {
    u16 s0;
    u32 *sp7C;
    M2C_UNK *sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    u32 sp68;
    f64 sp60;
    f64 sp58;
    f64 sp50;
    f64 sp48;
    f64 sp40;
    f64 sp38;
    f64 sp30;
    f64 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u32 spC;
    u32 sp8;
    u32 temp_r3;
    u32 var_r4;

    if (M2C_ERROR(/* Read from unset register $cr0_eq */)) {
        sp28 = (f64) farg0;
        sp30 = (f64) farg1;
        sp38 = (f64) farg2;
        sp40 = (f64) farg3;
        sp48 = (f64) farg4;
        sp50 = (f64) farg5;
        sp58 = (f64) farg6;
        sp60 = (f64) farg7;
    }
    spC = arg1;
    sp8 = arg0;
    sp10 = M2C_ERROR(/* Read from unset register $r5 */);
    sp14 = M2C_ERROR(/* Read from unset register $r6 */);
    sp18 = M2C_ERROR(/* Read from unset register $r7 */);
    sp1C = M2C_ERROR(/* Read from unset register $r8 */);
    sp20 = M2C_ERROR(/* Read from unset register $r9 */);
    sp24 = M2C_ERROR(/* Read from unset register $r10 */);
    sp74 = 0x02000000;
    sp78 = &arg_sp8;
    sp7C = &sp8;
    sp68 = arg0;
    sp6C = -1;
    sp70 = 0;
    temp_r3 = __pformatter_801F779C(fn_801F76D8, &sp68, arg1, &sp74);
    if (arg0 != 0) {
        var_r4 = -2U;
        if (temp_r3 < -1U) {
            var_r4 = temp_r3;
        }
        *((u8 *) (arg0) + var_r4) = 0;
    }
    return temp_r3;
}
