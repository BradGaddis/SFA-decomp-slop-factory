#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80359A00;

u32 fn_801A8084(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, M2C_UNK arg_sp8) {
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
    s32 spC;
    u32 sp8;
    s32 var_r3;
    u32 b0;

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
    spC = M2C_ERROR(/* Read from unset register $r4 */);
    sp8 = arg0;
    sp10 = M2C_ERROR(/* Read from unset register $r5 */);
    sp14 = M2C_ERROR(/* Read from unset register $r6 */);
    sp18 = M2C_ERROR(/* Read from unset register $r7 */);
    sp1C = M2C_ERROR(/* Read from unset register $r8 */);
    sp20 = M2C_ERROR(/* Read from unset register $r9 */);
    sp24 = M2C_ERROR(/* Read from unset register $r10 */);
    sp68 = 0x01000000;
    sp6C = &arg_sp8;
    sp70 = &sp8;
    var_r3 = fn_801F7400((u8 *)&lbl_80359A00 + 8, (s32) arg0, (s32) &sp68);
    if (((s32 (*)(s32, void *)) M2C_FIELD(&lbl_80359A00, s32 (**)(s32, void *), 0)) != NULL) {
        var_r3 = M2C_FIELD(&lbl_80359A00, s32 (**)(s32, void *), 0)(M2C_FIELD(&lbl_80359A00, s32 *, 4), (u8 *)&lbl_80359A00 + 8);
    }
    return (u32) var_r3;
}
