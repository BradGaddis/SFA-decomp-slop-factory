#include "types.h"
extern u32 __StringRead;

u32 fn_801F9520(u32 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, M2C_UNK arg_sp8) {
    u32 *self = arg0;
    u32 *sp78;
    M2C_UNK *sp74;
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
    s32 spC;
    u32 sp8;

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
    sp8 = (unsigned int)(self);
    spC = M2C_ERROR(/* Read from unset register $r4 */);
    sp10 = M2C_ERROR(/* Read from unset register $r5 */);
    sp14 = M2C_ERROR(/* Read from unset register $r6 */);
    sp18 = M2C_ERROR(/* Read from unset register $r7 */);
    sp1C = M2C_ERROR(/* Read from unset register $r8 */);
    sp20 = M2C_ERROR(/* Read from unset register $r9 */);
    sp24 = M2C_ERROR(/* Read from unset register $r10 */);
    sp70 = 0x02000000;
    sp74 = &arg_sp8;
    sp78 = &sp8;
    sp68 = (unsigned int)(self);
    if ((self == 0) || ((s8) *self == 0)) {
        return -1U;
    }
    sp6C = 0;
    return fn_801F9674((u32) __StringRead, (u32) &sp68, M2C_ERROR(/* Read from unset register $r4 */), (u32) &sp70, farg0);
}
