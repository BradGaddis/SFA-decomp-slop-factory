#include "types.h"

extern s32 fn_8015D214(s32);
extern void fn_80011CCC(s32, s32);
extern void fn_80014538(s32);
extern void fn_80162418(u32, u32, f32);
extern u8 lbl_802CAFF0[];
extern u8 lbl_802CD490[];

s32 fn_8009338C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    M2C_UNK sp8;
    s32 var_r28;
    u8 *var_r29;
    u32 b0;

    var_r29 = lbl_802CAFF0;
    var_r28 = 0;
loop_2:
    if (var_r28 < arg2) {
        fn_80014538((s32) &sp8);
        fn_80011CCC((s32) var_r29, (s32) &sp8);
        var_r29 += 0x40;
        var_r28 += 1;
        goto loop_2;
    }
    fn_80011CCC((s32) lbl_802CD490, arg1);
    fn_8015D214((s32) lbl_802CD490);
    fn_80162418((u32) arg0, (u32) lbl_802CAFF0, farg0);
    return 0;
}
