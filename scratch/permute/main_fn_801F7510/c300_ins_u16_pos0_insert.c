#include "types.h"

extern u32 __pformatter_801F779C(); /* extern */

    extern M2C_UNK __FileWrite;
u32 fn_801F7510(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, M2C_UNK arg_sp8) {
    u16 s0;
    u32 *sp70;
    M2C_UNK *sp6C;
    s32 sp68;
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
    u32 temp_r31;

    if (((s32)0)) {
        goto block_2;
    }
    sp28 = (f64) farg0;
    sp30 = (f64) farg1;
    sp38 = (f64) farg2;
    sp40 = (f64) farg3;
    sp48 = (f64) farg4;
    sp50 = (f64) farg5;
    sp58 = (f64) farg6;
    sp60 = (f64) farg7;
block_2:
    sp8 = arg0;
    spC = arg1;
    sp10 = ((s32)0);
    sp14 = ((s32)0);
    sp18 = ((s32)0);
    sp1C = ((s32)0);
    sp20 = ((s32)0);
    sp24 = ((s32)0);
    if (fwide((void *) arg0, -1) < 0) {
        goto block_4;
    }
    return -1U;
block_4:
    __begin_critical_region();
    sp68 = 0x02000000;
    sp6C = &arg_sp8;
    sp70 = &sp8;
    temp_r31 = __pformatter_801F779C(__FileWrite, arg0, arg1, &sp68);
    __end_critical_region();
    return temp_r31;
}
