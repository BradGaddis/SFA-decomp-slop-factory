#include "types.h"

extern void fn_800C9BF0(s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern const f32 lbl_8038A7F4;
extern const f32 lbl_8038A80C;
extern const s32 lbl_8038A7D8;
extern const s32 lbl_8038A7E0;
extern const u16 lbl_8038A7DC;
extern u8 lbl_8021D220[];

void fn_80123C54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0) {
    u16 s0;
    u16 sp10;
    s32 spC;
    s32 sp8;
    f32 var_f1;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;

    var_r5 = arg2;
    var_r6 = arg3;
    var_f1 = farg0;
    switch (arg4) {                                 /* irregular */
    case 0:
        var_r4 = 0xA6;
        break;
    case 2:
        var_r4 = 0xA6;
        break;
    case 3:
        var_r4 = 0x10E;
        break;
    default:
        var_r4 = 0x10D;
        break;
    }
    spC = lbl_8038A7D8;
    sp10 = lbl_8038A7DC;
    sp8 = lbl_8038A7E0;
    if (var_f1 != lbl_8038A80C) {

    } else {
        var_f1 = lbl_8038A7F4;
    }
    if ((u32) var_r6 != 0U) {

    } else {
        var_r6 = (s32) &spC;
    }
    if ((u32) var_r5 != 0U) {

    } else {
        var_r5 = (s32) lbl_8021D220;
    }
    fn_800C9BF0(arg0, var_r4, var_r5, var_r6, arg1, (s32) &sp8, lbl_8038A7D8, arg1, var_f1);
}
